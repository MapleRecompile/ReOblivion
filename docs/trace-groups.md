# 将多次调用与返回留在同一 Wasm 函数的潜力

[离线分析](../tools/perf/trace_groups.py)在 1,439 个原区上复用旧分组算法，加入实测间接调用、返回和跳转。每个原区只放进一个组。拟让组内多次转移直接跳到局部标签，不递归调用其他区函数。对动态目标依训练频次排列，只有实际 EIP 命中才扣除下一块预算。每次转移均检查故障、预算、精确入口及 previous。不命中则照旧退出。保留原始栈、导入、点积和栈合并实现。

训练使用[动态边](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json)及[普通 PC](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)前窗，门槛为各自样本 8 次。普通 PC 只取目标唯一且在其他热区的 CALL、JMP 和顺序转移。两轮按各窗总样本数折算，后窗不参与选址。动态热目标分母 294,476，静态直接源 87,847。扩展口径另计 15,884 个动态未知目标及 33,596 个冷区源。

| 每组块上限 | 每出口动态目标上限 | 动态命中 | 静态源 | 扩展覆盖 | 等成本折算 ms |
|---:|---:|---:|---:|---:|---:|
| 48 | 4 | 157,288 | 57,636 | 49.76% | 2.416 |
| 96 | 4 | 191,495 | 66,580 | 59.75% | 2.901 |
| 192 | 1 | 196,033 | 69,523 | 61.48% | 2.985 |
| 192 | 4 | 232,418 | 69,523 | 69.87% | 3.393 |
| 384 | 4 | 246,492 | 77,088 | 74.89% | 3.637 |

**尚无 3 ms 实测收益。** 按[跨轮模型](zone-ceiling.md)，38.028 ms 乘后窗路由占非空闲样本 8,498 / 66,551，得到 4.856 ms。表中暂把这部分全部按等成本分给扩展口径的事件，再假定局部跳转免费。每组 192 块、四个目标时，折算每帧约 41.4 万次组内转移，距 3 ms 只剩每次约 0.95 ns 的额外开销余量。未测的条件分支、预算中断、路由内固定工作、增大的函数体和检查成本都可能改变结果。两批采样也不能证明连续路径的长度。建议先在 192 块方案计数实际跳转、动态比较次数和退出原因，避免直接全量切换。

离线复核用 .venv/bin/python -m tools.perf.trace_groups 和 .venv/bin/python -m unittest tests.test_trace_groups。

## 192 块、每个动态出口至多四个目标的配对实验

[生成器](../tools/perf/trace_pair.py)从 d8300c31 已在使用的热区实现提取 case 和辅助函数。保留原始 u16 表和 B 入口，对 A 的选中表项改成调用同一个合并函数。两个含常量表的跳板区及下述越界回归区保持原状。89 个试验组包含 688 个原区、5,864 个块，1,301 个来源入选 1,559 条边。已有区内边仍优先。新增边检查预算、故障与精确 EIP，扣减预算并在落点执行前写入 previous，避免下一块发生陷阱时写入被编译器消掉。观察已启用的轮次走原 B。无需 Wasm 尾调，也不需要维护额外的调用栈。

```sh
set -o pipefail
.venv/bin/python -m unittest tests.test_trace_pair tests.test_trace_groups
.venv/bin/python -m tools.perf.trace_pair --output build/fps-trace/pair
node tools/perf/trace_pair.mjs build/fps-stack-single/candidate build/fps-trace/pair
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-trace/pair
.venv/bin/python -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs build/fps-stack-single/candidate build/fps-trace/pair
```

首版 `655ad7dc` 在两块差分的 `0x6d63d0` 种子 3 和 7 失败。入口栈参数为 `0x09000000`，`0x6d63e7` 读取地址 `0x6cae6a80` 时两侧都触发 Wasm 越界，陷阱后 EAX 高字节不同。合区可能改变了编译器回写寄存器的时机。新版保留 `0x6d6200` 整区的原实现，去掉所有进入它的新直连，增加两个种子在预算 1 与 2 下的独立回归。

修订版 `ef99ade9bbee32f6bbcb6cd6d38608340b46a58799b57b9190f2468f1d710f7b` 与独立 d8300c31 对照通过 352 组定向检查（20 组陷阱）、71,944 组单块（270 组陷阱，另排除 49 个入口）和 13,728 组两块（271 组陷阱）。两块检查覆盖既有静态边集的 1,598 / 1,776，无法证明新增动态边全覆盖。检查范围为 CPU、退出、陷阱及有限测试内存，未遍历全部访存和输入。上表模型未扣除排除区，不能代替帧耗实测。

## 室外 1080p 否决结果

[ef99ade9bbee 实测](../reports/tes4-1.0.228-cb6aa2fb/quick-trace-60-1920x1080-ef99ade9bbee-batch-local.json) 使用 `quick_soak --batch --alternate --soak 60`，A 为合并组，B 为原栈合并分派。两个窗口的完整组数量为 97 和 99，B 分别在 53 和 59 组更快。组内平均间隔 A−B 的中位数为 +0.200、+0.475 ms，扣除显式等待和让出后为 +0.225、+0.425 ms。P95 为 39.6 / 41.4 ms 和 40.0 / 39.1 ms（A / B），方向不一致。

完整 1,639 个间隔混合 27.29 FPS，17 帧超过 50 ms，音乐欠载 0。最长 216.1 ms 发生在首间隔，含 28.9 ms 准备、0.5 ms 等待和让出。余下耗时原因未确认。两个窗口的连续部分峰值分别为 81.7 和 73.6 ms。每窗开头 32 帧已经排除在组差统计之外，因此首帧不能解释两个顺序下的回退。

不晋升此构建。估算的等成本路由忽略了预算退出、组内比较、可观察状态写入以及生成大函数对编译器的影响。下一步应先计数实际避开的路由、每次成功前的比较次数和连续成功跳数，再分别比较只合并区、合并区加局部直连两种情况。
