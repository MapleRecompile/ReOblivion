# 试用整段清零

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --zero-stos --lean-engine --budget balanced
```

`--zero-stos` 已包含 [`--cold-spike`](cold-spike.md)，可配合 `--scan`、`--states`、`--inline-math` 或 `--lock-cache`。启动器核对完整构建和精简版各自的摘要、驱动目标文件和末尾对象。换回 `--cold-spike` 可单独撤下清零优化，去掉这两个选项则回到原扫描引擎。个人配置、Mod、存档与渲染设置都不需要变动。

## 实现与正确性

[查找尖峰](lock-sites.md#调用来源与链表快照)可能在一帧内多次清空相同的 93 项线程缓存。[构建器](../tools/perf/zero_stos.py)仅修改临时生成的驱动。385 个目标文件中只有 `driver.cpp` 对应目标变化。编译器在 `recomp_rep_bulk` 里生成 Wasm `memory.fill`，原先 `memory.copy` 仍保留。

- 仅限 `REP STOSD`、EAX 为零、正向写入、客体内存基址匹配、无监视及脏区记录。用 64 位计算 ECX 乘 4，检查最小长度和整个目标范围。完成后 EDI 前移相同字节数，ECX 清零，保留其他寄存器和标志。
- 任何条件不满足就走原有逻辑，包括跨边界时逐个写入直至陷阱，保留先前已写的数据和剩余计数。该路径也覆盖其他满足条件的清零调用。没有合并锁、缓存对象或修改游戏的遍历顺序。

[专项测试](../tools/perf/zero_stos.mjs)直接使用冷入口版和新构建。三个 Node 进程各运行 312 个样例和 497 次检查，包括 34 次异常，其中 28 次来自写监视。涉及拆分预算、方向位、未对齐、栈和节点别名、页末、跨界、变长清零和非零写入。

[差分记录](../reports/tes4-1.0.228-cb6aa2fb/zero-stos-checks-local.json)中的通用检查以原扫描版为基线。热入口 100,360 项、其他入口 18,681 项均无差异，各自最终的 1 GiB 客体内存逐页一致。依然排除 49 个无界重复指令入口。另核对低频新增入口 559 个、符合双块测试条件的 214 条直接边及异常专项 128 次。

## 独立微测

每个进程交替运行 12 对，每批 32,768 次，用线程 CPU 时间。表中每列分别取三个进程各自中位数的中位数，单位纳秒。包含 JS 设置 EIP 和进入 Wasm 的开销。

| 清空 93 项 | 冷入口版 | 清零版 | 配对节省 |
| --- | ---: | ---: | ---: |
| 单块对齐 | 128.83 | 21.12 | 106.78 |
| 单块错开 1 字节 | 131.85 | 21.79 | 110.17 |
| 连续两块 | 133.93 | 24.05 | 109.91 |

若按 57,260 次对齐清零、每次节省 106.78 ns 粗估，尖峰中这一项约有 6.11 ms 的改善空间。实际计数和运行环境各有差异。普通帧约 85 次，估计仅 0.009 ms。即使单项明显加速，也不足以消除整帧停顿。

## 引擎分块

[本机回环实测](../reports/tes4-1.0.228-cb6aa2fb/zero-stos-lean-stream-local.json)沿用相同分块边界，平衡档限速 2 MiB/s，请求数据段不超过 128 KiB。精简清零版冷启动 16,240,061 B，比原精简冷入口版多 122 B。原版本缓存完整时复用 110 / 116 块，升级补传 880,147 B。全部命中时只需 18,458 B 目录。重新固定切块则估算需要 16,239,113 B。冷启动请求的任意 100 ms 和 1 s 峰值为 326,482 和 2,139,483 B。这里只统计引擎与目录，不含游戏资源、HTTP 头或跨区延迟。

## 1080p 实际转镜

使用 1.0.228 的同一份存档与同一主机，先后启动两个独立的 Chrome 进程。两轮均使用完整构建、原画质、锁缓存、合并提交和异步音乐，统计全部 120 秒。五个检查点朝向一致，水平偏差最大 14.99，超出原有 10 单位容差。两轮各提供一次独立运行观察，无法把差值全部归因于引擎改动。

| 引擎 | 总间隔数 | 平均 FPS | 最慢 1% FPS | P95 ms | P99 ms | 超 50 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [原冷入口版](../reports/tes4-1.0.228-cb6aa2fb/cold-spike-120s-1920x1080-da2c52a25e88-local.json) | 4,227 | 35.21 | 17.81 | 31.70 | 38.80 | 17 | 255.30 |
| [清零版](../reports/tes4-1.0.228-cb6aa2fb/zero-stos-120s-1920x1080-1956dce27cc8-local.json) | 3,836 | 31.95 | 15.61 | 33.90 | 43.00 | 20 | 293.20 |

原冷入口版第 3,559 帧、清零版第 3,220 帧分别在第 101.07 和 100.62 秒出现各自最慢帧。两次都无页面送达、无显式等待，锁缓存命中 265,646 和 231,552 次。转镜期间游戏 Worker 分别收到 15,990,784 和 14,745,600 字节的资源页。音乐最低提前量 2,677 和 2,707 ms，欠载均为零，未试听。

清零版在本次完整测试中平均和尾部帧耗都更长，所有间隔都超过 16.67 ms。**不切换默认配置，不推荐为提高当前帧率而开启。** 保留实验入口，便于同一实例内进一步对照。后续优先研究普通帧每次分派时都要执行的操作，并缩小测试开始时的位置差异。

## 复测步骤

准备原版镜像、专用室外存档、stack-single 和 [冷入口版对照构建](cold-spike.md#本机复现)。以下命令都在仓库根目录运行，输出路径需尚未使用。

```sh
.venv/bin/python -B -m tools.perf.zero_stos --output build/fps-zero-stos/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-zero-stos/candidate --output build/fps-zero-lean/candidate
node tools/perf/zero_stos.mjs build/fps-cold-spike/candidate build/fps-zero-stos/candidate
set -o pipefail
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-zero-stos/candidate && node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-zero-stos/candidate
.venv/bin/python -B -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --scan --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-refscan-late/candidate build/fps-zero-stos/candidate --branches
node tools/perf/cold_traps.mjs build/fps-refscan-late/candidate build/fps-zero-stos/candidate
node tools/perf/engine_reuse.mjs build/fps-cold-lean/candidate build/fps-zero-lean/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.opt_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-zero-stos/candidate --output build/zero-stos-soak.json --sha256 1956dce27cc8f7e9f6bf803548cf185cc021a1c2b848c2c6dbe2daa6b30fe842 --seconds 120
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --build build/fps-zero-stos/candidate --zero-stos --lean-engine --short-distance
.venv/bin/python -B -m unittest tests.test_zero_stos_records tests.test_lookup_sites tests.test_lookup_site_records
```
