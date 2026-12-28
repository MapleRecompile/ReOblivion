# 固定游戏内存基址的全热区差分

[此前的 723 区实验](walk-cpu.md)只做过部分路径差分，Node 时间也不足以证明持续收益。本轮以 1.0.228 栈合并版 `d8300c31d256` 为对照。[独立生成器](../tools/perf/zone_arena.py)从当前正在使用的区函数取回点积、成对存储、栈合并的原代码，再补上普通区。核对全部 9,042 个块和 1,439 个区各出现一次。试验分支把每次读取 `g_mem` 改为引用同一固定数组。私有头文件先通过 wasm32 整数加法计算地址再转指针，保留地址回绕、监视和脏区检查。原始源快照和冷区对象不变。

## 输入与覆盖

```sh
.venv/bin/python -m tools.perf.zone_arena --output build/fps-arena/pair --paired
.venv/bin/python -m tools.perf.zone_arena --output build/fps-arena-single/candidate
node tools/perf/zone_offsets.mjs build/fps-arena/pair build/fps-wide/source
node tools/perf/zone_stack.mjs build/fps-arena/pair
set -o pipefail
for candidate in build/fps-stack-single/candidate build/fps-arena/pair build/fps-arena-single/candidate; do
  .venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate "$candidate"
done
```

[选择器](../tools/perf/arena_entries.py)按源映射及分片摘要核对入口，排除 49 个未证明次数有界的 REP 块。[差分脚本](../tools/perf/arena_entries.mjs)为每一侧创建独立 Wasm 实例，每块 8 种寄存器、对齐和标志输入，预算为一块。核对 CPU、当前与上一地址、停止状态、异常、12 KiB 测试区，以及内存起点前 64 字节和客体零页的改动。每次执行后恢复后两段，发生异常时也恢复。其余客体内存没有逐字节复核。两套试验的差分命令应以非零状态结束。

| 对照对象 | 耗尽预算且相同 | 相同陷阱 | 其他相同退出 | 不同 |
|---|---:|---:|---:|---:|
| 同一栈合并版两个实例 | 71,646 | 270 | 28 | 0 |
| 配对版 `730255c1f21b` 的固定入口 | 71,640 | 268 | 28 | 8 |
| 单入口版 `eaa71b6e628e` | 71,624 | 266 | 28 | 26 |

配对版在独立的 RET 地址边界 192 项、普通写入钩子 4 项、栈检查 720 项和栈写入钩子 36 项均与旧入口一致。对照反汇编核对了该版本写入控制字段的位置。这组检查只覆盖部分地址模式。

## 为何不启用

输入中包含接近零的基址，叠加负偏移后可能写入客体起点之前。恢复零页后的对照中，30 组改写了前置窗口，929 组改写了零页，两项可能重叠。未隔离这些写入时，后续旧版 `enter` 本身就可能触发越界。只恢复前置窗口、不恢复零页还会让后续块读到不同历史数据。

配对版和旧版的客体起点均为 7,252,800，内存基址指针在起点之前 16 字节。两处差异入口 `0x6ca463` 和 `0x808a85` 都有基址减 16 的写入。旧版后续地址计算可再次读取已变化的指针，固定数组路径则继续引用原位置。单入口版的客体起点为 7,252,304，另有 `0x8277f6`、`0x828b70`、`0x843440`、`0x843526`、`0x843660` 差异。这些是合成输入，未确认实际游玩会经过此种状态。

未通过等价检查，不将固定基址接入试玩，也不在该版本上记录 FPS。任何后续替代方案都应先证明写入范围及其对基址的影响。需要复测时用上述命令重新生成两个临时模块。
