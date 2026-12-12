# 按调用图排序的还原队列

> 生成方式：`python3 tools/fdps_callgraph.py`（可从反编译语料随时重算）。
> 事实来源：`analysis/decomp/*.c` 的逐字调用关系 + `reconstruct/` 的当前定义/桩状态。
> 统计口径：1357 个函数中，约 39 个判为 CRT/编译器运行时（不算还原工作量），
> 游戏逻辑 1289 个；其中已还原约 151–180 个（脚本按"有函数体定义"识别为 151，
> 状态表按"逐字对照通过"计为 194，差异来自跨行签名与部分还原）。
> 进度（2026-12-12）：批次 2 第一批完成（对白链 4 个，断点 23→20）；
> 批次 3 layer-0 + 地图链完成（13 个函数，含扇入 90 的 `sub_3D3E6`、扇入 29 的
> `sub_39BE0` 战斗结算、扇入 41 的 `sub_2E840` 调色板动画与 `sub_2BC40` 地图重绘，
> `game_batch3.c`）；批次 4 剩余 READY 完成（8 个函数，`game_batch4.c`）。
> vsync shim 已加防死锁保护（见 RECON_STATUS.md），不再依赖调用方开启交替模式。
> **vsync shim 已完成**（`reconstruct/platform.c` 双模式），
> `sub_207F0`/`sub_322E0` 已还原，其他含成对 vsync 的函数不再受平台阻塞。
> 进度（2026-12-11）：**批次 1 全部完成**——所有依赖就绪的游戏逻辑叶子均已还原并接入 `check.c`，
> 共 19 个函数（`sub_44CB2` + `game_batch1.c` 的 18 个）。
> CRT 排除（不占还原工作量）：`0x50000-0x50FFF` 整段 26 个 Watcom 软浮点函数
> （`__usercall`/`__fastcall` 扩展浮点转换/比较）+ `JUMPOUT` 桩 `sub_3C8DE`、
> 软浮点驱动 `sub_5172C`、Watcom `filelength()` `sub_3CEED` 等，共 68 个。
> **批次 1 剩余项已清空**：表中未勾选的只有 CRT 排除项；
> 两个原"vsync 推迟"项（`sub_207F0`/`sub_322E0`）已随 shim 完成而还原。
> 环境：`numpy`+`pillow` 已装入项目 `.venv`，`fdps_verify.sh` 一键全绿（见 README）。
> 修复：8 处历史遗留的"线性地址直接 cast 为指针"bug（`game_units.c`/`game_dialogue.c`），
> 详见 `RECON_STATUS.md`。
> 未还原调用统一由 `fdps_stub()` 中止。扇入 = 调用它的不同函数数。

## 排序原则

1. **自底向上**：优先"所有被调函数已就绪"的叶子——还原后立刻可做 golden 验证，
   不会因下层桩而中止。
2. **高扇入优先**：一个函数被越多未还原函数调用，还原它解锁的下游越多。
3. **场景驱动**：最终以 golden 场景（标题→开场→地图→战斗→存档）验收，
   优先打通"当前链路断点"——即已被还原代码直接调用、但仍会 abort 的函数。

---

## 批次 1 — 现在就能还原（依赖全就绪）· 高收益叶子

这些函数的所有被调函数要么是已还原、要么是 CRT，可以立即逐字移植并跑 `check`。
按扇入降序，前 6 个是最划算的切入点：

| 函数 | 地址 | 扇入 | 大小/说明 | 建议 |
|---|---|---|---|---|
| ~~`sub_44CB2`~~ | 0x44CB2 | 90 | 3 行，仅 `return dword_605F2` | ✅ 已完成，`game_misc.c` + `check.c` |
| ~~`sub_23950`~~ | 0x23950 | 30 | 遍历 `dword_60150` 单位，调用已还原的 `sub_2CFA0` | ✅ 已完成，`game_batch1.c` |
| ~~`sub_3A050`~~ | 0x3A050 | 21 | 战斗结束状态判定（写 `g_game_state=2`） | ✅ 已完成，`game_batch1.c` |
| `sub_506EE` | 0x506EE | 19 | 实为 int→10 字节扩展浮点转换（`_BitScanReverse`） | ⛔ CRT，已排除 |
| ~~`sub_25210`~~ | 0x25210 | 15 | 单位 8 方向可达位统计 | ✅ 已完成，`game_batch1.c` |
| ~~`sub_207F0`~~ | 0x207F0 | 14 | 对白头像绘制，含成对 vsync | ✅ 已完成，vsync shim 交替模式解锁，`game_batch1.c` |
| `sub_50296`/`sub_500C2` | 0x50xxx | 14/14 | 扩展浮点比较 / JUMPOUT 桩 | ⛔ CRT，已排除 |
| ~~`sub_17520`~~ | — | 13 | 数字→字形绘制，调 `sub_5664B` | ✅ 已完成，`game_batch1.c`（链接验证） |
| ~~`sub_15B80`~~ | — | 13 | 单精灵绘制，仅调 `sub_5664B` | ✅ 已完成，`game_batch1.c` |
| ~~`sub_322E0`~~ | — | 12 | 9 步滑入 + 成对 vsync + 显存写入 | ✅ 已完成，vsync shim 交替模式解锁，`game_batch1.c` |
| ~~`sub_15BD0`~~ | — | 9 | DAC 调色板动画（`outp` 走 shim） | ✅ 已完成，`game_batch1.c` + 断言 |
| ~~`sub_11E50`~~ | — | 8 | 范围筛选（AoE） | ✅ 已完成，`game_batch1.c` + 断言 |
| ~~`sub_2DDC0`~~ | — | 6 | 地形结果查询（寻路副作用，链接验证） | ✅ 已完成，`game_batch1.c` |
| ~~`sub_545F7`/`sub_12550`/`sub_11DA0`/`sub_137E0`/`sub_13670`/`sub_1F4E0`~~ | — | 3–9 | 单位类别/可通行格/相邻/相机步进/状态渲染 | ✅ 已完成，`game_batch1.c` + 断言 |
| ~~`sub_25110`/`sub_27810`~~ | — | 9/8 | 已就绪的中层 | ✅ 已完成，`game_batch1.c` |

完整 READY 列表：`python3 tools/fdps_callgraph.py --ready --top 40`。

---

## 批次 2 — 打通当前链路断点（被已还原代码直接调用，仍 abort）

这是"已还原代码跑不通"的直接原因。按 `callers_from_recon` 排序：

| 函数 | 扇入(总) | 被谁调用（已还原侧） | 阻塞原因 / 前置 |
|---|---|---|---|
| `sub_21620` | 62 | `sub_20E60`,`sub_21210` | 场景图文绘制，26 个被调函数中仅 3 个未还原（`sub_23950`,`sub_30790`,`sub_2E6A0`）——先做这 3 个即可解锁 |
| `sub_207F0` | 14 | `sub_1D960`(事件VM),`sub_1FF30`(对白) | 已就绪，见批次 1 |
| ~~`sub_203A0`~~ | 2 | `sub_1D960`,`sub_1FF30` | ✅ 已完成，`game_batch2.c`（对白头像循环，链接验证） |
| `sub_2BC40` | 41 | `sub_2D550`(地图滚动) | VGA vsync 重绘；vsync shim 已完成、不再阻塞，现缺 `sub_2E840`(复杂)与 `sub_2DA80`(中等)两个依赖 |
| `sub_17980` | 14 | `sub_1D960` | 缺 `sub_2E840`（已就绪），其余 7 个被调函数已还原 |
| ~~`sub_20580`~~ | 14 | `sub_1D960` | ✅ 已完成，`game_batch2.c`（依赖 `sub_177C0` 一并还原） |
| `sub_25990` | 5 | `sub_1D960` | 事件 VM 道具/金钱分支 |
| `sub_142D0` | 1 | `sub_14140`(特效链) | 音效触发，平台 shim |
| ~~`sub_20A40`~~ | 1 | `sub_1FF30` | ✅ 已完成，`game_batch2.c`（镜头移动+头像，链接验证） |
| `funcs_2A82E`,`sub_23DF0`,`sub_24460`,`sub_30CB0`,`sub_30F80` | 1–2 | `sub_2A280`(标题) | 标题画面剩余特效桩，打通后标题场景可完整对照 |

链路断点清单：`python3 tools/fdps_callgraph.py`（A 段）。

**批次 2 剩余断点的边界（2026-12-12）**：清掉对白链 3 个后，剩余 20 个断点分两类，
暂不做的原因：

- **高扇入骨干，依赖未就绪**：`sub_21620`(62，缺 13 个依赖)、`sub_2BC40`(41，缺
  `sub_2E840`/`sub_2DA80`)、`sub_17980`(14，缺 `sub_2E840`)、`sub_25990`(5，缺 7 个)、
  `sub_3D622`/`sub_142D0`(缺 5–7 个 0x3E/0x3F 段依赖)。这些要自底向上铺垫，属批次 3。
- **深依赖/平台相关**：标题特效桩 `funcs_2A82E`/`sub_23DF0`/`sub_24460`/`sub_30CB0`/
  `sub_30F80`（存档 UI、外部 fd.exe 播放、130 行场景切换，需真实资源/外部程序）；
  `sub_56560`（DOS int 21h 中断向量，平台 shim 范畴）；`sub_56xxx` 6 个（音效回调，依赖 CD 链）。
- ~~`sub_22BB0`（地图单位初始化）~~ ✅ 已完成（`game_batch3.c`），符号常量已解析、
  malloc 适配为线性 slot 0x78000；链接验证。它仍被 `sub_1D690` 依赖，但 `sub_1D690`
  另缺 STUB `sub_2BC40`，地图链还差后者。

下一步建议转批次 3 的 `sub_21620` 依赖铺垫（先 `sub_30790`/`sub_2E6A0` 等），或按 golden
场景需要啃 `sub_2BC40` 的 `sub_2E840`（237 行）。

---

## 批次 3 — 高扇入骨架（解锁大片未还原区域）

| 函数 | 扇入 | 性质 | 前置 |
|---|---|---|---|
| ~~`sub_3D3E6`~~ | 90 | 实为递归深度计数 + 调试日志（非胜负判断） | ✅ 已完成，连依赖 `sub_444FC`/`sub_44509`/`sub_3D7B4`/`sub_3D7B9` 一并还原，`game_batch3.c` |
| `sub_21620` | 62 | 见批次 2 | — |
| `sub_2BC40` | 41 | 见批次 2 | — |
| ~~`sub_39BE0`~~ | 29 | 战斗结算/掉落面板 | ✅ 已完成，符号常量全部解析（见 RECON_STATUS.md），gdb 实测价格扣减正确 |
| `sub_39B80`/`sub_3DA33`/`sub_2A1C0` | 24–29 | 战斗/状态逻辑簇 | `sub_39B80` 缺 `sub_1D690`(其缺 `sub_2BC40`)；`sub_3DA33`/`sub_44B9B` 是 AIL 音频驱动(DPMI int31h + JUMPOUT)，属平台层暂不做；`sub_2A1C0` 缺 `sub_30790` |
| `sub_3D7B4`/`sub_3D7B9`/`sub_5032F` | 15 | 数据/查表辅助 | — |
| `sub_2A1C0` | 24 | 音效触发分发 | `sub_30790`(9 个未还原被调),`sub_39A60`(叶子) |

**批次 3 layer-0 已完成（2026-12-12）**：`sub_444FC`/`sub_44509`（++/-- 递归计数）、
`sub_3D7B4`/`sub_3D7B9`（thunk）、`sub_3D3E6`（扇入90，实为调试日志非胜负判断）、
`sub_39A60`（大写名表查找，叶子）、`sub_2DA80`（字段状态面板）——共 7 个，均在
`reconstruct/game_batch3.c`。`sub_39A60` 的指针参数用 `intptr_t` 避免 64 位截断
（反编译的 `int a1` 直接 memmove 会段错误）。

**批次 3 地图链已完成（2026-12-12）**：`sub_2E840`（237 行调色板动画，9 组静态颜色表，
gdb 实测 DAC 字节精确）、`sub_2BC40`（扇入41 地图重绘）、`sub_1D690`（死亡动画）、
`sub_39B80`（清HP+触发）均已还原，`game_batch3.c`。`sub_39BE0` 符号常量也已全部解析。

**场景回放 harness 进展（2026-12-12，用户选"完整 main 循环"路线）**：
- ✅ `reconstruct/scene_harness.c` 已建，含 DOS 定时器模拟（IRQ0→`dword_69D64`
  帧计数 ticker 线程，解锁所有 `while(v==frame)` 等待）+ 键盘注入接口。
- ✅ title 场景端到端回放：**0/64000 像素差异**，已接入 `harness-golden` 与一键 verify。
- ✅ `field_spawn` 初始化链已跑通（2026-12-12 第二轮）：系统性修复了 64 位指针截断
  （fdps_malloc32 低4GiB 分配 / free 宏路由 / 大小写不敏感 fopen / 线性 scratch /
  6 个绘制函数签名改 intptr_t），见 RECON_STATUS.md「64 位 host 指针约定统一」节。
  帧缓冲成功导出。**第四轮定位**：调色板正确，差异根因是渲染了错误地图；
  枚举 scene 0..35 + camera 后确认 golden field_spawn = **scene 32 / camera(48,120)**，
  得到 **95.8% 像素匹配（2690/64000）**。剩余是一个缺失的 NPC 精灵
  （单位表/事件脚本状态 sub_14AA0 链）。`make -C reconstruct field-golden` 可复现。
- ✅ intro_line0/field_move 的**地图状态已定位**（2026-12-12 第五轮）：
  intro_line0 = scene 32 / camera(24,72)，**95.6% 像素匹配**（差两个角色精灵）；
  field_move = scene 32 / camera(48,120)，地图区 87.5% 但**底部对白框缺失**（61.7% 整体）。
  修复了字体渲染真实 bug：sub_1FD50 把线性显存地址当真指针写（已改走 fdps_lin_p 缝，
  check.c 回归通过）。枚举 TXT00 的 37 个非过场对白 token 均无法画出 golden 的对白框——
  该框由 -17 speaker 控制码 + sub_20A40 头像 blit 触发，而 TXT00 无 -17；
  **剩余障碍是事件 VM（sub_14AA0/sub_1D960）说话者状态链**，属 5 个 TODO 的核心，
  非参数可解。第六轮沿 sub_14AA0 深挖确认：场景32预设单位数=0，golden 的 NPC/角色
  由事件链动态注入；合成单位注入无法复现，必须正面还原事件执行
  （sub_16120/161F0/15850 + funcs_12A33 回调表）。期间修复 game_map_units.c
  资源指针 bug、sub_2CB30 签名截断，RLE case9/11 从 STUB 改为 WIP 还原。
  第七轮修正关键 bug：sub_22720 误调 sub_227B0 而非 sub_22BB0（单位表一直为空的根因），
  修正后场景32正确加载 9 个 NPC；另修 10+ 处资源指针/FILE* 截断 de-guest bug，
  0..8 场景全部稳定跑通。field_spawn 差异 2690→3497 是正确路径代价（NPC 已画出但
  sprite/颜色待校准）。"场景32预设单位数=0"的旧结论作废（map.dat header 0 只是预设，
  cod 文件另有单位）。详见 RECON_STATUS.md。

> 注：`sub_4E9AC`（扇入 46）、`sub_506EE` 等 0x4E000/0x50xxx 段多为编译器运行时
> （`MK_FP` 远指针、浮点/定点辅助），脚本已把其中 39 个判为 CRT；`sub_506EE` 等
> 仍需逐个人工确认是否属"直接复用 libc"范畴。

---

## 批次 4 — 场景收尾（golden 全绿所需）

| 场景 | 待补函数 | 说明 |
|---|---|---|
| 对白 | `sub_203A0`,`sub_207F0`,`sub_20580`,`sub_20A40` | 批次 1–2 覆盖后即可录制 `intro_line0` 对照 |
| 地图 | `sub_2BC40` + vsync shim | 打通 `sub_2D550` 后 `field_spawn`/`field_move` 可对照 |
| 战斗 | `sub_3D3E6`,`sub_3DA33`,`sub_39BE0`,`sub_21620` 一族 | 战斗触发路径仍需先录 golden |
| 存档 | `sub_56627` 已还原，`sub_56560` 待补 | `save_roundtrip` 待录制 |
| 事件 VM | `sub_1D960` 的 4 个被调桩（上表） | 还原后 `PARTIAL`→`RECONSTRUCTED` |

---

## 操作建议

1. 每个函数：先看 `analysis/decomp/<EA>.c`，按证据绑定规则写入 `reconstruct/`，
   文件头标注源路径，跑 `make -C reconstruct check`。
2. 每完成一批，跑 `sh tools/fdps_verify.sh`（含 title golden）确认无回归。
3. 每完成一个函数，更新 `docs/RECON_STATUS.md`；新增 golden 场景用
   `python3 tools/fdps_golden.py record --scene <name>`。
4. 重排队列：`python3 tools/fdps_callgraph.py --ready --top 40`。
