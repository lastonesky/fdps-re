# FDPS 还原踩坑指南（实战固化）

> 本文件记录 2026-12-12～2026-12-15 多轮 smoke / 实机测试踩过的坑，
> 每条都有崩溃现场与修复证据。**改代码前先读本文**，尤其是 de-guest 与
> 64 位参数截断两节。与 `docs/METHODOLOGY.md`（还原方法论）配套使用。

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

### 2026-12-15 复发：`resu()`/`res_p()`/`sub_140E0()` 返回值又套 `FDPS_AT`

这是同一类坑在实机流程里再次集中爆发，根因都一样：

| 取得方式 | 实际语义 | 正确访问 |
|---|---|---|
| `res_p(cell)` / `resu(cell)` / `sub_2A110` / `sub_39940` | 已是 host 真指针（或映射后的 host 指针） | 直接 `*(u8*)(p+off)`，**禁止**再套 `FDPS_AT`/`FDPS_PTR` |
| `sub_140E0(saf_host_ptr, i)` | 返回 host 指针（`saf_base + offset`） | 直接解引用 |
| `sub_2CFA0(i)` / `FDPS_AT(u32, A_MAN_DATA)`（=`0x78000`） | guest 线性地址 | **必须** `FDPS_PTR`/`FDPS_AT` |
| 资源指针 cell（`0x63FE0` 等）的裸值 | 低 4GiB host 指针 | 先 `res_p`/`resu` 再直接解引用 |

具体崩溃实例（均已修）：

- `sub_12230`：`v6 = resu(FDPS_AT(u32,0x63FE0)) + 23*v11` 后写
  `FDPS_AT(u8, v6+11)` → `fdps_orig_mem + 0x400e3000 + 11` 非法访问。
  同文件 `sub_125C0`、`sub_28430`、`sub_132B0`、`sub_13920`、`sub_1C4F0`、
  `sub_1C370`、`sub_19F60`、`sub_288C0`、`sub_196B0`、`sub_26270`、
  `sub_27150`、`sub_13C90`、`sub_12C10`、`sub_1A4A0`、`sub_18D50` 等
  同类表达式一并清理。
- `sub_25AF0`（物品/技能列表确认使用物品）：`FDPS_AT(u8, resu(...)+...)`。
- `sub_24D40`（装备/属性汇总）：单位表基址误写 `0x653F0`（RLE 混合表），
  正确应为 `sub_2CFA0(a1)`。
- `sub_25FB0`（装备兼容性）：`sub_2CFA0()` 返回的线性地址被直接 `*(u8*)` 解引用。
- `sub_119B0`（交互/物品界面 ESC 收尾）：`FDPS_AT(u32, A_MAN_DATA)+80*a1`
  是线性地址，却直接 `*(u8*)` 写入；应 `FDPS_PTR(...)[5] |= 0x80`。
- 反向错误：`sub_10DA0` 对线性地址直接 `*(u8*)`、`sub_2E370` 对线性地址直接
  `memset` → 均改为 `FDPS_AT`/`FDPS_PTR`。

**快速判据**：看到 `FDPS_AT(..., <变量>+off)` 时，先确认 `<变量>` 来自
`sub_2CFA0`/常量线性 slot，还是来自 `res_p/resu/sub_2A110/sub_39940/sub_140E0`。
后者一定是 bug。新代码优先保留 `resu/res_p` 结果类型为 `intptr_t`/`u8*`，
从类型上阻止再次经过 `FDPS_AT` 映射。

### 64 位参数截断 / 栈指针（2026-12-15 集中修复）

除了 `malloc` 指针，**栈上缓冲区和数组地址**也经常被写成 `int` 截断：

- `sub_26DD0` / `sub_26200` / `sub_1F8E0` / `sub_26FA0` / `sub_2A1C0`：
  `a2`/`a1` 参数从 `int` 改为 `intptr_t`；否则调用方 `(int)v9` 把栈地址
  截成低 32 位（残骸值如 `0xed0a8c24`），传进函数后立刻 SIGSEGV。
- `sub_25280`：菜单使能标志应是 4 元素数组 `vflags[4]`，不能拆成独立标量；
  `sub_160D0((int)&v8)` 会把栈地址截断，改传 `intptr_t vflags`。
- `sub_25990` / `sub_25AF0` / `sub_25D70` 等多处 `(int)malloc(...)` /
  `(int)v8` 去截断，统一改 `intptr_t`。
- `sub_168D0(a1, a2)` 调用参数写错：第一个参数应是 `sub_16830()` 返回的
  64000 字节状态缓冲，不是角色编号 `a1`；否则 ESC 退出时 `sub_16E70`
  拷 64000 字节越界崩溃。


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


## 6. 运行时/UI 专项修复（2026-12-15）

这一轮接实机流程后修掉的非 de-guest 逻辑 bug，改代码时可作参照：

| 位置 | 现象 | 根因 / 修复 |
|---|---|---|
| `sub_2DA80` | 地图空白处 AP/DP 显示巨大溢出值 | 地形表 `0x60040/0x60058` 索引漏乘 4；应为 `+ 4*byte_69D09` |
| `sub_15850` | 空白处按回车，四格菜单位置错成 9452 | `ys[4]` 顺序抄错；asm 为 `{dy-sin, dy+cos, dy-cos, dy+sin}`（9 宫格 8/6/2/4） |
| `sub_14E90` | 进入报告/存档菜单后其他三图标不变 | 图标表基址 `0x146D0` 应为 `0x146F0` |
| `sub_57503` | 移动范围半透明越来越亮最后全白 | RLE case10 的固定色表/精灵表 `0x2400` 偏移取反 |
| `sub_3D622` + `fdps_free32` | 菜单 END 退出时报错/崩溃 | 补音频关闭平台 no-op；`fdps_free32` 忽略 `<FDPS_MEM_SIZE` 的 guest 线性 slot |
| `demo/fdps_play.c` | Esc 应按原版取消/返回，不应直接退前端 | Esc 透传为 DOS scan code 1；游戏主函数返回后由 `game_done` 请求退出窗口；补 key release |
| LOAD 菜单链 | 点 LOAD / CONTINUE 崩溃 | 新增 `reconstruct/game_load.c`（`sub_24460/24620/24800/24A10/2F910`），统一 `intptr_t` 备份缓冲并修正线性槽位释放 |
| CONTINUE TURN 动画 | 只剩一个 `1` 从一侧进入 | 恢复 `sub_1E810` 的 `Turn.saf` 与 `dword_1C250` 偏移序列，按 asm 写回 EffectCtx[3]/[6] |

## 7. 调试工具与自动化测试的安全坑

### 7.1 XTEST 注入按键会把 pi 会话打断（`Operation aborted`）

复现链条：用 Xlib XTEST 给游戏窗口注入按键 → 游戏崩溃/退出导致窗口关闭 →
脚本继续发下一个 `Escape` → X 焦点已回终端，Escape 被 pi TUI 识别为“取消当前操作”
→ bash 工具报 `Command aborted`，模型请求报 `Operation aborted`。

防线（`/tmp/keytest.py` 已实现）：
- 每次发键前重新确认 `win.get_attributes()` 成功（窗口存活）。
- 每次发键前重新 `set_input_focus` 并校验焦点确实在目标窗口；`BadMatch` /
  `BadWindow` 立即退出，不发送按键。
- keypress/keyrelease 之间也检查窗口；窗口消失绝不补发按键。
- 更推荐回归测试用 `FDPS_KEYS=...` + `FDPS_KEY_INTERVAL=...` 走游戏内存键盘环，
  完全不经过 XTEST / 终端焦点。

### 7.2 gdb 与构建/运行的小坑

- `gdb -batch` 捕获 SIGSEGV、打印 bt 后退出会关掉游戏窗口；若后台还有 XTEST
  脚本，正是 7.1 的触发条件。
- 复现偶发崩溃时，可直接在 gdb 里对已加载存档的进程 `call sub_12230(2,1)`
  （或用 `FDPS_KEYS` 确定性驱动）验证具体函数；`call` 过程中设断点会触发
  “program stopped while in a function called from GDB”，需要 `set
  unwind-on-signal off` 或先确认输入状态再调。
- 后台旧游戏进程会占用 `FDPS/fdps_re`，`make install-play` 报
  “文本文件忙（Text file busy）”时先 `pkill -x fdps_re`；否则 gdb 跑的还是
  旧二进制，会看到“源码比可执行文件新”的 warning，误导排查。
- 改完先 `make -C reconstruct check`，再 `make -C demo install-play`，
  实机回归可配合 `FDPS_KEY_DEBUG=1 FDPS_KEYS=...` 看按键是否被消费。
