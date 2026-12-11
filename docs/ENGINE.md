# 炎龙骑士团外传（FDPS）引擎架构与逆向进度

> 本文档只是导航索引。逻辑证据以 `analysis/decomp/<EA>.c`（原版全量反编译）
> 为准；已还原代码在 `reconstruct/`。规则见 `docs/METHODOLOGY.md`。

## 1. 可执行文件与内存布局

- 主程序：`<GAME_DIR>/FDPS.EXE`（`<GAME_DIR>` 为游戏安装目录），DOS/4GW LE 可执行文件。
- LE 头在文件 `0x2A50`；入口 `0x43008`（`start`）。
- 用户态 `main` 在 `0x291F0`；C 运行时入口 `__CMain` 在 `0x4DCBC`。
- 对象（线性地址）：
  - `0x10000` 代码，0x479D0 字节
  - `0x60000` 数据，0xC3C0 字节
  - `0x70000` 尾部，0x54 字节
- 显存 `A000:0000`，线性 `0xA0000`，320×200 Mode 13h；前台缓冲区拷贝常写 `655360`。

## 2. 主流程（main @ 0x291F0）

```
start (0x43008) -> __CMain (0x4DCBC) -> main (0x291F0)
main:
  检查 Disk.No / CD 驱动 -> 资源初始化 sub_29630
  v5 = sub_2A280()                 标题/新游戏/存档选择
  while (!g_game_state):           主循环
      sub_2B870(v5)                当前状态每帧更新
      v5 = g_game_state
      if g_game_state <= 1: sub_2A920(); v5 = sub_2A280()
      elif g_game_state == 2: sub_30F80(funcs_29371[g_scene_id]())
      g_game_state = 0
  清理 sub_29410 -> sub_30330 -> CD 退出
```

状态变量 `g_game_state @ 0x69DA0`：0 = 正常运行，1 = 回标题，2 = 进入场景/战斗。

## 3. 标题流程（sub_2A280）

1. 读 `FDE.SAV` 到 22987 字节缓冲，`sub_56627` 解混淆，`sub_56608` 算校验和，与尾部 `+22983` 比较，判断是否有存档。
2. 播放 `LOGO.SAF`、`DYNASTY.PAL` 淡入。
3. 主菜单 `FIESTSEL.CEL` + `NDSTBOARD.CEL`，4 个选项：
   - 0 新游戏：`funcs_2A82E()` 初始化队伍后进入场景 0
   - 1 读取存档：`sub_24460()`，成功后 `sub_30F80()`
   - 2 系统/配置：`sub_23DF0()`
   - 3 退出：置 `g_game_state = 1`
4. 上下键为 72/80，确认键为 28/57。

## 4. 资源与显示

- `sub_29630`：初始化资源系统，加载 `MISC.VFS` 里的 FDE.PAL、FIGHT.PAL、Ticusor.CEL、COMMAND.CEL、SHADOW.CEL、ICONSTS.CEL、MESSAGE.CEL、NUMBER.CEL 等。
- `sub_39940`：按文件名在 VFS 中打开/装载资源（返回数据指针）。
- `sub_2A110`：通用资源加载入口，按名字从 VFS 取数据。
- `sub_2D930`：2-bit RLE 精灵绘制，所有 CEL/SAF 帧共用。
- `sub_22F10`：设置 DAC 调色板，支持 RGB 整体偏移做淡入淡出。
- `sub_177C0(a1, a2, frame)`：从 `FACE.CEL` 读第 `frame` 帧，125×100，画到显存。
- `sub_20A40(x, y, frame)`：显示场景中角色，最后调用 `sub_177C0` 画头像。

## 5. 对白与姓名固定对应

- `FDETXT00.TXT` 是固定姓名/文本表。说话人 `sp` 的姓名 = `entry[sp+1]`。
  - 证据：sp2/entry3 费塔加自称、sp121/entry122 艾蒜罗拉自称、sp63/entry64 魔导王吉欧、sp67/entry68 凯因巴。
- `sub_1FF30` 解析对白控制码；名字通过 `g_name_txt_entry_a/b` 指向的 TXT entry 显示。
- 68 个说话人中 55 个有固定姓名，13 个在 TXT 中本身为空。
- `FACE.CEL` 共 160 帧；主角 sp0..14 的头像帧号等于说话人 id（用户确认 + 数据表交叉验证）。

## 6. 已知函数地址

见 `analysis/generated/fdps_funcs.h`（1353 个函数）和 `analysis/generated/fdps_map.h`（全局地址）。

关键入口：
```
0x291F0 main                     0x29630 resource_init
0x2A280 title_screen             0x2B870 main_tick
0x30F80 scene_dispatch           0x39940 vfs_open
0x1FF30 draw_dialogue            0x22F10 set_palette
0x56627 sav_deobfuscate          0x56608 sav_checksum
```
