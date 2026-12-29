# 合并连续链表查找

[标志覆盖候选](state-access.md#条件分支上的标志覆盖)中，`0x6d7620` 读取当前节点并与 EDX 比较，未命中时 `0x6d7624` 读下一节点并检查是否到尾。原引擎已在区内直跳。此次实验在同一游戏线程内将多个节点保留在局部变量里，减少对中间标志、EAX、EIP 和上一块地址的反复写回。

## 约束

- [内核](../tools/perf/list_scan.inc)仅在未开启监视和脏区统计、无故障、内存基址正确时合并。每段最少完成 2 个节点，最多 32 个。首节点命中、单节点未命中、预算不足等情形继续原路径。到达危险指针之前，可以只提交已完成的安全前缀。循环链也受预算限制。
- 进入时已经扣除一块。未命中节点要执行比较和读下一项两块，命中只执行比较，不能提前读取偏移 8。到尾时还原 TEST 的 SF、ZF、PF、CF、OF，保留最后一次未命中 CMP 产生的 AF。命中按相等比较恢复标志。
- [构建工具](../tools/perf/list_engine.py)从固定扫描版的原区域复制同一组标签，保留 `0x6d7620`、`0x6d762b`、`0x6d7642` 三个出口的区内跳转。预算耗尽时直接返回，尚有预算才扣除下一块。这样下一块发生陷阱时不会提前覆盖 previous。开启观察器时直接执行原区。新增函数在原分片之后链接。
- 控制版默认打开，`list_select(0)` 切回原区，三个计数器暂停。合并段数以一次成功提交为单位，节点数为各段处理的节点总数。回退计数只统计到达合并入口并走原始比较的次数，不含关闭期间或直接进入其他标签的次数。

## 差分和短测

[实测记录](../reports/tes4-1.0.228-cb6aa2fb/list-scan-comparison-local.json)包含原扫描版、控制版和无计数器版摘要。[专项差分](../tools/perf/list_scan.mjs)针对 32 节点边界、错位、命中、未命中、环、不同起点、预算切分与恢复和越界陷阱。无计数器版 42,908 次，含 144 次相同陷阱和 20,756 次恢复。控制版额外核对开关，43,057 次，启用阶段实际合并 59,068 段。两版另各通过 100,360 次[通用入口](../tools/perf/driver_entries.mjs)与 18,681 次[补充入口](../tools/perf/optimized_entries.mjs)差分，检查过布局和最终客体内存。此覆盖未穷举所有输入。

三个独立 Node 进程，各先交替预热 4 对，再测量 16 对。每批处理 262,144 个节点，重复查找同一张表，计时包含启动本次查找的寄存器复位和 `run` 调用，不含后续退出块。下表为线程 CPU 时间，分别按各次进程内中位数再取中位数。短测期间有 Chrome 加载。

| 节点数 | 结果 | 原始 ns/次 | 合并 ns/次 | 配对节省 ns/次 | 更快对数 |
| ---: | --- | ---: | ---: | ---: | ---: |
| 1 | 未命中 | 17.01 | 17.55 | -0.59 | 9 / 48 |
| 1 | 末项命中 | 15.17 | 15.69 | -0.82 | 3 / 48 |
| 4 | 未命中 | 32.42 | 20.38 | 11.83 | 48 / 48 |
| 4 | 末项命中 | 30.33 | 19.94 | 10.16 | 48 / 48 |
| 16 | 未命中 | 94.67 | 34.33 | 60.21 | 48 / 48 |
| 16 | 末项命中 | 93.29 | 34.48 | 59.54 | 48 / 48 |
| 128 | 未命中 | 692.14 | 267.82 | 425.78 | 48 / 48 |
| 128 | 末项命中 | 686.28 | 269.78 | 422.36 | 48 / 48 |

单节点路径多付一次判断。长表的局部收益不能直接乘以源地址采样次数，实际还取决于查找次数、长度分布和提前退出。无计数器版主 Wasm 按既有分块边界冷加载 17,607,129 B，比扫描版多 716 B。从完整扫描版升级时复用 116 / 126 块，需补充 1,374,084 B。完全缓存后仍需读取 20,052 B 元数据。以上为本机引擎加载器实收，不含游戏资源。

## 同一场景交替切换

[1080p 配对记录](../reports/tes4-1.0.228-cb6aa2fb/list-scan-pair-1920x1080-0f41a25760f4-local.json)沿用原画质室外存档、锁缓存、异步音乐和合并提交。A 走原区，B 开启查找合并和统计。每窗 30 秒，先剔除前 32 帧，按完整八帧组比较，正数为 B 用时更短。计数器也会引入成本。

| 顺序 | 每侧帧数 | B 合并段 | B 回退 | B 合并节点 | 节点/段 | B 更快组 | 组差 ms | 扣等待和让出后 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 484 | 843,818 | 254,813 | 5,248,379 | 6.22 | 61 / 121 | 0.025 | −0.025 |
| BAABABBA | 500 | 883,568 | 265,209 | 5,506,977 | 6.23 | 53 / 125 | −0.125 | −0.100 |

| 顺序 | 平均 ms A / B | P99 ms A / B | 扣等待和让出后 P99 ms A / B | 最慢 1% FPS A / B |
| --- | ---: | ---: | ---: | ---: |
| ABBABAAB | 29.924 / 29.943 | 43.5 / 43.4 | 34.9 / 37.2 | 19.00 / 17.96 |
| BAABABBA | 28.877 / 28.909 | 40.4 / 38.0 | 34.0 / 35.6 | 20.45 / 18.34 |

两窗平均用时和最慢 1% 均回退。原始 P99 向好，但减去等待和主动让出后两窗 P99 均回退。整轮 2,036 个间隔，9 个超过 50 ms，最长 80.9 ms，音乐最低提前 2,700 ms，欠载 0。暂不接入默认路径。

## 复现

从已有本地游戏镜像、生成代码和 stack-single 构建开始。必须使用新的构建目录及输出文件。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.list_engine --output build/fps-list-control/candidate --control
.venv/bin/python -B -m tools.perf.list_engine --output build/fps-list-scan/candidate
node tools/perf/list_scan.mjs build/fps-refscan-late/candidate build/fps-list-control/candidate
node tools/perf/list_scan.mjs build/fps-refscan-late/candidate build/fps-list-scan/candidate --bench
set -o pipefail
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-list-scan/candidate && node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-list-scan/candidate
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-list-scan/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-list-control/candidate --output build/list-scan-pair.json --sha256 0f41a25760f4e68cfb19de80b5d9487458b321c91a7105e8f1addb51744a70cb --mode list
.venv/bin/python -B -m tools.perf.reference_tail build/list-scan-pair.json
```

要对照控制版，另将两条入口差分命令中的试验目录替换为 `build/fps-list-control/candidate`。
