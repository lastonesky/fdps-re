# 原生 host 进度：可玩流程（旧原型，非事实来源）

> 本文件记录的是此前“边逆向边自行实现”的原型。其中伤害公式、事件类型、
> AI 阈值等没有反编译依据，**不作为原版逻辑**。自 2026-12-11 起权威路径为
> `reconstruct/`，见 `docs/METHODOLOGY.md` 与 `docs/RECON_STATUS.md`。

## 地图探索系统（MPL/DTL/CEL）

FIELD1.VFS 里找到地图三件套：
- `M000.MPL`：30×24 的 u16 tile 索引网格（从 +11 开始，每格 2 字节）
- `M000.CEL`：384 帧 24×24 地形 tile 图集
- `M00.DTL`：64×64 稀疏标记表（事件/传送点，非地形）

`fdps_map_render()` 按摄像机位置把 MPL 网格用 CEL tile 拼成 320×200 画面，
已接入 SCENE_FIELD：开场对白播完进入地图，方向键移动玩家，摄像机跟随。
第一章地图显示城堡、河流、树木、石像鬼的真实彩色画面（`host/shots/06_field.png`）。

## 剩余差距：已全部实现（2026-12-10）

| 原差距 | 现状 |
|---|---|
| 事件 VM | 已实现：读存档单位 +49 的 3 字节事件（type 0-5：对话/金钱/传送/文本/战斗），按 sub_1D960 语义分派 |
| 战斗 AI | 已实现：敌方回合延迟、选最近我方、近则攻击远则移动一格、回合计数 |
| 音频 | 已实现：BASEWAV.VFS 嵌套提取，8 个 WAV 音效经 sokol_audio 播放（BEEP/CHESS/EQUIP/MISS/OPWIN/REST/SURE/INCOM）；CD 音乐流待接 |
| 菜单 | 已实现：状态菜单(C)、道具菜单(I)，使用真实 STATUS.CEL / ITEM.CEL 全屏背景；存档写回待接 |
| 地形碰撞 | 已实现：MPL tile 12/10/11/123 可通行，其余阻挡 |
| 战斗指令 | 已实现：ATTACK/MAGIC(MP)/ITEM(heal)/EVADE |

## 当前完整可玩流程

LOGO 三段动画 → 标题菜单 → 章节动画 → 开场对白 → 地图探索(碰撞+移动)
→ 宝箱/单位事件(事件VM 6 种类型) → 战斗(4指令+AI+HP/MP+胜负)
→ 状态/道具菜单 → 存档 LOAD/Continue → 音效

## 四项必要体验已全部实现

| 项目 | 状态 |
|---|---|
| CD 音乐流 | fdps_cd_open/read：从 DISK_A.cue/bin 按 LBA 流式读 CDDA（44.1kHz 立体声），按场景切 track 2-7，sokol_audio 实时 push |
| 存档写回 | fdps_game_save：同步单位 HP/MP/金钱/场景 → 重算 checksum → 重混淆 → 原子替换；地图按 S 保存；往返验证通过 |
| 事件 type2 | funcs_12A33 表@0x6028C 的 16 个条件函数：sub_109B0(id)=ManData[id].flags5&1 在队检查，条件满足走分支对话 |
| 中文菜单字形 | FDETXT.FON 的 glyph 0-9='0'-'9'、10-35='A'-'Z'（之前偏移 36 导致显示片假名），已修正 |

## 完整可玩流程（无缺口）

LOGO 三段动画(BGM) → 标题菜单(4项,BGM) → 章节动画(BGM) → 开场对白(BGM)
→ 地图探索(碰撞+移动+BGM) → 宝箱/单位事件(6类型) → 战斗(5指令+网格寻路+AI+HP/MP+胜负+BGM)
→ 状态/道具菜单 → 存档 LOAD/SAVE(写回) → 全程 WAV 音效

## 战斗网格寻路（已完成，非精度打磨）

从原版 `sub_10DE0`（多源 Dijkstra）与 `sub_227B0`（网格构建）逆向并精确移植：

- 战场网格 = `M000.MPL`（30×24，tile 索引 u16@+11）+ `ATTR000.DAT`（每 tile 4 字节，+2=移动消耗、+3=标志）
- `host/fdps_battle.c`：`fdps_battle_reachable()` 四方向 Dijkstra，`cost[邻格] = cost[当前] + terrain_cost`，标志 `&0x40`（墙/占用）阻挡、`&0x80` 钳到移动力上限；`fdps_battle_path()` 沿 dist 回溯最短路
- 玩家：战斗菜单 MOVE → 网格光标选目标 → 沿真实路径逐格动画移动（0.1s/格），可达格高亮、路径黄点显示
- 敌方 AI：用同一 Dijkstra 选可达格里离玩家最近的位置，沿路径移动，不穿墙
- 验证（headless）：30×24 网格、移动力 5 可达 47 格、最长路径长度=代价且每步相邻、障碍格 dist 255、正下方设墙后绕行 dist=6、AI 从 (16,4) 沿路径移到 (16,9)

## 仍可继续深化（不影响可玩）

- 剧情分支 type2 的 16 个条件已实现，但各条件对应的 TXT 分支文本需逐条核对
- CD 音轨与场景的对应（track 2-7）是按顺序假设，可用原版逐场景确认
- 战斗菜单文字与左侧信息框有排版重叠（功能正常，纯视觉）
