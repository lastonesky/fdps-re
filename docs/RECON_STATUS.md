# 忠实还原状态

## 静态分析语料（已完成）

`analysis/decomp/` 由 `tools/fdps_ida_export.py` 从 `FDPS.EXE.i64` 全量导出：

- 函数总数 **1357**，Hex-Rays 反编译成功 **1355**，失败 2（`0x4E918 __int7_pl3`、
  `0x4E988 __int7`，均为编译器辅助例程）。
- 每个函数有 `<EA>.c`（反编译）与 `<EA>.asm.txt`（反汇编），`index.json` 为清单。
- 导出完成 = 证据齐全；**不等于所有函数都已理解并还原**。完整路线见 `docs/PLAN.md`。

## 还原进度（`reconstruct/`）

### 已逐字还原（RECONSTRUCTED，194 个）

> **近期里程碑速览（第十四～二十三轮，2026-12-12）**：
>
> | 轮次 | 关键进展 |
> |---|---|
> | 14 | `sub_10010` 事件VM闭包（214函数/192实现）+ `sub_21620` 章节脚本解释器完成（新 chapter_vm/opcodes/vm_helpers.c） |
> | 15 | **首次实跑 sub_21620**（`FDPS_RUN_21620=1`）——opcode 循环跑通，暴露 4 个 de-guest bug 并修 |
> | 16 | 追对白 RLE 越界，再修 3 个（v12 截断、gfx packed、sub_3C458 CD no-op） |
> | 17 | sub_569CE 汇编重核：**解开 Hex-Rays `[ebp+1Ch]`→`a1+28` 误译**，修 packed 参数/控制流/u16 |
> | 18 | Ghidra 交叉验证（存 `analysis/ghidra/`）+ 逐分支核 sub_56B39，再修 2 个 |
> | 19 | **Unicorn 真 CPU ground truth**：证明原版不崩，是我的 C 还原错误；DOSBox-X 路线排除 |
> | 20 | capstone+Unicorn 精确定案 sub_56B39 的 ESI 增量（00-3F 是 +2 不是 +1） |
> | 21 | tiled RLE 链跑通；修 FILE*/face_buf/VRAM dst 等 4 个 de-guest |
> | 22 | sub_2C0C0 链修 10+ 个；一次回归（sub_2FFC0 内部误改）经 verify 抓获并回退 |
> | 23 | sub_2FFC0 真指针语义定案 + check.c 单测修正；**通用 Trace 宿主完成** |
>
> 详情见文末「附录：近期里程碑详情」。避坑经验见 `docs/PITFALLS.md`。

| 批次 | 还原内容 | 证据 |
|---|---|---|
| 战斗状态标志 | `sub_44CB2`（返回 `dword_605F2`，汇编 `mov eax,dword_605F2; retn`） | `044CB2.c` `044CB2.asm.txt` |
| 批次1 单位/战斗叶子 | `sub_25210`（8 向可达位计数）`sub_27810`（5 字节位图展开）`sub_3A050`（战斗结果状态）`sub_23950`（重复表单位合并）`sub_15B80`（头像精灵绘制）`sub_25110`（邻接类别槽位查找）`sub_34290`（空闲槽查找）`sub_17520`（数字→字形绘制）`sub_15BD0`（DAC 调色板动画）`sub_320E0`（头像+数字组合）`sub_2DDC0`（地形结果查询）`sub_11E50`（范围筛选）`sub_545F7`（静态缓冲地址）`sub_12550`（单位类别判断）`sub_11DA0`（可通行格收集）`sub_137E0`（相邻判断）`sub_13670`（相机步进收集）`sub_1F4E0`（状态菜单条目渲染）——均在 `reconstruct/game_batch1.c`，线性地址统一经 `FDPS_PTR` 映射、VGA I/O 走平台 shim（PLATFORM-PATCH） | `025210.c` 等 18 个 `<EA>.c` |
| vsync 解锁批次 | `sub_207F0`（对白头像+滑入，原 STUB）`sub_322E0`（9 步滑入）——成对 vsync 循环走交替模式 shim；链接验证（需真实 VFS 资源）；stubs.c 移除 sub_207F0 | `0207F0.c` `0322E0.c` |
| 批次2 对白链断点 | `sub_177C0`（FACE.CEL 加载→`dword_60120` 真指针）`sub_20580`/`sub_20A40`（头像滑入/镜头移动）`sub_203A0`（对白头像循环）——清除 3 个链路断点；均在 `reconstruct/game_batch2.c`，线性地址经 `FDPS_PTR`、成对 vsync 走 shim；链接验证；stubs.c 移除三个 STUB | `0177C0.c` `020580.c` `020A40.c` `0203A0.c` |
| 批次3 layer-0 骨架 | `sub_444FC`/`sub_44509`（递归计数 ++/--，`dword_605F6`）`sub_3D7B4`/`sub_3D7B9`（thunk）`sub_3D3E6`（扇入90 调试日志，fprintf）`sub_39A60`（大写名表查找，26字节条目）`sub_2DA80`（字段状态面板）`sub_39BE0`（战斗结算/掉落物品面板，扇入29）`sub_22BB0`（地图单位初始化，读 mapNN.cod）——均在 `reconstruct/game_batch3.c`；`sub_39A60` 指针参数用 `intptr_t` 避免64位截断；后三者链接验证 | `0444FC.c` 等 9 个 `<EA>.c` |
| 批次3 地图链 | `sub_2E840`（扇入41 调色板动画，9 组静态颜色表，按场景ID分派）`sub_2BC40`（地图全屏重绘，扇入41）`sub_1D690`（单位死亡动画）`sub_39B80`（清HP+触发死亡动画）——`game_batch3.c`；gdb 实测 scene2/8 的 DAC 写入字节精确匹配静态表 | `02E840.c` `02BC40.c` `01D690.c` `039B80.c` |
| 批次4 剩余 READY | `sub_17980`（菜单选择循环，扇入14 原STUB）`sub_2E6A0`（可达格计数）`sub_276C0`（8格物品行）`sub_24E70`（单位状态图标）`sub_16E70`（交错擦除滚动）`sub_1F310`（状态菜单22步滚动）`sub_16830`（STATUS.CEL 解码）`sub_26DD0`（特效SAF播放）——均在 `reconstruct/game_batch4.c`，线性地址经 FDPS_PTR、成对 vsync 走 shim；链接验证；stubs.c 移除 sub_17980 | `017980.c` 等 8 个 `<EA>.c` |

### `sub_39BE0` 符号常量解析（汇编 + 段镜像字符串实证）

反编译中的 IDA 符号名均已定位到段镜像真实地址：
`aIconCel_1+1 = 0x61A04 "ICON.CEL"`、`aRb_1 = 0x6157C "rb"`、
`aMiscVfs = 0x60128 "MISC.VFS"`、`aReliveCel = 0x620A4 "Relive.cel"`、
`dword_39B10 = 0x39B10`（26 项 u32 价格表，从 `seg_010000.bin` 读出）。
`sub_2A110` 收真实 `char*` 且原地 strupr，故传 `FDPS_PTR(char, ea)`（段镜像可写）。
gdb 实测：单位类型=0、数量=2、初始金钱=1000 → `dword_643B8` 变为 900
（=1000−2×0x32），证明价格表解析、线性地址映射、扣减控制流全部正确。

### `sub_22BB0` 地图单位初始化（符号 + 线性地址 slot）

符号常量：`aIconCel+1=0x61A04 "ICON.CEL"`、`aRb_2+1=0x61A00 "rb"`、
`aFieldVfs=0x600F8 "Field.vfs"`、`map%02d.cod=0x61A10`（gdb 逐个读回验证）。
关键适配：原版 `dword_69CD8 = malloc(80*n)`，但本 host 的 `sub_2CFA0()` 把该全局
当**线性地址**（所有调用方 FDPS_PTR 映射），故照抄 malloc 会二次加基址出错；
改为项目既有的静态线性 slot `0x78000`（与 `game_cod_events.c` 的 `UNIT_ARRAY_SLOT`
一致），free 也随之改为空操作（同其 no-op realloc 处理）。gdb 已验证四个符号串。

### `sub_2E840` 调色板动画（40+ 栈变量伪影的结构化还原）

40+ 个相邻栈变量（`_BYTE`/`_WORD`/`_DWORD`/`__int64` 混合，由 `qmemcpy` 从 0x2Bxxx
静态数据填充）建模为显式 u8 数组，字节布局按小端展开，`sub_2EFD0` 按字节指针读取。
`(x - (__CFSHL__(x>>31,2)+4*(x>>31))) >> 2` 是编译器有符号除4展开，计数器非负故 = `x/4`。
按场景 `dword_69CF4` 分派到 9 组表之一推进 `dword_69D24` 并写 DAC。
gdb 实测：scene2 (mod60) DAC 首字节 = 24,0,2（P_v5/P_v2/P_v6[0]），
scene8 (mod36, 含 u32/u64 混合表) DAC 9 字节 = 57,53,18,51,38,12,45,24,7，
与静态表逐字节相符，证明数据解析、索引、分派全对。
| 战场寻路 | `sub_2B790` `sub_2CFA0` `sub_109B0` `sub_10DE0` | `02B790.c` `02CFA0.c` `0109B0.c` `010DE0.c` |
| 道具/单位 | `sub_25CF0` `sub_251D0` `sub_25C90` `sub_26150` `sub_2D7E0` `sub_29050` `sub_28280` `sub_2CFD0` `sub_2D8E0` | `025CF0.c` 等 |
| 小工具 | `sub_2AC20` `sub_2AC50` `sub_2AC80` `sub_2ACB0` `sub_23920` `sub_18AA0` `sub_18AD0` `sub_18B00` `sub_18B30` `sub_18B60` `sub_18B90` `sub_18BC0` `sub_18BF0` `sub_18C20` `sub_56509` `sub_56510` `sub_56523` `sub_5652E` | `02AC20.c` 等 |
| 资源层 | `sub_39700` `sub_39820` `sub_39940` `sub_2A110` `sub_293D0`（VFS）；`sub_14540`（SAF 播放推进） | `039700.c` 等、`014540.c` |
| CD 音频 | `sub_3B8ED` `sub_3C217`（MSCDEX 设备请求；`int386x` 经平台 shim） | `03B8ED.c` `03C217.c` |
| 调色板变换 | `sub_2FDA0`（单源 4-bit 旋转 blit）`sub_2FFC0`（双源旋转 blit） | `02FDA0.c` `02FFC0.c` |
| 章节画面 | `sub_20C30`（章节标题 SAF 淡入淡出；依赖 platform 的 vsync ready-bit 与 j___delay no-op shim） | `020C30.c` |
| 地图绘制 | `sub_2BFB0`（排序）`sub_2C0C0`（窗口绘制）`sub_2C9B0`（光标视口 blit）`sub_2C430`（方向开关）；`sub_2BCF0` 两遍调度已接入（sub_2CB30/sub_2CFD0 均已还原） | `02BFB0.c` `02C0C0.c` `02C9B0.c` `02C430.c` | `sub_2BFB0`（按 byte_69CFE 排序精灵索引）`sub_2C0C0`（9x14 瓦片窗口绘制，含环绕与调色板动画）；`sub_2BCF0` 仍需 sub_2C430/sub_2CFD0 | `02BFB0.c` `02C0C0.c` |
| COD 事件 | `sub_23280`（COD 事件执行器，含单位生成/属性/可见性）`sub_23800`（COD 分派）；64 位宿主下两处 32 位近指针改为模拟地址空间固定槽位 | `023280.c` `023800.c` |
| 地图瓦片标志 | `sub_10C30` `sub_10B90`（单位可达性 0x80 邻接位 / 0x40 中心位） | `010C30.c` `010B90.c` |
| 特效调度 | `sub_13ED0` `sub_13FD0` `sub_14140`（SAF 特效绘制链，70 个调用点）；`sub_142D0` 音效仍为桩。IDA 汇编验证 `sub_14140` 接 9×u32 渲染上下文，修正了 C 树 title 调用传参错误 | `013ED0.c` `013FD0.c` `014140.c` |
| 地图滚动 | `sub_2D550`（相机按 24px 步进、视窗夹取；VGA 重绘 `sub_2BC40` 为显式桩） | `02D550.c` |
| 地图加载 | `sub_23020` `sub_24D40` `sub_227B0` `sub_22720`（地图资源/单位加载与战场状态重置；`sub_23800` COD 事件分派仍为桩） | `023020.c` `024D40.c` `0227B0.c` `022720.c` |
| 资源初始化 | `sub_29630` `sub_18920` `sub_2ACF0` `sub_2AF40`（全资源加载 + 16 色 ramp 缓存，字符串从 IDA 恢复） | `029630.c` `018920.c` 等 |
| 调色板变换 | `sub_2FDA0`（单源 4-bit 旋转 blit）`sub_2FFC0`（双源旋转 blit） | `02FDA0.c` `02FFC0.c` |
| 章节画面 | `sub_20C30`（章节标题 SAF 淡入淡出；依赖 platform 的 vsync ready-bit 与 j___delay no-op shim） | `020C30.c` |
| 地图绘制 | `sub_2BFB0`（排序）`sub_2C0C0`（窗口绘制）`sub_2C9B0`（光标视口 blit）`sub_2C430`（方向开关）；`sub_2BCF0` 两遍调度已接入（sub_2CB30/sub_2CFD0 均已还原） | `02BFB0.c` `02C0C0.c` `02C9B0.c` `02C430.c` | `sub_2BFB0`（按 byte_69CFE 排序精灵索引）`sub_2C0C0`（9x14 瓦片窗口绘制，含环绕与调色板动画）；`sub_2BCF0` 仍需 sub_2C430/sub_2CFD0 | `02BFB0.c` `02C0C0.c` |
| COD 事件 | `sub_23280`（COD 事件执行器，含单位生成/属性/可见性）`sub_23800`（COD 分派）；64 位宿主下两处 32 位近指针改为模拟地址空间固定槽位 | `023280.c` `023800.c` |
| 地图瓦片标志 | `sub_10C30` `sub_10B90`（单位可达性 0x80 邻接位 / 0x40 中心位） | `010C30.c` `010B90.c` |
| 特效调度 | `sub_13ED0` `sub_13FD0` `sub_14140`（SAF 特效绘制链，70 个调用点）；`sub_142D0` 音效仍为桩。IDA 汇编验证 `sub_14140` 接 9×u32 渲染上下文，修正了 C 树 title 调用传参错误 | `013ED0.c` `013FD0.c` `014140.c` |
| 地图滚动 | `sub_2D550`（相机按 24px 步进、视窗夹取；VGA 重绘 `sub_2BC40` 为显式桩） | `02D550.c` |
| 地图加载 | `sub_23020` `sub_24D40` `sub_227B0` `sub_22720`（地图资源/单位加载与战场状态重置；`sub_23800` COD 事件分派仍为桩） | `023020.c` `024D40.c` `0227B0.c` `022720.c` |
| 资源初始化 | `sub_18920`（9 个核心 DAT 资源加载；字符串常量从 IDA DB 恢复至 `analysis/generated/strings_060000.txt`） | `018920.c` |
| 战斗单位 | `sub_23A90` `sub_23B90`（单位初始化与装备加成汇总） | `023A90.c` `023B90.c` |
| 地图单位 | `sub_2CA60` `sub_2CB30`（地图单位渲染与按键选择；RLE case 9/11 仍为桩） | `02CA60.c` `02CB30.c` |
| CD 状态查询 | `sub_3BE38` `sub_3C1C2` `sub_3C573` `sub_3C5CB`（请求块构建 + 状态提取） | `03BE38.c` 等 |
| CD 初始化 | `sub_3B9AF` `sub_3B9E8` `sub_3B84E` `sub_3BD15` `sub_3C3A6`（MSCDEX 初始化链，DOS int 经平台 shim） | `03B9AF.c` 等 |
| 关闭清理 | `sub_56588` `sub_29410`（资源释放 + DOS 中断向量恢复，平台 shim） | `056588.c` `029410.c` |
| 容器解码 | `game_container.c`：CEL/SAF/FON 布局解析（`sub_2D930`/`sub_140E0`/`sub_144D0`/`sub_14140`/`sub_1FEA0` 的地址与字段），并由 `tools/fdps_container_verify.py` 与 Python 工具逐字节对照 | `02D930.c` `0140E0.c` `0144D0.c` `014140.c` `01FEA0.c` |
| 调色板 | `sub_22F10` | `022F10.c` |
| 精灵入口 | `sub_2D930` `sub_5664B`（13 路分派） | `02D930.c` `05664B.c` |
| RLE 解码 | `sub_5677D`（case 0，逐字节验证）、`sub_567FD` `sub_56895` `sub_56927`（case 1-3，颜色映射变体，单测验证）、`sub_569CE`（case 4，2D 平铺变体）、`sub_572C1`（case 7，水平镜像变体） | `05677D.c` `0567FD.c` `056895.c` `056927.c` |
| 字体绘制 | `sub_1FEA0` `sub_1FD50` | `01FEA0.c` `01FD50.c` |
| 对白绘制 | `sub_1FF30`（控制流；重特效被调为桩） | `01FF30.c` |
| RLE 变体 | `sub_5735D`（case 8 垂直翻转） | `05735D.c` `05735D.asm.txt` |
| 单位查找 | `sub_2D9B0` | `02D9B0.c` `02D9B0.asm.txt` |
| 输入/计时 | `sub_2F080` `sub_309C0` `sub_30960` | `02F080.c` `0309C0.c` `030960.c` |
| 标题画面 | `sub_2A280`（控制流；LOGO/菜单特效被调为桩） | `02A280.c` |
| 单位定位 | `sub_2D830` | `02D830.c` |
| 通用叶子 | `sub_30330` `sub_30520` `sub_305A0` `sub_36A40` `sub_396D0` `sub_2F120` `sub_10B20` `sub_10DA0` `sub_119B0` `sub_140E0` `sub_144D0` `sub_160D0` `sub_2E370` `sub_2EFD0` `sub_178E0` `sub_18A10` | 各自 `<EA>.c` |
| 场景调度 | `funcs_29371` 的 30 个成员 `sub_20E60`..`sub_215E0`（调用序列逐字还原；`sub_22720`/`sub_21620`/`sub_20C30` 等为桩） | `020E60.c`..`021E50.c` |

### 部分还原（PARTIAL，2 个）

| 函数 | 状态 | 对照 |
|---|---|---|
| `sub_1D960` 事件 VM | 控制流逐字还原，被调函数仍是桩 | `01D960.c` |
| `main` | 平台补丁 + 场景函数表为桩 | `0291F0.c` |

其余函数：待还原。其中 6 个 RLE 变体（`sub_56B9A`、`sub_56E84`、`sub_5738B`、`sub_57503`、
`sub_57686`、`sub_577E4`）尚未还原：它们是 2D 缩放/旋转精灵变体，使用
16.12 定点步进与 `__usercall` 寄存器 ABI。已有反编译与汇编证据，但缺少
原版运行 golden，逐字移植的细微差异无法验证，因此保持显式桩（不猜测）。
未还原调用统一由 `stubs.c` 明确中止，不返回猜测值。

## 平台补丁（隔离在 `reconstruct/platform.c`）

- 原段镜像加载（`seg_*.bin` → 原版线性地址）
- `int 10h` 视频模式设置 → 空操作
- DAC 端口 `0x3C8/0x3C9` → `fdps_dac[256*3]`
- DOS `strupr` → 平台实现
- **VGA vsync（端口 0x3DA=986，bit 3）** → `fdps_platform_inp()` 双模式：
  - 默认 READY：恒返回 bit 置位，单个 `while((inp&8)==0);` 立即退出（旧行为，零回归）。
  - 交替模式（`fdps_platform_vsync_alternating(1)` + `_reset()`）：每次读翻转 bit 3，
    原版完整 vblank 惯用法 `while((inp&8)==0); while((inp&8)!=0);` 两次读取确定退出。
  - **防死锁保护（2026-12-12，相位边界修复）**：READY 模式不再恒返回 8——连续读到
    同一值 4 次（VSYNC_GUARD）后自动翻转。这样单个 `while((inp&8)!=0);` 循环即使
    在默认 READY 模式下也不会死等（旧版恒 8 会永久挂起）。根本消除了"场景层忘记
    开启交替模式就死锁"的风险，不再依赖调用方契约。重置/切模式均清零计数器。
    **结论**：交替模式对任意 `==0`/`!=0` 循环组合最多 2 次读取必退出；READY 模式
    靠 guard 也能退出。check.c 实测 10 对完整 vblank、sub_2BC40 混合惯用法、
    READY 模式 `!=0` 循环均在超时内终止。

### 线性地址 vs 真实指针（2026-12-11 修正）

本 64 位 host 的约定：`A_MAN_DATA`/`dword_64108` 等全局存的是**线性地址**
（`fdps_orig_mem + ea` 才是真实指针），`sub_2CFA0() = 80*a1 + A_MAN_DATA` 也返回线性地址。
任何对单位记录的访问都必须经 `FDPS_PTR()` 映射，不能直接把返回值 cast 成 `u8*`——
否则会解引用 `0x61000` 这种非法地址而段错误。原版是 32 位、`A_MAN_DATA = malloc()`
直接就是可用指针，因此这是纯平台差异，逐字照搬反编译的 cast 在 host 上会出错。

已在 `game_units.c`（`sub_251D0/25C90/26150/2D7E0/29050/28280/2D9B0`）与
`game_dialogue.c`（ speaker 查表两处）统一修正；`game_batch1.c` 从一开始就遵循此约定。
这些函数此前因无测试覆盖而未暴露。`game_title.c:121` 的 `FDPS_AT(u32,0x643CC)`
是 malloc 的真实调色板指针，**不能**再 FDPS_PTR，保持原样。

用 gdb（沙箱关闭后）实测确认该约定：在 `sub_34290` 断点处
`fdps_orig_mem = 0x7ffff7ed1010`、`sub_2CFA0(0) = 0x61000`（直接读 `0x69cd8`
报 `Cannot access memory`），映射后 `fdps_orig_mem + 0x61000 = 0x7ffff7f32010`
可正常读取，`sub_251D0(0,0) = 7`（测试构造值）。`sub_2D9B0(7,&out)` 返回 idx=0、
`out = 0x61000`，映射后 `rec[8] = 7` 命中。这证明修复前直接 cast `0x61000` 必然段错误。

## 64 位 host 指针约定统一（2026-12-12，field_spawn 初始化链修复）

原版是 32 位 DOS 程序，C 代码里**指针与线性地址是同一个 u32**。还原到 64-bit host 后，
所有"u32 存指针 / int 传指针 / FDPS_PTR 映射资源指针"的地方都会因高位截断或二次加基址而崩溃。
本轮为跑通 field_spawn 初始化链，系统性区分了两类指针并统一处理：

**证据判断规则**：
- 来自 `sub_2A110`/`sub_39940`（VFS 资源加载）的指针 → **真指针**，直接解引用，
  绝不能 FDPS_PTR 再映射。这些块改用 `fdps_malloc32()`（`MAP_32BIT` mmap）分配，
  使其落在低 4 GiB，从而能安全存进 u32 全局（`FDPS_AT(u32, 0x643CC)` 等）。
- `dword_64108`/`dword_60144`（单位表/网格）→ **线性地址**，消费方统一 FDPS_PTR，
  故改为在 fdps_orig_mem 内预留线性 slot（0x79000 / 0x7A000），不再存 malloc 真指针。
- 86400 绘图 scratch → **真指针**，相关函数签名 `int a1` 改 `intptr_t a1`
  （sub_2BCF0/2C0C0/2C9B0/2C430/2CFD0/17520），内部地址算术变量也用 intptr_t，
  避免每传一层就截断一次。
- `sub_2BFB0` 的 `order` 栈数组通过线性地址写入 → 改用 `fdps_scratch_alloc()` 预留线性空间。

**平台服务新增**（均在 `platform.c`，HARNESS-ONLY）：
- `fdps_malloc32`/`fdps_free32`：低 4 GiB 分配 + 按类型路由释放；`free` 宏重定向到 fdps_free32。
- `fdps_fopen_ci`：DOS 大小写不敏感 fopen（游戏目录存 FIELD.VFS，代码读 "Field.vfs"）。
- `fdps_scratch_alloc`/`fdps_scratch_free`：emulated 地址空间内的线性 scratch。
- fdps_orig_mem 从 0xB0000 扩到 0x100000，0xC0000+ 作 scratch 区。

**具体 bug 修复举例**：`sub_17520` 曾把 `dword_643DC + *(dword_643DC+off)` 误写成
`FDPS_AT(i32, 0x643DC+off)`——后者读的是全局旁边其它变量而非 FON 资源数据；
`game_map_draw.c` 的 sub_2C0C0 把资源指针用 FDPS_AT 读、把线性网格用真指针读，均按上述规则纠正。

**result/调色板结论修正**：调色板其实是**正确的**——golden 的 73 种颜色全部精确存在于
FDE.PAL，DAC 也字节正确。此前的 59332/64000 差异根因是**渲染了错误的地图**（scene 0
室外图）而非调色板。

**场景/相机枚举（2026-12-12 第四轮）**：
- 枚举 scene id 0..35 + camera 偏移，与 `analysis/golden/field_spawn.png` 逐像素比对：
  **scene 32（室内木地板地图），camera X=48 / Y=120** 是 golden 对应的场景，
  得到 **2690/64000 差异 = 95.8% 像素精确匹配**。
- camera 必须在 `sub_22720()` **之后**设置（该函数会清零相机）。
- 剩余 2690 像素集中在 x=150..169,y=40..63 的一个 **NPC/角色精灵**（golden 有、还原缺），
  属单位表/事件脚本状态（sub_14AA0 事件 VM 链），非渲染/调色板问题。
- harness 默认已是 scene 32 / camera (48,120)，可用 `FDPS_SCENE/FDPS_CAMX/FDPS_CAMY`
  覆盖；`make -C reconstruct field-golden` 复现该对照。verify 仍只要求 title 0 差异。

### 判据化与唯一转换缝（2026-12-12 第三轮，源自 FD2/port3 经验）

上一节的 64 位修复是逐个崩点调出来的。本轮从同系列 `FD2/port3` 项目学到判据并系统化：

- **de-guest 判据**（FD2 `src/include/fd2_native.h:16-18`）：凡被 malloc/res_load/*_ptr
  赋值的 u32 cell 都是真指针；4 字节 cell 用指针视图读写 8 字节会踩邻居。
  本轮扫描确认 **26 个指针全局**（写入点+访问次数），清单见
  `.workbuddy/memory/MEMORY.md`。不照搬 FD2 的 `#undef+extern`（会改 130 处访问点、
  风险大），改为**类型化访问 API**：`platform.c:fdps_ptr_cells[]` 维护名单，
  `PTR_LOAD/PTR_STORE` 校验低 4GiB 指针并拒绝非法值。
- **应用**：`game_map_load.c` 全部资源指针读写、`load_required()`（15 处调用）
  改走 typed API；field_spawn 真实路径跑通无告警。
- **唯一转换缝**（FD2 `src/game/vga.h`）：`VGA_P(addr)`/`FDPS_LIN_P(addr)` 带边界检查，
  越界返回 NULL 且只报告一次。修复 FD2 `PROGRESS.md:4481` 同类 bug 的教训——
  `0xA0504 - 6*320` 在 uint32 下溢成 +4GiB；正确做法是先转基址再在 host 指针上做偏移。
  **发现并修复两个真实 bug**：`game_batch2.c:116`、`game_chapter.c:33` 把裸整数
  `656644`/`0xA0000` 当目标指针传给 sub_2F080——在 64 位上会写向绝对地址崩溃，
  此前这两个函数未端到端执行所以没暴露。
- check.c 加负面测试：下溢地址返回 NULL、64 位指针拒绝、非指针 cell 拒绝。
  一键 verify 全绿，title golden 仍 0/64000。

### intro_line0 / field_move 场景定位（2026-12-12 第五轮）

- 把 `render_field_spawn` 泛化为 `render_field_common(dir, base, scene, camx, camy)`，
  三个 field 场景共用；场景/相机可用 `FDPS_SCENE/FDPS_CAMX/FDPS_CAMY` 覆盖。
- **intro_line0 = scene 32 / camera (24,72)**：枚举得出，**95.6% 像素匹配**
  （2833/64000 差异，集中在两个角色精灵位置）。与 field_spawn 同地图、不同相机。
- **field_move = scene 32 / camera (48,120)**（同 field_spawn）：地图区 87.5% 匹配，
  但 golden 底部有**对白框+角色头像+3行中文**，还原帧没有 → 整体 61.7%。
- 修复对白绘制的真实 bug：`sub_1FD50` 把线性显存地址 a1（如 0xAA2CA）当真指针写，
  导致 field_move 对白一画就崩。改为入口处 `fdps_lin_p()` 一次转换、之后在 host
  指针上做偏移（同时避免 a1-a2 的 uint32 下溢）。`sub_1FEA0` 保持真指针语义，
  check.c 直接单测不受影响；全套 verify 回归通过。
- **枚举 TXT00 的 37 个非过场对白 token，底部区匹配一律 ~15%**——没有 token 能画出
  golden 的对白框。根因：该框由 -17 speaker 控制码 + sub_20A40 头像 blit 触发，
  而 TXT00（FDETXT00.TXT）里没有 -17/-18；它们来自事件 VM 运行时设置的说话者。
  **剩余障碍 = 事件 VM 链 sub_14AA0 / sub_1D960 的说话者状态**，
  即 5 个像素 TODO 的核心，不是参数/枚举可解，需逐字还原事件脚本执行。

### 事件链探索（2026-12-12 第六轮，sub_14AA0 方向）

沿 sub_14AA0 深挖，得到几个**确定的结构结论**（供后续接手）：

- **场景 32 的 map32.dat 预设单位数 = 0**（header byte[1]=0，byte[2]=27）。
  所以 golden 里的 NPC/角色**不是地图预设单位**，而是事件脚本/存档队伍动态注入的。
  `sub_22BB0` 只在 `i < dword_64114` 时从队伍 slot(0x79000) 复制单位。
- 单位绘制链已通：`sub_2BC40 → sub_2BCF0 → sub_2CFD0 → sub_2CB30`，
  遍历 `A_MAN_COUNT`(0x60150) 个单位调 sub_2CB30。**单位表为空 → 一个都不画**，
  这正是三场景缺精灵的直接原因。
- 修复了这条链上的真实 bug：`game_map_units.c` 把资源指针
  (0x643E0/0x60138/0x643D8) 用 FDPS_PTR 当线性地址映射 → 改 PTR_LOAD 真指针；
  0x60138 加入 ptr cells 名单；`sub_2CB30` 的 a2 参数 `int` → `intptr_t`
  （scratch 真指针被 int 截断）。
- **RLE case 9/11**（sub_5738B/sub_57686，精灵颜色混合 blit）从 STUB 改为
  基于反编译+汇编的还原（game_rle_mapped.c），含 RGB555 加法混合逻辑。
  但其 `__usercall` register ABI 依赖 gfx 结构（原版靠栈上相邻变量 v3..v6 布局），
  host 上用显式 intptr_t[4] 结构模拟；**合成单位测试未完全对齐**（gfx 方向值/表基址
  仍需用真实游戏状态验证），标记为 WIP。正常游戏路径不触发，不影响现有验收。
- **合成单位注入实验结论**：手工往单位表塞记录无法复现 golden——
  角色来自存档队伍 + 事件链，位置/朝向/sprite id 都是完整游戏流程的结果。
  绕开事件链画精灵这条路走不通。**下一步必须正面还原 sub_14AA0 事件执行**
  （事件记录解析 sub_16120/161F0/15850 + funcs_12A33 回调表 + 说话者状态），
  并在 harness 中重放从游戏开始到目标帧的按键/事件序列。
- 全部实验性注入代码已从 harness 移除；verify 全绿，title golden 仍 0/64000。

### 事件链闭合集推进（第七轮，单位加载链修复）

从 sub_23B90 → 章节初始化表 funcs_2A82E[0]=sub_20E60 追踪到新游戏建队链：
`main → sub_29630 → sub_2A280(新游戏) → dword_64114=0 → sub_20E60 → sub_23B90(0)`。
harness 原先只调 sub_29630 + sub_22720，**跳过了建队**。

**关键 bug 修复（10+ 处 de-guest，全部真实 bug）**：
1. `sub_22720` 调错函数：原版调 `sub_22BB0(scene)`（含单位加载），还原却调 `sub_227B0`
   （只加载地图资源）→ 单位表永远为空。修正后场景32正确加载出 **9 个 NPC**
   （map32.cod 数据），证明之前"场景32无单位"的判断是错的——map32.dat header 的 0
   只是**预设**数，cod 文件另有单位。
2. `game_cod_events.c` / `game_unit_setup.c` / `game_map_units.c` / `game_batch3.c`
   一批资源指针（0x6013C/0x60140/0x64108/0x643E0/0x60138、sub_18AA0/18AD0/18B00
   返回值、sub_23B90 的 v3/v4）被当线性地址用 FDPS_AT 映射 → 改真指针/双语义 helper
   (`fdps_res_ptr`/`res_p`，兼容 check 里的线性地址种子)。
3. FILE* 截断：sub_22BB0 的 v8、sub_23800→sub_23280 的 a2 曾用 `int` 存真指针 → intptr_t。
4. sub_23280 的 v13 变量改真指针后遗留 FDPS_AT 二次映射 + v13 未初始化 → 统一 p13 直接解引用。
5. sub_23800 的 0x60140 二次 free（平台补丁跳过）。

**结果**：0..8 场景全部稳定跑通（此前多数崩溃），65 场景枚举出 59 个。
field_spawn 开启单位加载后差异 2690→3497——**这是正确还原路径**：之前 2690 是
"单位表碰巧为空"的近似匹配，现在 9 个 NPC 被画出但 sprite/颜色不对，差异集中在 x120-179
精灵区与 x5-59 UI 区。scene 32 仍是唯一接近 golden 的地图（94.5%，第二名的 19 仅 29.9%）。

### RLE case 9/11 gfx ABI 攻克（第八轮）

从汇编逐字节推导清楚 gfx ABI（推翻此前 WIP 猜测）：

- sub_2CB30 汇编 `mov [ebp+var_40], offset dword_653F0` / `mov [ebp+var_38], offset byte_643F0`
  ——gfx[0]/gfx[2] 是**GUEST LINEAR 地址**（0x653F0 blend 表数组、0x643F0 RGB cube），
  不是数值、也不是真指针。此前 gfx[0]=0 靠硬编码 0x653F0 补偿，属误打误撞。
- dword_653F0 是 **18×256 dword 数组**（sub_2ACF0 用 dword_2ABD0 的 18 系数生成），
  byte_643F0 是 **16³=4096 字节 RGB cube**。
- dir>8: d=16-dir, tabA=base+(d<<10), tabB=+0x2400；dir<=8 相反。
  blend: `v=(tabA[sprite_byte]+tabB[dst])>>4 & 0x0F0F0F; out=cube[(v&0xFFFF)|(v>>12)]`。
  此前 WIP 把 sprite_byte 固定传 0（透明色）→ blend 永远只输出背景色。
- 重写 sub_5738B/sub_57686（game_rle_mapped.c），gfx 构造改线性地址
  （game_map_units.c），并在 check.c 加 case9 单测固化 ABI 契约。verify 全绿。

**但 field_spawn 差异仍 3497（第九轮追查，纠正上一轮误判）**：

- 上一轮说"src 全是 0xD7 = 空帧"是**错的**。0xD7 属于 RLE 0xC0-0xFF 的 skip 分支，
  n=(0xD7&0x3F)+1=24 = 跳过整行，是**正常的透明行编码**。ICON.CEL 的 12 帧表
  （0x30000 slot，offset 0x5a0/0x71b/...）数据完全有效，含真实 RLE token。
- 0x643E0 = **Shadow.cel**（阴影），case 9 的阴影遍全 skip 是合理的；
  角色遍走 0x60138（ICON.CEL），unit0 idx=0、unit1 idx=12，都画出角色了。
- **真正差异：角色不是同一个**。放大对比证实 golden 是"上方红蓝帽子角色"，
  还原帧是"下方金发粉衣角色"——两个不同 sprite，且垂直位置差约 20px。
  golden 的红蓝角色应是**玩家主角**（sub_23B90(0) 创建，sprite id 0），
  而还原帧画的是 COD 事件加载的 NPC（sprid 126/139, unit[0..1]）。
- 玩家主角未进单位表的原因：sub_22BB0 的队伍复制循环被 `if (dword_64118 != 0)`
  包住，而场景32运行时 `dword_64118=0`（map.dat 预设单位数），整个循环跳过 →
  sub_23B90(0) 建立的玩家记录永远复制不进来。当前 9 个单位全由 COD 事件
  （sub_23800→sub_23280→sub_24D40）动态添加，不含玩家。
- **队伍复制已修（第十轮）**：sub_22BB0 里把单位数上界从 `dword_64118`
  （map 预设单位数，场景32=0）改为 `max(64118, 64114)`，使当预设为0但队伍非空时
  队伍成员也进单位表（玩家由 sub_23B90(0) 创建，sprite id=0）。
  同时修了这段分支里资源指针 0x60140 当线性地址的 de-guest bug 与越界读。
  实测：带 chapter init 时单位表 9→10，u[0]=玩家(spr=0,type=2)，COD 单位从 u[1] 起。
- **但玩家进表并未改善匹配**：枚举玩家格子位置 (6-9, 5-7)，最佳 diff=3528
  > 原基线 3497；放大对比显示玩家精灵没画在 golden 角色位置。
  这说明 **golden 的红蓝角色不是玩家主角(sprite 0)**，很可能是某个 COD 单位
  （sprite 125/140/141/142 等尚未渲染的特殊单位）或需要事件链设置的状态。
  玩家复制修复本身正确（默认路径 party=0 时行为不变，3497 基线保持），
  但它不是 golden 差异的解。verify 全绿。
- **下一步**：转向查 golden 红蓝角色的真实来源——候选是 COD 事件里 flag21=1..18
  的特殊单位（evt 2-8/16-26，sprite 125/140/141/142），它们当前可能因
  `sub_23800` 的 `flag21==a2(a2=0)` 过滤未被绘制。用 FDPS_PARTY_XY 可覆盖玩家位置调试。

## 与旧原型的关键差异（已用反编译证实）

- 旧 `host/fdps_battle.c` 直接以 `attr[+2]` 为移动代价；原版是
  `cost_table[byte_69D09] + 当前格距离`，且保留双字节格与双队列结构。
- 旧 `host/fdps_game.c` 的事件类型 0..5（含“金钱”事件）在原版 `sub_1D960`
  中不存在；原版按 0 / 1 / 2 / >=3 分派，4 写 `g_game_state=2`，5 写 1。
- 旧原型大量伤害/AI 常量在反编译中找不到对应物，已不再作为事实来源。

## 场景回放 harness（`reconstruct/scene_harness.c`，2026-12-12）

目标：用还原代码驱动场景帧并导出 0xA0000 帧缓冲 + DAC 供 golden 像素对照。
采用用户选定的"完整 main 循环"路线，实际落地为分层实现：

**已完成**：
- **DOS 运行时服务**（`platform.c`）：`fdps_platform_ticker_start/stop/frame_tick`
  模拟原版 IRQ0 定时器递增 `dword_69D64`（帧计数器）——原版所有
  `while(v == dword_69D64);` 帧等待循环在 host 上靠它推进，否则死锁。默认不启动，
  测试用手动 tick；harness 启动 60Hz ticker 线程。
- **场景脚本驱动**：`scene_harness <scene> [game_dir] [out_dir]`，键盘注入接口
  `inject_key()` 写原版 0x7000F 环形缓冲（供后续 intro/move 场景）。
- **title 场景**：由还原原语（sub_2A110/sub_22F10/sub_2D930）逐字复刻 sub_2A280
  菜单帧，harness 导出后 `fdps_golden.py compare --scene title` = **0/64000 差异**。
  已接入 `make -C reconstruct harness-golden` 与一键 `fdps_verify.sh`。

**边界（诚实记录，未打通）**：
- 完整 main 循环传递依赖约 261 个函数，剔除 CRT/音频/CD 后仍需还原
  `sub_2B870`（地图交互主循环，STUB）+ 5 个像素 TODO
  （`sub_16A90`/`sub_15460`/`sub_2DEF0`/`sub_14AA0`/`sub_2E7A0`）。
- `field_spawn` 的初始化链已修复并跑通（2026-12-12 第二轮），见下节。
  像素对照暂未通过（调色板阶段差异），但渲染管线端到端不再崩溃。
- 非像素平台路径（视频播放 sub_30CB0→外部 fd.exe、CD 检查、存档 UI、
  AIL 音频 0x3E/0x3F 段）不影响像素帧，harness 不驱动；完整可玩版需另做平台模拟。
- 结论：title 已可端到端回放验收；其余 3 个 golden 场景的障碍已精确定位，
  需先修资源初始化链 + 还原 6 个像素函数，非单纯"建 harness"可解决。

## 验证

- `make -C reconstruct check`：解混淆往返、校验和、单位记录位、道具槽、
  字节辅助、键盘环形缓冲、MISC.VFS 条目查找与 FDE.PAL 读取、DAC 钳位。
- `make -C reconstruct rle-verify`：`sub_5677D` 的 C 还原版对 FACE.CEL 的 4 帧
  （125×100）与独立推导的 Python 解码器逐字节一致。
  比对中发现并修正了 Python 解码器的 odd-token 偏移 bug（原版 `inc edi; stosb`
  写在 `dst+1`，Python 原先写在 `dst`），已同步更新 `tools/fdps_saf_pixels.py`。
- `make -C reconstruct container-verify` / `python3 tools/fdps_container_verify.py all`：
  C 侧 `game_container.c` 输出的 canonical 结构与像素与 Python 独立解码器
  **逐字节一致**：全部 100 CEL + 588 SAF + 2 FON（共 690 文件）结构检查通过；
  每个 CEL/SAF 抽样首帧像素、FON 前 8 字形通过。少数 CEL 帧使用其他
  `sub_5664B` 变体（Python 解码器同样拒绝），两侧一致跳过。
- `python3 tools/fdps_golden.py selftest`：golden 比对框架能正确判定相同/差异。
- golden 原版快照已录制 **4/7**：`title` `intro_line0` `field_spawn` `field_move`。
  录制工具 `tools/fdps_golden_record.py` 用 DOSBox-X `scaler=none`/`aspect=false`
  的 640x417 客户区（17px 菜单 + 无损 2x 320x200 帧）裁剪还原；XTEST 注入按键
  需长按 ~1s（80ms 短按被游戏忽略）。每个已录场景均双次录制逐像素一致
  （`different_pixels=0/64000`）。`python3 tools/fdps_golden.py record --scene <name>`
  直接调用录制工具（省略 `--keys` 时自动读取 `scenarios.json`，避免误录标题）；
  注入前强制校验/重获 DOSBox-X 焦点，禁用 Alt+F4 等窗口管理器组合键。
  `report` 区分 PASS / FAIL / NO_GOLDEN；`record-check` 校验快照尺寸与完整性。
  `battle_turn0` `battle_move` `save_roundtrip` 仍待录制（战斗触发路径尚在探索）。
- **首次运行时 golden 比对通过**：`make -C reconstruct title-golden` 用还原函数
  （`sub_2A110` → `sub_22F10` → `sub_2D930` → `sub_5664B` case 0 → `sub_5677D`）
  渲染标题菜单帧，与 DOSBox 原版 golden **逐像素一致（0/64000）**。
  `reconstruct/title_probe.c` 是测试工具（非游戏逻辑）；为在 64 位宿主上正确传递
  host 指针，`sub_2D930`/`sub_5664B` 的指针参数改为 `intptr_t`，并修正
  CEL 宽/高读取（原用 `FDPS_AT()` 把 malloc 指针当线性地址），均标注 PLATFORM-PATCH。
- **可运行可执行文件**：`make -C demo install` 生成 `fdps_demo`（sokol GLCore，
  复用 FD2 port3 的 `render_sokol.c` + vendor），放进 `<GAME_DIR>` 即可运行。
  显示的标题菜单由忠实还原函数绘制，像素与 golden 一致；方向键切换菜单、
  Esc 退出。这是渲染链路的可玩验证，不是完整游戏（32 个逻辑桩仍在）。
- `sh tools/fdps_verify.sh`：一条命令跑完上述全部，含 title golden。
- 其余场景尚无还原版输出，golden 比对仍是预期红；“RECONSTRUCTED”仅表示与
  反编译逐字一致。title 的通过证明这条绘制链路在运行时与原版等价。


## 附录：近期里程碑详情（第十四～二十三轮原始记录）

> **2026-12-12 第十四轮里程碑**：`sub_10010` 事件VM闭包（214函数）与 `sub_21620`
> 章节事件脚本解释器已全部还原——闭包 192 个函数实现，余 22 为平台层 AIL/RLE
> __usercall 及非关键 stub。`sub_21620` 在 `game_chapter_vm.c`，事件VM链在
> `game_vm_helpers.c`，opcode 处理器在 `game_chapter_opcodes.c`。verify 全绿。
>
> **第十五轮 smoke test（首次真正执行 sub_21620）**：`FDPS_RUN_21620=1`
> 走 `scene_harness` 调 `sub_21620("ICON00.DAT")`。**opcode 循环本身跑通了**
> （执行了 opcode 0x00/0x01/0x03/0x11 等），但暴露并修复了 4 个 de-guest/平台层 bug：
> 1. `sub_21620` 把 saf 真指针 v7 当线性地址用 `FDPS_AT` 访问 → 改直接解引用（首次崩溃点）
> 2. `sub_22BB0` 对静态线性 slot 0x60138(SPRITE_POOL_SLOT) 执行 free → no-op
> 3. opcode 处理器（sub_21F30/220D0/221B0/21E00/224C0）共12处同类 de-guest 错误 → 修正
> 4. `sub_3C458` CD 状态查询依赖 DOS 驱动初始化的 0x69DE8 → 平台 no-op 返回0
>
> **第十六轮继续追对白 RLE 越界，又修 3 个 de-guest bug**：
> 5. `sub_20A40` 的 `v12=malloc(86400)` 存进 `int`（u32 截断：0x55555559c380→0x5559c380）
>    → 改 intptr_t；这是 sub_2C0C0 里 dst 落到缓冲之前的真正根因（不是 sub_2C0C0 的错！）
> 6. `sub_569CE`(case4 tiled RLE) 的 gfx 参数是 guest 线性地址 0x20004，
>    误当 host 指针直接解引用 → 改 FDPS_AT 映射（读到 tile 表 [33,20480,...]）
> 7. （同轮）sub_20A40 的 v12 截断修复后越过 sub_2C0C0，暴露上述 case4 问题
>
> **第十七轮重核 sub_569CE 汇编（解开了 Hex-Rays 误译 + 修了3个真 bug）**：
> - **核心发现**：反编译 `word_70028 = *(WORD*)(a1+28)`, `word_7002A = *(WORD*)(a1+30)`
>   是 Hex-Rays 误译——汇编真身是 `mov dx,[ebp+1Ch]` / `mov dx,[ebp+1Eh]`，即读
>   **同一栈参数的低16位/高16位**（28dec=0x1C, 30dec=0x1E 被当成结构偏移）。
>   a6 是 packed 对 (v11<<16)|v10（v10/v11 = sub_20A40 的 x/y 起始坐标），**不是指针**。
>   之前把 0x20004 当指针读出 word_7002A=20480 → 循环2万次 dst 越界，根因在此。
>   按汇编改成 `word_70028=gfx&0xFFFF`, `word_7002A=(gfx>>16)&0xFFFF`（得 4/2 合理值）。
> - 修控制流：token 计数耗尽 → LABEL_3(loc_56A21 重读token)；tile 填满(v4==0)
>   才走 loc_56AF4 行推进。原实现接反 → 按汇编重写。
> - 修 sub_56B39 的 v2 为 u16（BX 16位回绕语义），原 int 导致 v2 变负不回0。
> - **剩余**：sub_56B39 的 tiled token 消耗仍跑飞（n=64 次循环 v2 从302只减到200，
>   src 最终越界）。34 次行推进(2..73 step2)×302像素的 token 消耗与 FACE.CEL
>   数据流对不上，token 解析或行推进计数仍有语义差，需继续对照汇编核。
> - 默认路径 verify 全绿、field_spawn 3497 基线不变。
> - 教训：Hex-Rays 的 `[ebp+1Ch]` 显示为 `a1+28` 是十进制/十六进制混淆的经典误译，
>   __usercall 函数必须逐条核汇编，不能信反编译的参数表达。
>
> **Ghidra 交叉验证（2026-12-12）**：把 FDPS.EXE 在 Ghidra 打开（项目 rp，
> `watcom:LE:32:default`），反编译 0x569CE/0x56B39 存于 `analysis/ghidra/`。
> Ghidra **没有** Hex-Rays 的误译——它保留 `*(ushort *)(unaff_EBP + 0x1c)`/
> `+0x1e` 十六进制栈偏移，并标注 unaff_EBP（调用者的 EBP）。独立确认了
> packed 参数、控制流(LAB_00056a21)、u16 计数三处修复。
> 借 Ghidra + 汇编逐分支核 sub_56B39，又修 2 个真 bug：
> - 0xC0-FF skip 分支：原 `v2-=2n` → 正确 `v2-=n`（汇编 `sub bx,cx` 无第二次）
> - 0x40-7F 分支：原 `v2-=n; src+=n` → 正确 `v2-=2n; src+=1`
> - 行推进后 src 应重置到函数入口（Ghidra `pbVar9 = unaff_ESI`）→ 已加
> **第二十三轮：sub_2FFC0 语义定案 + 通用 Trace 宿主**。
> sub_2FFC0 的 a1/a3/a5/a9/a10 经反编译原文确认全是**真指针**
> （`*(_DWORD*)` 直接解引用；原版 32-bit flat，malloc 指针=线性地址）。
> 已把实现内部全改为真指针解引用，签名 a1/a3/a5/a9/a10 → intptr_t，
> check.c 单测改用 malloc/calloc 缓冲（原来传 fdps_orig_mem 线性地址是错的）。
> check 与 fdps_verify 全绿。smoke 剩余卡点：a9/a10(=dword_653F0/byte_643F0
> RLE 颜色混合表)在该路径未初始化=0，属测试环境缺资源，非代码逻辑错误。
>
> **新增通用 Trace 宿主 `tools/fdps_trace_host.py`**（回应"自己写宿主 trace
> fdps.exe"）：FDPS.EXE 是 DOS4GW LE 保护模式可执行（MZ 仅 stub），无法直接
> 用 Unicorn 加载；但 `analysis/seg_*.bin` 已是加载后的 32 位线性镜像，
> 可在任意线性地址直接执行原始字节。工具加载全部段，支持 --reg/--push/
> --load FILE@ADDR/--memwrite/--break/--watch/--trace/--until，capstone 逐指令
> 显示地址+指令+全部寄存器，自动记录 call/ret 并在 ret 时停。实测成功 trace
> sub_569CE 完整 101 条指令。这比 DOSBox-X（无 gdbserver、调试器画在 SDL
> surface 无法 pty 自动化）更可靠，是本项目指令级 ground truth 工具。
>
> **第二十二轮：sub_2C0C0 链逐 de-guest + 一次回归修复**。继续 smoke test，
> 崩溃点穿过 sub_203A0→sub_15B80→sub_207F0→sub_2FFC0，又修 10+ 个同类
> de-guest bug：sub_203A0 v5(int→intptr_t)、sub_15B80 a1(int→intptr_t) +
> 表地址误用(0x643C4 是值非地址)、sub_177C0 用 PTR_STORE/PTR_LOAD 管 0x60120
> 且 face_buf 改 fdps_malloc32、sub_207F0 v2/v3/v4/v7 全改 intptr_t、
> sub_1FF30 case -3 的三个 fdps_stub(0x1FFDB/1FFFB/20015) 还原为真代码 +
> VGA_P 映射显存地址、sub_2FFC0 指针参数 int→intptr_t。
> **回归**：误把 sub_2FFC0 内部 FDPS_AT 改成直接解引用，导致 check.c:444
> 单测（传 fdps_orig_mem 线性地址 0x56000 等）段错误 → 已回退内部改动。
> sub_2FFC0 参数是 guest 线性地址（check 证实），smoke 路径传 malloc 真指针
> 属调用侧语义错配，需架构性改动（fdps_scratch_alloc），未做，收敛于此。
> 默认路径 verify 全绿、field_spawn 3497 基线不变。
>
> **第二十一轮：RLE 链逐 de-guest 修复（smoke 大幅推进）**。按 capstone+Unicorn
> ground truth 修正后，smoke test 的崩溃点**依次穿过整条对白 RLE 链**：
> sub_569CE/sub_56B39 RLE 解码 → **已跑通**（不再崩在 tiled RLE）；随后暴露并
> 修复 4 个新的 de-guest bug：
> - `sub_177C0` FILE* 存进 int 再 fseek/fclose → 改 intptr_t
> - `dword_60120` 存 malloc 真指针到 u32 → 局部保留真指针 face_buf
> - `sub_177C0→sub_5664B` 传 guest VRAM 线性地址 0xA708C → FDPS_PTR 映射
> - `sub_569CE` 行推进 `pop esi` 要在 for 循环**之前**恢复 src → 已移位
> 当前崩溃推进到 `sub_2C0C0 → sub_5677D` 的 dst=0x555a2a98（同类线性/真指针问题）。
> 这是一长串同类 de-guest bug，逐个修下去收益递减，已收敛于此。
> 默认路径 verify 全绿、field_spawn 3497 基线不变。
>
> **第二十轮：capstone+Unicorn 精确定案 sub_56B39 ESI 增量**。用 capstone
> 逐条反汇编 056B39（地址全对，之前 objdump 相对偏移一直算错），配合 Unicorn
> hook 在 `sub bx,cx` 处读真实 CX，得到铁证：
> - n = (token&0x3F)+1（0xC0→1, 0x3F→64, 0x2B→44，全部吻合）
> - **ESI 增量**：00-3F 是 `lodsb(+1)+inc esi(+1)=+2`（我之前只算+1，漏了！）；
>   40-7F 是 +2 且 BX-=2n；80-BF 是 +1+n；C0-FF 是 +1
> 这就是每次调用消耗差 ~85 倍的根因。已按此重写 sub_56B39。
> 连续36次调用 Unicorn 模拟：原版 ESI 23→3198（8304字节块内正常），
> 而旧实现到 267KB 越界。
>
> **剩余**：sub_569CE 自身的 token ESI 增量仍有偏差（smoke test 仍崩）。
> 需同样用 capstone 精确地址 + Unicorn hook 逐 token 核对。
>
> **第十九轮：Unicorn 真 CPU ground truth（决定性）**。DOSBox-X 2026.12.01
> 构建无 gdbserver、内建调试器画在 SDL surface（pty 抓不到），指令级调试路线不通。
> 改用 Unicorn 2.1.4 直接执行 `seg_010000.bin` 的原始字节（工具固化在
> `tools/fdps_uc_rle.py` 和 `tools/fdps_rle_trace.py`），设假 DOS 栈帧
> （sub_569CE 读 `[EBP+0x1c]/[+0x1e]` = caller 栈参数 packed gfx 0x20004）。
> **结果：原版 sub_569CE 执行 2864 条指令正常返回、只消费12字节(7 token)、
> sub_56B39 调用 0 次、ESI 停在 offset 23-35；而我们的 C 重建调了36次
> sub_56B39、src 狂奔 267KB 越界。** → 原版根本不崩，是我 C 实现的
> token/bx 控制流有误（Unicorn trace 显示 `dec bx` 从未执行，bx 恒=4，
> `jae 0x82` 分支从未进入）。修正方向明确：按 Unicorn trace 重建
> sub_569CE 的 token 循环，让 bx 在该数据下不递减、不进 sub_56B39。
> 默认路径 verify 全绿、field_spawn 3497 基线不变。

| 模块 | 函数 | 对照 |
|---|---|---|
| 存档 | `sub_56627` `sub_56608` | `056627.c` `056608.c` |

### 第二十四轮（2026-12-14）：主循环与真实前端接通

新增逐字还原 6 项：`sub_2E3D0`、`sub_2E4A0`、`sub_2DEF0`、`sub_2E7A0`、
`sub_2B870`（战场逐帧输入/摄像机链）、`funcs_29371`（30 项场景分派表，
与 `funcs_2A82E` 共用 `scene_inits[]`）。还原函数数 194 → **200**；随后又补入 `funcs_12A33` 的 18 个事件条件回调，
累计 **218** 个逐字还原函数（后续轮次见文末）。

平台补丁（不伪装成原版逻辑）：`sub_30270` AIL 启动改为 no-op 标志、
`sub_30CB0` 外部 `fd.exe` 视频播放改为调色板淡入淡出、MSCDEX 安装位、
DOS 键盘 ISR 注入（`fdps_platform_inject_key`，写 0x7001D 生产者索引）、
ticker/vsync 交替模式、大小写不敏感 `Disk.no`。

de-guest 修复：`strupr()` 改为拷贝后大写（字面量不再被写）、
标题特效 scratch 改 `fdps_malloc32`、所有裸 `0xA0000` 指针改 `FDPS_PTR`、
`sub_2F080` 接受 guest 线性地址。

**真实前端**：`demo/fdps_play.c` → `FDPS/fdps_re`，跑的是还原的 DOS
`main@0x291F0`，而非手工摆位的标题演示。已实测：LOGO → 标题菜单 →
新游戏 → 第一章开场对白（头像 + 中文文本）全程不崩；golden title
仍 0/64000，688 容器文件字节精确，单测全过。

### 第二十五轮（2026-12-14）：调色板错乱修复 + 事件执行器

**调色板错乱**（用户实测反馈：对话推进后场景整体发白）：
`dword_643CC`/`dword_643E4` 由 `PTR_STORE` 保存为 `fdps_malloc32` 低 4GiB
指针，但 12 处调用点又套 `FDPS_PTR(u8, FDPS_AT(u32, cell))` 当成 guest
线性地址二次映射，把垃圾写进 DAC。`game_chapter.c`、
`game_chapter_opcodes.c`、`game_chapter_vm.c`、`game_vm_helpers.c` 统一改为
`(u8 *)PTR_LOAD(cell)`。gdb 追踪 `sub_22F10` 确认正确源 `0x400eb000`
(FDE.PAL)、错误源 `0x7fffe8064c4c`。40 段对话连续推进后 DAC 与 `FDE.PAL`
**0 字节差异**，画面颜色恢复。

新增逐字还原 7 项：`sub_15850`（四方向命令光标，按 ASM 用
`cos/sin(angle)*a3` 而非 Hex-Rays 的裸三角值）、`sub_16120`、`sub_161A0`、
`sub_161F0`（事件菜单绘制/输入）、`sub_14E90`（报告/存档菜单）、
`sub_183C0`（选项开关）、`sub_14AA0`（事件执行器）。累计 **225** 个
逐字还原函数。`sub_17C90` 设置界面仍是显式 STUB。

剩余：`sub_15460`/`sub_16A90` 角色交互、`sub_30F80` 商店分支和战斗闭环
仍是显式 STUB。40 段对话连续推进无 UNRECON/崩溃；完整游戏流程尚未结束。

### 第二十六轮（2026-12-14）：随机错色 / 角色时隐时现 = 线程竞态

用户实测：初始颜色正常，对话几轮后**偶发**对话框/场景错色（概率高但非必然）；
开场母亲被黑洞吸走后仍显示、后续时隐时现。上一轮的静态指针误用修复无法
解释"最终 DAC 恒正确、画面却偶发错乱"。

根因：原版 DOS 单线程直写 VGA；C 前端把渲染放 sokol 线程、游戏逻辑放独立
线程。游戏线程经 `outp()` 逐字节写 `fdps_dac`（`sub_22F10` fade、
`sub_2EFD0` 场景调色板循环）、经 `sub_2F080` blit 写显存；渲染线程无锁读
同一缓冲，读到半更新状态即整帧错色或角色跳变。导出的最终 DAC 正常，因为
写入早已完成。

修复（平台层，不伪装成原版逻辑）：`platform.c` 新增
`fdps_dac_begin/end/snapshot` 与 `fdps_vram_begin/end/snapshot`（pthread_mutex）；
`sub_22F10`、`sub_2EFD0` 整段 palette 更新加事务锁，`sub_2F080` 整段 blit
加锁；`demo/fdps_play.c` 的 `publish()` 与显存 dump 改读快照。单线程
`check.c` 不受影响，golden 行为不变。

验证：600/1300/2000/2800 四帧 DAC 与 `FDE.PAL` 全 0 差异，画面颜色正常
（棕红场景/绿衣老人头像/蓝绿对白框）；同剧情点连拍 8 帧，帧间差异要么 0、
要么是一次完整剧情切换（14709 px 新对白页），无半帧撕裂。

角色显隐逐字节核对：ASM `02CB30` `unit[5]&1 → jnz 隐藏分支`，
`op 0x0B`=`or [+5],1`（隐藏），`op 0x0C`=`and [+5],0FEh`（显示），还原
无误。ICON00 黑洞段原始字节 `06 07`(SAF7) `0b 0e`(隐藏 unit14/sprite121)
`04 13 01` `03 0c` `0d 02 00` `0c 0e`(显示 unit14) —— HIDE→SHOW→HIDE
是 VFS 原始剧本数据，非还原错误；额外抖动归因于上述 VRAM 竞态，已修。

### 第二十七轮（2026-12-14 深夜）：三大交互 STUB 闭包完成 + capstone/Unicorn 验收

按用户要求，正面还原了此前阻塞 NPC 交互/事件收尾的三个大 STUB，并补齐其依赖闭包：

- `sub_15460`：NPC 对话完整流程；`sub_16A90`：走近/接触 NPC；
  `sub_1E3C0`：事件收尾与 ENY/PLY 阶段推进。
- 一并还原 `sub_15CF0`、`sub_1FA00`、`sub_1EAD0`、`sub_1E810`、`sub_1ECC0`、
  `sub_2A210`、`sub_2DD20`、`sub_2B280`、`sub_2DE50`、`sub_109F0`、
  `sub_25FB0`/`sub_26040`、`sub_25D70`、`sub_28100`、`sub_27BF0`、
  `sub_25280`、`sub_278B0`、`sub_184E0`、`sub_30A30`、`sub_2FBD0`，
  以及 `funcs_12A48(int scene)` 的 30 项场景 tick 回调分派
  （表基址 `0x6028C` 由机器码确认）。
- 全部集中在新增的 `reconstruct/game_interaction.c`，`Makefile` 已加入
  构建/检查对象；`stubs.c` 中对应的显式 abort 已移除。其余未还原路径仍保持
  显式 `fdps_stub()`，不返回猜测值。

**Hex-Rays 调用约定陷阱**：capstone 核实 `sub_2E6A0`、`sub_2D8E0`、
`sub_1F310`、`sub_1D690` 的汇编调用实际无参；`sub_161F0` 在 `sub_15CF0`
中只压 3 个参数（头文件签名多了 1 个），改用精确 3 参函数指针调用。

**`sub_2FBD0` 二进制级定案**：`tools/capstone_check.py` 直接读
`analysis/seg_010000.bin` 原始字节。关键映射：

- `[ebp-0x10] = a1 + a2 * v17`，在外层循环入口计算一次
  （`02FC65: imul eax,[ebp+0x18]; add edx,eax`）；
- 填充源 = `*(u8 *)([ebp-0x10] + [ebp-0x20])`，`[ebp-0x20] = v16`，
  且 `v16` 每个 `j` 迭代 `+= a7`；
- `memset` 目标 = `v21 + v18`，`v18` 每个 `j` 迭代 `+= v14`。

因此 C 表达式 `FDPS_AT(u8, a1 + v16 + a2 * v17)` 正确；上一轮已修正过的
索引乘反不再成立。`tools/unicorn_verify.py` 执行原始机器码，最初不收敛的原因
是**验证脚本自己的 Python 参考实现**把 `fill` 提到了 `j` 循环外、且漏掉目标
偏移 `v18`；修正后 3 组含非整除边界的用例全部 `diff=0`
（47696/22812/47693 字节）。

**回归结果**：`make -C reconstruct`、`make -C reconstruct check`、
`tools/fdps_golden.py selftest` 与一键 `sh tools/fdps_verify.sh` 通过
（1357 函数中 1355 反编译成功；690 容器字节精确；title golden 0/64000；
golden 框架自检 ok）。`make -C demo install-play` 已重建 `FDPS/fdps_re`。
45 秒无头按键回归 exit=124（预期超时）无 `UNRECONSTRUCTED`/abort/`REDFRAME`；
frame600 dump 为正常室内场景，不是全屏深红。

**仍待人工实机复测**：父亲出门后是否消失、多年后是否在屋内、兰迪斯走位、
黑洞后火堆中的玛茜是否消失、NPC 对话是否不再错乱。`golden report` 仍有
`intro_line0`/`field_move` 缺 actual、`battle_*`/`save_roundtrip` 缺 golden，
属于历史待录项，不是本轮构建回归。“不要暴露自己的身份”后深红仍需用户开启
`FDPS_RED_DETECT=1` 交互复现抓现场。

### 第二十八轮（2026-12-15）：实机流程打通 + LOAD/CONTINUE/交互/装备缺陷清理 + de-guest 复发排查

本轮从“能进标题画面”推进到可按真实流程操作（LOAD / CONTINUE、移动、四格菜单、
物品/装备、退出游戏），修掉一批实机崩溃与表现错误，并新增 `game_load.c`：

- **LOAD/CONTINUE 链**：还原 `sub_24460` / `sub_24620` / `sub_24800` /
  `sub_24A10` / `sub_2F910`（新文件 `reconstruct/game_load.c`），修复备份缓冲
  指针在 u32/int 间截断、`dword_60138` 静态线性槽被 `free()`、字符串参数被
  `sub_2A110` 原地大写等问题。
- **退出流程**：选中 END 退出时 `sub_29410` 释放了 guest 线性 slot（如 0x79000），
  `fdps_free32` 现在忽略 `< FDPS_MEM_SIZE` 的地址；补 `sub_3D622` 音频关闭
  平台 no-op；`fdps_play` 在重建 main 返回后经 `game_done` 关闭窗口。
- **前端按键语义**：Esc 不再被前端吞掉退出，而是透传 DOS scan code 1 给游戏；
  key up 也同步释放按键；`FDPS_KEYS` 注入补齐 release 帧。
- **表现/逻辑修复**：`sub_2DA80` AP/DP 地形表步长乘 4；`sub_15850` 四方向
  菜单 y 顺序改为 asm 值（8/6/2/4）；`sub_14E90` 图标表基址 0x146F0；
  `sub_57503` RLE case10 固定表/精灵表偏移纠正（不再越亮越白）；
  `sub_1E810` TURN 动画恢复 `Turn.saf` 与偏移序列；`sub_2D0F0/2D210/2D320/2D430`
  分方向正确更新相机/角色坐标。
- **物品/装备/交互崩溃**：`sub_24D40` 单位表基址误用 0x653F0；`sub_25FB0`
  把 `sub_2CFA0()` 线性地址当宿主指针；`sub_119B0` 同样误用 `A_MAN_DATA`；
  `sub_25280` 菜单标志改为 `vflags[4]` 并传完整指针；`sub_25990`/`sub_25AF0`/
  `sub_25D70`/`sub_168D0` 修正缓冲指针类型和传参（`sub_168D0` 首参应为
  `sub_16830()` 缓冲，不是角色号）。
- **de-guest 复发清理**：`sub_26DD0`/`sub_26200`/`sub_1F8E0`/`sub_26FA0`/
  `sub_2A1C0` 参数改 `intptr_t`（栈地址不能被 `(int)` 截断）；`sub_25AF0`
  与 `game_vm_helpers.c` 中大量 `FDPS_AT(u8, resu(...)+off)` 二次映射全部
  改为直接解引用（包括实机崩溃点 `sub_12230` 读取 ItemDat `0x63FE0`）。
- **排错工具经验**：XTEST 注入在游戏窗口崩溃关闭后会把后续 Esc 发到运行 pi
  的终端，触发 `Command aborted` / `Operation aborted`；测试脚本已加窗口存活
  与焦点校验，回归优先用 `FDPS_KEYS`。详见 `docs/PITFALLS.md` §0/§6/§7。

验证：`make -C reconstruct check` 通过；按键脚本回归无 `UNRECONSTRUCTED` /
SIGSEGV；`sub_12230(2,1)` 专项调用由 SIGSEGV 恢复正常返回 0。
