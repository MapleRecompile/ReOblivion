# 0x86cc50 链表遍历

[普通帧采样](walk-cpu.md#栈合并版日常转镜的完整译块样本)中，第二窗口的四个节点处理块共有 63,301 次采样。[生成器](../tools/perf/zone_list.py)以当前栈合并版本为基础，核对四个原始译块的完整函数体。配对版 `2cd91394826f` 的 `run` 使用原入口，`run_prefix` 只切换 0x86cc00 区。单入口版 `f4f51e7232cd` 只改该区中的循环头，其他 383 个对象与栈合并版一致。

每次未命中依次执行 TEST EDX、取对象并比较键、取下一节点、TEST EAX。仅当 EDX 为零、没有挂起故障、完整剩余预算至少为四块、节点和对象都可安全读取时试探。键相等、末项、无效范围等交回原译文。循环中每次成功推进扣四块，循环链也受预算约束。最后一轮比较产生的 AF 保留，其他算术标志由原始循环头 TEST 重算。ECX 记录最后访问的对象，EAX 记录下一节点。保留最后一次循环头的执行，以保持下一块故障前的 PC 和状态。

## 复现

```sh
.venv/bin/python -m tools.perf.zone_list --output build/fps-list/pair --paired
.venv/bin/python -m tools.perf.zone_list --output build/fps-list-single/candidate
set -eo pipefail
for candidate in build/fps-list/pair build/fps-list-single/candidate; do
  node tools/perf/zone_list.mjs build/fps-stack-single/candidate "$candidate"
  .venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate "$candidate"
done
node tools/perf/zone_list.mjs build/fps-stack-single/candidate build/fps-list-single/candidate --bench
```

[专项差分](../tools/perf/zone_list.mjs)覆盖匹配、未匹配、非零 EDX、环、无效首节点、无效后继和无效对象，四种对齐、五种键和逐块预算。两套候选各通过 9,920 项，其中 720 项匹配原有陷阱。[全热区差分](stack-arena.md)各通过 71,944 项，71,646 项耗尽预算，270 项匹配原有陷阱，28 项其他相同退出。另有 [C++ 边界测试](../tests/test_zone_list.py)直接检查首末地址和辅助进位。单入口版原始 Wasm 128,196,744 字节，多 308 字节，8 级引擎分块和索引合计 17,597,135 字节，少 680 字节。与现版本仅一块可跨版本复用。

## 单入口合成测试

每行每侧访问 262,144 个节点，命中设在最后一项，预算为每轮链长乘四再加一，确保最后一项也会尝试快速路径。预热 4 次、交替 15 次取线程 CPU 毫秒中位数，再取三个 Node 进程的中位数。测试时另有 Chrome 加载任务。

| 链长 | 末项命中 原版 → 试验 | 全未命中 原版 → 试验 |
|---|---:|---:|
| 1 | 6.024 → 6.469 | 9.089 → 9.578 |
| 4 | 3.493 → 1.838 | 4.166 → 2.596 |
| 16 | 2.978 → 0.722 | 3.074 → 0.890 |
| 128 | 2.705 → 0.487 | 2.724 → 0.508 |

仅一项时会多付试探成本，长链则可以跳过多轮。采样频数没有给出链长分布，不能用合成时间推算整帧收益。
