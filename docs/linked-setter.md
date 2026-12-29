# 合并链表中连续未改变的状态设置

[原有筛选](setter-loops.md)的第三条循环在 0x6d7510 经虚表偏移 0x64 调用设置函数，0x6d7524 读取下一节点。[普通帧样本](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)中两个窗口在循环头分别有 4,252 和 4,231 个样本。按每 512 块一次和 398、394 帧折算，每帧约 5,470 和 5,498 轮。循环出口 0x6d752b 分别有 428 和 400 个样本。

[动态边样本](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json)中，由此处虚调用转到 0x6dfe40 有 4,729 和 4,666 次，从 0x6dfe7d 返回 0x6d7524 有 4,614 和 4,580 次。两种边各自独立采样。即使都返回到该处，也可能已经调用过改变状态的慢路径。每串有多少连续等值节点仍须实测。

## 快路

[私有生成器](../tools/perf/linked_setter.py)基于引用扫描版，保留原有跨区虚调用优化。仅在候选区副本的循环头尝试[连续前缀](../tools/perf/linked_setter.inc)。同区跳转到循环头也可命中。

1. 仅适用于单线程私有内存。检查故障、内存基址、三个观察开关和 28 字节栈写入范围。验证对象与虚表槽后，只在目标精确等于 0x6dfe40 时尝试。
2. 对每个节点检查全部读取与潜在栈写入不重叠，索引乘 8、加对象偏移和最终读取不得回绕或越界。比较当前值与请求值。相同且无观察器时，省去同值写回。遇到首个变化、不安全读取、剩余预算不足或达到 32 个节点即停止。循环链表可分段执行，每段按原预算推进。
3. 未匹配任何节点时继续原译文。成功时重新写入最后一轮压栈的七个字，保留虚表地址高 24 位、对象、最后的键和节点，保留相等 CMP 产生的 AF。每轮共五块，首块已经扣除，再扣 5n−1。先发布 previous，再进入已扣费的原 0x6d7524，由原译文加载下一节点、设置标志并选择出口。

## 小模块验证

[测试](../tests/test_linked_setter.py)从 generated/post 读取原始五块，复用现有栈合并和直接调用生成器。[独立 Wasm 对照](../tools/perf/linked_setter.mjs)在第一处不等、未知调用或离开循环时止步。2,150 组对照一致，共合并 8,339 个节点，含 19 次两侧相同的越界陷阱。核对完整 CPU、相关内存页、剩余预算或陷阱、上一块、写监视与脏区。覆盖未对齐、单节点、中途变化、各处栈别名、循环链表、32 个节点边界和部分预算。另在临时目录生成真实 driver.cpp，通过源清单和 em++ 语法检查。

两个 Node 进程均关闭 Liftoff 与 Wasm 分层升级。每组交替测 21 对，每侧 20,000 次，从最后 15 对取中位数。单位为每次处理同一条输入链的 ns，包括复原输入 CPU 及候选计数。变化分支只测到第一处不等。

| 输入 | 进程一原版 / 合并 | 进程二原版 / 合并 |
|---|---:|---:|
| 一个节点相同 | 44.70 / 33.19 | 26.40 / 24.27 |
| 十个节点相同 | 179.14 / 37.25 | 182.79 / 37.52 |
| 首项变化 | 20.60 / 26.57 | 20.68 / 26.94 |
| 前六项相同，第七项变化 | 115.47 / 51.87 | 114.86 / 60.38 |

若按每帧 5,498 轮且每十轮都能一起合并计算，单次差值折算约 0.08 ms/帧。首项变化时多花约 6 ns。尚无完整引擎差分或浏览器收益结论。

## 独立复测

```sh
.venv/bin/python -B -m unittest tests.test_linked_setter
.venv/bin/python -B -m tools.perf.linked_setter --bench
```

下列命令供单独构建和整机测量。需要原始镜像、参考构建、同版本室外检查点和 emsdk。TRIAL_SHA 使用新构建输出的完整 Wasm 摘要。

```sh
out=build/fps-linked-setter/candidate
.venv/bin/python -B -m tools.perf.linked_setter --output "$out"
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --route build/fps-refscan-late/candidate "$out"
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.linked_setter_soak --chrome "$CHROME" --from-wasm "$SEED_SHA" \
  --build "$out" --sha256 "$TRIAL_SHA" --short-distance --output build/linked-setter.json
```

[双序计时](../tools/perf/linked_setter_soak.py)沿用锁缓存和数学合批。A 关闭，B 开启。route_count 统计开启时的 run 次数。linked_attempts 统计到达候选循环头的次数，linked_hits 统计成功合并的前缀数，linked_nodes 统计其节点总数。每个窗口略过前 32 帧和末尾残组。重点核对 nodesPerFrame、nodesPerMerge、组差与长帧。
