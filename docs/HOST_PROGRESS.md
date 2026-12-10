# 原生 host 进度：可玩流程

## 地图探索系统（MPL/DTL/CEL）

FIELD1.VFS 里找到地图三件套：
- `M000.MPL`：30×24 的 u16 tile 索引网格（从 +11 开始，每格 2 字节）
- `M000.CEL`：384 帧 24×24 地形 tile 图集
- `M00.DTL`：64×64 稀疏标记表（事件/传送点，非地形）

`fdps_map_render()` 按摄像机位置把 MPL 网格用 CEL tile 拼成 320×200 画面，
已接入 SCENE_FIELD：开场对白播完进入地图，方向键移动玩家，摄像机跟随。
第一章地图显示城堡、河流、树木、石像鬼的真实彩色画面（`host/shots/06_field.png`）。

## 距离"正常玩游戏"的差距（诚实评估）

已实现：LOGO 动画、标题菜单、章节动画、开场对白、地图探索+移动、战场单位显示、存档 LOAD/Continue。

**还差的核心部分**：
1. **事件 VM**：MAPxx.COD 是事件脚本（63 个），`sub_1D960`/`sub_1FF30` 是执行器。
   当前对白是线性推进，真实游戏由地图事件触发（踩格子、说话、战斗）。
2. **战斗系统**：回合制 UI、指令菜单、AI、伤害计算、动画（`funcs_12A33` 等）。
3. **菜单系统**：状态菜单已实现（C 键，显示我方队伍 LV/HP/MP/道具/金钱）；装备/存档菜单待接。
4. **音频**：CD 音轨（DISK_A.bin）+ AIL/SB 音效未接。
5. **地形碰撞**：DTL/MPL 的 tile 属性决定可通行性，当前玩家可穿越一切。

最少还需 2-3 个重大模块（事件 VM → 战斗 → 菜单）才能称为"完整可玩"。

## LOGO 动画修复（对照 DOSBox 原版）

原版开场：彩色电脑从左上角 → 右下角 → 蹦到中间，最后显示「漢堂 DYNASTY」标志，白底。

**根因**：SAF 头字段字节序/偏移读错：
- width 在 `+6..+7` 是 **大端**（`0x0018=24`），height 在 `+8..+9` 大端
- 我之前读 `+7/+8` 且当成小端 → 得到 6144×6144，所有 tile 解码失败 → 黑屏/绿字
- sequence 数量 `+22`、sprite 数量 `+32`、sequence 表 `+24`、sprite 表 `+34` 都是小端
- frame 的 8.8 定点坐标（`x=256→1px`）属于另一套滚动用途，整屏播放 sequence 时不用

验证帧（headless 截图）：`host/shots/01_logo_5.png`（左上）、`01_logo_50.png`（右下）、`01_logo_160.png`（中间+HANDO 标志）。

## 标题菜单

原版 4 项顺序：START NEW GAME / LOAD GAME / CONTINUE / EXIT。
- 选项图 `STSEL.CEL`（85×8，12 帧 = 4 项 × 3 态：棕/白/蓝）—— 已接入
- 背景图 `STBOARD.CEL`（320×200）—— 已接入，显示 FLAME DRAGON PLUS 真实标题画面

**CEL 宽高字段修正**：`sub_2D930` 从 `+7/+9` 按小端读（`width=i16[+7]`, `height=u16[+9]`）。
之前 `fdps_cel.py` 用 `+6/+8` 大端，FACE.CEL 恰好两种读法相同所以没暴露，
STBOARD.CEL 被误读成 64×456 导致解码失败。修正后 320×200 零错误。

调色板按场景切换：LOGO/CHAPTER=DYNASTY.PAL，TITLE=STBOARD.PAL，INTRO/BATTLE=FDE.PAL。

## 当前可运行流程（C + Sokol，`host/fdpshost`）

```
LOGO 动画 (LOGO.SAF, 186 帧, 任意键跳过)
  -> 标题菜单 (4 项, 上下键 + Enter)
       ├─ 新游戏: CHAPTER.SAF 章节动画(30帧) -> 第一章开场对白
       │           (FDETXT01.TXT entry 9+, 头像 + 固定姓名 + Enter 推进)
       ├─ Continue: 从 FDE.SAV 的 ManData (offset 4771, stride 80)
       │             恢复 23 个单位, 画 16x10 战场网格 + 单位头像
       ├─ LOAD: 重新读 FDE.SAV -> 进入对应章节剧情
       └─ 退出
```

## 已实现的 C 模块

| 文件 | 功能 |
|---|---|
| `fdps_res.c` | VFS 查找、调色板、CEL/SAF RLE 解码、SAF 序列、FON 字形、TXT 对白行解析 |
| `fdps_game.c` | 游戏状态机、存档解密/校验/单位解析、各场景渲染、PNG 截图 |
| `sokol_main.c` | sokol 窗口/帧缓冲上传/键盘映射 |

## 关键验证（headless 自动截图 `host/shots/`）

- `04_intro0.png`：兰迪斯头像 + "蘭迪斯" + "啊！天气真好！" —— 与游戏第一章第一句完全一致。
- `06_continue.png`：16×10 战场棋盘 + 从存档 pair 坐标恢复的单位头像。
- `06_load.png` / `07_load.png`：LOAD 后进入剧情场景。

## 与真实游戏的差距

- 对白目前按 TXT entry 线性推进；游戏实际由地图事件（`sub_1D960`）控制分支与跳转。
- 战场是存档单位的可视化，尚未实现移动/战斗/AI（`funcs_12A33`）。
- 音频、动画过渡、菜单图标、鼠标等未接入。
- 字体绘制的 ASCII 提示使用简化映射，中文对白用真实 FON 点阵（正确）。

## 下一步

1. 解析 COD 地图事件表，把线性对白换成真实事件驱动。
2. 接入 ICON.CEL 作为战场单位图标（替代头像缩略）。
3. 实现菜单选择的光标音效/图标（FIESTSEL.CEL / STSEL.CEL）。
4. 音频：从 CD 音轨或 WAV 播放 BGM/SFX。
