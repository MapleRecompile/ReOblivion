# 室外热区与冷区共用分派表

[上一次按调用点合并](state-access.md)在实机常走的相等分支上，折算每间隔约 0.12 ms。
这次针对所有走到外层分派的 PC，测试能否少查一次页表，同时避免区内空洞先进入热函数。
[逐轮记录](../reports/tes4-1.0.228-cb6aa2fb/walk-unit-table.json)均为 Node 模拟显示。
未切换默认构建，未测浏览器。

## 两种布局

保留 723 个区域函数与 381 个原始单元的完整入口检查。
原版先按 512 字节区号找热函数。未命中再查 4 KiB 冷页及页内单元边界。
实验版用同一个 512 字节桶，一次读取两个编号。12005 桶中 340 桶跨单元，
这些桶的冷路径仍交原分派。只有 driver.cpp.o 改变，两个入口共用其余 383 个对象。
同一热函数和单元只需编译和预热一次。驱动入口本身仍有首次执行开销。

* exact，f97c43a4。高低各 16 位记录冷、热编号。非零热编号再查 512 位的精确入口图。
  只有对应位有效才调用热函数。两张表的元素合计 94292 字节。
* packed，47fa267d。高低各 12 位记录冷、热编号，中间 8 位标出每个 64 字节片段
  是否含热入口。表元素共 48020 字节。空片段直接走冷路径，有入口的片段仍可能热区未命中。

在 0x401000 至 0x9dd94b 的 6146380 个地址上逐字节核对每个非零冷编号与
原单元边界二分查找结果。原有热区跨度共 370176 字节，packed 保留 129984 字节，
exact 精确包含 5052 个入口。两者均未漏掉热入口。
另试过直接用函数指针表，反序单轮中 65536 次热 RET 耗时 0.337 → 0.771 ms，
混合 RET 为 0.568 → 0.784 ms，筛选后弃用。

## 路径差分与短测

每版都通过 964 次预算和各种出口、4922 次译块及预算切点、3293 次查表路径、
4096 次状态和故障比较，其中有 128 次真实越界陷阱。
另按固定种子打乱全部匹配的简单 RET，逐步核对 1434 个地址的完整 CPU 字节和最后 PC。

下表按每次 65536 个 RET，或 65536 次查找路径，列出六进程耗时中位数，单位 ms。
每进程先预热六轮、交替测 21 轮。原版 → 试验。两次构建各有自己的原版基线。
value 和 shuffle 的 ms 数组顺序为原版、试验。zone 与室外回放的 A 为试验，B 为原版。

| 路径 | exact | packed |
|---|---:|---:|
| 热区 RET | 0.331 → 0.371 | 0.351 → 0.634 |
| 区内空洞 RET | 0.855 → 0.612 | 0.954 → 0.704 |
| 冷区 RET | 0.516 → 0.414 | 0.520 → 0.419 |
| 三者交错 RET | 0.547 → 0.458 | 0.559 → 0.463 |
| 打乱 88 个区内空洞 RET | 3.464 → 2.107 | 4.492 → 2.321 |
| 打乱 1330 个冷区 RET | 7.433 → 6.424 | 7.999 → 7.519 |
| 0x6dff70 查找命中 | 1.126 → 1.168 | 1.135 → 1.151 |

两版的热 RET 均为六次更慢，三者交错均为六次更快。不同基线耗时差别较大。
测量时有其他同机工作，短测与 Node 加载重叠。短测不能代替实际路线。

## 同进程室外回放

沿用 [此前交替试验](performance.md) 的统计窗口。每个进程 44 个行走间隔，
起始 4 个只用 B，随后按指定顺序交替 10 组。先略去首次交替组，
余下 9 组每组比较两个 A 与两个 B 的平均。每行每版各 18 个间隔，P95 取第 18 个。

| 布局与顺序 | 平均 ms | P50 ms | P95 ms | A 较快组 |
|---|---:|---:|---:|---:|
| exact ABBA | 60.746 → 59.886 | 59.812 → 59.683 | 78.963 → 81.298 | 7/9 |
| exact BAAB | 55.208 → 54.742 | 53.328 → 52.813 | 65.232 → 62.814 | 6/9 |
| packed ABBA | 54.286 → 53.955 | 53.270 → 53.444 | 63.830 → 62.494 | 7/9 |
| packed BAAB | 52.721 → 51.800 | 50.758 → 50.339 | 67.136 → 61.367 | 7/9 |

四个进程均通过 24 次前进轮询、松键及停步检查。
exact 合计平均 57.977 → 57.314 ms。若保留首次交替组，平均反向为 59.144 → 60.275 ms。

**优先复核 packed。** 两轮合计平均 53.503 → 52.877 ms，P50 为 52.647 → 51.525 ms，
P95 为 64.592 → 61.367 ms。两边入口 2164895 → 2165672，绘制 25831 → 25832。
组内平均节约的中位数为 0.535 ms。保留首次交替组，平均 55.157 → 54.335 ms，
15/20 组更快。再多跳过一组，平均 52.430 → 51.838 ms，12/16 组更快。
这支持在 Chrome 进一步测量 packed。短路径中仍存在热入口回退，
两个顺序的中位数变化方向也不完全一致。不能把这组 Node 数据当作实绘加速或稳定 60 FPS。

## 复测

在源快照所在卷创建临时目录。构建器为只读文件使用硬链接，
driver.cpp 和 manifest.json 单独创建。需要有效的检查点 key、REOBLIVION_IMAGE
和 Emscripten 环境，参见 [室外配对说明](performance.md)。

```sh
src=build/fps-wide/source
.venv/bin/python -m unittest tests.test_unit_table tests.test_page_dispatch tests.test_paired_walk
for mode in exact packed; do
  out="build/unit-$mode"
  .venv/bin/python -m tools.perf.unit_table "$src" "$out" --mode "$mode" --audit --cache build/obj-cache
  node tests/perf/defer_state.mjs "$out"
  node tools/perf/lookup_hit.mjs "$out" AB
  for order in AB BA AB BA AB BA; do
    node tools/perf/value_budget.mjs "$out" "$src" "$order"
    node tools/perf/zone_state.mjs "$out" "$src"
    node tools/perf/unit_table.mjs "$out" "$src" "$order"
  done
  for order in ABBA BAAB; do
    .venv/bin/python -m tools.perf.paired_walk run --build "$out" --from-wasm "$key" \
      --order "$order" --output "$out/$order.json"
  done
done
```

## 正常单入口的独立复验

`--single` 只替换 run 中的查找逻辑，保留现有导出。基线
`6b26739e` 和候选 `71c67ceb` 各有 384 个对象，
两版仅 driver.cpp.o 摘要不同。两者分别与 build/post 比较时均只有 driver.cpp.o 和
regions.cpp.o 变化。测试用的 Chrome 进程复用同一份冻结 JS 模块，冷暖启动共用临时
浏览器目录。每个构建使用独立的临时端口与目录。

复测命令如下。需要与上节相同的环境变量和 723 区快照。

```sh
base=build/fps-wide/candidate
src=build/fps-wide/source
trial=build/unit-single
.venv/bin/python -m tools.perf.unit_table "$src" "$trial" --mode packed --single --audit --cache build/obj-cache
node tests/post_window.mjs "$trial"
node --test --test-concurrency=1 tests/perf/*.test.mjs
for tool in walk_loops steady_paths scene_regions scene_loops cluster_paths; do
  node "tools/perf/$tool.mjs" "$base" "$trial"
done
node tools/perf/walk_loops.mjs --prefix "$base" "$trial"
node tools/perf/steady_wide.mjs "$base" "$trial" "$src" reports/tes4-1.0.228-cb6aa2fb/walk-wide.json
node tools/perf/unit_table.mjs "$trial" "$src" AB "$base"
.venv/bin/python -m tools.perf.unit_chrome --baseline "$base" --candidate "$trial" \
  --from-wasm "$key" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output "$trial/chrome.json"
```

单入口通过 112 项 post-window 夹具、68 项性能 Node 测试、58 项相关 Python
回归。与原版对照的路径、预算和区间检查共 10032 次，另有 1434 个 RET 单步检查。

[Chrome 159 WebGPU 记录](../reports/tes4-1.0.228-cb6aa2fb/walk-chrome-71c67ceb2d97-local.json)
的脚本组合摘要为 4b9a6b7a。按测试顺序，每次行走 44 个连续间隔，
P95 取升序第 42 项。各列耗时为 ms。

| 构建 | 缓存 | 平均 | FPS | P50 | P95 | 最长 | 可编程绘制 | 前进距离 |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| 6b26739e | 冷 | 47.545 | 21.03 | 46.10 | 55.3 | 59.7 | 29940 | 112.662 |
| 6b26739e | 暖 | 50.948 | 19.63 | 49.25 | 69.6 | 87.7 | 30200 | 130.116 |
| 71c67ceb | 冷 | 48.477 | 20.63 | 47.25 | 58.9 | 77.5 | 30097 | 114.772 |
| 71c67ceb | 暖 | 47.223 | 21.18 | 46.75 | 53.4 | 67.9 | 30091 | 112.946 |

四次均通过场景、读档、绘制、声音、24 次前进轮询和停步检查。
音乐调度欠载为零，176 个间隔中最快 40.6 ms，均超过 16.67 ms。
候选冷缓存下慢 0.932 ms，最长帧增加 17.8 ms。暖缓存下快 3.725 ms，
但前进距离短 13.2%。每种条件仅一轮，测试先后顺序和同机负载也可能影响结果。
Chrome 未能稳定复现 Node 的改善，继续使用原默认分派。
