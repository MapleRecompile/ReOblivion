# 热区的 CPU 状态与块预算

室外 walk8 的浏览器探针在驱动内计到约 [49.79 ms/间隔](host-boundary.md)，包含客体执行和分派。[稳定段入口采样](../reports/tes4-1.0.228-cb6aa2fb/walk-wide.json)的 745,287 个样本中有 460,568 个已直接链接的区内后继。按 128 个块抽一个样本、43 个间隔换算，约 137 万条/间隔。宽索引还覆盖额外链接。由于观测时拆分块预算会展开生产路径已经合并的循环，不能把每块短测差值直接乘这个总数当作整帧收益。

## 两种候选

[独立构建工具](../tools/perf/zone_state.py)用现有 723 区的 u16-driver 快照构建配对 Wasm。A 为新增的 `run_prefix` 试验入口，B 为原有 `run`。两者共享静态数据、来宾内存、线程状态与冷区代码。保留现有构建器对原始区域、索引、源码映射和符号的检查。

1. 在区函数定义处给 CPU 指针、预算引用和最后块地址引用加上译块原本就用的 `RECOMP_CTX` 标注。当前构建中为 `__restrict`。这要求三者互不别名。驱动分别传入静态 `cpu`、局部 `budget` 和静态 `previous`，来宾地址通过另一个 arena 访问。若改用可与 CPU 窗口重叠的内存模型，需要重新判断。
2. `--local` 在此基础上把预算拷到区内局部变量。每次沿已核对的后继跳转时仍减一。预算耗尽、故障或出区的所有成功返回均先写回剩余预算。首次进入未匹配的 PC 时直接返回 false，保持预算不变。最后块地址仍逐块更新，保留异常发生前最近执行的位置。区间划分、跨区路由、x86 寄存器与标志指令均不变。

## 差分与短测

[JS 对照](../tools/perf/zone_state.mjs)在同一 Wasm 比较 4,881 次纯寄存器单步或双步执行、41 次实际访存路径各预算拆分。核对 CPU 字节、标志、停止原因、PC、最后块和测试数据区。另用本地预算候选和原始 6b26739e 对照，复用步行循环 2,568 项、稳定段 460 项、场景区域 780 项与场景循环 1,683 项差分，均通过。[本机 C++ 测试](../tests/test_zone_state.py)另测空洞、故障、零预算和正常后继。

Node v25.6.0 在 M1 Pro 上运行。每个进程预热 6 轮，再交替 21 轮，先取进程内耗时中位数，再取 5 个进程的中位数。表内为每轮毫秒。首两条路径使用预写的连续返回栈，各执行 65,536 遍。第三条为 8 次循环共 24 块，执行 16,384 遍，包含每遍复位 EIP、ESI、EDI 及调用驱动的成本。测试数据是人工布置的命中路径。

| 起始 PC | 块数 | 不别名 A / B | 局部预算 A / B | 局部预算每块节省 ns |
|---|---:|---:|---:|---:|
| 0x6DFF70 | 5 | 1.1123 / 1.1414 | 1.0573 / 1.1256 | 0.201 |
| 0x6E0080 | 2 | 0.5583 / 0.5683 | 0.5508 / 0.5670 | 0.122 |
| 0x6D8100 | 24 | 1.4297 / 1.4088 | 1.3348 / 1.4105 | 0.193 |

每块节省量为各进程的 (B − A) 除以块数，再取中位数。仅不别名在第三组 4/5 次更慢。加局部预算后每组 5/5 次较快，故只让后者进入整帧对照。

## 整帧结果

**不启用。** [配对计时](../reports/tes4-1.0.228-cb6aa2fb/walk-zone-state.json)采用与宽索引对照一致的窗口。每次 44 个室外步行间隔，跳过只执行 B 的 4 个预热间隔及 A 首次激活所在的 4 个间隔。剩余 36 个间隔按顺序分成 9 组，每组内比较两次 A 的平均和两次 B 的平均。使用 Node 模拟显示，并有并发构建和回放。单位为毫秒，P95 取升序第 ceil(0.95 × n) 项。

| 顺序 | A 平均 | B 平均 | A P50 | B P50 | A P95 | B P95 | A 较快的组 |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBA | 88.031 | 107.158 | 86.289 | 84.903 | 130.843 | 293.104 | 5/9 |
| BAAB | 56.477 | 53.914 | 55.005 | 53.048 | 67.707 | 73.218 | 1/9 |

A/B 共 2,143,613 / 2,135,905 次入口及 25,684 / 25,680 次绘制。ABBA 中 B 的两个间隔达到 229.361 和 293.104 ms，明显影响均值。两个顺序中 A 的中位间隔均较长，合计仅 6/18 组占优，组内 B − A 的中位数为 −0.795 ms。再略去每次第二个交错组仍为 −0.795 ms。三条短测路径的局部收益未转化为可靠的步行加速，结论限于该配对试验。

## 复现

使用[宽索引实验](performance.md)生成的源目录和已有闸门检查点。以下 `source_dir` 可以替换为本地对应快照。生成物与缓存均放入新的临时目录。

```sh
tmp=$(mktemp -d)
source_dir=build/fps-wide/source
.venv/bin/python -m unittest tests.test_zone_state
.venv/bin/python -m tools.perf.zone_state "$source_dir" "$tmp/restrict" --cache "$tmp/cache"
.venv/bin/python -m tools.perf.zone_state "$source_dir" "$tmp/local" --cache "$tmp/cache" --local
for branch in restrict local; do
  for i in 1 2 3 4 5; do
    node tools/perf/zone_state.mjs "$tmp/$branch" "$source_dir"
  done
done
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
for order in ABBA BAAB; do
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" \
    --build "$tmp/local" --order "$order" --output "$tmp/$order.json"
done
```
