# 室外步行 CPU 自耗时

[测量结果](../reports/tes4-1.0.228-cb6aa2fb/walk-cpu.json)用 723 区单入口
`6b26739e`。现有退役块探针能看到频率，但一个极短的取值函数和一个完整的浮点运算块
会各算一次。这次额外记录 V8 正在执行哪一个函数，只统计栈顶，各项互斥。

## 采样窗口

Node 25.6.0，模拟显示，独立进程读取同一份闸门快存。每次核对室外到达、
24 次前进轮询和停步。44 个间隔中跳过前 4 个。第 4 和第 44 次 Present 后
读取当前线程 CPU 时间。通过进程内 inspector 在相同边界启停采样，无调试端口。
首次间隔采样设置为 100 µs，中间单独采集退役块分布，再跑关闭采样的对照和
173 µs 复测。主线程计时不含启动和导出 profile 的操作。

| 每间隔 ms | 100 µs | 关闭 | 173 µs |
|---|---:|---:|---:|
| 总墙钟 | 54.454 | 49.762 | 55.740 |
| 线程 CPU | 53.838 | 49.101 | 54.991 |
| run、dispatch 等入口路由 | 6.685 | — | 6.506 |
| unit 冷区单元 | 4.272 | — | 4.285 |
| zone 热区函数 | 14.966 | — | 15.789 |
| fn 冷区译块 | 7.050 | — | 7.715 |
| 其他游戏 Wasm | 0.186 | — | 0.196 |
| JS，含 trace | 19.417 | — | 19.545 |
| 其他引擎及 GC | 1.262 | — | 0.954 |

两次分别有 14166 和 8418 个非 idle 样本。分项按非 idle 样本占比分摊线程
CPU 时间。采样本身、不同移动距离及并发负载均有影响，不能用分项推算 Chrome FPS。
与关闭采样相比线程时间多 9.6% 和 12.0%。trace.mjs 自身分别约 4.84 和 5.51 ms。
zone 内部包含分支与状态读写，无法把整个区间的时间归给单个 PC。
报告 top 数组为类别、名字、前半样本数、后半样本数。两次采样间隙超过 1 ms 的
次数分别为 1 和 4。

## 短函数的实际量级

另一个进程对 43 个行走间隔按平均每 128 块抽一次，收集 731780 个源和后继样本。
把有 CALL 入边且单个冷块以普通 RET 结束的入口按生成源码筛选。表中频率按源块
样本数乘 128 除 43。CPU 估算只统计能直接匹配 fn 名字的样本，未把路由时间
或相邻热区成本分给它们。hits 列按 100、173 µs 顺序记录。

| 形态 | 入口数 | 估计访问/间隔 | 自耗时 ms |
|---|---:|---:|---:|
| 仅寄存器和标志运算，另有 RET | 77 | 20111 | 0.099 / 0.052 |
| 显式读取，无写入辅助函数 | 69 | 18093 | 0.114 / 0.124 |
| 浮点及显式写回 | 13 | 2289 | 0.285 / 0.359 |
| 浮点及整段复制 | 2 | 1283 | 0.281 / 0.294 |

0x6e2710、0x818730、0x7a3c10 是前三个寄存器候选，0x41fca0、0x69d5c0
是最频繁的两个只读取值候选。单个短函数常没有采到栈顶，不能视为零成本。
直接并行这些调用可节省的计算量很小，还必须保留返回地址、寄存器和读取顺序。
0x716f30 和 0x6c6580 两个单块浮点函数在两个周期都位列前排，但都有写入。
它们依赖 x87 控制、标志、精度、NaN 规范化和地址别名，未证明相邻调用间无依赖。
静态形态仅用于排序，不能据此并行执行或替换。

两个路由层合计约 10.8 至 11.0 ms。10725 个非热区入口贡献 68935 个退役样本，
折合约 20.5 万次冷块访问/间隔。按前半样本频率选择 512 个无槽位冲突的入口，
在后半样本覆盖 17517 / 32586 次冷块访问。这个比例不代表能省掉同等比例的路由时间。

复测需要与[热区分派对照](unit-table.md)相同的本地镜像、检查点 key 和源快照。
报告只包含汇总和入口列表。完整调用栈、原始 PC 序列和来宾数据不会写入报告。

```sh
node --test tests/perf/walk_cpu.test.mjs
.venv/bin/python -m unittest tests.test_walk_cpu
.venv/bin/python -m tools.perf.walk_cpu --from-wasm "$key" --source build/fps-wide/source \
  --build build/fps-wide/candidate --output build/walk-cpu.json
```

## 冷块精确地址表

[配对结果](../reports/tes4-1.0.228-cb6aa2fb/walk-cold-route.json)使用独立双入口
`a1620eb6`，原版与实验共用同一份 723 区代码和 381 个单元。唯一变化的对象是
driver.cpp.o。正常热区查找未命中后，实验驱动按 PC 乘法哈希读取 8192 槽、
共 64 KiB 的只读表。槽值同时含完整地址和序号，精确匹配后直接调用原 fn 函数。
空槽、冲突、未选中的入口仍由原页分派器处理。原预算、停点、异常及每个译块的
代码均不变。未截断短函数，也未并行化来宾逻辑。

生成时对照原 driver 和源码映射摘要，验证每个目标都在源码映射中且不是已选热块。
占用相同槽时，优先前半训练样本更多的入口，同频选较低地址。
本机 C++ 测试用标签替代译块，遍历 0x401000 至 0x9dd94b 全部 6146380 个地址，
确认只有指定的 512 个入口会调用相应目标。另验证零地址和最大地址均回退。

```sh
src=build/fps-wide/source
plan=reports/tes4-1.0.228-cb6aa2fb/walk-cpu.json
out=build/cold-pair
.venv/bin/python -m unittest tests.test_cold_route tests.test_walk_cpu tests.test_unit_table tests.test_page_dispatch
.venv/bin/python -m tools.perf.cold_route "$src" "$plan" "$out" --cache build/obj-cache
node tools/perf/value_budget.mjs "$out" "$src" AB
node tools/perf/zone_state.mjs "$out" "$src"
node tools/perf/unit_table.mjs "$out" "$src" AB
node tests/perf/defer_state.mjs "$out"
for order in AB BA AB BA AB BA; do node tools/perf/cold_route.mjs "$out" "$plan" "$order"; done
for order in ABBA BAAB BAAB ABBA; do
  .venv/bin/python -m tools.perf.paired_walk run --build "$out" --order "$order" \
    --from-wasm "$key" --output "$out/$order-$RANDOM.json"
done
```

### 命中与回退短测

专项测试每轮 2342 次差分，包括 0 至 64 块预算拆分、返回、动态宿主停点、
非法和未映射地址、两次真实越界陷阱。另通过 964 次预算和动态返回、
4922 次区内路径、1434 个分散 RET、4096 次状态和故障检查。
短测计时每批执行 65536 个普通返回，每进程预热 12 批后交替 21 批。
bench 数组为原版、实验，单位 ms，以下取六进程中位数。

| 人工输入链 | 原版 | 实验 | 较快进程数 |
|---|---:|---:|---:|
| 三个寄存器函数 | 1.000 | 0.267 | 6/6 |
| 两个只读函数 | 0.695 | 0.346 | 6/6 |
| 五者交错 | 0.528 | 0.296 | 6/6 |

未命中有代价。另一次独立进程短测的 12 个冷区 RET 为 0.521 → 0.564 ms，
12 个热区空洞为 0.811 → 0.855 ms，不能只按命中样例推算整帧。

### 实际室外回放

原版 B、实验 A。每次 44 个行走间隔，略去仅运行 B 的 4 个及首次交替组的
4 个，余下 36 个间隔分为 9 组。每组比较两次 A 与两次 B 的均值。
各轮每版 18 个间隔，P95 取升序第 18 个。原版 → 实验，单位 ms。

| 顺序 | 平均 | P50 | P95 | 实验较快组 |
|---|---:|---:|---:|---:|
| ABBA | 55.983 → 53.560 | 55.921 → 51.596 | 64.148 → 68.281 | 8/9 |
| BAAB | 50.049 → 48.228 | 47.670 → 48.666 | 60.273 → 53.024 | 7/9 |
| BAAB | 50.477 → 49.495 | 49.763 → 47.584 | 61.099 → 57.385 | 7/9 |
| ABBA | 51.727 → 50.965 | 50.443 → 49.182 | 58.714 → 71.275 | 8/9 |

四次均通过 24 次前进轮询与停步验证，同机有长时间的 Node 营地回放。
合并后每版 72 个间隔，均值 52.059 → 50.562 ms，P50 为 51.061 → 49.263 ms，
P95 为 61.323 → 60.128 ms。入口 4316719 → 4318844，绘制 52137 → 52135。
36 组中 30 组有改善，组内平均节约中位数 1.395 ms。多去掉一组仍有 26/32
改善，平均节约 1.439 ms。保留首次交替组，均值 52.930 → 52.061 ms，
但 P95 为 62.572 → 68.281 ms。两次 ABBA 的最长帧也均变慢。
这些 Node 结果支持复核单入口的浏览器表现。均未达到 16.67 ms 预算。

### 单入口 Chrome 复验

[WebGPU 实绘记录](../reports/tes4-1.0.228-cb6aa2fb/walk-chrome-ee3becf895f5-local.json)
使用冻结的 JS 模块组 228e39ea 和独立临时用户目录。候选 `ee3becf8` 的
384 个对象中仅 driver.cpp.o 与 723 区原版不同。导出列表相同，未增加试验入口。
通过 25 项 Python 检查、112 项 post-window 夹具和[上轮单入口差分](unit-table.md)
的 11466 项路径、预算与 RET 比较。

```sh
trial=build/cold-single
.venv/bin/python -m tools.perf.cold_route "$src" "$plan" "$trial" --single --cache build/obj-cache
.venv/bin/python -m tools.perf.unit_chrome --baseline build/fps-wide/candidate --candidate "$trial" \
  --from-wasm "$key" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output "$trial/chrome.json"
```

按启动顺序列出每次 44 个行走间隔，时间为 ms，P95 取升序第 42 个间隔。

| 构建 | 缓存 | 平均 | FPS | P50 | P95 | 最长 | 可编程绘制 | 移动距离 |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| 6b26739e | 冷 | 44.655 | 22.39 | 44.6 | 51.5 | 55.6 | 30181 | 99.929 |
| 6b26739e | 暖 | 45.811 | 21.83 | 44.7 | 52.4 | 81.2 | 29962 | 106.464 |
| ee3becf8 | 冷 | 46.161 | 21.66 | 44.5 | 59.5 | 64.3 | 29976 | 107.817 |
| ee3becf8 | 暖 | 46.052 | 21.71 | 44.0 | 54.2 | 73.8 | 30097 | 108.718 |

四次均通过读档、场景、画面、24 次前进轮询和停步检查，音乐调度欠载为零。
候选中位间隔分别短 0.1 和 0.7 ms，但平均间隔长 1.506 和 0.241 ms，
P95 分别长 8.0 和 1.8 ms。两侧先后运行，另有 Node 路线负载，
实际移动距离不同。176 个间隔均超过 16.67 ms。
Chrome 没有复现 Node 的整段改善，保留原默认构建。

## Chrome 室外分派复核

[采样与对照](../reports/tes4-1.0.228-cb6aa2fb/walk-chrome-cpu.json)仍用
`6b26739e`，不改生成器、入口或试玩服务。每个设置启动独立验收端口和空白临时目录，
冷、暖两次独立进程共享该目录。通过专属匿名管道附加到室外 Worker，
不用 TCP 调试端口。仅在内存中的验收脚本第 4 和第 44 次行走 Present 后
用 `console.profile` 和 `console.profileEnd` 圈定中间 40 个间隔。
关闭采样时直跑原验收，既不改脚本也不附加。六次均须通过实际加载、WebGPU 绘制、
画面、前进 24 次轮询和停步检查。测量顺序如下。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
for period in 100 0 173; do
  .venv/bin/python -m tools.perf.chrome_cpu --interval "$period" \
    --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
    --build build/fps-wide/candidate --output "build/chrome-$period.json" \
    --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
done
```

只计叶子样本，每个样本恰落一类。报告中 `hot` 每行依次是标签、
按样本序号均分的前半和后半命中数。Chrome 没有这里 Node 的线程 CPU 时钟，
以下百分数用游戏 Wasm 样本数做分母，不能直接乘未插桩帧耗推算节省时间。
`run` 包含预算、宿主停点、故障检查以及内联的 `region` 热区查表和跳转，
`dispatch` 是回退时的页选择。`unit` 还含冷区单元内分派，
`zone` 同时包含游戏运算和区内控制流，均不能整个算作可消除开销。

| 采样 µs | 启动 | Worker 样本 | 游戏 Wasm 样本 | run % | dispatch % | 合计 % | zone % | unit % | fn % |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 冷 | 16858 | 10802 | 12.81 | 5.72 | 18.53 | 45.97 | 12.96 | 21.93 |
| 100 | 暖 | 16360 | 10731 | 13.07 | 3.82 | 16.89 | 45.64 | 11.72 | 25.24 |
| 173 | 冷 | 8862 | 5706 | 13.25 | 5.45 | 18.70 | 46.07 | 12.08 | 22.47 |
| 173 | 暖 | 8791 | 5593 | 12.73 | 4.04 | 16.77 | 45.56 | 11.50 | 25.57 |

Chrome 159 中路由占全部 Worker 样本 10.67% 至 12.04%，以游戏 Wasm
为分母时略低于上面的 Node 20.16% 和 18.86%。仅优化回退 `dispatch`
覆盖不到 `run` 的热区分派成本。四次排名前六的区均为 `0x717000`、
`0x933a00`、`0x934400`、`0x6dfe00`、`0x6d8000` 和 `0x41cc00`，
合计仅占游戏 Wasm 的 8.83% 至 9.42%。应优先查找多个区共有的控制流或
状态读写，单个热区或路由都不足以填平帧预算缺口。

| 采样 µs | 启动 | 40 间隔均值 ms | 第 5 间隔 ms | 后 39 间隔均值 ms | 40 间隔可编程绘制 | 前进距离 |
|---|---|---:|---:|---:|---:|---:|
| 100 | 冷 | 61.380 | 313.1 | 54.926 | 27334 | 141.278 |
| 100 | 暖 | 60.227 | 321.6 | 53.526 | 27163 | 137.706 |
| 关闭 | 冷 | 47.060 | 48.0 | 47.036 | 27301 | 108.386 |
| 关闭 | 暖 | 47.340 | 47.4 | 47.338 | 27465 | 110.198 |
| 173 | 冷 | 54.990 | 261.7 | 49.690 | 27341 | 135.231 |
| 173 | 暖 | 55.930 | 309.2 | 49.436 | 27190 | 131.168 |

四次开启采样后第一个间隔均超过 260 ms。这一间隔含采样启动成本。
保留它计入整段，同时单列其后 39 个间隔。采样窗口与 40 间隔计时总和
差值均小于 1 ms。按实际时间推进使移动距离不同，同机并发负载也未隔离。
因此这里只比较归因的稳定性。关闭采样的 80 个间隔中最短也有 40.7 ms，
没有达到 16.67 ms。无默认配置变更。

## 区函数内的稀疏分支

[私有配对试验](../reports/tes4-1.0.228-cb6aa2fb/walk-zone-index.json)
在更新后的 723 区 `be6dc3f5` 上保留外层选择和原有区内连边。
仅改有至少 5 个入口的 380 个区，共 4121 个入口。原来的稀疏地址 switch
改为按地址低 9 位查区内编号，再用连续编号分支。构建前验证外层路由和每个入口。
逐字节核对全部 194560 个偏移对应的 PC，空洞编号 0 回退冷分派。
其余区共用原函数。配对模块 `9415afc2` 中 A 是 `run_prefix`，B 是 `run`。

```sh
.venv/bin/python -m tools.perf.zone_index build/fps-wide/source build/ord --cache build/obj-cache
node tools/perf/zone_state.mjs build/ord build/fps-wide/source
node tools/perf/value_budget.mjs build/ord build/fps-wide/source BA
node tools/perf/unit_table.mjs build/ord build/fps-wide/source
node tools/perf/cold_route.mjs build/ord reports/tes4-1.0.228-cb6aa2fb/walk-cpu.json
```

四项差分分别通过 4922、964、1434 和 2342 例。沿用上文的 Node
`paired_walk run`，并行有其他回放。每轮前四个间隔只运行 B，再略过首个交错组，
其后 9 组比较每组两次 B 与两次 A。每版 18 个间隔，单位 ms。

| 顺序 | B → A 均值 | B → A 中位数 | B → A 最大值 | A 较快组 |
|---|---:|---:|---:|---:|
| ABBA | 63.896 → 63.068 | 61.605 → 57.694 | 86.529 → 107.634 | 6/9 |
| BAAB | 57.503 → 57.268 | 56.693 → 57.245 | 69.586 → 63.188 | 4/9 |

组内节约中位数分别为 1.716 和 −0.291 ms，合并 P95 从 84.822 增至
88.981 ms。两次前进距离分别为 232.094 和 161.933，负载有差异。
证据不足以支持默认启用，未做单入口 Chrome 测试。

## 热区读写的固定基址

[另一次配对试验](../reports/tes4-1.0.228-cb6aa2fb/walk-zone-arena.json)
独立于区内入口索引。原始译块在写入后会重新读取 `g_mem`。A 仍执行原来的
723 区，直接引用同一片固定内存。仅 A 的私有头文件使用
`RECOMP_STATIC_GUEST_ARENA`，整数、浮点与原子访问均先用 32 位
`uintptr_t` 加地址，再转成指针。保留监视、脏区、故障和预算逻辑。
原版 B 和全部冷区仍用 `g_mem`。这一试验依赖驱动不改址，未覆盖损坏
`g_mem` 指针本身的越界写入。

直接用静态数组指针做加法时，Wasm 内存指令的常量偏移可能把原来的地址回绕
变成越界陷阱。16 个 RET 各测 12 个栈地址，最初有 48 次差异，弃用该版本。
显式整数加法的 `553b5acd` 通过全部 192 个边界用例和上节四项差分。
另对该构建按 `recomp_store_hooks` 反汇编核对监视和脏区字段位置，
测试 4 种开关组合，包括写入后触发监视陷阱。为防误写，此项检查只对
该摘要执行。用 llvm-objdump 符号表加总区函数体，B 为 2032678 字节，
A 为 2000419 字节。

```sh
.venv/bin/python -m tools.perf.zone_index build/fps-wide/source build/arena-pair --cache build/obj-cache --arena
node tools/perf/zone_offsets.mjs build/arena-pair build/fps-wide/source
for order in ABBA BAAB; do
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" \
    --build build/arena-pair --order "$order" --output "build/arena-$order.json"
done
```

沿用相同 Node 分组与并行负载限制。每列单位为 ms。

| 顺序 | B → A 均值 | B → A 中位数 | B → A 最大值 | A 较快组 |
|---|---:|---:|---:|---:|
| ABBA | 55.377 → 54.227 | 53.694 → 53.114 | 73.000 → 65.462 | 4/9 |
| BAAB | 65.020 → 63.082 | 64.804 → 62.870 | 95.129 → 80.805 | 6/9 |

每版 36 个间隔，均值 60.198 → 58.655 ms，中位数 57.213 → 57.144 ms，
P95 为 77.819 → 71.613 ms。两版绘制总数仅差 1 次，但前进距离在两轮间
从 161.378 变为 196.391。18 组里最大两组节约 11.853 和 13.904 ms，
占组内净差总和 27.789 ms 的 92.7%。余下 16 组平均仅节约 0.127 ms。
不能确认稳定收益，未改默认配置，未跑 Chrome。

## 矩阵与向量的 x87 临时值

Chrome 四次采样中 `0x717000` 均居前六。该区含三个入口，合计仅占游戏
Wasm 约 1.6% 至 2.0%。[本次试验](../reports/tes4-1.0.228-cb6aa2fb/walk-zone-matrix.json)
只替换 `0x7170c0` 和 `0x717120` 的区内实现。两者均在一个块中完成
9 次乘法和 6 次加法。A 把临时结果留在局部变量，每个运算仍按原顺序调用
`fx87`。最后一次性写回四个用过的物理槽，包括已弹出的值、整数标记及空标签。
保留控制字、状态字、逐次舍入、输出次序和返回前再读返回地址的行为。
写入前读取全部输入，允许输出与矩阵、向量和返回栈重叠。遇到非有限输入、
监视、脏区、低地址和范围异常，交回原区函数。未改块预算、冷区或其他热区。

`81406a61` 配对构建独立复建得到相同 Wasm 摘要。通过 25150 组 CPU 和内存差分及 8 组写监视和脏区检查。
覆盖 8 个 TOP、16 种精度与舍入组合、非有限数、上溢、下溢、非对齐别名、
越界、预算切分、宿主停点和错误返回。浮点写入照常更新脏区，无整数写监视陷阱。
以下短测每批 65536 次独立 `run(1)`，每侧预热 6 批、计时 21 批，
取 5 进程各自中位数的中位数。两条路径在所有进程均缩短。

| 入口 | 原版 ms | A ms | 每次差值 ns |
|---|---:|---:|---:|
| 0x7170c0 | 3.278 | 2.051 | 18.72 |
| 0x717120 | 3.240 | 2.167 | 16.38 |

Node 室外配对仍按每次 9 组、每版 18 个步行间隔比较。主线有并发工作，
前进距离分别为 155.845 和 174.131。

| 顺序 | B → A 均值 ms | B → A 中位数 ms | B → A 最大值 ms | A 较快组 |
|---|---:|---:|---:|---:|
| ABBA | 53.942 → 53.999 | 53.201 → 52.343 | 60.486 → 64.855 | 3/9 |
| BAAB | 64.592 → 76.236 | 63.029 → 63.979 | 87.591 → 273.961 | 2/9 |

两版记录的绘制均为 25767 次。合并 P95 从 73.877 增至 79.748 ms。
即使去掉有 273.961 ms 长帧的整组，均值仍是 58.360 → 58.910 ms。

额外的计数构建 `f6f5bc75` 独立执行 ABBA，不计入耗时比较。
记录全部 20 个 A 间隔，两个入口分别走新路径 44976 和 28558 次，
均无回退。用每间隔次数乘短测的单次差值，量级约为 0.042 和 0.023 ms。
实际游戏在 Wasm 内分派，短测由 JS 逐次进入，两者的调用方式、数据和缓存状态不同。
这只是估计可覆盖的量级。局部收益没有转化为稳定帧率提升，默认配置保持不变。

复验时 `key` 取上文的闸门检查点摘要。两次构建使用各自的新目录。

```sh
.venv/bin/python -m tools.perf.zone_index build/fps-wide/source build/matrix --cache build/obj-cache --matrix
node tools/perf/zone_matrix.mjs build/matrix
for order in ABBA BAAB; do
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" \
    --build build/matrix --order "$order" --output "build/matrix-$order.json"
done
.venv/bin/python -m tools.perf.zone_index build/fps-wide/source build/matrix-count --cache build/obj-cache --matrix --counts
node tools/perf/zone_matrix.mjs build/matrix-count
.venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" \
  --build build/matrix-count --order ABBA --output build/matrix-count.json
```

## 1,439 区点积版持续转镜的 Chrome 样本

[独立采样记录](../reports/tes4-1.0.228-cb6aa2fb/soak-cpu-0f8d6e443928-173.json)来自 `0f8d6e44`，Chrome 159 无头 WebGPU、原始 Wasm、640×480，重启自动存档后完成步行及 60 秒转镜。只在两个 30 秒段各自约 10 至 25 秒时采集游戏 Worker 的 V8 栈顶，避开检查点读回和首次加载。Profiler 请求间隔 173 µs，实际到达次数见表，每个样本只计一类。采样会影响运行速度，正式帧率应看[关闭采样的运行](audio-window.md#120-秒无模拟限速复测)。

| 指标 | 首段 | 次段 |
|---|---:|---:|
| 起止帧号 | 296–710 | 1,155–1,564 |
| 帧间隔数 | 414 | 409 |
| 可编程绘制数 | 301,644 | 299,696 |
| 样本 | 55,305 | 55,299 |
| zone 热区 | 43.24% | 43.39% |
| run、dispatch 等分派 | 12.78% | 12.60% |
| fn 冷块 | 6.04% | 6.10% |
| unit 入口 | 3.79% | 3.98% |
| 其他游戏 Wasm | 0.30% | 0.29% |
| JS | 24.13% | 23.37% |
| 引擎、GC、空闲 | 9.71% | 10.26% |

两个时段的前六名热区相同，顺序略有变化。下表给出独占样本数。每个热区包含多个入口，不能直接把全部样本归给某一条指令。

| 热区 | 首段 | 次段 |
|---|---:|---:|
| 0x006dfe00 | 905 | 817 |
| 0x00717000 | 857 | 801 |
| 0x00933a00 | 820 | 869 |
| 0x0041cc00 | 737 | 695 |
| 0x006d8000 | 735 | 723 |
| 0x00934400 | 632 | 638 |

六区合计各约占全部样本的 8%。下轮应优先看跨多个区域的共性开销。单个冷块最多只有 15 和 19 个样本。分派各占游戏 Wasm 样本的 19.32% 和 18.98%。JS 首位为 `startup.mjs`，另有 `programmable.mjs`、`runtime.mjs` 及调度器。验收代码 `exterior_soak.mjs` 和 `menu_input.mjs` 也出现在栈顶。自动菜单回调跟踪已停用，但其入口仍转调真实 `w.run`。手动试玩不经该包装，不能将它的所有样本都视为可节省的游戏开销。

```sh
work=$(mktemp -d)
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.soak_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --interval 173 --build build/fps-dot-single/candidate --output "$work/soak-cpu.json"
```

[采样工具](../tools/perf/soak_cpu.py)只连接自己启动的临时 Chrome 的私有管道，不开启 TCP 调试监听。临时启动器和采样日志在结束后删除。输出保留组别与热点汇总，未保留原始栈和本地资源路径。

## 栈合并版日常转镜的完整译块样本

[普通帧计数](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)使用 1.0.228、`d8300c31d256`、Chrome 159 WebGPU 640×480，在出门、存档、重启和移动后转镜 60 秒。两个窗口按时间分开，不把同一帧的样本拆到两组。仅计完整帧，排除超过 80,000 次驱动进入的帧。期间静音音乐欠载为零。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.ordinary_blocks --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/ordinary-blocks.json
```

[探针](../tools/perf/ordinary_blocks.mjs)以平均 512 块的几何分布拆分执行预算，在内部采样边界继续执行。不会人为交还调度器。分割预算可能影响已有循环优化，探针也有额外成本，故不报告该轮 FPS。计数按 PC 顺序完整保留，使用[源映射核验](../tools/perf/ordinary_blocks.py)，只用前一窗口决定是否选入。

| 窗口 | 完整帧 | 排除帧 | 进入驱动次数 | 样本 | 现有 9,042 块覆盖 | 现有热区外 | [长帧 559 块](stack-spike.md)命中 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 5–20 秒 | 398 | 1 | 24,010,077 | 1,506,432 | 97.64% | 35,601 | 2,043 |
| 35–50 秒 | 394 | 1 | 23,769,943 | 1,540,393 | 97.82% | 33,596 | 1,763 |

共采到 18,889 个不同译块。长帧选出的 559 个块中仅 91 个在普通窗口出现，58 个在两窗都有计数。后窗的 1,763 个样本只占总样本的 0.114%。按[长帧体积限制选址](../tools/perf/spike_subset.py)默认 12 区、25% 冷函数体积上限选择的 149 个块，普通帧分别只命中 95 和 62 次。把普通帧训练阈值定为 32 次时选出 25 区的 62 个冷块，在后窗命中 4,667 次。即使全部命中，也只覆盖总样本的 0.303%。

更值得调查的是已热的区。按 512 字节聚合，`0x714c00` 两窗分别有 140,010 和 138,077 个样本，已经使用循环加速。`0x6dfe00` 共 107,532 和 106,919 次，包含此前的查表路径。`0x86cc00` 则由 31,003 增至 70,220 次，其中 `0x86cc50 → 0x86cc54 → 0x86cc5f → 0x86cc61` 四个入口在后窗各出现约 1.58 万次。这段链表遍历可检查能否一次执行多次未命中，仍保留预算、匹配、末项和异常出口。各入口的独立计数不代表实际转移次数，也不等于独占 CPU 时间。

## 栈合并版 1080p 采样

[双窗口结果](../reports/tes4-1.0.228-cb6aa2fb/soak-cpu-173-1920x1080-d8300c31d256.json)采用 1.0.228、Chrome 159、栈合并版 `d8300c31d256`，在可编程常量暂存优化前录制。每个 30 秒窗口的第 10 至 25 秒对游戏 Worker 做独占栈顶采样，保留各 JS 模块中命中最多的函数声明行，不记录原始栈、URL 或函数名。初始化阶段有短时 Node 微测，转镜时已结束。重启后音乐欠载为零。

| 指标 | 257–596 帧 | 979–1316 帧 |
|---|---:|---:|
| 间隔数 | 339 | 337 |
| 可编程绘制 | 283,229 | 283,493 |
| 总样本 | 66,158 | 67,002 |
| 热区 zone | 45.18% | 45.05% |
| 分派 router | 12.60% | 12.68% |
| JS | 22.89% | 22.24% |
| 采样中平均间隔 ms | 44.28 | 44.55 |

共同的高频热区为 `933a00`、`6dfe00`、`717000`、`6d8000`、`41cc00`、`934400`。JS 入口中 `startup.mjs` 的 handle 分别有 1,975 和 1,951 次，`programmable.mjs` 的 draw 为 1,045 和 1,088 次，常量打包为 646 和 659 次。自动化菜单和转镜代码也在样本中。采样改变执行速度，不能与关闭采样时的帧耗直接比较。分派占比值得专项检查，但即使完全消去这部分成本，仍需同时优化热区内执行和宿主开销。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.soak_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --resolution 1920x1080 --output build/soak-cpu-hd.json
```

## 普通帧中主热区以外的分派

[筛选器](../tools/perf/ordinary_tier.py)复用[栈合并版的普通帧记录](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)，先核对原版 1.0.228、源映射摘要和 9,042 个已加速译块。仅用前窗决定门槛内的候选地址，再看后窗 394 帧的 33,596 个主区外样本。按每 512 个执行块抽一个的期望值估算每帧覆盖量。假设新分派的额外开销为零，目标每帧省 2 ms，最后一列给出每次命中平均需要节省的时间。

| 前窗至少命中 | 译块 | 512 B 区 | 后窗命中 | 有同区候选后继 | 估计覆盖块/帧 | 需节省 ns/块 |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 9,240 | 1,748 | 30,239 | 12,047 | 39,295 | 50.90 |
| 2 | 5,657 | 1,404 | 26,418 | 9,659 | 34,330 | 58.26 |
| 4 | 2,556 | 856 | 20,616 | 6,831 | 26,790 | 74.65 |
| 8 | 926 | 400 | 14,119 | 4,260 | 18,348 | 109.01 |
| 16 | 249 | 129 | 7,947 | 2,845 | 10,327 | 193.67 |
| 32 | 62 | 25 | 4,667 | 1,933 | 6,065 | 329.78 |

同区候选只看分支、直接跳转、顺序执行和 switch，排除调用后的返回地址。每个源样本最多计一次，未观测是否真的跳到该目标。最低门槛下，候选数已超过整个主热区，约 40% 的后窗命中有上述同区候选后继。新增代码也会占用下载、编译和指令缓存预算。

建议先试门槛 4 的独立次级路由，仅在原热区未命中时进入。对照原分派，测量命中及未命中的实际开销、压缩后新增字节和 1080p 转镜帧时间。差分应覆盖精确 PC、剩余预算、上一条 PC、异常和宿主出口。当前数据来自早期 640×480 记录，不能直接套用到新版 1080p。未更改玩家构建。

```sh
.venv/bin/python -m tools.perf.ordinary_tier
.venv/bin/python -m unittest tests.test_ordinary_tier tests.test_ordinary_blocks
```
