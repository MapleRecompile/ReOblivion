# 室外转镜时音效页等在哪里

[本机记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-compact-clock-io3-120s-1920x1080-f7d07887f563-local.json)使用原版 1.0.228、Chrome 159 无头模式、1920×1080、[精简对象查询版](object-list.md)和紧凑包。采用三路按需读取、balanced-audio、音乐定时提升和普通消息回执，未开启共享音乐页。包含 DirectSound 向量读取和单页读取的改动。没有同场景消融对照，无法量出两项改动各自对 FPS 的贡献。

进场用了 198.32 秒，请求 194,868,378 B。之后转镜 120.03 秒，增加 9,365,130 B。全程 100 ms / 1 s 滚动请求峰值为 262,144 / 2,017,865 B。音乐最低余量 2,701 ms，记录欠载 0 次。测试使用回环 HTTP 和静音浏览器，未测公网延迟和实际听感。

| 7,242 个 Present 间隔 | 实测 | 门槛 | 结果 |
| --- | ---: | ---: | --- |
| 平均 FPS | 60.34 | ≥59.4 | 通过 |
| 最差连续 10 秒 FPS | 53.2 | ≥59 | 未过 |
| P99 帧耗 ms | 27.0 | ≤18 | 未过 |
| 1% low FPS | 18.11 | ≥55 | 未过 |

超过 100 ms 的 12 帧中，9 帧主要在等资源，2 帧主要让出给音乐。最长的第 4,115 帧为 263.4 ms，其中音乐让出 246.4 ms。剩下的第 6,270 帧为 141.1 ms，记录到 115,893 次锁调用，显式等待 0 ms，让出 0.3 ms。仅由调用次数无法断定锁耗时。

## 拆分音效等待

[采集器](../tools/perf/sound_timing.py)只在测试路由加探针。两端通过 performance.timeOrigin 把相对时间换算到游戏 Worker 的时钟，报告保存相对微秒。单端要求单调，跨端允许 500 µs 误差并保留有符号差。每次读取限定在同一帧内，串行读取不重叠。[分析器](../tools/perf/sound_stages.py)对照页号、读取范围、请求 ID、回执顺序和可选的本地资源包索引。并行的兄弟页只取最后收到的一页拆分时间，流量则计全部页。同步缓存命中绕过探针。

36 帧的 87 次异步读取共收到 181 页，均走网络。逐页核对得到音效有效载荷 6,452,764 B。总读取时间 1,375.9 ms，其中末页入队至发起请求合计 961.3 ms（69.9%），发起至收到响应头 191.4 ms，分页 Worker 回送到游戏 Worker 接收 124.7 ms，解码和验证分别为 14.0 和 3.6 ms。入队耗时也包含其他任务和浏览器调度延迟。

超过 20 ms 的 11 次读取中，10 次以排队为主。最长一次在第 3,186 帧，读取 107.0 ms，末页 516 排队 103.7 ms。另一次在第 2,055 帧，回送后 62.6 ms 才接收。第 5,891 帧末页 64 排队 66.1 ms，该帧自身音效没有超限，仍要检查同时发出的其他范围和调度情况。本轮未重现[上轮异常长的读取](music-shared.md)，仍保留跟踪。

## 哪些等待可以靠提前读消除

[容量分析](../tools/perf/sound_capacity.py)只计算本帧音效压缩页。假设额度已满，忽略所有其他流量、响应和计算耗时。目标帧长 16.67 ms 短于 100 ms 窗口。将每个物理请求按实际调度器向上取整为 4 KiB 的整数倍，在 64 份额度内用背包算法保留尽可能多的有效字节，相同时保留更多页。剩下的页必须移出本次窗口或命中缓存，才有可能在一帧内完成。此下限不表示有可靠的提前读取信号。

| 帧号 | 压缩字节 | 首末发起间隔 ms | 最少提前字节 | 该解页数 |
| ---: | ---: | ---: | ---: | ---: |
| 75 | 265914 | 113.6 | 31698 | 1 |
| 132 | 326792 | 115.4 | 70390 | 2 |
| 541 | 389615 | 112.4 | 135377 | 3 |
| 598 | 338015 | 114.5 | 90679 | 2 |
| 1228 | 308580 | 112.3 | 69799 | 2 |
| 1457 | 357769 | 111.1 | 101352 | 2 |
| 3186 | 328831 | 111.3 | 77348 | 2 |
| 4377 | 298746 | 111.4 | 50727 | 2 |
| 5454 | 341459 | 107.7 | 88396 | 2 |

这 9 帧恰好对应全部以显式等待为主的百毫秒长帧。即使取消计费取整，9 帧仍然超限。保持现有调度至少要移出 715,766 B，这组最小字节解共 18 页。

再取同引擎和资源版本的三次历史转镜（sound、isolated、shared）的音效回执交集，排除本次数据。70 页中本轮实际请求 58 页，共 2,197,482 B。另有 12 页共 432,112 B 在本轮转镜没有网络需求。假设全部提前到达且没有淘汰，仍有 6 帧超限，至少还差 367,450 B。历史回执可能包含本地命中，此处只用作预测，未向浏览器添加预取。下一步优先追踪已经确认需要的读取能否和其他工作重叠，并对照第 4,115 帧的音乐让出。

## 复现

离线检查只需仓库里的记录。加上 `--packs build/turn-sound-compact` 可复核实际包内长度和未使用的候选字节。

```sh
.venv/bin/python -B -m tools.perf.sound_stages reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-compact-clock-io3-120s-1920x1080-f7d07887f563-local.json
.venv/bin/python -B -m tools.perf.sound_capacity reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-compact-{clock,sound,isolated,shared}-io3-120s-1920x1080-f7d07887f563-local.json
.venv/bin/python -B -m unittest tests.test_sound_stages
```

重新采集前先按[引擎与紧凑包说明](object-list.md#复现)准备本机文件和存档，使用新的输出路径。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.sound_timing --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine object-list --build build/units-probe/objects-lean --output build/units-probe/timing.json --packs build/turn-sound-compact
.venv/bin/python -B -m tools.perf.sound_stages build/units-probe/timing.json --packs build/turn-sound-compact
```
