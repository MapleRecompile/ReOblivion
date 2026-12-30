# 使用消息通道给音乐补页留出执行机会

**继续使用原试玩器的调度策略。** 消息通道试验中音乐让出总时间少了 5.2 ms，但超过 20 ms 的次数由一次升至三次。两轮都存在约 100 ms 以上的长停顿。

[试验](../tools/perf/music_port.py)仅在临时测试页面改变 Worker 的任务队列。所有参与补页的轨道均在播放、剩余至少三秒时，创建私有 MessageChannel 并等待一条空消息，完成后关闭两个端口。每次进入前计一次，四次没有读页进展便退回可提升优先级的后台任务。读完一页后才重置额度。等待初始数据和低余量轨道也走后台任务。没有改变解码、媒体时钟、音乐文件、预读范围或带宽档位。

## 120 秒转镜

Chrome 159，1920×1080，本机回环 HTTP，原版 1.0.228，短视距、简化光照、后台寻路，使用同一精简链表版 Wasm 与双块音效包。均冷启动一次，镜头检查通过，最大平面偏差为 0.279 以内。两轮使用不同宿主脚本，第二轮多记录了任务入口，也包含新版 OPFS 查找。各只测一次。

| 指标 | [定时提升](../reports/tes4-1.0.228-cb6aa2fb/outdoor-list-miss-compact-sound-io3-120s-1920x1080-7059923b76d0-local.json) | [消息通道](../reports/tes4-1.0.228-cb6aa2fb/outdoor-list-miss-compact-port-io3-120s-1920x1080-7059923b76d0-local.json) |
| --- | ---: | ---: |
| 平均 FPS | 55.59 | 58.95 |
| 最差连续十秒 FPS | 48.7 | 54.5 |
| P99 帧间隔 ms | 29.0 | 27.9 |
| 1% low FPS | 15.60 | 18.17 |
| 帧间隔超过 100 ms | 14 | 12 |
| 音乐让出次数 / 超过 20 ms 次数 | 90 / 1 | 81 / 3 |
| 音乐让出合计 / 最大 ms | 615.1 / 208.3 | 609.9 / 165.6 |
| 音乐读取最大 / 最低缓冲 ms | 212 / 2,656 | 183 / 2,710 |
| 音乐欠载 | 0 | 0 |
| 收到音效页 / 转镜请求总量 B | 179 / 9,424,864 | 188 / 9,839,244 |
| 扣除显式等待和主动让出后平均 ms | 17.575 | 16.608 |
| 扣除两项后仍超过 1/60 秒的间隔 | 4,372 / 6,672 | 2,527 / 7,076 |

消息通道 79 次，累计 594.2 ms，后台任务两次共 15.7 ms。第 5,845 帧剩余 5,989 ms 音乐缓冲，消息在发出 165.6 ms 后才进入回调。其间没有记录到读页完成。三次超过 20 ms 都发生在首次尝试。时间戳无法区分执行其他工作与未获得 CPU 的时间。两轮每帧剩余耗时相差约 0.967 ms，远大于音乐让出的差异，不能据此将 FPS 变化归因于消息通道。

进场请求 194,264,644 B。请求峰值为 262,144 B / 100 ms 与 1,999,405 B / 秒。最慢帧耗时 235.601 ms，其中等待 215.5 ms。第 6,064 帧于约 102.397 秒开始，115,787 次锁命中、耗时 145.6 ms。四项稳定帧率指标均未过线。未做扬声器听感或公网验证。

## 复现

先按[音效打包](packing.md#音效差分的两个压缩块)与[室外回放](sound-compact-turn.md#复现)准备包、存档和精简构建。每次使用新的报告路径。单元测试可直接检查入库记录。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.music_port --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine list-miss --build build/units-probe/inlined-lean --output build/units-probe/port.json --packs build/turn-sound-compact
.venv/bin/python -B -m unittest tests.test_music_port tests.test_music_wake tests.perf.audio_deadline
```
