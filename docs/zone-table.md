# 按热区地址选择函数入口

[实验生成器](../tools/perf/zone_table.py)基于实际栈合并版 `d8300c31d256`。将 512 字节区号减去首区号，用差值作无符号范围检查，空槽退回原冷分派，有效槽间接调用该区的当前实现。各区保留原有 case 对精确 PC 的检查。沿用全部 9,042 个热块、1,439 个热区，包括已有的点积、成对存储和栈合并入口。构建时先重建原索引并逐项核对目标区，避免误选已被替换的旧区函数。

## 原型与内存布局

直接使用静态初始化的指针数组时，配对模块 `1528756b3dd3` 的客体起点从 7,252,800 移至 7,297,472。71,944 项合成差分有 22 项不一致，涉及 7ce2bc、8277f6、828b70、843440、843526 和 843660。此类近零寄存器输入叠加负偏移可见客体区域之前的模块数据，详见[固定基址实验](stack-arena.md)。这版未用于计时，构建已清理。

新配对版 `ba068d915f0b` 在零初始化区域为表预留空间，首次有预算且无待处理故障时填充，后续在外层循环前检查首槽。零预算和已有故障不触发填表。首槽是有效最低热区，保留空洞。该模块 128,221,253 字节，比栈合并版多 24,817 字节，包含两个入口。非配对版另需独立核对内存位置及行为。

```sh
.venv/bin/python -m tools.perf.zone_table --paired --output build/fps-table/pair
.venv/bin/python -m unittest tests.test_zone_table
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-table/pair
```

[合成测试](../tests/test_zone_table.py)覆盖普通、栈合并和成对存储入口、同区未命中、表中空洞、表前表后及无符号极值。新版的独立模块差分通过 71,944 项，其中 71,646 项预算耗尽，270 项相同陷阱，28 项其他相同退出。排除 49 个未核对重复次数的入口。

新版配对模块实测客体起点为 7,252,800，CPU 寄存器起点为 1,080,994,712，两者与栈合并版一致。整个 Wasm 线性内存从 1,081,016,320 增至 1,081,081,856 字节，多一页。

## 1080p 对照结论

[Chrome 159 实绘](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-ba068d915f0b-wakes-pages-paired-poll-local.json)使用默认画质、原生 1920×1080、1.0.228、本地镜像和静音 Web Audio。出门、自动档重启和移动后，同一次转镜 60 秒内在 Present 之间按 ABBABAAB 选入口。A 为函数表，B 为旧索引和 switch。每个 30 秒窗口去掉前 32 帧和末尾不完整组。两侧共用同一份[宿主实现](import-frames.md)、线程、世界及客体状态。加载期另有编译，计时前已结束。

| 指标 | A 函数表 | B 原分派 |
|---|---:|---:|
| 间隔 | 688 | 688 |
| 驱动调用 | 46,178,759 | 46,177,732 |
| 绘制 | 576,110 | 576,137 |
| 均值 ms | 42.773 | 40.330 |
| 中位 ms | 41.05 | 38.10 |
| P95 ms | 51.2 | 51.1 |
| P99 ms | 74.0 | 88.2 |
| 超过 100 ms | 2 | 4 |

172 组中原版快 155 组，组内平均帧时间 A−B 的中位数为 +2.825 ms，两个窗口分别 +2.800、+2.825 ms。函数表的极慢帧较少，普通帧持续变慢。整段混合帧率 24.07 FPS，不能归给任何一侧。两次启动的音乐欠载计数均为零。保留原分派，清理试验模块。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-table/pair --resolution 1920x1080 --restart --soak-seconds 60 --poll-soak --frame-io --paired-soak
```
