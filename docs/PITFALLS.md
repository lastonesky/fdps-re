# FDPS 还原踩坑指南（实战固化）

> 本文件记录 2026-12-12 第十五～二十三轮 smoke test 中踩过的坑，
> 每条都有崩溃现场与修复证据。**改代码前先读本文**，尤其是 de-guest 一节。
> 与 `docs/METHODOLOGY.md`（还原方法论）配套使用。

## 0. 最高频坑：64 位 host 的指针语义（de-guest）

原版是 32 位 DOS 程序，**指针与线性地址都是 u32，且在 flat 地址空间里是同一个数**。
搬到 64 位 host 后，`malloc()` 返回 48 位真指针，塞进 u32 就截断；塞进
`FDPS_AT(addr)` 又会被二次映射（加 `fdps_orig_mem` 基址）。这两类错误今天
制造了 20+ 次崩溃，是本项目第一大坑。

### 判据（de-guest rule，源自 FD2 `src/include/fd2_native.h:16-18`）

| cell 来源 | 语义 | host 访问方式 |
|---|---|---|
| `malloc` / `fdps_malloc32` / `sub_2A110` / `sub_39940` / `*_ptr` 赋值 | **真指针** | 直接解引用 `*(u8*)p`，**绝不** `FDPS_AT` |
| 标量全局（`dword_69CF4` 场景号等） | 数值 | `FDPS_AT` 镜像 |
| 显存地址（`0xA0504` 等） | guest 线性 | `VGA_P(addr)` 转换后 host 指针运算 |
| 资源表基（`dword_653F0`/`643F0` 等，反编译有 `offset` 或 `[]`） | guest 线性 | `FDPS_PTR` / `FDPS_AT` |

**关键判据**：反编译里 `*(_DWORD*)(base + ...)` 的 `base` 若是 malloc 来的 =
真指针，直接解引用；若是 `offset dword_XXXX` 或纯常量 = 线性地址。

### 今天踩过的具体实例（全部已修）

1. `sub_21620`：saf 数据指针 `v7` 当线性地址用 `FDPS_AT` → 首次读 opcode 就崩。
2. `sub_22BB0`：`free(0x60138)`——0x60138 是静态线性 slot(0x30000)，不能 free。
3. opcode 处理器 12 处：读 `(a2+a1)` 的 saf 数据误用 `FDPS_AT`。
4. `sub_20A40`：`v12=malloc(86400)` 存进 `int` → 0x55555559c380 截断成 0x5559c380。
5. `sub_569CE`：gfx 参数 `(v11<<16)|v10` 是 packed 坐标不是指针（见 §2 Hex-Rays 误译）。
6. `sub_177C0`：FILE* 存进 `int` 再 fseek/fclose → 用 `intptr_t`。
7. `dword_60120`：malloc 真指针存 u32 → 用 `PTR_STORE`/`PTR_LOAD` + `fdps_malloc32`。
8. `sub_15B80`：`dword_643C4` 是**值**（真指针）不是地址，表偏移要读 `*(u32*)(值+...)`。
9. `sub_207F0`：v2/v3/v4/v7 四个 malloc 指针全声明成 `int`。
10. `sub_2FFC0`：a1/a3/a5/a9/a10 全是真指针（反编译 `*(_DWORD*)` 直接解引用）。
11. `sub_2D930`/`sub_2C0C0`：目标缓冲真指针被层层传参截断。

**统一防线**：新代码必用 `PTR_LOAD(cell)` / `PTR_STORE(cell,p)`（fdps_orig.h），
维护者名单在 `platform.c:fdps_ptr_cells[]`。它们拒绝 64 位指针和非指针 cell。

**教训**：改任何函数前，先看 `check.c` 单测怎么传参——今天就因为把 `sub_2FFC0`
内部 `FDPS_AT` 改成直接解引用，破坏了 check.c 用线性地址写的单测，导致回归。

## 1. 别信反编译器的"结构体访问"——先核汇编

### Hex-Rays 经典误译：`[ebp+0x1C]` → `a1+28`

反编译写：
```c
word_70028 = *(_WORD *)(a1 + 28);   // 看起来像读结构偏移 +28
word_7002A = *(_WORD *)(a1 + 30);
```
汇编真身：
```asm
mov dx, [ebp+1Ch]    ; 0x1C = 28 十进制
mov dx, [ebp+1Eh]    ; 0x1E = 30 十进制
```
Hex-Rays 把**栈偏移 0x1C/0x1E** 写成十进制 28/30 的"结构字段偏移"，
还把 `unaff_EBP` 命名为参数 `a1`——双重误导。真相是读同一栈参数的
**低16位/高16位**（packed 坐标 `(v11<<16)|v10`），不是读指针。

**Ghidra 交叉验证**（`analysis/ghidra/` 有导出）：Ghidra 保留
`*(ushort *)(unaff_EBP + 0x1c)` 十六进制偏移，还标注 `unaff_EBP`，
无误译。两款反编译器结论冲突时，**以汇编为准**，再用 Ghidra 交叉核。

### 通用规则

- `__usercall` / 寄存器 ABI 函数（RLE 变体等）的反编译参数表达**不可信**，
  必须逐条读汇编 + capstone 精确定址。
- **objdump 相对偏移 ≠ 绝对地址**：今天多次把 objdump 的 `0x6c` 相对偏移
  当绝对地址，导致分支判断全错、误判十几次。用 capstone 直接给绝对地址：
  `python3 -c "from capstone import *; ... md.disasm(code, 0x569CE)"`。

## 2. 逐字节反编译靠不住时——用真 CPU 执行原始字节

### 指令级 ground truth 工具

| 工具 | 用途 |
|---|---|
| `tools/fdps_trace_host.py` | **通用 trace 宿主**：加载 seg_*.bin，任意地址执行原始 x86，逐指令显示地址/指令/寄存器；支持 --reg/--push/--load FILE@ADDR/--memwrite/--break/--watch/--trace；ret 自动停 |
| `tools/fdps_uc_rle.py` | Unicorn 执行 sub_569CE 原始字节的专用 harness |
| `tools/fdps_rle_trace.py` | 离线 RLE token 轨迹分析 |
| `analysis/ghidra/` | Ghidra 反编译交叉验证证据 |

**为什么不用 DOSBox-X**：系统 dosbox-x 2026.12.01 未编 GDB stub；内建调试器
画在 SDL surface，pty 抓不到。而 FDPS.EXE 是 DOS4GW LE 保护模式程序（MZ
只是 stub），不能直接用 Unicorn 加载——但 `analysis/seg_*.bin` 已是加载后的
32 位线性镜像，可绕过 DOS 层直接执行任意函数，这就是最可靠的 trace 宿主。

**典型用法**（trace sub_569CE + 加载 CEL 数据块）：
```bash
python3 tools/fdps_trace_host.py 569CE \
  --load /tmp/face_block.bin@40014000 \
  --reg EBP=90000 --reg ESI=40014017 --reg EDI=A0000 \
  --memwrite 9001c=0400 --memwrite 9001e=0200 \
  --maxins 4000 --break 56B09 --trace
```

### Unicorn 使用的两个陷阱

1. `emu_start(start, until)` 的 `until` 是"停在这里的地址"。若目标函数紧邻
   另一个函数（0x569CE 后面就是 0x56B39），设 `until=下一个函数地址` 会在
   `call` 跳过去时提前停——要设成永不执行的地址如 `0xDEADBEEF`。
2. EBX/EBP 等 16 位临时寄存器：x86 里 `mov bx,...` 只改低16位，但 hook 里
   读整个寄存器会混入高位。跟踪 16 位计数器时始终 `& 0xffff`。

## 3. RLE/tiled 解码专项

- `case 9/11` gfx ABI（`sub_5738B`/`sub_57686`）：`gfx[0]=0x653F0`、
  `gfx[2]=0x643F0` 都是 **guest LINEAR 地址**（汇编 `offset dword_653F0`），
  不是数值/真指针。混合公式见 RECON_STATUS「RLE case9/11 gfx ABI 攻克」。
- `sub_56B39` 的 ESI 增量（capstone+Unicorn 实证，别再猜）：
  `n = (token & 0x3F) + 1`；00-3F: `lodsb(+1)+inc esi(+1)=+2`；
  40-7F: `+2` 且 BX-=2n；80-BF: `+1+n`；C0-FF: `+1`。
  曾经把 00-3F 只算 +1，导致每次调用消耗差 85 倍、src 越界 267KB。
- `sub_569CE` 行推进的 `pop esi`（0x56AF4）在 for 循环**之前**恢复入口
  ESI——src 重置的位置放在循环后是错的。
- `0xD7` 是 RLE `0xC0-FF` 的 skip 分支 n=24=跳过整行，是正常透明行，不是空帧。

## 4. 场景回放与 golden

- `FDPS_RUN_21620=1` opt-in smoke test 走 `scene_harness` 调
  `sub_21620("ICON00.DAT")`，可暴露对白链的 de-guest bug。默认关闭，
  不影响 golden。
- **任何改动后必跑** `sh tools/fdps_verify.sh`：title golden 必须仍
  0/64000，690 个 CEL/SAF/FON byte-exact，field_spawn diff 必须仍 3497。
- 工作树改动多时，先 `make -C reconstruct check` 快速确认单测没被破坏，
  再跑完整 verify。

## 5. 目录与职责（详见 METHODOLOGY.md）

- `reconstruct/`：权威 1:1 还原代码树，只放逐字游戏逻辑。
- `reconstruct/platform.c`：平台 shim（音频/CD/CRT no-op、指针 seam、scratch）。
- `analysis/decomp/`：只读反编译语料，不手工改写。
- `analysis/ghidra/`：Ghidra 交叉验证证据（本轮新增）。
- `tools/`：分析工具与 trace 宿主。
- `.workbuddy/`：本地 memory（**被 .gitignore 忽略，不入库**）——
  恢复进度用 `docs/RESUME.md`，不要依赖 .workbuddy 内容。
