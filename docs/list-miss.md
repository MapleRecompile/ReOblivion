# 合并链表查找中连续未命中的节点

[室外分派计数](unit-counts.md)在单帧记录了 71,666 次 0x467c50 和同样次数的 0x467c54。查看 1.0.228 本地生成的 `src/blocks_00065fdf.cpp`，前一块比较节点首字和 EDI，相等就离开循环。后一块保存当前节点到 EDX，从节点偏移 4 读取下一地址到 EAX，若为零则结束。两块都没有写入游戏内存。

## 适用条件

[生成器](../tools/perf/list_miss.py)以七项组合版为起点，核对驱动和原译块文件摘要。只修改最后链接的 prefix.cpp。沿用原有热区、外层预算检查和停止条件，在冷分派里原有的监视、脏区和帧观察保护之后才进入[循环](../tools/perf/list_miss.inc)。

- 每次要求节点的八个字节均位于有效客体范围内。允许非对齐读取。地址无效、比较命中或预算不足时，将未执行的指令留给原有分派。只有确认未命中才读取下一地址。
- 首次比较由主循环计费，再扣一个块即可完成该节点。后续每个完整节点各扣两个块。下个节点仍存在但只剩一个块时，回到原入口单独执行比较。环形链表也受同一个预算约束。
- 最后一次比较产生的辅助进位 AF 需要保留。其余算术标志依照原版 TEST 更新。将上一块地址设为 0x467c54，EIP 按下一地址是否为零分别返回 0x467c5d 或 0x467c50。没有跨调度点保存节点，也没有重排角色更新。
- 只在 `--combined-transform --lean-engine --store-pair` 后追加 `--list-miss` 时启用。精简构建仍需通过 12,185 个写监视合并位置检查。去掉链表选项可回到上一版。使用 `--build` 时，两版须分别提供对应的完整父构建。

## 验证

[专项检查器](../tools/perf/list_miss_check.mjs)在同一组输入上分别运行七项完整构建与新完整构建，以及原写监视精简版与新精简版。每一对均通过 28,701 组检查，包括 204 次陷阱和 13,821 次恢复，完整客体内存相同。测试包括不同对齐、边界读取、头中尾匹配、空指针、无效指针、循环链表和奇偶预算。

[精简版微测](../reports/tes4-1.0.228-cb6aa2fb/list-miss-loop-7059923b76d0-local.json)用 257 个节点组成环形链表，预算恰好允许 71,666 次未命中。交替先后预热 6 对，再计时 20 对。墙钟耗时中位数 1.514 → 0.145 ms，配对节省中位数 1.367 ms，20 对均更快。实际角色的链长、节点局部性、调度和其他工作不同，不能用此数值扣减浏览器帧耗。

[精简版通用检查](../reports/tes4-1.0.228-cb6aa2fb/list-miss-lean-entries-7059923b76d0-local.json)另以未改写的七项完整版本为参照，完成 100,360 组入口、88 组路由和 2,968 组写入对照，包含 2,636 组成对陷阱。与[原检查](store-pair.md)一样，通用测试排除 49 个无界重复入口。

## 本机试玩

在仓库根目录运行，使用终端输出的地址。命令不要求保留本轮临时构建。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --budget balanced-audio
```

## 升级时的缓存命中

[首版](../reports/tes4-1.0.228-cb6aa2fb/list-miss-stream-f358545cc792-local.json)把循环放入独立 Wasm 函数。与上一版精简写监视引擎比较，第 2 到第 106 个块的主体仍可找到，但起始位置整体偏移 1 B。参照各自完整构建的分块后仅复用 7 / 115 块。改为在原有冷分派函数内展开循环，避免新增函数，保留早期边界。

[内联成品](../reports/tes4-1.0.228-cb6aa2fb/list-miss-stream-7059923b76d0-local.json)的引擎首次传输 16,251,301 B，完整命中时 18,306 B。从上版精简写监视引擎升级可复用 112 / 115 块，只请求 303,302 B，首版为 13,277,814 B。两份数据均经实际解压、摘要校验、缓存和实例化，均不包含游戏资源。启动器校验上述两种引擎各自对应的完整父构建。[对比工具](../tools/perf/engine_reuse.mjs)新增 `--previous-parent`，用于还原旧版本原来使用的分块，不需要客户端持有完整父构建。

## 复现

在仓库根目录运行，先准备[完整七项构建依赖](combined.md)与室外存档。所有输出目录均使用未占用路径。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/units-probe/base
.venv/bin/python -B -m tools.perf.store_release --build build/units-probe/base --output build/units-probe/release
.venv/bin/python -B -m tools.perf.list_miss --output build/units-probe/inlined
.venv/bin/python -B -m tools.perf.store_release --list-miss --build build/units-probe/inlined --output build/units-probe/inlined-lean
node tools/perf/list_miss_check.mjs build/units-probe/base build/units-probe/inlined
node tools/perf/list_miss_check.mjs build/units-probe/release build/units-probe/inlined-lean --lean --bench
node tools/perf/store_pair_check.mjs build/units-probe/base build/units-probe/inlined-lean --list-miss
node tools/perf/engine_reuse.mjs build/units-probe/release build/units-probe/inlined-lean --stream --anchor build/fps-stack-single/candidate --parent build/units-probe/inlined --previous-parent build/units-probe/base
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.check_compact_sidecar --build build/units-probe/inlined --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --check-stream
.venv/bin/python -B -m unittest tests.test_list_miss tests.test_store_pair tests.test_play_compact tests.test_check_compact_sidecar
```

本机回环 HTTP 复核使用最终精简版。冷缓存下引擎加三个 64 KiB 资源样本页请求 16,447,909 B，共 172 个范围，单次最大 131,072 B。滚动 100 ms 和 1 s 请求峰值分别为 262,144 B 和 2,065,539 B。热缓存下发起 0 个范围请求，只读取 18,306 B 元数据。测试目录已回收。这项检查不含进场和持续播放的游戏资源读取。

## 同一存档的 1080p 室外回放

原版 1.0.228，HeadlessChrome 159，本机回环 HTTP。两版使用相同的宿主脚本、短视距、简化光照、后台寻路、合并渲染通道、锁缓存、异步音乐定时器和 balanced-audio 三路分页。进场后计时 120 秒。首次基线在第二个检查点的位置偏差达 52.486，超过 10 的限制，已中止。重跑的[写监视版](../reports/tes4-1.0.228-cb6aa2fb/outdoor-store-pair-registers-io3-120s-1920x1080-ae8bf5ca791f-local.json)和[链表内联版](../reports/tes4-1.0.228-cb6aa2fb/outdoor-list-miss-io3-120s-1920x1080-7059923b76d0-local.json)通过镜头检查，最大平面偏差 3.65。各有一次有效试验，不能把全部差值归因于内联。

| 指标 | 写监视版 | 链表内联版 | 稳定 60 FPS 的验收线 |
| --- | ---: | ---: | ---: |
| 平均 FPS | 50.36 | 52.47 | ≥ 59.4 |
| 最差连续 10 秒 FPS | 43.2 | 48.6 | ≥ 59 |
| P99 帧间隔 | 36.7 ms | 33.6 ms | ≤ 18 ms |
| 1% low | 10.21 FPS | 9.94 FPS | ≥ 55 FPS |
| 超过 16.67 ms 的间隔 | 4,572 / 6,044 | 5,380 / 6,298 | — |
| 最长连续超过 16.67 ms | 3,009 | 579 | — |
| 超过 50 ms / 100 ms | 43 / 23 | 35 / 28 | — |
| 收到资源页且显式等待至少 50 ms | 22 | 23 | — |

两版四项均未达标，保留可选开关。内联版平均间隔 19.059 ms，平均显式等待 0.579 ms，主动让出 0.222 ms。逐帧扣除两项后仍有 18.258 ms，距每帧 16.667 ms 还差 1.591 ms。因此，消除读取停顿也需要同时降低常规帧耗时。

[逐帧对照](../reports/tes4-1.0.228-cb6aa2fb/turn-delays-store-list-7059923b76d0-local.json)跨采样边界连续计算 Present 间隔，不能据此推算实际显示器丢帧数。检查点的 `setupUs` 计入下一间隔，验收保留这段耗时。按总时长排序，最慢 20 帧中两版分别有 19 和 18 帧收到页。扣除显式等待与让出时间后重新排序，两版前 20 帧分别只有 1 和 0 帧收到页。剩余时长仍含宿主调度等成本。

- 内联版第 142 帧耗时 369.2 ms，显式等待 348.6 ms，收到 960 KiB 音效页。四次慢速 ReadFile 唤醒分别耗时 98.7、100.1、99.3、36.1 ms。下一步应跟踪首次知道文件和偏移量的时点，验证能否提前分批读取，维持现有带宽上限。
- 第 5,370 帧耗时 131.801 ms，记录 95,599 次锁操作，无显式等待或收页，主动让出 0.2 ms。应单独采样该类帧的调用点，确认锁操作和寻路各占多少时间。
- `pages` 依次表示音效、语音、音乐、其他资源的交付字节。交付与等待同时出现只能说明相关性。`slowWakes` 只收录至少 8 ms 的唤醒，依次给出符号、调用点和微秒数。

进场请求量分别为 215,958,081 B 和 214,254,145 B。120 秒内交付资源页 15,372,748 B 和 16,079,643 B。两版滚动 100 ms / 1 s 请求峰值均为 256 KiB / 2 MiB，到达峰值均为 448 KiB / 2.0625 MiB。两次音乐缓冲欠载均为 0，最短提前量分别为 2,680 和 2,699 ms。未做听感验收，也未测试 R2 公网延迟。引擎缓存数据见上文，单独测量。

完成上节构建后，依次运行以下命令。对照工具只读原始报告，输出使用新路径。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.outdoor_io --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine store-pair --music-timer --build build/units-probe/release --output build/units-probe/before.json
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.outdoor_io --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine list-miss --music-timer --build build/units-probe/inlined-lean --output build/units-probe/after.json
.venv/bin/python -B -m tools.perf.turn_delays build/units-probe/before.json build/units-probe/after.json --output build/units-probe/delays.json
.venv/bin/python -B -m unittest tests.test_turn_delays
```
