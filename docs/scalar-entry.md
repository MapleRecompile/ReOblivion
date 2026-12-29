# 高频标量导入的独立入口试验

保留默认宿主。按室外稳定段的八种标量调用比例，独立入口能降低约 4.3% 的线程 CPU 耗时。普通双参数导入的对照却慢了 5.7%。没有测量整帧 FPS。

## 改动与边界

[试验补丁](../tools/perf/scalar_entry.patch)仅在临时宿主副本中修改 `startup.mjs`。为首段连续导入桩建立平行数组，仅固定绑定、签名有效且已有标量处理器的槽保存其原绑定。停点必须由实时内存窗口确认。仅对齐且落在数组内的入口检查该槽。按原来的顺序读取 ESP、检查调用帧、读返回地址与参数、验证返回地址、调用处理器并提交。阻塞时返回持有线程和地址，重试重新读栈。仍使用 DataView，沿用原有寄存器写回、计数和调度。

未命中的调用额外经过一次分支和一般处理函数。动态 COM、稀疏地址、签名不符、可变拦截和没有实时停点地址的旧 ABI 仍由原分派器处理。代码重复和普通入口的额外成本使它暂时只适合作为对照。

在选择这个候选前，用真实桩对几种重复读写做了两进程正反初筛。提交时把新 EIP、ESP 直接传给调度器，稳定段 CPU 变化 +0.20%。入口复用运行时先前读取的 EIP、ESP 约 −1.05%。栈帧长度和上界预计算约 −0.43%。对齐读取栈、改写引用计数、改写临界区三种独立的 Uint32Array 试验依次为 +1.58%、+0.37%、+0.26%。这些初筛只用于选方向，未保留原型。另做八进程对照，仅精简固定绑定对象的间接访问，稳态 −0.02%，4/8 更快。与独立入口结合仍使双参数组增加 5.00%。

## 测量

Node v25.6.0，现有 Wasm `d8300c31d256`，宿主 `startup.mjs` 摘要前缀从 `6dae9f02` 到 `e3728254`。复用 [scalar_turns.mjs](../tools/perf/scalar_turns.mjs) 与[已有频率样本](scalar-imports.md)。8 个独立进程，4 次 ABBA、4 次 BAAB，每个字母为 48,000 次经过调度器和实际 Wasm 导入桩的 `poll`。各负载预热 2 组，测量 7 组，核对每次 EAX、ESP、EIP 和完成状态，每批核对计数、引用计数复位、临界区、线程状态和 LastError。每侧纳秒数和配对比值分别先取进程内中位数，再跨进程取中位数。

| 负载 | 原版 ns/次 | 试验 ns/次 | CPU 变化 | 墙钟变化 | CPU 更快进程 |
|---|---:|---:|---:|---:|---:|
| 稳定段比例 | 46.302 | 44.109 | −4.30% | −4.15% | 8/8 |
| 首间隔比例 | 42.167 | 39.911 | −5.69% | −5.67% | 8/8 |
| 固定地址混合 | 40.469 | 39.521 | −3.26% | −3.30% | 8/8 |
| 引用加减 | 37.776 | 35.891 | −4.89% | −5.03% | 8/8 |
| 临界区与线程号 | 38.438 | 36.495 | −3.71% | −3.34% | 8/8 |
| TLS 三连 | 37.333 | 35.125 | −5.25% | −5.49% | 8/8 |
| 双参数 InterlockedExchange | 72.802 | 77.552 | +5.71% | +6.16% | 0/8 |

[实测计数](../reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json)的 43 个稳定间隔合计 2,012,446 次对应标量调用。按 46.302 ns/次与 4.30% 变化线性估算，平均每间隔仅这部分约省 0.093 ms。未计入普通导入退化。另用 [com_frames.mjs](../tools/perf/com_frames.mjs) 验证真实 COM 动态桩，10 万次 VS 与 PS 短常量上传，正反各三进程，墙钟配对变化 −0.03%，3/6 更快。该项没有可靠收益。上述工作负载均未提交 GPU 命令，未模拟客体导入间的指令。

## 校验与复现

在仓库根目录运行。准备好与 `generated/post` 匹配的同一 Wasm 模块和本地 RecompCore。基线为 `962738c` 的 web 源码，避免未来生产代码变化影响对照。待测副本通过 38 项宿主测试及 218 次调度快照差分，其中含 10 次线程切换。[专项差分](../tests/perf/scalar_entry.mjs)还覆盖未对齐栈与寄存器、参数和返回地址重叠、等待后改参、无效停点、稀疏别名和错误签名。

```bash
(
set -e
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
base="$work/base"
trial="$work/trial"
build=build/fps-stack-single/candidate
mkdir -p "$base/third_party/RecompCore" "$base/tools/perf" "$base/tests/host"
git archive 962738c web | tar -x -C "$base"
cp -R third_party/RecompCore/web "$base/third_party/RecompCore/"
cp tools/perf/com_frames.mjs "$base/tools/perf/"
cp tests/host/{locals,scheduler,modules,critical,com_frames,threads,com}.test.mjs "$base/tests/host/"
cp -R "$base" "$trial"
patch="$PWD/tools/perf/scalar_entry.patch"
(cd "$trial" && git apply "$patch")
node --test "$trial"/tests/host/*.test.mjs
node tests/perf/scalar_entry.mjs "$trial"
node tests/perf/schedule_snapshots.mjs "$build" "$base" "$trial"
for i in 1 2 3 4
do
  node tools/perf/scalar_turns.mjs "$base" "$trial" "$build" --walk-mix
  node tools/perf/scalar_turns.mjs "$base" "$trial" "$build" --walk-mix --reverse
done
for i in 1 2 3
do
  node "$trial/tools/perf/com_frames.mjs" "$build" --baseline-host "$base" --registers mixed
  node "$base/tools/perf/com_frames.mjs" "$build" --baseline-host "$trial" --registers mixed
done
)
```

## 共用一次地址校验和索引计算

后续在 [startup.mjs](../web/host/startup.mjs) 的 `handle` 中把 16 字节对齐校验和索引计算提到标量与通用分支之前。旧接口仍用 `w.pc()` 交叉核对，动态桩和稀疏桩仍按各自的地址查找。调度器的显式让出与批量分派资格没有变化。[宿主测试](../tests/host/import_frames.test.mjs)在新旧两种接口下检查连续段、空洞、动态段、首地址之前的条目、未对齐地址和调用计数。

以 `48adbfa2` 为对照，`5c919342` 在 `scalar_turns.mjs --walk-mix` 默认顺序的八进程短测中，稳定段 CPU 耗时变化中位数为 −6.02%，首段为 −5.92%。把纯标量混排优先执行时，稳定段只有 −0.02%。预热顺序影响很大。这些数字只描述宿主短测，不能据此估算游戏帧率或辅助 Wasm 的收益。
