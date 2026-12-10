# 炎龙骑士团外传（FDPS）逆向工程

本项目独立于 FD2/port3，专门分析《炎龙骑士团外传》（FDPS）。
下文用 `<GAME_DIR>` 指代原始游戏安装目录（含 `*.VFS`、`FDPS.EXE`、`FDE.SAV` 等）。
所有工具只读 `<GAME_DIR>`；生成的提取文件与分析产物在 `extracted/` 和 `analysis/`。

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

## 状态

- 已完成：资源层、字形、对白、姓名对应、剧本浏览器、主流程逆向、事件 VM、存档读/写回、
  原生 host（C+Sokol）、CD 音乐流、战斗网格寻路。
- 待核对（不影响可玩）：剧情分支 TXT 文本逐条校验、CD 音轨与场景对应确认、战斗菜单排版。
