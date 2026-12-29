# 引用计数扫描

## 本机试玩

```sh
.venv/bin/python -m tools.perf.play_compact --scan
```

使用原版 1.0.228、现有 stack-single 和 emsdk。`--scan` 单独选择查表引擎的派生版，包含 `--math`、常量写入和连续标量批处理。与 `--lookup`、`--virtual`、`--setters` 互斥。默认启动方式保持原样。启动时若标量辅助模块构建或校验失败，会提示并保留 JS 批处理，引用合并也不会启用。使用 [本机分块入口](http://127.0.0.1:8937/#balanced-engine-io3)或 [Mod 管理器](http://127.0.0.1:8937/?mods=1#balanced-engine-io3)。

## 执行路径和验证

循环位于 0x934400 区。常规执行对当前对象增加一次引用，返回 0x934463，随后可能对前一个对象减引用并对下一个对象增引用。[辅助模块](../tools/perf/reference_batch.py)仅在原增引用已成功、返回地址正确、批次还剩至少两次调用时尝试合并。[引擎](../tools/perf/reference_engine.py)核对执行位置、停止原因、两个导入桩、块预算、监视状态、对象范围、计数和可能别名。排序、释放、重复对象或保护条件不满足时，继续原有路径。每对只消耗本轮剩余的两次调度额度，保留调用栈写入、整数标志和计数变化。

- [小模块](../tools/perf/reference_scan.py)对照真实热区译块，1,329 项检查包含 48 次异常。
- [初版](../reports/tes4-1.0.228-cb6aa2fb/refscan-entries-a43f5b70b267.json)及[延后链接版](../reports/tes4-1.0.228-cb6aa2fb/refscan-entries-ec00c32b8cf3.json)各通过 806 组真实引擎与辅助模块差分，累计 4,333 对合并、13 次陷阱及 9 次入口保护拒绝。覆盖非对齐列表、栈别名、预算边界、调用上限、完成一对后再触发陷阱的进度。合成用例不能穷举游戏路径。
- [启动器检查](../tools/perf/check_compact_sidecar.py)从一次性回环端口读取实际 Wasm 和三个私有脚本。按 0x934459 执行三次调度，核对未手动开启开关时命中一对，退出时验证服务停止及临时会话清理。

## 分块成本

直接在驱动对象增加函数只增加 1,386 个 Wasm 字节，但会影响后续函数编号。新版本把该函数放在原对象及 libc 之后，通过原 CPU 接口操作同一实例。播放器仅接受匹配的引擎摘要和唯一末尾对象摘要，其他对象仍要满足原校验。下面是本机引擎分块、解压、编译和实例化实测，包含索引，未部署到 R2。升级假设对应旧版已完整缓存。

| 版本与旧块边界 | 冷启动字节 | 升级字节 | 复用块数 |
|---|---:|---:|---:|
| [初版，按查表版](../reports/tes4-1.0.228-cb6aa2fb/refscan-engine-a43f5b70b267.json) | 17,610,364 | 14,911,485 | 6/124 |
| [延后链接，按查表版](../reports/tes4-1.0.228-cb6aa2fb/refscan-engine-ec00c32b8cf3.json) | 17,610,808 | 632,897 | 119/125 |
| [延后链接，按默认 stack-single](../reports/tes4-1.0.228-cb6aa2fb/refscan-engine-from-stack-ec00c32b8cf3.json) | 17,606,413 | 1,373,374 | 115/126 |

试玩命令默认按 stack-single 边界构建索引。实测暖启动只请求 20,051 字节。上表不含辅助脚本或游戏资源，也不能据此推出远端吞吐。

## 1080p 室外转镜

Chrome 159，专用存档，查表版加数学批处理。每窗按 8 帧分组，略去开头 32 帧和末尾不足 8 帧部分。A 关闭，B 打开引用合并。所有 B 帧均命中，所有 A 帧都没有命中。A−B 对每组平均帧时间求差，再取中位数。P99 为各自模式下的帧时间，单位毫秒。

| 引擎 | 顺序 | B 更快组数 | 合并对数/帧 | A−B ms | P99 A/B |
|---|---|---:|---:|---:|---:|
| [初版](../reports/tes4-1.0.228-cb6aa2fb/refscan-1920x1080-a43f5b70b267-local.json) | ABBABAAB | 77/115 | 6,350 | +0.375 | 41.9 / 44.1 |
| 初版 | BAABABBA | 73/115 | 6,351 | +0.225 | 48.5 / 46.7 |
| [延后链接版](../reports/tes4-1.0.228-cb6aa2fb/refscan-1920x1080-ec00c32b8cf3-local.json) | ABBABAAB | 79/117 | 6,386 | +0.350 | 41.0 / 42.4 |
| 延后链接版 | BAABABBA | 74/116 | 6,387 | +0.325 | 41.0 / 44.8 |

最终版两窗平均帧时间分别从 30.962 降至 30.795 ms、31.085 降至 30.888 ms，扣掉显式等待与让出后组差中位数均节省 0.275 ms。两个窗口的 P99 和最慢 1% 帧率均有回退，因此保留显式开关，继续用其他路线复测。

[独立运行](../reports/tes4-1.0.228-cb6aa2fb/refscan-time-1920x1080-ec00c32b8cf3-local.json)全程启用延后链接版，没有模式切换和 CPU 采样。60.051 秒，1,961 个间隔，平均 32.66 FPS，最差 10 秒为 31.8 FPS。两窗 P95 为 34.6 / 32.6 ms，P99 为 46.1 / 40.6 ms，最慢 1% 为 15.61 / 18.71 FPS。超过 50 ms 的有 12 帧，最长 125.7 ms，其中约 91.9 ms 为显式让出。平均 30.62 ms，减去等待与让出仍有 30.25 ms。所有转镜轮次音乐欠载为零，未验证主观音质。单独启动的 FPS 受机器负载等因素影响，不能直接拿历史启动值相减作为净收益。

## 复测步骤

输出路径要用新目录，准备[查表构建](lookup-batch.md)所需的本地镜像和门外存档。传入 `--build` 将保留该构建。省略时启动器创建临时构建并在退出后清理。

```sh
set -eo pipefail
.venv/bin/python -m unittest tests.test_reference_scan tests.test_reference_batch tests.test_reference_soak tests.test_play_compact
.venv/bin/python -m tools.perf.reference_scan
.venv/bin/python -m tools.perf.reference_engine --output build/fps-refscan/candidate
.venv/bin/python -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
for build in build/fps-refscan/candidate build/fps-refscan-late/candidate; do
  .venv/bin/python -m tools.perf.reference_engine --check "$build"
  node tools/perf/engine_reuse.mjs build/fps-vlook/candidate "$build" --stream
done
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-refscan-late/candidate --stream
.venv/bin/python -m tools.perf.check_compact_sidecar --scan --build build/fps-refscan-late/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan/candidate --output build/ref-scan-switch.json --sha256 a43f5b70b267ac0f52dd137ac7f1b407ca1e87bec1a9cfa4c9ea9e2c160abcc2
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/ref-scan-final-switch.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/ref-scan-time.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --timing
```
