# 室外转镜的最慢 1% 与音乐调度复测

[本机回放](../reports/tes4-1.0.228-cb6aa2fb/outdoor-seven-audio-deadline-io3-120s-1920x1080-16ad377fe41f-local.json)使用 1.0.228、Chrome 159、1920×1080、[七项精简版](combined.md) 16ad377fe41f，开启短视距、降低光照、后台寻路、锁缓存、异步音乐和计时唤醒。使用[音乐调度修复](audio-starvation.md)，未启用[对象合并试验](object-chain.md)。游戏资源走本机 HTTP 散页，三页读取窗口，balanced-audio 限速。引擎单独加载，[压缩页队列优化](audio-siblings.md)在此配置不生效。

## 结果

进场准备约 204 秒，随后四个约 30 秒窗口的帧率依次为 56.21、49.78、46.38、46.94。共 5,981 帧。每次启动的环境与角色状态会变化，不能将与另一次启动的差值归因于音乐修改。

| 指标 | 验收值 | 实测 |
|---|---:|---:|
| 平均 FPS | ≥59.4 | 49.83 |
| 最差连续十秒 FPS | ≥59 | 44.1 |
| P99 帧耗 ms | ≤18 | 39.7 |
| 最慢 1% FPS | ≥55 | 10.37 |

- 启动转镜前请求 215,827,009 B。转镜另请求 14,734,775 B，含音效 11,862,016 B 和音乐 2,872,759 B。请求峰值 256 KiB / 100 ms 与 2 MiB / 秒，到达峰值 320 KiB / 100 ms 与 2.0625 MiB / 秒。请求限速不保证同时到达的响应总量。
- 音乐最低缓冲 2,654 ms，欠载 0 次。这里检查浏览器调度。连续样本对照见[离线渲染](audio-starvation.md)。未试听。
- 平均帧耗 20.068 ms，显式等待与主动让出分别为 0.553 和 0.178 ms。扣除后剩余 19.337 ms，距离每帧 16.667 ms 尚差 2.670 ms。未收页、原始帧耗至多 50 ms 的帧扣除暂停后仍贡献 15.39 秒超额，占 21.12 秒的 72.9%。应优先减少[常规帧分派和译块开销](outdoor-cpu.md)。

## 扣除暂停后重新选择最慢帧

[分析器](../tools/perf/frame_budget.py)合并四段完整帧序列，取总帧数的 1% 向上取整。先按原始帧耗排序，再从每帧分别扣去显式等待和主动让出，按剩余时间重新排序。同耗时按帧号较小者优先。只看原先的慢帧会漏掉一批没有显著停顿的高耗时帧。剩余墙钟时间还包含浏览器调度和检查点，不能视为纯 CPU。

| 记录 | 取样帧数 | 原始组收页帧 | 重排组收页帧 | 两组重合 | 重排组总耗时 ms | 超出 55 FPS 所需预算 ms |
|---|---:|---:|---:|---:|---:|---:|
| [之前的七项精简版](../reports/tes4-1.0.228-cb6aa2fb/outdoor-combined-transform-timer-io3-120s-1920x1080-16ad377fe41f-local.json) | 61 | 31 | 5 | 32 | 2,824.521 | 1,715.430 |
| 本轮 | 60 | 29 | 4 | 29 | 2,789.122 | 1,698.213 |

本轮原始最慢 60 帧用时 5,784.925 ms，其中等待 3,095.8 ms，主动让出 250.8 ms。假定帧集合与工作量不变，即使能完全消除暂停，重排后这 60 帧仍须从 2,789.122 ms 缩到 1,090.909 ms 以内。其他帧也可能成为新的最慢帧。

第 600 帧耗时 251.7 ms，等待 217.8 ms，收到 576 KiB 音效。第 5,182 帧未收页，显式等待为零，115,920 次锁操作，扣除让出后仍耗时 151.8 ms。后者位于[角色批处理](path-handoff.md)此前出现尖峰的时间段，需要追踪角色状态查询分支才能进一步归因。

## 复测

按[组合构建](combined.md)准备精简版和独立存档，使用空闲的本机浏览器环境。命令输出包含原始验收和重排统计。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.outdoor_io --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine combined-transform --music-timer --build build/fps-locks/seven --output build/seven-deadline.json
.venv/bin/python -B -m unittest tests.test_frame_budget tests.test_outdoor_io
```
