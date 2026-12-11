# 忠实还原状态

## 静态分析语料（已完成）

`analysis/decomp/` 由 `tools/fdps_ida_export.py` 从 `FDPS.EXE.i64` 全量导出：

- 函数总数 **1357**，Hex-Rays 反编译成功 **1355**，失败 2（`0x4E918 __int7_pl3`、
  `0x4E988 __int7`，均为编译器辅助例程）。
- 每个函数有 `<EA>.c`（反编译）与 `<EA>.asm.txt`（反汇编），`index.json` 为清单。
- 导出完成 = 证据齐全；**不等于所有函数都已理解并还原**。完整路线见 `docs/PLAN.md`。

## 还原进度（`reconstruct/`）

### 已逐字还原（RECONSTRUCTED，169 个）

| 模块 | 函数 | 对照 |
|---|---|---|
| 存档 | `sub_56627` `sub_56608` | `056627.c` `056608.c` |
| 战斗状态标志 | `sub_44CB2`（返回 `dword_605F2`，汇编 `mov eax,dword_605F2; retn`） | `044CB2.c` `044CB2.asm.txt` |
| 批次1 单位/战斗叶子 | `sub_25210`（8 向可达位计数）`sub_27810`（5 字节位图展开）`sub_3A050`（战斗结果状态）`sub_23950`（重复表单位合并）`sub_15B80`（头像精灵绘制）`sub_25110`（邻接类别槽位查找）`sub_34290`（空闲槽查找）`sub_17520`（数字→字形绘制）`sub_15BD0`（DAC 调色板动画）`sub_320E0`（头像+数字组合）`sub_2DDC0`（地形结果查询）`sub_11E50`（范围筛选）`sub_545F7`（静态缓冲地址）`sub_12550`（单位类别判断）`sub_11DA0`（可通行格收集）`sub_137E0`（相邻判断）`sub_13670`（相机步进收集）`sub_1F4E0`（状态菜单条目渲染）——均在 `reconstruct/game_batch1.c`，线性地址统一经 `FDPS_PTR` 映射、VGA I/O 走平台 shim（PLATFORM-PATCH） | `025210.c` 等 18 个 `<EA>.c` |
| vsync 解锁批次 | `sub_207F0`（对白头像+滑入，原 STUB）`sub_322E0`（9 步滑入）——成对 vsync 循环走交替模式 shim；链接验证（需真实 VFS 资源）；stubs.c 移除 sub_207F0 | `0207F0.c` `0322E0.c` |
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
    **契约**：含成对 vsync 循环的函数须在交替模式下运行；场景层负责开启。
    check.c 实测 10 对完整 vblank（模拟 sub_322E0 的 9+1 次）在超时内全部终止。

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

## 与旧原型的关键差异（已用反编译证实）

- 旧 `host/fdps_battle.c` 直接以 `attr[+2]` 为移动代价；原版是
  `cost_table[byte_69D09] + 当前格距离`，且保留双字节格与双队列结构。
- 旧 `host/fdps_game.c` 的事件类型 0..5（含“金钱”事件）在原版 `sub_1D960`
  中不存在；原版按 0 / 1 / 2 / >=3 分派，4 写 `g_game_state=2`，5 写 1。
- 旧原型大量伤害/AI 常量在反编译中找不到对应物，已不再作为事实来源。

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
