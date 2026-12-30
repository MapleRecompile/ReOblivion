# 室外候选链表扫描

## 用已验证的引擎试玩

按[本机试玩](development.md#本机交互试玩)准备 1.0.228 的本地构建、原始镜像和工具链。在仓库根目录执行下面的命令，退出时临时引擎会被清理。当前仍需自行选择此实验路径。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --frontier --lean-engine --budget balanced
```

以上为原画质。要复测下文的画质设置，追加 `--short-distance`。用 `--cold-spike` 替换 `--frontier` 即可恢复普通冷入口版。`--frontier` 包含冷入口加速，与 `--zero-stos` 互斥。精简 Wasm 为 119,391,350 B，仅比冷入口精简版多 414 B。生成的代码、试玩服务器和检查程序均核对原版与精简版摘要、驱动和末尾对象的组合。带计数器的版本只用于采集。

## 追到上层循环

[上次观测](lookup-parents.md)中最常见的返回地址是 `0x4ae41b`。[上层观测工具](../tools/perf/frontier_walk.py)在临界区镜像写回之前读取入栈记录，只把计数写入报告。仅当查询键为 0x32、包装返回为 `0x41d1b7`、上层返回为 `0x4ae41b` 时继续检查。以下偏移以进入 lock_fast 时的 ESP 为起点，单位为字节，全部为十进制。

| 条件 | 栈偏移与返回点 | 命中 |
| --- | --- | ---: |
| 给候选对象计算附加代价 | +60 为 `0x66a2f0` | 24,634 |
| 从距离计算进入附加代价 | +92 为 `0x66a7fb` | 24,634 |
| 初始枚举 | +116 为 `0x669573` 且 +164 为 `0x66a020` | 1,565 |
| 扩展邻接候选 | +116 为 `0x669729` 且 +180 为 `0x66a074` | 23,069 |
| 两条路径回到同一上层调用 | 分别在 +220 和 +244 读到 `0x674594` | 24,634 |

核对 +128 候选指针的第二个字段、+64 的栈值及当前 EBX，还要求 +68、+96、+132 与客体全局 `0xae4f08` 一致，+136 为 1。24,634 条都通过。按帧比较相邻两条通过检查的记录，只有 2 次候选和角色同时相同。中间可能有其他调用，未统计间隔重复，也未证明相同指针的对象内容不变。没理由把前一次的结果直接用于下一次查询。

[带计数器的 120 秒转镜](../reports/tes4-1.0.228-cb6aa2fb/frontier-walk-distance-120s-1920x1080-f71cdcdd5a68-local.json)中，以上记录全部集中在第 5,065 帧，约第 102.19 秒结束。该帧 266.101 ms，绘制 371 次，目标加锁 70,381 次，前台等待 0，主动让出 0.5 ms，没有页面送达。以下链表优化在同一帧内生效 5,088 组，跳过 256,190 次完整节点迭代，共 1,280,950 个基本块。其余帧没有计到合并。该计数针对候选排序，不能等同于减少了同样数量的加锁或代价计算。

## 只跳过可证明的连续迭代

[生成器](../tools/perf/frontier.py)在[低频块采样](spike-cpu.md)中最常见的五块循环上工作。候选插入前，客体沿 EDI 指向的链表查找插入位置。首先重建冷入口版，固定冷块源码和 x87 头文件摘要，检查五条边、预算扣减和上一个地址的更新。仅修改 `prefix.cpp`，其余对象逐一对照。

1. 在 `0x66aba8` 入口确认无故障、观察器关闭、客体基址正确、栈上阈值可读，剩余预算至少允许执行两次完整迭代。当前块已扣一次，故至少还需 9 步。
2. 依次检查节点、对象、16 位索引、表基址和分数的有效范围。只有分数严格小于阈值才接受节点。遇到 NaN、相等、较大值、断链、无效地址或预算不足时停止预读。按剩余预算限制扫描次数，循环链表也不会无限预读。
3. 对连续通过的 n 个节点只略过前 n−1 个，每个扣 5 步。从最后一个已验证的节点开始，原样执行 `0x66aba8 → 0x66abaf → 0x66abbd → 0x66abe0 → 0x66abed`。五块覆盖先前迭代改动的通用寄存器、整数标志、浮点比较状态和 FLD/FCOMP 涉及的物理槽。NaN 走原路径，保留浮点无效操作标志。后续错误、插入和退出都由原译块决定。

[真实 Wasm 专项差分](../tools/perf/frontier_entries.mjs)在试验版与计数版分别完成 1,885 个用例、2,564 次检查，包含 50 次相同陷阱。覆盖分段执行、不同浮点栈顶、非数、无序代价、循环、索引和指针异常及观察器。另有 100,360 项热区和 18,681 项跨区及冷热交界检查，补充 214 条低频控制流边与 128 项陷阱测试。热区测试排除 49 个未证明重复次数有界的入口。

[三个进程的局部计时](../reports/tes4-1.0.228-cb6aa2fb/frontier-checks-local.json)按进程内中位数再跨进程取中位数。每行 15 轮，包含 JS 重置入口及调用开销。

| 节点 | 原版 ns | 快进版 ns | 逐对节省 ns |
| ---: | ---: | ---: | ---: |
| 4 | 81.97 | 39.25 | 40.77 |
| 32 | 557.62 | 108.40 | 451.17 |
| 256 | 4,039.06 | 507.81 | 3,535.16 |

按长链合成用例每节点约 13.8 ns 的差值折算，峰值帧约省 3.5 ms。浏览器运行环境、链长和缓存命中不同，此数只描述量级。

## 室外实测

[关闭计数器的精简版](../reports/tes4-1.0.228-cb6aa2fb/frontier-distance-120s-1920x1080-9a1080ba8929-local.json)和[此前的冷入口版](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)均使用 1.0.228、本地资源、1920×1080、短视距、限速分块加载和 120 秒室外转镜。起点一致，五个采样点的最大平面偏差为 0.891，满足轨迹对比条件。两次采集时间不同，本轮还调整了 COM 参数解码和固定管线缓存键，无法把差异单独归因于链表快进。

| 版本 | 平均 FPS | 最差 10 秒 FPS | 1% Low FPS | P99 帧耗时 | 最长帧 | 超过 100 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 冷入口 | 53.74 | 51.8 | 24.57 | 27.2 ms | 239.601 ms | 1 |
| 候选扫描 | 52.55 | 50.3 | 21.22 | 29.0 ms | 248.4 ms | 4 |

本次 6,308 个帧间隔中，6,270 个超过 16.67 ms，16 个超过 50 ms。约第 102.58 秒结束的第 5,390 帧耗时 248.4 ms，其中等待 0.1 ms、主动让出 0.3 ms，无页面送达。全程扣除等待和主动让出后平均仍需 18.81 ms，离 60 FPS 约差 2.15 ms。链表快进只在计数版的一帧生效，保留为可选实验。下一步先分析普通帧反复执行的计算，再核对邻接扩展的触发条件和每次计算代价。

转镜期间新增资源 15,925,248 B，其中音效 13,041,664 B、音乐 2,883,584 B。共有 83 帧收到页面，单帧最多 720,896 B。这个范围不含启动和进入场景的流量，也没有测量线上 R2 的带宽。两次音乐缓冲耗尽计数均为 0。本轮无头浏览器静音运行，未做听感验收。

## 复测命令

在[冷入口版](cold-spike.md)的测试环境中使用新的输出路径。常规和观察构建需分开。下列复测不涉及远程部署。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.frontier --output build/fps-frontier/candidate
.venv/bin/python -B -m tools.perf.frontier --output build/fps-frontier-observe/candidate --observe
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-frontier/candidate --output build/fps-frontier-lean/candidate
node tools/perf/frontier_entries.mjs build/fps-cold-spike/candidate build/fps-frontier/candidate --bench
node tools/perf/frontier_entries.mjs build/fps-cold-spike/candidate build/fps-frontier-observe/candidate
set -o pipefail
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-frontier/candidate && node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-frontier/candidate
.venv/bin/python -B -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --scan --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-refscan-late/candidate build/fps-frontier/candidate --branches
node tools/perf/cold_traps.mjs build/fps-refscan-late/candidate build/fps-frontier/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --build build/fps-frontier/candidate --frontier --lean-engine --short-distance
.venv/bin/python -m tools.perf.frontier_walk --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-frontier-observe/candidate --output build/frontier-walk.json
.venv/bin/python -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-frontier-lean/candidate --output build/frontier-release.json --sha256 9a1080ba89291029b44af786060bad7e34773cc67494521bb338d4826207335a --seconds 120 --preset distance
.venv/bin/python -B -m tools.perf.stability build/frontier-release.json
.venv/bin/python -B -m tools.perf.camera_match reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json build/frontier-release.json
.venv/bin/python -B -m unittest tests.test_frontier tests.test_play_compact tests.test_lean_engine
node --test tests/perf/reference_build.test.mjs
```
