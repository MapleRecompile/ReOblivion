# 连续虚调用后的循环回边

[筛选工具](../tools/perf/setter_loops.py)使用 d8300c31 的[动态边](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json)前窗选择单一目标且至少 256 个样本的间接调用，未知目标也算竞争。只检查已核对的三个设置函数，排除嵌套调用。每个调用的栈返回地址必须与生成代码中的后继相符。沿后继只允许更多此类调用，直到一条分支回到首块。此前的 0x6d8100 和 0x6d8160 循环不满足这个结构。

| 入口 | 每轮虚调用 | 每轮短路或等值块 | 每轮压栈字数 | 前窗 / 后窗估计轮数每帧 | 后窗假设覆盖块每帧 |
|---|---:|---:|---:|---:|---:|
| 0x6d64f0 | 4 | 13–22 | 22–28 | 2,121 / 2,138 | 27,790–47,029 |
| 0x6d6552 | 1 | 4 | 4 | 6,123 / 6,200 | 24,800 |
| 0x6d7510 | 1 | 5 | 7 | 5,470 / 5,498 | 27,491 |

用[普通帧](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)入口样本乘 512 再除以 398 / 394 帧。块数含 CALL、被调路径、RET 和末尾条件块。压栈字数包含 CALL 自动压入的地址，按客体语义计，实际 Wasm 可能合并写入。三行合计只相当于后窗全部块的约 4.0%–5.0%，即使全部命中也不能据此推出节省的毫秒数。

**首选同一函数的前两行。** 0x6d64e0 先保存 ESI，第一段将 ESI 递增到 [0xaced38]，第二段从当前 ESI 递增到 [0xaced40]。两段共用 [0xae70f8] 指向的对象。第一段每轮先经槽 0xe0 调 0x6e0080 比较零，再经槽 0xc8 连调三次 0x6dff70，键和值分别是 (1,1)、(4,1)、(24,0)。第二段仅比较零。第一段四处调用的后窗目标样本分别为 1,861、1,772、1,738、1,770，返回到各自后继的独立样本为 1,872、1,851、1,779、1,835。第二段为 5,102 和 5,073。这些计数既非配对事件，也无法区分慢回调后返回与直接命中。

优先预检两段共用对象及连续零值区。按原始无符号比较限制轮数，核对槽、对象、索引表、全部访问范围、ESP 以下 32 字节的别名及观察器。0x6dff70 的索引超限只走两块，等值走五块，每轮预算必须按三次实际分支分别累加。短路只覆盖栈顶 24 字节，深两字仍可能来自较早一次等值调用。第二段只覆盖栈顶 16 字节。不能只保留最后一次调用的栈，也不能在发现不匹配前写入。若第一段从未执行，仍应允许单独尝试第二段。先统计两段分别命中的次数，再决定是否合并。第三行依赖客体链表，需另行限制循环长度并处理环路。

复核用 `.venv/bin/python -B -m tools.perf.setter_loops` 和 `.venv/bin/python -B -m unittest tests.test_setter_loops`。不生成或运行游戏模块。

## 分开验证两段等值路径

[快路](../tools/perf/setter_batch.inc)只接受 ESI 小于相应上界、上界不超过 16 的非空区间，要求单线程、无共享内存和观察器。先检查整段读取和预算，ESP 以下 32 字节（尾段 16 字节）不得与任何读取重叠，任一比较失败均回到原入口。前段每轮扣 13 块加每个有效键 3 块，尾段每轮 4 块。最后一个键超限时 EDX 留下虚表地址。只要有一个有效键，前段最深两字就留下末轮 ESI、EDI。尾段保留前段留下的较深字。前段完成后仍执行原来的 0x6d654a 跳转，尾段可单独命中。

[小模块生成器](../tools/perf/setter_batch.py)从本地 generated/post 抽取三个区的对应分支，含原始调用者和增加两处快路的副本。其余客体目标在分派处停止。[对照](../tools/perf/setter_batch.mjs)共 6,682 项，含 282 个相同越界陷阱。前后段各命中 906、287 次，另直接验证 3,381 次未命中不改变可见状态。比较 CPU 全体、上一块、状态、观察记录、脏区和测试内存。覆盖键掩码、所有 0–16 的非空槽区间、错位栈、边界、别名、预算分割与继续、强制关闭、重定向、同值与异值。陷阱中断了编译器私有栈的回收，测试夹具在每次陷阱后恢复其栈指针，避免污染后续独立输入。

```sh
.venv/bin/python -B -m tools.perf.setter_batch --bench
```

每种合成输入交替预热 6 对，再测 21 对，每批 16,384 次。三次独立进程的配对节省中位数再取中位数。每次都会复位 CPU，客体均为稳定等值。去掉 `--bench` 只做差分，每次结束清理临时模块。

| 路径 | 块预算 | 原译区 ns | 快路 ns | 配对节省 ns | 快路更快对数 |
|---|---:|---:|---:|---:|---:|
| 前段两轮，键全超限 | 26 | 139.8 | 28.6 | 110.6 | 63 / 63 |
| 前段两轮，键全有效 | 44 | 196.0 | 29.2 | 166.9 | 63 / 63 |
| 尾段六轮 | 24 | 125.3 | 25.0 | 100.5 | 63 / 63 |
| 两段和前后处理，键全有效 | 72 | 315.7 | 47.6 | 267.2 | 63 / 63 |
| 前段两轮，预算耗尽回退 | 21 | 97.0 | 108.9 | −12.0 | 1 / 63 |

小模块缺少完整游戏的热区优化、其他回调和实际参数分布。未命中有额外成本，实际命中率和帧率仍须另测。

## 和整段查表共用单入口

[生成器](../tools/perf/virtual_setter.py)在[虚调用加整段查表](lookup-batch.md)基础上，仅替换 0x6d6400 区中的两个循环头。保留五个原始调用点及各自的目标保护。使用 `--control` 时，`setter_select(0)` 关闭两处预检，`setter_select(1)` 启用，`setter_count(0)` 和 `setter_count(1)` 分别返回累计命中段数。每个成功段可能包含多轮。去掉该选项可生成没有开关和计数的版本。

```sh
base=build/fps-stack-single/candidate
out=build/fps-setter-control/candidate
.venv/bin/python -B -m tools.perf.virtual_setter --control --output "$out"
sha=$(.venv/bin/python -c 'import sys,json;print(json.load(open(sys.argv[1]))["wasm"]["sha256"])' "$out/objects.json")
node tools/perf/setter_batch.mjs "$base" --single "$out" "$sha"
```

完整模块用单独实例比较原栈合并版和候选。只有带计数的候选能验证预期命中和关闭分支，监视、脏区和已有故障注入保留在小模块验证中。上述命令需要本地生成内容及新的输出路径。

带开关版本 `03c602c1ac017ba11c18f084028c2f37b160658a7dbf42366c0c4be47a98bcd0` 通过 6,652 项专项对照，含 282 个相同的越界陷阱。候选命中前段 906 次、尾段 287 次，关闭时两个计数均无增量。测试仅覆盖合成输入，未据此推算实际覆盖率。

## 在查表版上单独测量两条循环

[1080p 配对报告](../reports/tes4-1.0.228-cb6aa2fb/setter-switch-1920x1080-03c602c1ac01-local.json)使用上面的 03c602c1ac01、同一份连续标量辅助模块与 1.0.228 室外存档。A 打开两条额外快路，B 关闭。两者都保留虚调用和整段查表，此次没有启用 D3D9 常量批处理。控制版还通过 71,944 个单块、13,728 个双块、3,484 个查表和 30 个虚调用差分。双块覆盖既有静态边 1,598 / 1,776。

每窗除去前 32 个间隔和尾部不足八帧的部分后，A 的 808 个间隔均命中两条快路，B 的所有间隔均无命中。

| 顺序 | 每边帧数 | 前段 / 尾段每帧命中 | 组均值 A−B 中位 ms | 均值 A / B ms | P95 A / B ms | P99 A / B ms | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 408 | 454 / 875 | −0.338 | 35.21 / 35.40 | 40.8 / 41.3 | 51.5 / 48.1 | 15.53 / 17.59 |
| BAABABBA | 400 | 461 / 882 | −0.238 | 35.89 / 36.13 | 42.0 / 43.3 | 46.4 / 49.5 | 15.99 / 19.65 |

扣除等待和主动让出后，组均值差中位分别为 −0.313 和 −0.250 ms。A 绘制分别比 B 多 21、23 次。全部 1,680 个间隔混合测得 27.97 FPS，19 个超过 50 ms，最长 107.2 ms，音乐欠载零次。两轮组中位数有改善，但最慢 1% 折算的帧率均下降。继续保留为实验，未改变试玩默认构建。

```sh
set -eo pipefail
base=build/fps-stack-single/candidate
out=build/fps-setter-control/candidate
node tools/perf/lookup_batch.mjs "$base" "$out" --single 03c602c1ac017ba11c18f084028c2f37b160658a7dbf42366c0c4be47a98bcd0
node tools/perf/virtual_entries.mjs "$base" "$out"
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs "$base" "$out"
.venv/bin/python -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs "$base" "$out"
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.virtual_lookup_soak --setters --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-setter-control/candidate --output build/setter-switch.json
```

### 独立构建和陷阱时的栈状态

初版无开关构建 24a07fcb9ca6 已废弃。0x6d64f0 和 0x6d6552 遇到不可读取的虚表槽时，它比基准提前把 ESP 减了 8。即使两边都抛出越界陷阱，异常后的寄存器也须相同。修正版在这两个入口用局部变量保存压栈位置，仍按原顺序写入两个参数，读取虚表槽成功后才发布 ESP。专项测试在两个地址明确检查异常时的 ESP 和栈内容。

新版 3bf9e7ce5856 不含运行开关，6,620 项专项对照通过，含 282 个相同陷阱。另通过 71,944 个单块、13,728 个双块、3,484 个查表和 30 个虚调用对照。[分块加载复验](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-3bf9e7ce5856-local.json)使用本地模拟缓存、真实解码、编译和实例化。冷启动 17,605,824 字节，热索引 19,904 字节，另有解码器 60,900 字节。从 d8300c31d256 升级复用 117 / 125 块，下载量 1,205,178 字节，较 e498f94dc7f1 从同一基线升级增加 620 字节。未测远端网络。

```sh
.venv/bin/python -m tools.perf.virtual_setter --output build/fps-setter-retry/candidate
set -eo pipefail
base=build/fps-stack-single/candidate
out=build/fps-setter-retry/candidate
node tools/perf/setter_batch.mjs "$base" --single "$out" 3bf9e7ce585665e3156d59610e007e82ce55ac9bfbc80da93fe90417a2ae89fd
node tools/perf/lookup_batch.mjs "$base" "$out" --single 3bf9e7ce585665e3156d59610e007e82ce55ac9bfbc80da93fe90417a2ae89fd
node tools/perf/virtual_entries.mjs "$base" "$out"
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs "$base" "$out"
.venv/bin/python -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs "$base" "$out"
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-setter-retry/candidate --stream
```

### 修复版与数学模块组合

[独立 60 秒转镜](../reports/tes4-1.0.228-cb6aa2fb/math-time-1920x1080-3bf9e7ce5856-local.json)使用同一套场景、显示器与存档，启用 `--setters --math`。1,892 个间隔为 **31.52 FPS**，平均帧时间 31.73 ms，最差 10 秒为 30.9 FPS。前后窗 P95 为 34.5 / 34.7 ms、P99 为 44.1 / 47.0 ms，最慢 1% 折算 18.39 / 13.92 FPS。共有 11 个间隔超过 50 ms，两个超过 100 ms。第 938 帧是检查点后的第一个间隔。第 1,532 帧的 120.6 ms 只有 0.5 ms 主动让出，没有显式等待。音乐 62 包，欠载计数为零。

[查表与数学模块](batch-coverage.md#数学与常量组合独立计时)单跑 31.75 FPS。两轮只各启动一次，不能据此认定回退原因。当前保留两条显式选项以便复测，优先用 `--lookup --math`。同一配置的本地 HTTP 服务实收脚本、主模块及四项执行对照已验证。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-setter-retry/candidate --output build/setters-math-time.json --math --timing --setters
.venv/bin/python -m tools.perf.check_compact_sidecar --setters --math --build build/fps-setter-retry/candidate
```
