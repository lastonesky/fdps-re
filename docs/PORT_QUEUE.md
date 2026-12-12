# 按调用图排序的还原队列

> **⚠️ 阅读提示（2026-12-12 Save Point）**：下方带行号的表/清单是
> `tools/fdps_callgraph.py` 某次生成时的**历史快照**，其中个别行仍写着
> `sub_21620`/`sub_2BC40` 等"未还原"——这些**已经完成**，以本文件头部
> 的进度注记和 `docs/RECON_STATUS.md` 为准。可用
> `python3 tools/fdps_callgraph.py` 随时重算最新队列。

> 生成方式：`python3 tools/fdps_callgraph.py`（可从反编译语料随时重算）。
> 事实来源：`analysis/decomp/*.c` 的逐字调用关系 + `reconstruct/` 的当前定义/桩状态。
> 统计口径：1357 个函数中，约 39 个判为 CRT/编译器运行时（不算还原工作量），
> 游戏逻辑 1289 个；其中已还原约 151–180 个（脚本按"有函数体定义"识别为 151，
> 状态表按"逐字对照通过"计为 194，差异来自跨行签名与部分还原）。
> 进度（2026-12-12）：批次 2 第一批完成（对白链 4 个，断点 23→20）；
> 批次 3 layer-0 + 地图链完成（13 个函数，含扇入 90 的 `sub_3D3E6`、扇入 29 的
> `sub_39BE0` 战斗结算、扇入 41 的 `sub_2E840` 调色板动画与 `sub_2BC40` 地图重绘，
> `game_batch3.c`）；批次 3 第十一轮再完成 4 项（`funcs_2A82E` 章节分派表、
> `sub_305C0`/`sub_30790`/`sub_2A1C0` 音频层 no-op、`sub_2A920` game-over 淡出）；
> 批次 3 第十二轮再完成 12 个 `sub_21620` opcode 处理器（新 `game_chapter_opcodes.c`，
> 直接依赖 12→1）；第十四轮完成 `sub_10010` 事件VM闭包 + `sub_21620` 本体
> （214函数闭包192已实现，其余平台层；新 `game_chapter_vm.c`）；
> 批次 4 剩余 READY 完成（8 个函数，`game_batch4.c`）。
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
| ~~`sub_21620`~~ | 62 | 章节事件脚本解释器 | ✅ 已完成（第十四轮，`game_chapter_vm.c` + `game_chapter_opcodes.c`；第十五轮起 smoke 验证中） |
| ~~`sub_2BC40`~~ | 41 | 地图重绘 | ✅ 已完成（game_batch3.c） |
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

**批次 3 第十一轮推进（2026-12-12）**：新完成 4 项——
- `funcs_2A82E`（章节初始化分派表）：汇编 `call funcs_2A82E[eax]`，表在 0x60074 共30项
  （sub_20E60..sub_215E0），实现为按 dword_69CF4 分派，`game_scenes.c`，越界安全。
- `sub_305C0`（RIFF/WAVE fmt+data 解析，纯数据）+ `sub_30790`（AIL 播放，按项目约定
  平台 no-op，保留 byte_69D70/69D71 初始化守卫）+ `sub_2A1C0`（音效 id 查表分发）——
  新文件 `reconstruct/game_audio.c`，已加入 Makefile OBJS/CHECK_OBJS。
- `sub_2A920`（game-over 淡出动画，16 步 SAF 播放 + vsync）已还原，`game_batch3.c`。
- check.c 加 funcs_2A82E 越界 / sub_30790 未初始化守卫单测；verify 全绿。

**批次 3 第十二轮推进（2026-12-12，sub_21620 依赖闭包）**：新还原 12 个 opcode
处理器/辅助函数，放 `reconstruct/game_chapter_opcodes.c`：
- `sub_223E0`/`sub_22450`（淡入淡出）、`sub_220D0`（单位朝向）、`sub_221B0`（flag切换）、
  `sub_21E00`（相机平滑移动）、`sub_224C0`（相机相对移动）、`sub_225D0`（三选一对白）、
  `sub_22290`（SAF效果）、`sub_21F30`（6步旋转动画）、`sub_1E340`（随机数+数字）、
  `sub_300F0`（11参数 RGB555 加法混合 blit，同 case9 公式，a9/a10 是 guest 线性地址）、
  `sub_304D0`（AIL driver 检查，平台 no-op 返回0）、`sub_1DD00`（升级/伤害数字动画，
  172行，依赖 sub_1E340/300F0/304D0 已补齐）。
- **成果：sub_21620 的 12 个缺失依赖降至 1 个——只剩 `sub_10010`。**
- check.c 加 sub_304D0 no-op 断言；verify 全绿。

**批次 3 第十三轮推进（2026-12-12，sub_10010 闭包大批量还原）**：
闭包共 214 函数，已实现 **169/214**（22个平台/不做），剩余游戏逻辑 23 个。
本轮在 `reconstruct/game_vm_helpers.c` 新增约 50 个函数，包括：
- L0 叶子：sub_28590/13C20/17730/28EB0/19230/274B0/27570/125C0/28430/13E10/
  1EDE0/1C2B0/27040/1D5A0/118F0/168D0/285E0/10760/1F660/1F7A0/1FBD0/
  28F40/132B0/2FEB0/170B0（菜单输入循环）
- 单位移动：sub_2D0F0/2D210/2D320/2D430（共用 vm_step）、sub_2D060
- 战斗/AI：sub_1CAD0（状态条blit）、sub_12230/13040/13420/13920（AI评分）、
  282F0/1C4F0（伤害）、192F0/162F0（状态面板）
- 动画/UI：sub_22290/1F8E0/120D0/1A350/25990/25AF0/1EF10/1CD90/194C0/26FA0
- 所有指针按 de-guest 约定处理（FDPS_PTR 线性单位池 / resu() 双语义资源指针）；
  sub_300F0/2FEB0 两处 RGB555 混合的 a9/a10 是 guest 线性地址。
- 删 stubs.c 中 sub_25990 stub；verify 全绿。
- **剩余 23 个**：sub_1A4A0(451行)/26270(258)/196B0(256)/288C0(178)/11460(180)/
  1C4F0 等大函数，以及 sub_119E0/12C10/12E50/13C90/142D0/27150 深层链，
  最终是 sub_10010(177行) 本身。

**批次 3 第十四轮（2026-12-12）— sub_10010 闭包 & sub_21620 全部完成！**
- 闭包 214 函数：**192 个已实现**，剩余 22 个全是平台层 no-op（AIL/RLE __usercall）
  或批次1/2其他 stub（sub_30270 等不在关键路径）。
- 本轮完成剩余全部 23 个游戏逻辑：1C370/142D0/3C0BF/290D0/11460/119E0/19F60/
  126B0/127C0/45CC0/288C0/196B0/26270/18D50/27150/1A4A0(451行)/13C90/12E50/
  12C10/**10010**(AI状态机) + **sub_21620**（章节事件脚本解释器，274行 opcode 0x00-0x63）。
- `sub_21620` 放新文件 `reconstruct/game_chapter_vm.c`（保留1参数ABI：filename 作参数，
  scene id 取 dword_69CF4；ICONANI.VFS 字符串在 0x600EC）。
- Makefile：game_chapter_vm.o/game_vm_helpers.o/game_event.o 加入 OBJS/CHECK_OBJS，
  移除 stubs.c 中 sub_142D0/3C458/25990/21620 stub。
- **verify 全绿，title golden 0/64000**。批次3的 sub_21620 卡点已解除——
  批次4的战斗场景回放现在具备函数层条件（待录制 battle_turn0/battle_move golden）。

**批次 3 剩余缺口（按价值排序）**：
1. `sub_21620`（62扇入，章节事件脚本解释器，274行）——直接依赖现在只差 `sub_10010`。
   而 sub_10010 是完整事件VM子系统：闭包 60 个函数（31个叶子就绪、29个待铺），
   核心是 sub_12C10/12E50/1A4A0(451行)/26270(258行)/288C0(178行) 事件执行链。
   这是最大缺口，也是章节级单位位置/场景切换状态设置的核心，与 golden 角色状态相关。
2. `sub_2B870`（field 主循环，13依赖缺7，含 sub_14AA0 事件VM）——游戏主循环。
3. `sub_30F80`/`sub_30270`（title 分支/启动，缺6-10个 AIL/平台依赖）。
4. `sub_25990`（事件VM道具分支，缺 sub_2A1C0 现已就绪 + 3个）、`sub_24460`/`sub_23DF0`（读档）。
5. `sub_5032F`（缺 sub_50359，154行 __usercall 算术，低价值）、`sub_3C458`/`sub_3D622`（各缺1叶子）。
6. AIL 音频驱动簇（sub_3EC6B/3EDDE/... 与 sub_30790 的 9 个依赖）：平台层，按约定 no-op 不做。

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
