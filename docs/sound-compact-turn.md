# 1080p 室外转镜与音效页交付

[本机冷启动记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-list-miss-compact-sound-io3-120s-1920x1080-7059923b76d0-local.json)使用 Chrome 159、原版 1.0.228、[链表内联精简版](list-miss.md)和[双块差分资源包](packing.md#音效差分的两个压缩块)。Wasm 与上次内联版的摘要相同。此次通过本机 HTTP 实际加载压缩引擎和资源，保留三路分页、短视距、简化光照、后台寻路和音乐定时器。WebGPU 顶点流登记也有调整。采集开始时冻结的宿主脚本来自 `dece1c5f`，不含随后加入的旧音效缓存复用。两轮工作量、宿主脚本和读取模式不同，不能用帧率之差估算单项优化的收益。

进场耗时 195.48 秒，进场请求 194,374,000 B，含引擎。之后转镜 120 秒，共 6,672 个 Present 间隔。实测平均 55.59 FPS，最差连续 10 秒 48.7 FPS，P99 为 29.0 ms，1% low 为 15.60 FPS。四项均未达标。超过 50 ms 的有 25 帧，超过 100 ms 的有 14 帧。

## 相同页的编码对照

[临时探针](../tools/perf/sound_reads.py)跨四个检查点捕获 90 次异步音效读取和 179 次不同页交付，共 32 帧。每条交付含帧号、逻辑页号和长度，逐帧复核总字节数，并验证页号落在该时段的读取范围。同步命中不计入异步调用。

[对照工具](../tools/perf/sound_receipts.py)从校验过的紧凑包读取实际记录，复原原始页后按旧版差分重新编码。178 页更小，1 页大小相同，少 713,352 B（9.83%）。下表按交付帧分组，超过 256 KiB 的列按单页向上取整至 4 KiB。数据描述同一组页的载荷需求，无法仅凭交付时间判定网络请求起点或推算节省了多少等待。

| 页表示 | 总量 B | 单帧峰值 B | 超过 256 KiB 的帧数 |
| --- | ---: | ---: | ---: |
| 散页 | 11,730,944 | 917,504 | 19 |
| 原差分 | 7,256,103 | 665,472 | 11 |
| 双块差分 | 6,542,751 | 606,406 | 9 |

转镜开始到排空的网络请求和到达均为 9,424,864 B，包含其他资源。全程滚动 100 ms / 1 秒请求峰值分别为 262,144 / 1,999,405 B，到达峰值为 374,760 / 1,999,405 B。未提高调度器上限。音乐缓冲最短提前量 2,656 ms，记录到 0 次欠载，未做听感测试。

## 后续优化顺序

1. 第 2,070 帧耗时 241.1 ms，显式等待 217.5 ms。六次异步读取依次交付 3、2、2、2、3、2 页，先取 Sounds.bsa 第 533–541 页，再取第 464–468 页。两段不连续，不能把中间空洞也下载。先追踪两次选定音效的时间，再判断能否提前发出已确定的读取。
2. 第 2,029 帧耗时 228.5 ms，未交付资源页。等待音乐任务让出 208.3 ms，期间提升任务优先级一次。下一轮应区分排队、提升和真正恢复的时刻，同时检查缓冲提前量。
3. 第 5,801 帧在约 102.9 秒结束，耗时 144.7 ms，116,121 次锁缓存命中。没有显式等待或收页，扣除主动让出仍有 144.3 ms。与[上次约 103 秒的峰值](list-lock-budget.md)时间接近，适合在 96–108 秒采样分配、查找与角色队列。全程扣除等待和让出后平均仍需 17.575 ms，比预算多 0.909 ms，需要同时压低普通帧耗时。

## 复现

按[打包步骤](packing.md#音效差分的两个压缩块)准备资源包和[原有构建依赖](list-miss.md#复现)。输出路径应为空，复跑时更换报告文件名。旧报告可以直接用最后一条测试命令复核，指定 `REOBLIVION_COMPACT_PACKS` 时额外重新计算逐页编码量。

```sh
.venv/bin/python -B -m tools.perf.list_miss --output build/units-probe/inlined && .venv/bin/python -B -m tools.perf.store_release --list-miss --build build/units-probe/inlined --output build/units-probe/inlined-lean
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.sound_reads --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine list-miss --music-timer --build build/units-probe/inlined-lean --output build/units-probe/compact.json --packs build/turn-sound-compact
.venv/bin/python -B -m tools.perf.sound_receipts build/units-probe/compact.json --packs build/turn-sound-compact
REOBLIVION_COMPACT_PACKS=build/turn-sound-compact .venv/bin/python -B -m unittest tests.test_sound_reads tests.test_sound_receipts
```
