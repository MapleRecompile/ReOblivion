# 由分页 Worker 提前交付已校验的音乐页

本机试玩器提供可选参数 `--shared-music`。它同时启用原有的音乐定时提升和恢复策略。在[对象查询版](object-list.md)的私有构建环境下可运行以下命令。若已有通过校验的紧凑包，可额外设置 `REOBLIVION_PACKS` 指向包目录。关闭共享时把 `--shared-music` 换回 `--music-timer`。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --shared-music --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --object-chain --budget balanced-audio
```

## 工作方式

1. [本机服务器](../tools/play.mjs)在选择共享时为页面和 Worker 发送 COOP `same-origin` 与 COEP `require-corp`。未选择时保持原设置。只有使用分页 Worker 的页面走这条路径。浏览器不支持共享内存、页面未隔离或发送共享缓冲区失败时，继续使用原消息通道。
2. [游戏 Worker](../web/worker-assets.mjs)只给已有的 `Data/Music/*.mp3` 请求附带共享缓冲区。最多保留两个待回执的槽，每个槽最多 65,536 B 数据和一个 4 B 状态字。每次申请独立槽，避免旧请求覆盖新数据。缓存命中不发请求，范围、编码、优先级、校验和预读量均保持不变。
3. [分页 Worker](../web/page-worker.mjs)在原读取器返回并核对长度后复制字节，用原子写发布长度。音乐服务在已有的帧调度点读取状态，把就绪内容复制到私有页。正常消息仍负责回执、调度统计和排空。两条路径只结算一次字节，正常回执先到也可以完成读取。
4. [调度策略](../web/host/music_resume.mjs)要求所有活动曲目均已播放且至少有 3 秒余量。每次只检查一次状态，随后按普通帧让出。每次读页完成前最多尝试 6 次，首次尝试起满 120 ms 后改回后台任务。曲目启动、余量不足、缺少共享页或达到上限都保留原调度。没有阻塞等待或忙轮询。
5. 测试页面的 [音乐唤醒记录](../tools/perf/music_shared.py)区分普通帧让出和回退任务，记录分段时间、读页数量、提前完成数量和未确认数。普通帧的任务时间取自 `scheduler.yield()` 恢复，后台任务的时间取自回调入口，两者只比较完整让出时长。

## 带宽约束

第一次共享试验在转镜结束时超过请求峰值门槛，未采纳其帧率。原[限速器](../web/r2/pacing.mjs)先记录许可，传输层准备控制器、取消处理和超时后才记录请求。若准备耗时 2.5 ms，100 ms 统计窗口里的先前四页仍有效，按许可计时却可能已放行第五页。修正后在派发时统一更新该请求占用的所有 4 KiB 计费槽，统计器沿用相同时间。短、长窗口上限仍为 256 KiB / 100 ms 和 2 MiB / 秒，重试和取消均计费。该修正确认消除了模拟延迟下的超限，首次试验没有逐请求时间戳，无法追溯那一次的确切成因。

[传输回归](../tests/r2/transport.mjs)还模拟了同步统计回调停顿 200 ms。先调用 fetch，再通知观察器，避免已记时的请求被阻塞到下一批。同步抛错也会通知请求和取消。

## 最长的同步读取

共享组第 6,199 帧为 505.606 ms，其中显式等待 483.335 ms，收到 8 页音效和 1 页音乐。当帧没有记录音乐主动让出。四次音效读取依次交付 3、2、2、1 页。第一次读耗时 381.34 ms，涉及的三页压缩载荷共 122,375 B。

[按实际包重放](../tests/test_music_shared.py)核对第 8 至 15 页后得到总载荷 314,469 B。单独重放这四批音效，假设空闲额度充足、响应耗时为零、无其他请求，原 4 KiB 计费窗口可在起始时放行前五页，其余三页在 100.001 ms 时放行。当前记录没有各页实际发起、解码完成和 Worker 收取时刻，无法将 381.34 ms 拆成限速、读取或调度耗时。后续优先补齐同一请求两端的时间戳，不扩大音效预读范围。

## 两次冷启动实测

**默认保留原音乐调度，暂时不推荐为提升 FPS 打开共享读取。** 在同一台机器顺序运行 Chrome 159、1.0.228、1920×1080、短视距、简化光照、后台寻路，使用同一存档、对象查询版 Wasm、紧凑音效包、隔离页面与音乐定时提升。两组脚本摘要一致，最大水平偏差小于 0.8，转镜各 120 秒。一次对照因角色偏移超过既定容差中止，表中只使用重跑后通过路线验证的记录。

| 指标 | [普通回执](../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-compact-isolated-io3-120s-1920x1080-f7d07887f563-local.json) | [共享读取](../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-compact-shared-io3-120s-1920x1080-f7d07887f563-local.json) |
| --- | ---: | ---: |
| 进场耗时 s | 194.59 | 193.04 |
| Present 间隔数 | 7,313 | 6,532 |
| 平均 FPS | 60.93 | 54.42 |
| 最差连续 10 秒 FPS | 54.1 | 49.9 |
| P99 帧间隔 ms | 26.625 | 30.385 |
| 1% low FPS | 18.48 | 14.04 |
| 超过 100 ms 的帧数 | 12 | 10 |
| 其中音乐让出占比最大的帧数 | 3 | 0 |
| 音乐让出合计 / 最长 ms | 984.860 / 213.460 | 160.245 / 55.915 |
| 音乐最低余量 ms / 欠载次数 | 2,688 / 0 | 2,684 / 0 |
| 扣除显式等待和主动让出后平均 ms | 16.070 | 17.918 |
| 进场请求 B | 195,040,380 | 194,004,599 |
| 转镜请求 B / 收到音效页数 | 8,482,240 / 153 | 9,514,451 / 185 |
| 100 ms / 1 秒请求峰值 B | 262,144 / 1,992,758 | 262,144 / 1,992,758 |

共享组 99 个附带缓冲区的请求中 38 个先从共享页交付，结束时未确认数为零。116 次普通帧让出共 32.105 ms，另有 6 次后台任务共 128.140 ms。两组声音需求、线程调度和其他帧耗均有差异，每组只有一次完整样本，无法把帧率差归因于共享页。两组都没有通过全部 60 FPS 指标。测试在本机回环 HTTP 和静音浏览器中完成，未做外放试听或公网测试。

## 复现

先按[对象查询版](object-list.md#复现)和[紧凑包](object-list.md#1080p-室外实测)准备本机引擎、资源和存档。两次采集分别使用空闲输出文件。实测冻结了提交 `b8296dfa` 对应的浏览器脚本。此后对同步观察器顺序和已消费共享页的回退做了单元测试，未使用这两处后续改动重跑完整转镜。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.music_shared --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine object-list --build build/units-probe/objects-lean --output build/units-probe/shared.json --packs build/turn-sound-compact
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.music_shared --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine object-list --build build/units-probe/objects-lean --output build/units-probe/control.json --packs build/turn-sound-compact --control
REOBLIVION_COMPACT_PACKS=build/turn-sound-compact .venv/bin/python -B -m unittest tests.test_music_shared
node --test tests/host/music_shared.test.mjs tests/perf/music_resume.test.mjs tests/r2/{pacing,transport,audio_siblings}.mjs
```
