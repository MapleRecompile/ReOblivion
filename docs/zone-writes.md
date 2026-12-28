# 连续 MOV 写入与监视点

[生成器](../tools/perf/zone_writes.py)在 1.0.228 栈合并版的 83 个热区识别 94 个入口内的 105 组，共 555 条 32 位 MOV 写入。每组至少三次写入，地址为绝对地址或同一基址加非负偏移，数据来自寄存器或立即数。允许穿插绝对地址读取，按原次序逐条读写，基址寄存器不能在组内改变。

- 仅当 `g_mem` 等于当前 arena，未启用写入监视和脏区追踪，且所有地址均在客体范围内时，才合并重复的检查。用 memcpy 处理错位访问，先前写入仍对后面的读取可见。
- [轻量单测](../tests/test_zone_writes.py)覆盖存储别名、改写基址、未对齐、回绕、异常和启用观察器时的行为。独立 C++ 小样逐项比较 112 个输入。
- 初版配对模块 `c11dec049661` 通过全热区单块差分，但在 `0x87eacd` 监视 `0xb522a8` 时，陷阱后的 EBP 与原模块不同。仅保留一份相同的 C++ 回退语句不能保证停点寄存器现场相同。该模块已清理，没有跑浏览器计时。
- 修正版 `f1f124dc498a` 在入口发现观察器或基址不匹配时直接调用原 `run`，另外保留组内范围和状态校验。原始 Wasm 128,718,711 字节。客体、寄存器起点和整个线性内存大小分别为 7,252,800、1,080,994,712 和 1,081,016,320，与默认构建相同。

## 执行差分

[通用差分](../tools/perf/arena_entries.mjs)使用独立 Wasm 实例，测试 8,993 个入口各 8 组输入，排除 49 个未限制重复次数的入口。修正版 71,944 项全部通过，含 71,646 个预算耗尽、270 个同样陷阱和 28 个其他同样退出。通用差分仅覆盖选定内存区，不足以检查全部绝对写入。

[专项复核](../tools/perf/zone_writes.mjs)只在已核验散列的两个模块上运行，按 LLVM 反汇编确认的监视和脏区偏移设置观察器。首条绝对写入位于 `0xb522a8`，检查范围覆盖 `0xb52138` 至 `0xb5241f`。测试覆盖该块中 72 个写入地址的每个字节、四种栈位置（含与源和目标重叠）及脏区开关。在每个对齐组重新实例化，避免大量主动触发的 Wasm 陷阱耗尽未正常展开的栈。对照 CPU、停止状态、保存寄存器的栈、源、目标和脏区范围。共 2,336 项一致，其中 2,304 项捕获监视点陷阱。

## 局部计时

[计时脚本](../tools/perf/zone_writes_bench.mjs)只测 `0x87eacd`，每轮分别运行 131,072 次，包含复位 ESP 和 EIP 以及返回检查。预热 4 轮、测量 17 轮。8 个独立进程各自交替先后顺序，初始顺序正反各 4 个。先取进程内线程 CPU 中位数，再跨进程取中位数。原版 34.584 ns，试验版 33.115 ns，逐轮配对耗时比的中位数为 0.9604，8 个进程的比值均小于 1。当时另有 Chrome 加载。该短测不含其他 93 个入口，不能直接反映游戏帧率。

```sh
.venv/bin/python -m tools.perf.zone_writes --output build/fps-writes/pair
.venv/bin/python -m unittest tests.test_zone_writes
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-writes/pair
node tools/perf/zone_writes.mjs build/fps-stack-single/candidate build/fps-writes/pair
for i in 1 2 3 4; do
  node tools/perf/zone_writes_bench.mjs build/fps-writes/pair
  node tools/perf/zone_writes_bench.mjs build/fps-writes/pair --reverse
done
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-writes/pair --resolution 1920x1080 --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
```

## 室外转镜复测

Chrome 159，原生 1920×1080，本地 1.0.228 镜像，两个独立会话都通过出门、自动存档、重启读档和步行检查。首次加载和重启后音乐欠载计数均为零，输出静音。A 调用连续写入版，B 调用原版。在上述命令末尾加 `--reverse-pair` 可切换次序，`--report` 保存报告。

- [正序 ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-f1f124dc498a-wakes-pages-paired-poll-local.json) 共 1,552 个间隔，60.040 秒，混合 25.85 FPS。35 帧超过 50 ms，5 帧超过 100 ms。
- [反序 BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-f1f124dc498a-wakes-pages-reverse-paired-poll-local.json) 共 1,584 个间隔，60.067 秒，混合 26.37 FPS。22 帧超过 50 ms，无帧超过 100 ms。两轮均无间隔在 16.67 ms 内。

[分组统计](../tools/accept_exterior.py)在每个 30 秒窗口剔除前 32 帧及不足 8 帧的尾组。每组取 4 帧 A 的均值减 4 帧 B 的均值，再取各组的中位数，负值表示 A 用时更短。扣除项只减逐帧显式等待和让出时间，仍可能包含线程抢占等开销。单位均为 ms。

| 顺序 | 窗口 | 组数 | A / B 均值 | 组差 | 扣除后组差 | P95 A / B | P99 A / B |
|---|---|---:|---:|---:|---:|---:|---:|
| 正序 | 首窗 | 92 | 38.469 / 39.333 | −0.375 | −0.263 | 44.6 / 41.8 | 74.1 / 59.5 |
| 正序 | 次窗 | 93 | 38.122 / 38.378 | −0.475 | −0.350 | 41.6 / 41.7 | 53.1 / 50.8 |
| 正序 | 合并 | 185 | 38.295 / 38.853 | −0.425 | −0.350 | 41.9 / 41.7 | 71.0 / 53.3 |
| 反序 | 首窗 | 94 | 37.681 / 38.395 | −0.413 | −0.400 | 41.5 / 43.4 | 49.8 / 57.5 |
| 反序 | 次窗 | 95 | 37.537 / 37.838 | −0.625 | −0.475 | 40.7 / 40.7 | 62.1 / 48.8 |
| 反序 | 合并 | 189 | 37.609 / 38.115 | −0.500 | −0.425 | 41.2 / 41.9 | 52.2 / 50.9 |

正序第 202 帧 B 耗时 519.6 ms，其中 471.0 ms 为显式等待。四次 DrawIndexedPrimitive 唤醒等待共 470.5 ms，无法据此区分管线编译、缓冲区准备和调度延迟。第 329 帧 A 耗时 224.0 ms，含主动让出 160.0 ms。反序全程最长帧为 89.0 ms。扣除两类时间后，A 分别在 113 / 185 和 133 / 189 组更快。正序两侧均有 618,594 次绘制，反序 A / B 分别为 632,249 / 632,233 次。

两次合并的组差均有改善，但两次合并 P99 都变差。先做单入口复测，不直接更换默认构建。配对 Wasm 和对象清单已清理。

## 单入口与更新开销

`--single` 将路由放入 driver.cpp，保留内部的原执行函数，观察器开启或基址不匹配时调用它。另有两种仅供分块试验的布局。两者都在同一个导出函数内按入口状态选择原循环或新循环，额外的 83 个区函数单独编译。`--append-zones` 先链接这些函数再链接 libc，`--late-zones` 将这些函数放到 libc 之后。三版的热区范围和连续写入选择相同，均没有导出 run_prefix。

| 模式 | Wasm 摘要前缀 | 字节数 | 普通入口差分 | 写入专项差分 |
|---|---|---:|---:|---:|
| single | bc6d388007af | 128,708,742 | 71,944 | 2,336 |
| append-zones | cf9dbf4b29d0 | 128,718,522 | 71,944 | 2,336 |
| late-zones | a3a46f40137a | 128,718,522 | 71,944 | 2,336 |

各版客体基址、寄存器起点和内存总大小一致。普通入口各 270 个相同陷阱，专项各 2,304 个监视点陷阱。后两版额外链接一个对象，[缓存升级试验](play-engine.md#大幅移动代码后的升级)只验证了对应的加载路径，没有跑游戏实绘。试玩服务仍只接受原有清单结构。

```sh
set -eo pipefail
for mode in single append-zones late-zones; do
  dest="build/fps-writes-$mode/candidate"
  .venv/bin/python -m tools.perf.zone_writes --output "$dest" "--$mode"
  .venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate "$dest"
  node tools/perf/zone_writes.mjs build/fps-stack-single/candidate "$dest"
done
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-writes-single/candidate --resolution 1920x1080 --report --restart --soak-seconds 60 --poll-soak --frame-io
```

[单入口实绘](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-bc6d388007af-wakes-pages-poll-local.json)使用 bc6d388007af、Chrome 159、1080p。加载阶段另有编译。出门、存档、重启读档、步行正常，静音输出音乐欠载为零。60.078 秒内记录 1,536 个间隔，合计 25.57 FPS，平均 39.11 ms，最长 123.6 ms。45 帧超过 50 ms，2 帧超过 100 ms，均未达到 16.67 ms。前后窗 P99 分别为 60.3 和 64.4 ms。单独会话没有同期对照，无法确认独立运行时的帧率提升，保留原默认版本。
