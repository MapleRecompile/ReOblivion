# 室外 Worker 让出明细

在[逐帧线程计时命令](worker-soak.md)中加 `--yield-detail`，给 `--output` 指定新的文件名。沿用相同的构建、分辨率和验收参数。临时服务只在自己的模块副本中添加标记，每个采样窗口的首尾 Present 之间启用明细。默认关闭，原有报告和 [worker_budget](../tools/perf/worker_budget.py) 仍可使用。

每个 `windows[]` 多一个 `yieldDetail`。两张表都按间隔的**终点帧号**与 `rows` 对齐。

| 表 | 列 | 含义 |
| --- | --- | --- |
| `pages` | `frame, sound, voice, music, other` | 游戏 Worker 在该间隔收到的四类字节。没有到达的帧省略。分类复用 `framePages` 的 Sounds BSA、Voices BSA、MP3 及其余路径。 |
| `spans` | `frame, kind, offset, wall, cpu, inside` | 从前一 Present 跟踪标记算起的偏移、该段墙钟、该段同线程 CPU，单位均为微秒。最后一列标出外层让出类型，无外层为 `null`。 |

- `yield` 围住 `scheduler.yield()`。当 `serviceMusic()` 返回正在读取时，`background` 围住低优先级 `scheduler.postTask`。两者都从调用前到恢复后，可在同一帧出现多次。
- `refill` 从当前音乐轨道的 `readAt` 完成回调校验轨道后开始，到 `send('data', ...)` 返回结束。覆盖 MP3 帧头扫描、字节拼接与消息发送。读取前的调度、网络、Promise 的其他阶段、接收端解码与播放均在此范围之外。
- 同线程 `ts` 和 `tts` 必须单调，标记必须配对并落在相邻 Present 之间。未完整记录时拒绝输出。标记本身会增加开销，原有 `park` 取自 `performance.now()`，与明细墙钟之和可能略有差异。

检查原始墙钟或线程 CPU 超过 50 ms 的帧时，先看 `inside == null` 的让出段，再看其中的 `refill`。嵌套的 CPU 已计入外层。若 `background` 很长而 `refill` 很短，未解释的时间仍可能属于同线程其他回调、浏览器内部工作、垃圾回收或线程未执行时段。页到达与音乐回调在同一帧也无法单独证明因果关系。

```sh
.venv/bin/python -m unittest tests.test_worker_soak
```

## 70 处调用与试玩批处理的组合版

使用栈合并版 `d8300c31d256` 的[构建依赖](development.md#本机交互试玩)，再生成[仅内联两个重叠区](zone-calls.md#只内联两个重叠区)的独立版。复建的 Wasm 摘要为 `9064ff8f6455`，71,944 个单块和 2,284 个多块差分均通过。以下命令在本地原镜像和既有出门检查点上执行，生成器和计时工具均要求新路径。

```sh
.venv/bin/python -m unittest tests.test_zone_calls && .venv/bin/python -m tools.perf.zone_calls --compact --inline-shared --output build/fps-calls/compact-shared
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.music_task --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-calls/compact-shared --resolution 1920x1080 --output build/music-background.json --batch --baseline
.venv/bin/python -m tools.perf.music_task --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-calls/compact-shared --resolution 1920x1080 --output build/music-visible.json --batch
.venv/bin/python -m tools.perf.worker_budget build/music-background.json
```

两轮只切换音乐读取期间的调度策略。出门、自动存档、完全重启、继续和移动通过后，每个室外转镜间隔都使用同一个独立入口，分辨率 1920×1080，画质不变。`--batch` 直接调用[试玩循环](../web/play-poll.mjs)。`--baseline` 指原有音乐优先级。帧率按完整 60 秒、含所有长帧计算。带线程标记的两个 15 秒子窗口用于查找让出和音乐回调。该计时会产生额外开销。

### 原策略

[本地报告](../reports/tes4-1.0.228-cb6aa2fb/music-background-batch-1920x1080-9064ff8f6455-local.json)在 60.058 秒内累计 1,672 个间隔，27.84 FPS，平均 35.92 ms。22 帧超过 50 ms，最长 95.0 ms，全部间隔超过 16.67 ms。49,755,087 次外层调用执行 113,181,388 个轮询步骤。首次和重启后的音乐欠载均为零。加载时有并行回归测试，转镜计时前已结束。

两窗共 835 个间隔。游戏 Worker 平均线程 CPU 35.534 ms，P95 为 38.894 ms。即使完全隐藏其他耗时，平均还需减少 18.868 ms。两窗各到达五个音乐页。14 次后台让出中有 4 次超过 10 ms，最长 39.956 ms，其间线程 CPU 37.731 ms。10 次补充音乐的回调最长仅 0.283 ms，合计 1.034 ms，无法独立解释长帧。

### 音乐优先级对照

[试验策略](../tools/perf/music_task.mjs)在所有待补充轨道都至少还有 3 秒余量时，前两次任务边界尝试 user-visible 优先级。超过 64 ms、余量不足或连续两次仍没读完，就使用原来的 background 优先级。无待读时仍用 scheduler.yield。两轮都运行同一组合版和相同计时标记。时长类列的单位为 ms。

| [原策略](../reports/tes4-1.0.228-cb6aa2fb/music-background-batch-1920x1080-9064ff8f6455-local.json)与[试验](../reports/tes4-1.0.228-cb6aa2fb/music-visible-batch-1920x1080-9064ff8f6455-local.json) | 原策略 | 试验 |
|---|---:|---:|
| 60 秒间隔数 | 1,672 | 1,617 |
| FPS | 27.84 | 26.92 |
| 超过 50 / 100 ms | 22 / 0 | 27 / 2 |
| 最长帧 | 95.0 | 119.1 |
| 子窗口线程 CPU 均值 | 35.534 | 36.668 |
| 子窗口线程 CPU P95 | 38.894 | 41.637 |
| user-visible / background 次数 | 0 / 14 | 19 / 9 |
| 两种让出合计墙钟 | 133.976 | 103.724 |
| 最长单次让出 | 39.956 | 13.500 |
| 两种让出超过 10 ms 的次数 | 4 | 3 |
| 重启后最长音乐读取 | 31 | 139 |
| 重启后最小音乐余量 | 2,695 | 2,677 |

四次启动均无音乐欠载。两种策略在各自的两段采样中都到达 10 个音乐页，合计 655,360 字节。普通优先级缩短了最长单次让出，同时增加了音乐待补充状态跨越的任务边界数。实测最长读取变长，整段帧率没有改善。每个策略只有一个会话，两轮帧数和音效需求有差异，无法归因全部帧耗变化。继续使用原来的后台优先级。

[合成慢读测试](../tests/perf/music_task.mjs)禁用计时器和客体轮询，使用模拟时钟和解码器，覆盖延迟页、长帧、仅后台时机可完成的请求以及主动断供。检查连续发送的字节、总样本和缓冲欠载。实机静音测试不能代替扬声器听感验收。
