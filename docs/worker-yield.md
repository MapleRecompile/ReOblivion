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
