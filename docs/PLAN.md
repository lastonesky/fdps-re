# FDPS 忠实还原：分阶段实施计划

本计划把“在现代系统上运行与原版逻辑等价的 FDPS”拆成可逐段验收的阶段。
每个阶段都有明确的**交付物、验证方法、退出条件**；未满足退出条件不进入下一阶段。

## 0. 最终目标与完成定义

目标：在现代操作系统上运行一个与 1998 年原版《炎龙骑士团外传》**逻辑等价**的实现。

“完成”必须同时满足以下五条，缺一不可：

1. **逻辑等价**：所有 game-specific 函数在 `reconstruct/` 中有 1:1 对应实现，
   逐行可对照 `analysis/decomp/<EA>.c`；除 `reconstruct/platform/` 外不存在
   自行设计的游戏逻辑。
2. **可验证**：存在自动化 golden 测试，覆盖 LOGO / 标题 / 开场对白 / 地图 /
   战斗 / 状态菜单 / 存档读回等关键场景，还原版输出与原版 DOSBox 输出
   逐像素/逐字节一致（差异若属平台非决定论须逐条说明）。
3. **平台隔离**：VGA 显存、DOS 中断、DAC/CD 音频、鼠标键盘、定时等替代实现
   只出现在 `reconstruct/platform/`；游戏逻辑文件不含平台分支。
4. **可回归**：一条命令完成“重新导出语料 → 编译 → 单测 → golden → 报告”。
5. **可运行**：Linux 上可走完“新游戏 → 对白 → 地图 → 战斗 → 存档 → 读档”；
   macOS / Windows 至少编译通过。

## 1. 计划原则

- **自底向上**：按调用图从叶子到根。高扇入函数优先——`sub_2CFA0`（141 调用者）、
  `sub_1FF30`（75）、`sub_21620`（62）、`sub_2F080`（48）、`sub_2D7E0`（47）、
  `sub_2BC40`（41）、`sub_2D930`（34）、`sub_109B0`（33）均已定位。
- **先建量尺**：Stage 0 先做 golden 框架，此后每个函数/场景的“完成”由它判定。
- **不重造 CRT**：`malloc/free/printf/fprintf/memcpy/memset/memmove/fopen/fclose/
  fread/fwrite/fseek/strcmp/strupr/exit/inp/outp/int386` 属于 C 运行时或 BIOS，
  直接复用宿主 libc 与 platform shim，**不占用还原工作量**。
  这正是原版 1357 个函数中约 1/3 是库函数/桩的原因。
- **证据绑定**：每个还原函数文件头必须写明 `analysis/decomp/<EA>.c`；无路径不得标
  `RECONSTRUCTED`。
- **未知即失败**：未还原调用走 `fdps_stub()` 中止，禁止猜测返回值。
- **状态分级**：`RECONSTRUCTED` / `PARTIAL` / `STUB` / `PLATFORM-PATCH` 四级，
  每阶段结束更新 `docs/RECON_STATUS.md`。

## 2. 阶段总览

| Stage | 名称 | 主要交付物 | 验证方式 | 退出条件 |
|---|---|---|---|---|
| 0 | 基线与量尺 | 全量语料 + golden 框架 | 录制/比对标题场景 | 框架能正确判定通过/失败 |
| 1 | 纯逻辑叶子 | 小工具函数（<256B、无设备 I/O） | 表驱动单元测试 | 该集合 100% RECONSTRUCTED |
| 2 | 资源层 | VFS / CEL / SAF / FON 解码 | 与 Python 工具逐字节比对 | 全部条目解码一致 |
| 3 | 绘制原语 | RLE / DAC / 对话框 | 逐像素 golden | 单精灵与对话框一致 |
| 4 | 输入与状态 | 键盘 / 音效触发 / 相机 | 脚本化按键序列 golden | 序列可复现 |
| 5 | 场景与游戏逻辑 | 标题 / 章节 / 地图 / 战斗 / 事件 VM | 全场景 golden | 无 STUB，golden 全绿 |
| 6 | 平台适配 | video / audio / CD / input shim | 可玩流程 + 跨平台编译 | Linux 可玩，三平台编译 |
| 7 | 回归与收尾 | CI 脚本 + 文档 + 旧原型归档 | 一条命令全验证 | 全绿 |

## 3. 各阶段详细

### Stage 0 — 基线与量尺

**状态**：语料与 golden 框架完成；4/7 场景已录制并验证逐像素稳定。
还原版已产出首张可比对快照：title 菜单帧与原版 golden **0/64000 像素差异**。

- 交付：
  - `analysis/decomp/`：1357 个函数反汇编 + 1355 个反编译，2 个失败
    （`0x4E918`、`0x4E988`，编译器辅助例程）。`index.json` 为清单。
  - `tools/fdps_golden.py`：`record`（DOSBox 录制）/ `compare`（还原版比对）/
    `report` / `record-check` / `selftest`。
  - `tools/fdps_golden_record.py`：DOSBox-X 自动录制。640x417 客户区 =
    17px 菜单 + 无损 2x 320x200 帧；XTEST 注入按键（需长按 ~1s）。
  - `analysis/golden/`：场景清单 `scenarios.json` 与快照（帧缓冲 PNG、FDE.SAV、
    TXT 输出、寄存器/内存检查点）。
  - `reconstruct/Makefile` 增加 `golden` target。
- 场景清单（先录这 7 个）：`title`、`intro_line0`、`field_spawn`、
  `field_move`、`battle_turn0`、`battle_move`、`status_menu`、`save_roundtrip`。
  已有 `analysis/dosbox_ref/shots/` 35 张参考图可复用为素材级对照。
- 验证：`python3 tools/fdps_golden.py compare --scene title` 输出像素差异数与
  首个差异坐标；当前因存在 STUB 应当失败，这证明量尺有效。
- **退出条件**：golden 框架对同一场景的两次录制比对结果为 0 差异；对人为篡改
  一像素的样本能报出差异。
- **实测**：已录 `title` `intro_line0` `field_spawn` `field_move`，每个双次录制
  `different_pixels=0/64000`；`record-check` 校验全部快照为 320x200。
  `battle_turn0` `battle_move` `save_roundtrip` 仍待录制。

### Stage 1 — 纯逻辑叶子函数

- 范围：`sub_56509/56510/56523/5652E/56560/56588/5664B`、`sub_2BCF0`、
  `sub_23800`、`sub_23950` 等——长度 <256 字节且无设备 I/O 的 game-specific 函数。
  已完成：`sub_2CFA0`、`sub_109B0`、`sub_25CF0`、`sub_56608`、`sub_56627`。
- 交付：每个函数一个 C 文件（或按模块合并），函数头标注反编译路径；
  `reconstruct/check.c` 扩展为表驱动测试。
- 验证：`make -C reconstruct check` 对每个函数有输入/输出断言；
  `tools/fdps_verify.py --stage 1` 检查状态表与源码注释一致性。
- **退出条件**：该集合全部 `RECONSTRUCTED`，单测通过，无 `FDPS_STUB` 残留。

### Stage 2 — 资源层

**状态**：VFS 与 CEL/SAF/FON 容器解码均已完成并实测通过。

- 函数：`sub_39820`（VFS 索引加载）、`sub_39700`（文件名查找）、`sub_39940`
  （VFS 打开）、`sub_2A110`（资源加载入口）、`sub_29630`（资源初始化）、
  `sub_177C0`（FACE.CEL 帧读取）。
- 交付：`reconstruct/game_resource.c/.h`，实现原版 VFS/CEL/SAF/FON 解码，
  读取 `analysis/seg_*.bin` 中的原版数据结构。
- 验证：与 `tools/fdps_vfs.py catalog`（9 个 VFS、1521 条目）及
  `tools/fdps_cel.py` / `fdps_saf.py` 的解码输出逐字节比对。
- **退出条件**：1521 个条目全部可读；抽查的 CEL/SAF/FON 解码与 Python 工具
  逐字节一致。
- **实测**：`make -C reconstruct container-verify` 对 100 CEL + 588 SAF + 2 FON
  的结构逐字节一致，并对每个 CEL/SAF 的首帧像素与 FON 前 8 字形抽样通过；
  VFS 的 1521 条目由 `tools/fdps_vfs.py catalog` 实测（1214 个顶层 + 307 个
  嵌套）；C 侧 `sub_39820`/`sub_39940` 在 `check.c` 中对 MISC.VFS/FDE.PAL
  做了读写实测，其余条目的 Python 全量目录作为待补的 C 侧 catalog 对照。

### Stage 3 — 绘制原语

- 函数：`sub_2D930`（2-bit RLE 精灵，34 调用者）、`sub_22F10`（DAC 调色板）、
  `sub_2BC40`（41）、`sub_2D7E0`（47）、`sub_1FF30`（对白绘制，75）。
- 交付：`reconstruct/game_render.c/.h`；显存写入抽象为
  `fdps_video_put_pixel/put_row`，实现留在 platform。
- 验证：单个精灵渲染结果与 `analysis/cel_preview/*.png` 逐像素一致；
  对话框与 `analysis/dosbox_ref/shots/` 中对应图一致；DAC 写入序列与反编译一致。
- **退出条件**：精灵/对话框/调色板三项 golden 通过。

### Stage 4 — 输入与状态

- 函数：`sub_2F080`（48）、`sub_56509`（键盘缓冲）、`sub_309C0/30960`、
  `sub_2A1C0`（音效触发）、`sub_2D550`（相机）。
- 交付：`reconstruct/game_input.c/.h`，平台输入通过 shim 注入原版键码。
- 验证：`tools/fdps_golden.py replay --keys <script>` 回放按键序列，
  与 DOSBox 录制的状态检查点（坐标、光标、场景号、FDE.SAV）比对。
- **退出条件**：至少 3 条按键脚本（标题选择、地图移动、战斗菜单）可复现原版状态。

### Stage 5 — 场景与游戏逻辑

- 函数：`main`（当前 PARTIAL）、`sub_2A280`（标题）、`sub_2B870`（主 tick）、
  `sub_30F80`（场景调度）、`sub_1D960`（事件 VM，当前 PARTIAL）、
  `sub_2A920`、`sub_29410`、`sub_30330`、战斗相关函数。
- 交付：全部场景逻辑在 `reconstruct/` 中无 STUB。
- 验证：Stage 0 定义的 7 个场景 golden 全部通过；`sub_1D960` 的事件类型
  按反编译的 0/1/2/>=3 分派，不再沿用旧原型的 0..5。
- **退出条件**：golden 全绿；`docs/RECON_STATUS.md` 中无 PARTIAL/STUB（平台除外）。

### Stage 6 — 平台适配

- 范围：只改 `reconstruct/platform/`：
  - 显存 `A000:0000` → sokol/SDL 帧缓冲（原版 Mode 13h 320×200）
  - DAC `outp(0x3C8/0x3C9)` → 调色板表
  - `int386`/`inp` → 窗口事件与键码映射
  - `j___delay` → 单调时钟
  - CDDA 按 LBA 流读 → 文件流
  - 音频 → sokol_audio
- 验证：Linux 可玩完整流程；golden 回归仍全绿；macOS/Windows 编译通过。
- **退出条件**：三条平台目标均满足；`git diff` 显示游戏逻辑文件零改动。

### Stage 7 — 回归与收尾

- 交付：`tools/fdps_verify.sh`（一条命令跑完导出/编译/单测/golden/报告）、
  更新 README 与状态表、把 `host/` 归档为 `host/legacy/`（保留可运行性但不再引用）。
- 验证：CI 式全量运行；抽查 5 个随机函数的反编译对照。
- **退出条件**：一条命令全绿；文档中不再有“自行实现”的歧义表述。

## 4. 如何判定单个函数“还原完成”

按此清单逐项打勾，全部满足才可写 `RECONSTRUCTED`：

1. 文件头有 `analysis/decomp/<EA>.c` 路径。
2. 表达式、常量、分支条件与反编译逐字一致（变量名可改，语义不可改）。
3. 所有被调函数要么已还原，要么明确标 `STUB`（此时本函数标 `PARTIAL`）。
4. 至少有一条断言或一个 golden 场景覆盖它。
5. `docs/RECON_STATUS.md` 已更新。

## 5. 立即下一步

从 Stage 0 剩余部分开始：**建立 golden 框架**，先录 `title` 场景；
随后进入 Stage 1，把 `sub_56523` 等小工具函数还原并加入 `check.c`。
每完成一个函数就更新状态表，保证进度随时可查、可回退。
