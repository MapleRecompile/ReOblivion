# 无损音效包与共享音乐页的室外回放

采用原版 1.0.228、同一 [Wasm 构建](object-list.md)和[逐页 Rice 包](packing.md#可选的逐页-rice-编码)，Chrome 159 本机回环 HTTP 冷启动，1920×1080，短视距、简化光照、后台寻路、音乐定时提升和三路按需分页。每次进入室外后连续转镜 120 秒，保留全部帧。浏览器静音，欠载和缓冲来自运行记录，未测扬声器听感及公网时延。

两轮都使用 4 KiB 向上计费，均早于[1 KiB 调整](audio-exact.md#版本-3-压缩包的-1-kib-计费)。第一轮冻结了 `e344e32e` 的网页脚本并加测试探针。第二轮包含 16 位批量读入 Rice 位流、重复访问旧差分缓存、整页复制时跳过临时视图、D3D9 采样器读取共用状态字的改动。还启用隔离页面和共享音乐页。每轮都有独立负载和资源需求，不能用两轮 FPS 差值推算单项优化收益。

## 音效排队

[普通回执记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-rice-clock-io3-120s-1920x1080-f7d07887f563-local.json)中共 98 次异步读取，涉及 37 帧、197 个网络页。按实际页重算，压缩载荷从旧版 7,149,526 B 降至 6,290,604 B，195 页变小。第 1,066 帧不再超过短窗限额。该轮与[早先双块压缩回放](sound-stages.md)的镜头水平偏差最大 16.20，超过匹配条件，不比较 FPS 差值。

[计时探针](../tools/perf/sound_timing.py)在一个音效请求首次因调度器计算出的时间限制而推迟时，记录当前时刻、预计唤醒时刻和最近 100 ms 尚未过期的其他、音效、音乐计费份数。没有成为队首的等待请求可能没有这条记录。早期记录一份为 4 KiB，后续记录另存每份的字节数。实际唤醒可能还受执行队列和后续请求影响。

普通回执的 13 次推迟均发现短窗余量不足。其中一次在第 1,677 帧，页 521 需要 14 份，当时音效和音乐分别占用 46 与 16 份，预计等待 79.401 ms，实际从入队到发起 81.6 ms。这一页若没有音乐流量，短窗自身可以容纳它。但全帧音效 492,547 B，单独计费共 528,384 B，仍需跨窗。最长一次音乐让出发生于第 4,027 帧，余量为 5,995 ms，定时提升直到 189.8 ms 才发生，之后同一时刻恢复。

## 组合实测

[组合回放](../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-rice-shared-clock-io3-120s-1920x1080-f7d07887f563-local.json)与普通回执的镜头最大水平差为 20.09，未通过小于 10 的匹配条件。两次记录分列，未作为严格性能对照。启动期间另有本地测试运行。四项帧率目标两轮均未通过。

| 统计 | 普通回执 | 共享音乐与组合优化 |
| --- | ---: | ---: |
| 进场用时 s | 196.00 | 199.11 |
| 进场请求 B | 194,197,962 | 193,375,981 |
| 转镜请求 B | 9,156,109 | 9,021,369 |
| 请求峰值 B / 100 ms | 262,144 | 262,144 |
| 请求峰值 B / 秒 | 2,046,664 | 2,082,232 |
| 平均 FPS | 52.02 | 46.99 |
| 最差连续 10 秒 FPS | 43.6 | 43.4 |
| 1% low FPS | 11.83 | 12.32 |
| P99 帧耗 ms | 38.90 | 38.14 |
| 超过 100 ms 的帧数 | 16 | 13 |
| 其中主要为等待 / 音乐让出 / 其他 | 8 / 4 / 4 | 10 / 0 / 3 |
| 音乐让出合计 / 最长 ms | 1,086.70 / 189.80 | 111.56 / 35.24 |
| 音乐最低余量 ms / 欠载 | 2,675 / 0 | 2,690 / 0 |
| 扣除显式等待与主动让出后的平均帧耗 ms | 18.70 | 20.76 |

组合版 101 个附带共享缓冲区的请求中，40 个提前交付，结束无未确认请求。109 次共享让出合计 22.85 ms，7 次普通任务合计 88.71 ms。音效 196 个网络页逐页核对，载荷 6,082,443 B，按相同页重算旧版为 6,924,855 B。11 次推迟发起的首次采样均没有音乐占用短窗额度。超过 20 ms 的 31 次音效读取中，16 次最长阶段是等待响应头，9 次为排队，6 次为回送后等待游戏 Worker 接收。该分段包含本机任务调度影响。

继续将共享音乐保留为可选项。即便将显式等待和主动让出全部扣除，组合版平均每帧仍比 60 FPS 预算多约 4.09 ms。剩余时间含主线程调度和其他开销，不能全部归入游戏 CPU。[后续独立转镜](render-clock.md)已分开统计常规帧游戏 Worker CPU、图形提交和锁调用集中的长帧。各轮镜头未配对。

## 复现

按[构建说明](object-list.md#复现)准备引擎和存档，按[打包说明](packing.md#可选的逐页-rice-编码)准备本地包。测试路由增加计时，使用新路径保存输出。以下命令使用工作树当前的计费粒度，历史版本的结果可直接用仓库记录离线复查。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.sound_timing --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine object-list --build build/units-probe/objects-lean --output build/units-probe/rice.json --packs build/turn-sound-rice --pressure
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.sound_timing --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine object-list --build build/units-probe/objects-lean --output build/units-probe/rice-shared.json --packs build/turn-sound-rice --pressure --shared-music
.venv/bin/python -B -m tools.perf.sound_stages build/units-probe/rice-shared.json --packs build/turn-sound-rice
.venv/bin/python -B -m unittest tests.test_rice_replay tests.test_sound_stages
```
