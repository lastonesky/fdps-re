# 恢复进度指南（Save Point 2026-12-12）

> 重装系统后从 git 克隆本仓库，按本文恢复环境并继续工作。
> **本文是恢复进度的权威索引**——`.workbuddy/memory/` 被 .gitignore 忽略，
> 不在仓库里，不要依赖它。文档体系入口见 `docs/ENGINE.md`。

## 1. 环境与依赖

游戏原始资源**不入版本控制**（版权 + .gitignore），现位于仓库内 `FDPS/`：
```
<REPO>/FDPS/           # 含 FDPS.EXE, *.VFS, FDE.PAL, FACE.CEL 等
```
新机器若路径不同，需设置/软链到同一路径，或改 `reconstruct/platform.c`
里 `fdps_fopen_ci` 的资源查找路径（当前硬编码 CWD = 游戏目录）。

Python 依赖（verify 用）：
```bash
python3 -m venv .venv
.venv/bin/pip install numpy pillow python-xlib
# trace 宿主 / 离线分析工具另需：
.venv/bin/pip install unicorn capstone pyte
```

golden 录制另需系统软件：`dosbox-x`（Arch: `pacman -S dosbox-x`）；
窗口截图优先用 ImageMagick 的 `import`，未安装时自动回退到
`ffmpeg -f x11grab`（两者均为无损窗口区域截取，像素等价）。
IDA `.i64` 数据库（`FDPS.EXE.i64`）不在仓库，但 `analysis/decomp/` 的全量
反编译语料**已入库**——还原工作不依赖 IDA 本身。

## 2. 恢复后第一件事：跑 verify

```bash
cd <clone>/fdps-re
sh tools/fdps_verify.sh
```
期望输出（这是"健康基线"，任何改动后都必须保持）：
```
corpus: 1357 functions, 1355 decompiled, 2 failed
golden: 4/7 scenes recorded: title, intro_line0, field_spawn, field_move
FDPS verification OK: 690 CEL/SAF/FON byte-exact; title golden 0/64000 pixel diff
```
关键不变量：
- **title golden = 0/64000** 像素差（绝不能回退）
- **field_spawn diff = 3497**（当前基线）
- 690 个 CEL/SAF/FON byte-exact
- `make -C reconstruct check` 单测全过

若 verify 失败，先读 `docs/PITFALLS.md` §0（de-guest）与 §4。

## 3. 当前状态快照

| 项目 | 状态 |
|---|---|
| 反编译语料 | 1357 函数，1355 成功导出（`analysis/decomp/` 入库） |
| 还原代码 | `reconstruct/` 51 个 .c，45 个含 RECONSTRUCTED 标记 |
| 事件VM闭包 | `sub_10010` 214 函数闭包 192 已实现（新文件 `game_vm_helpers.c`） |
| 章节脚本 | `sub_21620` 完成（`game_chapter_vm.c` + `game_chapter_opcodes.c`） |
| 场景回放 | `scene_harness` 工作；field_spawn=scene 32/camera(48,120) |
| 验证工具 | `tools/fdps_verify.sh` 一键回归；`tools/fdps_trace_host.py` 指令级 trace |
| 跨核验证 | `analysis/ghidra/` 存有 Ghidra 反编译证据 |
| 实机流程 | 2026-12-15：LOAD/CONTINUE、地图移动、四格菜单、物品/装备/商店入口、退出流程已打通并修一批 de-guest/指针截断问题；经验见 `docs/PITFALLS.md` §0/§6/§7 |

**未完成的两个方向**：
1. `FDPS_RUN_21620=1` opt-in smoke test 尚未跑通到底——最后卡在
   `sub_2FFC0` 的 a9/a10（`dword_653F0`/`byte_643F0` RLE 颜色混合表）
   在测试路径未初始化（=0），属测试环境缺资源，非代码错误。
2. field_move 对白框缺失（事件VM 说话者状态链 sub_14AA0/sub_1D960），
   以及 field_spawn 剩余 3497px 差异（疑似 COD 特殊单位 sprite125/140/141/142）。

## 4. 下单步建议（恢复工作从这里开始）

按优先级：

1. **补 RLE 表初始化再跑通 smoke**：在 smoke 路径调用 `sub_2ACF0` 生成
   `dword_653F0` 混合表 + 加载 `byte_643F0` RGB cube（原版由资源加载链填充），
   然后重跑 `FDPS_RUN_21620=1`，验证 sub_21620 端到端不崩。
2. **用 trace 宿主核对残留 RLE 函数**：`tools/fdps_trace_host.py` 已在
   sub_569CE 上验证可用，可直接跑任何函数看真实执行轨迹。
3. **推进 golden 匹配**：查 COD 特殊单位（evt2-8/16-26, flag21=1..18）
   是否是 golden 里那个红蓝帽角色，目标把 field_spawn 3497px 降下去。
4. **批次4战斗场景**：battle_turn0/battle_move golden 尚未录制。

## 5. 文档索引（按用途）

| 文档 | 用途 |
|---|---|
| `docs/RESUME.md` | **本文**：恢复进度、环境、健康基线 |
| `docs/PITFALLS.md` | **踩坑指南**：de-guest、Hex-Rays 误译、RLE、golden（改代码前必读） |
| `docs/METHODOLOGY.md` | 还原方法论（事实来源、1:1 映射、验证方法） |
| `docs/RECON_STATUS.md` | 逐函数还原状态与历史里程碑（10 轮细节） |
| `docs/PORT_QUEUE.md` | 按调用图排序的还原队列（`tools/fdps_callgraph.py` 可重算） |
| `docs/PLAN.md` | 总体计划 |
| `docs/ENGINE.md` / `HOST_PROGRESS.md` | 引擎概要 / 旧原型进度（非事实来源） |

## 6. 工具索引

| 工具 | 用途 |
|---|---|
| `tools/fdps_verify.sh` | 一键回归（必跑） |
| `tools/fdps_trace_host.py` | **通用指令级 trace 宿主**（Unicorn + capstone） |
| `tools/fdps_uc_rle.py` / `fdps_rle_trace.py` | RLE 专项验证/轨迹 |
| `tools/fdps_callgraph.py` | 重算还原队列 |
| `tools/fdps_golden.py` | golden 录制/比对/selftest |
| `tools/fdps_ida_export.py` | 从 .i64 全量导出反编译语料（需 IDA） |

## 7. Git 状态

本 Save Point 之后的 2026-12-15 提交包含：真实 DOS main 接入、LOAD/CONTINUE
菜单链（`game_load.c`）、交互/物品/装备/退出流程修复、RLE case10 与多项 UI
表现修复、64 位参数截断和 de-guest 复发清理，以及 `docs/PITFALLS.md` 的
最新踩坑经验。下次克隆后从 §2 开始。
