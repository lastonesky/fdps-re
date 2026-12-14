# 炎龙骑士团外传（FDPS）逆向工程

本项目独立于 FD2/port3，专门分析《炎龙骑士团外传》（FDPS）。
下文用 `<GAME_DIR>` 指代原始游戏安装目录（含 `*.VFS`、`FDPS.EXE`、`FDE.SAV` 等）。
所有工具只读 `<GAME_DIR>`；生成的提取文件与分析产物在 `extracted/` 和 `analysis/`。

> **方法已修正（2026-12-11）**：此前 `host/` 是“边逆向边自行实现”的可玩原型，
> 其游戏逻辑并非原版逻辑。现在以 `FDPS.EXE.i64` 的全量反编译
> （`analysis/decomp/`，1357 个函数）为唯一事实来源，按 1:1 还原到
> `reconstruct/`。规则见 `docs/METHODOLOGY.md`，分阶段计划见 `docs/PLAN.md`，
> 进度见 `docs/RECON_STATUS.md`。
> `host/` 仅保留作验证/对照，不再向其中添加猜测逻辑。

> 路径约定：`<GAME_DIR>` 为游戏安装目录，`<REPO>` 为本仓库根目录。
> 工具默认读取本机游戏目录；`fdps_vfs.py` 支持 `--data <GAME_DIR>` 覆盖，
> 其余工具与原生 host 通过源码中的默认数据目录常量指定（可按本地环境修改）。

## 快速开始

在 `<REPO>` 根目录执行：

```bash
# 资源目录（9 个 VFS，1521 个条目）
python3 tools/fdps_vfs.py catalog --data <GAME_DIR>

# 提取资源
python3 tools/fdps_vfs.py extract --vfs FIELD.VFS --ext fon txt cod
python3 tools/fdps_vfs.py extract --all --ext saf --out extracted/saf

# 对白与剧本
python3 tools/fdps_dialogue_export.py --map analysis/glyph_map_final4.json \
    --out analysis/dialogue_final4.txt --json analysis/dialogue_final4.json
python3 tools/fdps_auto_character_map.py
python3 tools/fdps_script_browser.py     # 生成 analysis/script_browser.html

# 存档只读分析
python3 tools/fdps_sav.py info

# 最小运行时（从原始 VFS 直接渲染头像）
python3 host/fdps_runtime.py --face 10 --out host/face10.png

# C + Sokol 原生 host（可直接从原始 VFS 玩到开场剧情）
make -C host && ./host/fdpshost
# 流程：LOGO(任意键) -> 标题菜单(上下选, Enter 确认) ->
#   新游戏: 章节动画 -> 第一章开场对白(Enter 推进) ->
#   Continue: 从 FDE.SAV 恢复战场单位 ->
#   LOAD: 读取存档并进入对应章节剧情

# 无头验证（自动截图所有场景到 host/shots/）
make -C host headless && (cd host && ./fdps_headless)
```

## 关键结论

- **姓名固定对应**：说话人 `sp` 的姓名 = `FDETXT00.TXT` 的 `entry[sp+1]`，55/68 个说话人有名字，
  剩余 13 个 TXT 条目本身为空。证据见 `docs/ENGINE.md`。
- **字形映射**：`glyph_map_final4.json` 覆盖 48394/48394 字形（100%）。57 号字为「珊」。
- **主流程**：`main@0x291F0` → 标题 `sub_2A280` → 状态机 `g_game_state@0x69DA0` → 场景调度 `sub_30F80`。
- **资源格式**：VFS 容器 + CEL/SAF 帧 + 2-bit RLE + 768 字节调色板；已全部可解码。
- **引擎头文件**：`analysis/generated/fdps_funcs.h`、`fdps_map.h`。

## 目录

- `tools/`：所有 Python 工具（VFS/CEL/SAF/字体/对白/存档/IDA/Ghidra 辅助）
- `analysis/`：结构化分析产物、图集、HTML 浏览器、IDA 导出
- `extracted/`：从 VFS 提取出的游戏资源（不入版本控制）
- `host/`：Python 资源运行时验证器 + C+Sokol 原生 host（`fdpshost`），含从原版 Dijkstra 移植的战场网格寻路（`fdps_battle.c`）
- `docs/ENGINE.md`：引擎架构与逆向进度文档

## 工具清单

| 工具 | 用途 |
|---|---|
| `fdps_vfs.py` | VFS 容器 list/extract/catalog |
| `fdps_le.py` | LE 可执行文件解析与段镜像 |
| `fdps_cel.py` / `fdps_cel_pixels.py` | CEL 帧解析与渲染 |
| `fdps_saf.py` / `fdps_saf_pixels.py` | SAF 动画解析与渲染 |
| `fdps_font.py` | 16×16 字体图集与 TXT 结构提取 |
| `fdps_dialogue_export.py` | 字形映射 → 可读对白 |
| `fdps_auto_character_map.py` | 从 TXT 固定表生成说话人姓名 |
| `fdps_script_browser.py` | 生成带头像的剧本浏览器 |
| `fdps_face_character.py` / `fdps_viewer.py` | 头像与角色对应校对 |
| `fdps_sav.py` | 存档解混淆/校验/只读布局 |
| `fdps_gen_headers.py` | 从 IDA 函数清单生成 C 头文件 |
| `fdps_ida_export.py` | 从 IDA 全量导出反汇编/反编译到 `analysis/decomp/` |
| `fdps_callgraph.py` | 从反编译语料构建调用图，按扇入/依赖就绪度排出还原队列 |

## 忠实还原（权威路径）

```bash
# 从 IDA 数据库重新导出全量语料（在 IDA Python 中执行）
exec(compile(open('tools/fdps_ida_export.py').read(), 'fdps_ida_export.py', 'exec'), globals()); run(db)

make -C reconstruct      # 编译 1:1 还原代码树
make -C reconstruct check
make -C reconstruct container-verify   # CEL/SAF/FON 与 Python 逐字节对照
sh tools/fdps_verify.sh  # 一条命令全量回归
python3 tools/fdps_golden.py record --scene title  # 从原版录制 golden
python3 tools/fdps_golden.py report               # 还原版比对报告
make -C reconstruct title-golden                   # 首次运行时 golden：title 0/64000
make -C demo install    # 生成 sokol 可执行文件并复制进 <GAME_DIR>
```

- **真实还原前端**：`demo/fdps_play.c` → `make -C demo install-play` 生成
  `FDPS/fdps_re`。它运行的是还原的 DOS `main@0x291F0`（LOGO → 标题 →
  新游戏/读档 → 场景调度 → 战场循环），前端只提供显存、ticker 与键盘事件。
  实测已进入第一章开场对白并可连续推进 40 段（调色板错乱已修复，DAC 与
  `FDE.PAL` 逐字节一致）。事件执行器已接通；设置界面/商店/战斗闭环仍是显式桩。
  无头回归可用 `FDPS_KEYS=57,28 FDPS_KEY_INTERVAL=240 FDPS_DUMP_VRAM=/tmp/f FDPS_DUMP_FRAME=1200`。

- **可运行演示**：`demo/fdps_demo` 用 sokol（复用 FD2 port3 已验证的 320x200
  BGRA 后端与 vendor 头）呈现**忠实还原**的标题菜单。画面来自反编译逐字
  还原的 `sub_2A110 → sub_22F10 → sub_2D930 → sub_5664B → sub_5677D`，
  与 DOSBox 原版 golden **0/64000 像素一致**。方向键切换菜单、Esc 退出。
  放进 `<GAME_DIR>` 直接运行（默认从 cwd 找游戏资源、`./fdps-re` 找分析镜像；
  可用 `FDPS_GAME_DIR` / `FDPS_REPO` 覆盖）。这不是完整游戏：战斗/地图逻辑仍是桩。

## 状态

- 静态分析：1357 个函数的反汇编 + 1355 个反编译已全量导出到 `analysis/decomp/`。
- 忠实还原：见 `docs/RECON_STATUS.md`（当前 225 个函数逐字还原，2 个 PARTIAL，
  其余为显式 STUB；未还原调用一律中止而非猜测）。CEL/SAF/FON 容器层已与
  Python 解码器对 690 个文件逐字节验证通过。
- 旧原型：资源层、字形、对白、剧本浏览器、原生 host、CD 音乐等仍可运行/对照，
  但游戏逻辑不作为原版依据；详见 `docs/HOST_PROGRESS.md` 的顶部说明。
- 待办：按调用图自底向上继续还原，之后逐场景做原版 golden 比对，最后才做现代系统适配。
  按调用图排好的可执行还原队列见 `docs/PORT_QUEUE.md`（由
  `python3 tools/fdps_callgraph.py` 从反编译语料生成，可随时重算）。
