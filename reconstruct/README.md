# FDPS 权威还原代码树

本目录是按 `docs/METHODOLOGY.md` 建立的**忠实还原**代码树，取代 `host/fdps_game.c`
那类“照着逆向结果自行实现”的做法。规则见该方法论文档；当前进度见 `docs/RECON_STATUS.md`。

- 所有原版线性地址通过 `FDPS_AT` / `FDPS_PTR` 访问原段镜像，函数名保留 `sub_XXXXXX`。
- 每个文件头标注对应 `analysis/decomp/<EA>.c`，可直接逐行对照。
- 未还原的调用统一走 `fdps_stub()`，运行时明确报错，绝不返回猜测的默认值。
- 平台差异（视频模式中断、段镜像加载）只在 `platform.c`，调用处标 `PLATFORM-PATCH`。
- `game_container.c` / `container_check.c`：CEL/SAF/FON 容器解码与 canonical 摘要，
  由 `tools/fdps_container_verify.py` 与 Python 工具逐字节对照（690 个文件）。

构建（仅做编译/链接校验，不产生可玩游戏）：

```sh
make -C reconstruct
make -C reconstruct check
```
