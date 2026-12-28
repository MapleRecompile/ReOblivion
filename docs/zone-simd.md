# 热区自动向量化试验

在 1.0.228 栈合并版上比较编译器的自动向量化。A 走 `run_prefix`，B 走原有 `run`。[生成器](../tools/perf/zone_simd.py)按实际路由收集 9,042 个入口的热区实现，包括栈操作、点积和成对写回特化。两个跳板区 `0x7ff000` 和 `0x974c00` 共用原实现，避免复制地址表。只在临时构建的 prefix.cpp 添加 `-msimd128`，保留原优化级别和浮点语义。普通构建没有增加 SIMD 要求。

## 编译与差分

配对模块 `7d189c8580f0` 为 132,198,761 字节，含两个版本。原单入口版为 128,196,436 字节。两者客体起点、寄存器起点和线性内存大小均为 7,252,800、1,080,994,712 和 1,081,016,320。配对产物的大小差不能当作单入口发布时的下载增量。

按链接后的函数范围统计 llvm-objdump 反汇编，1,437 个 SIMD 试验区中有 308 个包含向量指令，共 20,178 条。包括 1,335 条 v128.load、1,850 条 v128.store、635 条 f32x4.mul、312 条 f32x4.add、224 条 f32x4.sub 和 708 条 i8x16.shuffle。静态指令数无法说明执行次数和吞吐量。

[入口差分](../tools/perf/arena_entries.mjs)对 8,993 个有界入口各运行 8 组输入，共 71,944 组。71,646 次预算用尽、270 次相同陷阱、28 次其他相同退出。排除了 49 个含不定次重复的入口。核对范围限于探针记录的 CPU、停点和部分内存，未穷举浮点输入或多块路径。

```sh
.venv/bin/python -m tools.perf.zone_simd --output build/fps-simd/pair
.venv/bin/python -m unittest tests.test_zone_simd
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-simd/pair
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-simd/pair --resolution 1920x1080 --report --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
```

## 正序室外对照

[实绘报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-7d189c8580f0-wakes-pages-paired-poll-local.json)采用本地镜像、Chrome 159、原生 1080p。使用 `--report` 留存数据。出门、自动存档、重启、继续和步行均通过。首次和重启后静音输出的音乐欠载均为 0。预加载阶段另有编译和回归测试。转镜全程 60.058 秒，1,573 个间隔，混合 26.19 FPS。19 帧超过 50 ms，4 帧超过 100 ms，最长 151.7 ms，全部超过 16.67 ms。

与[连续写入试验](zone-writes.md#室外转镜复测)相同，每窗跳过头 32 帧和不足 8 帧的尾组，取 A 减 B 的组差中位数。各列时间单位为 ms。扣除后组差仅移除调度器统计的等待和让出。

| 窗口 | 组数 | A / B 均值 | 组差 | 扣除后组差 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|
| 首窗 | 93 | 38.235 / 38.776 | −0.550 | −0.700 | 43.0 / 43.9 | 56.3 / 65.8 |
| 次窗 | 95 | 37.167 / 37.888 | −0.675 | −0.700 | 40.7 / 40.3 | 47.7 / 46.6 |
| 合并 | 188 | 37.695 / 38.328 | −0.675 | −0.700 | 42.1 / 42.4 | 49.9 / 50.5 |

A 与 B 各 752 帧，绘制分别为 626,424 与 626,426 次，耗时中位数分别为 36.85 和 37.50 ms。扣除等待和让出后 A 在 145 组中更快，B 在 40 组中更快。A 的两个窗口均值均较低，次窗 P95 和 P99 则稍高。

## 独立入口

`--single` 将试验区放入 driver.cpp 并只导出一个执行入口。保留原有两处跳板路由。此次整个 driver.cpp 都使用 SIMD 编译选项，编译器的上下文与配对时独立编译 prefix.cpp 有差别。构建 `298b9184b9df` 的 1,437 个目标区中，309 个包含向量指令，合计 20,092 条。客体、寄存器和内存大小与默认版相同。

```sh
.venv/bin/python -m unittest tests.test_zone_simd && .venv/bin/python -m tools.perf.zone_simd --single --output build/fps-simd-single/candidate
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-simd-single/candidate
for task in zone_stack zone_dot zone_pair_store cluster_paths; do
  echo "$task"
  node tools/perf/"$task".mjs build/fps-stack-single/candidate build/fps-simd-single/candidate || exit 1
done
node tools/perf/zone_writes.mjs build/fps-stack-single/candidate build/fps-simd-single/candidate
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-simd-single/candidate
```

- 独立模块通过同样的 71,944 项入口检查，[栈](../tools/perf/zone_stack.mjs)通过 720 项，含 15 个相同陷阱。
- [点积和矩阵](../tools/perf/zone_dot.mjs)通过 20,013 项，[成对写回](../tools/perf/zone_pair_store.mjs)通过 13,602 项，覆盖 x87 控制字、不同栈顶、特殊浮点输入、错位和重叠。两份脚本未启用其内部的旧模块监视点测试。
- [路径检查](../tools/perf/cluster_paths.mjs)通过 380 项。按反汇编确认本版的控制字地址后，[绝对写入检查](../tools/perf/zone_writes.mjs)通过 2,336 项，含 2,304 个监视点陷阱。
- 原始体积 127,932,704 字节，比默认版少 263,732 字节。固定边界压缩后含索引冷读 17,559,207 字节，少 38,608 字节。按[旧块定位](play-engine.md#大幅移动代码后的升级)打包，冷读 17,565,905 字节，旧缓存仅可复用 6 个编码块，预计升级 14,868,703 字节。以上为本地打包器统计。

## 反序室外对照

在配对命令后再加 `--reverse-pair`，按 BAABABBA 交替。[独立 Chrome 会话](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-7d189c8580f0-wakes-pages-reverse-paired-poll-local.json)重启读档和步行正常，两次启动音乐欠载均为零。单入口编译和短测在加载期运行，于计时前完成。转镜 60.057 秒，1,520 个间隔，混合 25.31 FPS，全部超过 16.67 ms。59 帧超过 50 ms，7 帧超过 100 ms，最长 139.1 ms。

| 窗口 | 组数 | A / B 均值 | 组差 | 扣除后组差 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|
| 首窗 | 90 | 39.402 / 38.695 | +0.150 | +0.163 | 45.9 / 44.3 | 74.6 / 54.2 |
| 次窗 | 91 | 38.893 / 39.673 | −0.325 | −0.425 | 46.8 / 49.2 | 58.5 / 74.2 |
| 合并 | 181 | 39.146 / 39.187 | −0.150 | −0.175 | 46.8 / 46.9 | 68.0 / 62.4 |

两侧各 724 帧，A 和 B 分别绘制 606,278 和 606,309 次。扣除等待和让出后，A 在 100 组更快，B 在 79 组更快。反序首窗 A 的组差和 P99 均回退，两个会话的合并 P99 变化方向也不一致。没有足够证据将自动向量化设为默认。两轮帧率都混合了两个内核，不能当作独立入口的实绘帧率。

独立版另经 [Node 行走检查](../tools/perf/walk_blocks.py)从闸门存档继续，完成 24 次前进轮询和停步，共记录 44 个间隔。前进距离 135.306，停步漂移 8.514。跳过前 4 个间隔后，余下 40 个间隔平均 48.18 ms。使用模拟显示，和 Chrome 的完整实绘口径不同。复测时给上述脚本指定相同的 `--from-wasm`、`--time-build build/fps-simd-single/candidate` 及独立的 `--output` 路径。
