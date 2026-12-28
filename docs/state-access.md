# 室外热区的 CPU 状态读写

[汇总](../reports/tes4-1.0.228-cb6aa2fb/walk-state-access.json) 用
`walk-steady.json`、`walk-wide.json` 的各 43 个行走间隔确定权重。
前 16 个 PC 分别占 23.28%、25.86% 的采样。只对这些热点所属的短路径建模。
未运行新的全游戏回放。

## 原始 Wasm 实际做了什么

在 723 区版 `6b26739e` 的临时副本，按 LLVM 指令偏移插入访存记录。
只跟踪区内指令，按字节判断读后再读或写后再读、未被使用就被全部覆盖的写。
辅助调用、切区、批量拷贝、可能陷阱的整数除法和取余都会清空活跃集。
strict 还在每次 guest 访存处清空。guarded 代表未来能预检整个范围、
排除监视和别名并保证精确故障出口时的机会，不能直接据此消除写入。
所有统计都是执行轨迹上的候选。即便一条写无人读，分支也可能直接使用
同一局部计算的值。预算出口、故障、动态跳转、路径汇合都要求另做静态证明。

* 0x6d8100 的 24 块路径实际写出 128 次算术标志。strict 可见 40 次覆盖，
  guarded 122 次。23 次区内 EIP 重读均可见先前写入。
* 0x6dff70 的 5 块相等分支写出 17 次标志，strict 无可消除覆盖，guarded 有 11 次。
* 0x714c37 和 0x691e70 各处理 32 项时均只写出 12 次标志。
  采样展开的逻辑块数会放大已经批处理过的工作量。

## 权重与范围

每个 PC 的频率取样本数乘 128 除 43。用 0x6dff83 频率估计相等分支，
0x6dff70 剩余频率走短分支。0x6d8100 每次 8 轮，其余两个固定路径按入口频率。
扫描、拷贝、链表长度未知，分别假设三者均为 2、8、32 项，
用各自循环头频率除长度估算调用数。模型包含所走分支的尾块，不覆盖所有实机分支。

| 每行走间隔，wide，长度 8 | strict | guarded |
|---|---:|---:|
| EIP 重读 | 201237 | 201237 |
| 算术标志覆盖写 | 74850 | 695230 |
| 通用寄存器重读 | 65841 | 356979 |
| 通用寄存器覆盖写 | 0 | 116650 |
| 上一块地址覆盖写 | 14970 | 201237 |

原版未插桩模块以 Node 线程 CPU 时间测每条路径，含 JS 调用、寄存器恢复和拷贝游标重置。
每批 8192 次，预热 25 批后取 11 批中位数。在同机有其他负载时，
上述三档模型合计 steady 4.278 / 2.317 / 1.884 ms，wide 4.928 / 2.510 / 1.974 ms。
这些是包含全部短路径工作的敏感性估计，无法直接换算可节省的浏览器时间。
优先验证廉价的 EIP 转发和有确定覆盖的 flags 路径。更大空间依赖跨访存状态保留。

## 复测

用匹配源和构建，Node 25 及 Emscripten LLVM。工具校验 Wasm 哈希、区名和编码。
额外页仅供固定短路径使用。比较原版及插桩版 14 条路径每个预算切点与余量，
共 606 次返回状态、CPU、上一块地址、出口和局部内存比较。只输出计数与耗时。

```sh
node --test tests/perf/state_access.test.mjs
.venv/bin/python -m tools.perf.state_access build/fps-wide/source build/fps-wide/candidate \
  --objdump ../emsdk/upstream/bin/llvm-objdump
```

## 独立去冗余原型

[同模块对照](../reports/tes4-1.0.228-cb6aa2fb/walk-defer-state.json)
在 `run_prefix` 中对 4025 个块的 4960 条直连边先取下一 EIP，再写上一块地址。
CPU 和 previous 必须是不同对象，仍然逐块提交两者。另有 313 个末尾条件跳转，
在剩余预算非零、无故障、命中区内直接后继且后继确定重写全部相关标志时，
仅计算跳转所需的谓词。生成器只接受固定整数表达式，在后继的访存、
调用、读取旧标志或控制流之前结束覆盖证明。未命中、预算耗尽和故障均执行原分支。
该原型仅用于上述版本的局部配对实验，没有接入产品构建。

复测使用新的空输出目录。使用同一套已验证的源、工具链和对象缓存。

```sh
src=build/fps-wide/source
out=build/defer-test
.venv/bin/python -m unittest tests.test_defer_state
.venv/bin/python -m tools.perf.defer_state "$src" "$out" --cache build/obj-cache
node tests/perf/defer_state.mjs "$out"
node tools/perf/value_budget.mjs "$out" "$src" AB
node tools/perf/lookup_hit.mjs "$out" AB
for i in 1 2 3 4 5 6; do node tools/perf/zone_state.mjs "$out" "$src"; done
```

独立差分包含 4096 次返回或陷阱状态比较。覆盖 64 种标志初值、24 块路径的
所有预算切点与余量、两侧出口，以及 128 次真实越界陷阱，含条件前和继续到下一轮
再触发的读故障。另验证 4881 个纯寄存器样本、41 个预算截点、964 个返回跳转
和 3293 个查找样本。以上通过不代表覆盖全部 313 个分支。

zone 记录 A 为实验，B 为原版。每进程交替次序，六个进程的每块节约中位数
在 0x6dff70、0x6e0080、0x6d8100 上分别为 0.056、0.043、0.110 ns。
按 wide 中相等路径、比较路径和八轮循环的频率及各自 5、2、24 块折算，
合计约 0.011 ms/间隔。模块布局和同机负载均可能影响这类小差值，未测 Chrome。
没有证据支持推广。下一步优先寻找可一次跳过多个块的有界循环，
或能在区内安全推迟一整组状态写入的连续路径。

## 0x6d8100 的真实非零分支

[分支计数与时间记录](../reports/tes4-1.0.228-cb6aa2fb/walk-lookup-caller.json)
来自两组独立配对构建。两者都保留当前 723 区版的原始入口 B，A 是额外的实验入口。
每个 Node 进程用 B 预热 4 个 Present 间隔，随后 40 个间隔按指定顺序各运行 20 个。
只是模拟显示，不涉及 Chrome 实绘。

第一组 `edc1e7d6` 在 ESI 为零、有完整 24 块预算、无观察且两段合法时，
试探两组各八个字节按位置配对后的连续前导零对。两个顺序下的 36690 和 36747 次
合格入口均在第一对就遇到非零字节。保留命中直方图，丢弃只对全零样例有效的实验代码。

第二组 `fa5d1349` 转向非零时实际经过的 0x6d8117。
`--caller` 保留原 CALL 和压栈，用动态 EIP 核对被调入口 0x6dff70，至少再有五块
预算才直接进入。查表相等走现有的带保护合并路径。索引越界走原始短路径。
未通过检查时继续执行原块，保持故障时的上一块地址。返回后仅在真实返回值等于
0x6d8132 且预算充足时继续本区。其他调用方完全不变。
报告中 callerCounts 依次为相等、索引越界、比较慢路径、目标不同或预算不足。
只统计 A，在 CALL 后还剩至少一块预算且无故障时计数，耗时包括计数开销。

```sh
src=build/fps-wide/source
out=build/lookup-caller
.venv/bin/python -m tools.perf.lookup_hit "$src" "$out" --caller --cache build/obj-cache
for order in AB BA AB BA AB BA; do node tools/perf/lookup_caller.mjs "$out" "$order"; done
node tools/perf/zone_state.mjs "$out" "$src"
node tools/perf/value_budget.mjs "$out" "$src" AB
node tools/perf/lookup_hit.mjs "$out" AB
# 使用 performance.md 中的 REOBLIVION_IMAGE 与 gate 检查点 key
for order in BAAB ABBA; do
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" --build "$out" \
    --order "$order" --output "build/caller-$order.json"
done
```

专项差分每进程 2154 次，含 33 次真实越界陷阱、两种输入列、所有预算切点、
不同栈对齐、非预期目标、栈别名和回退。另通过区域、返回和查找三组 9179 项。
一批 8192 次八轮全相等循环，六进程逐轮交替，进程中位数的中位数从 2.420 降到
1.549 ms，六轮方向一致。每次调用差额中位数约 13.22 ns。

| 顺序 | 相等/慢路径 | 每间隔相等次数 | P50 原版→实验 ms | P95 原版→实验 ms |
|---|---:|---:|---:|---:|
| BAAB | 184243 / 200 | 9212 | 52.41 → 53.54 | 61.99 → 84.36 |
| ABBA | 186121 / 252 | 9306 | 54.06 → 54.13 | 59.86 → 89.91 |

每轮均通过 24 次前进轮询、松键及停步校验，两个其他计数均为零。按相等次数
折算约 0.12 ms/间隔。两轮 A 最慢的两个间隔都正好是首次和第二次调用实验入口。
只有 B 经历完整加载预热，双入口复制了热区代码。即使两边各略去最早四次，
两轮 P50 仍分别为 51.24 → 52.57、51.90 → 53.04 ms。同机有并发工作，
各间隔的绘制和调用次数不同，不能把差异全部归因于这段局部优化。
实测没有证实整帧获益，保持独立实验，未改默认构建。
