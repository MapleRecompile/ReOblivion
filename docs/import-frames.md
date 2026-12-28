# 同步导入的栈帧读取

[早期独立入口试验](scalar-entry.md)让普通导入多经过一层函数，双参数组稳定退化。这次在 [startupHost.handle](../web/host/startup.mjs) 内直接处理连续桩表中签名有效的固定标量调用。其余入口走原来的查找路径。普通提供者收到 0 至 3 个参数时直接构造等长数组，较长的调用沿用循环。每次都创建独立数组，包括等待重试。调度器、量子、调用计数、Wasm 和完整事件格式保持原样。

首段连续桩表额外占用每槽一个 JS 引用。快速入口先核对实际停点、EIP 对齐和槽范围，每次重读 ESP、返回地址及参数。与原逻辑共用寄存器和计数提交。无实时停点地址的旧驱动、稀疏槽、无效签名、可变拦截和专用引用计数试验绑定继续使用原路径。两种入口各自校验调用帧，今后改动需同时检查两处。

## 实桩对照

Node v25.6.0，现有 Wasm `d8300c31d256`，对照源码 `9c0cda2`，`startup.mjs` SHA-256 前缀从 `6dae9f02` 到 `9e80ea3f`。在 [scalar_turns.mjs](../tools/perf/scalar_turns.mjs) 中，双方分别用同一编译模块创建实例，保留一条挂起线程。8 个独立进程，正反初始化各 4 次，交错 ABBA 或 BAAB，每个字母执行 48,000 次真实桩、调度和 `poll` 返回检查。预热 2 组，计时 7 组。各侧每次调用的线程 CPU 纳秒数和配对变化率分别先取进程内中位数，再跨进程取中位数。表中每组均为 8/8 个进程的配对 CPU 时间改善。

| 负载 | 旧 ns | 新 ns | 线程 CPU | 墙钟 |
|---|---:|---:|---:|---:|
| 室外稳定段比例 | 44.526 | 42.557 | −3.96% | −4.32% |
| 首间隔比例 | 40.818 | 39.057 | −5.20% | −5.01% |
| 固定地址混合 | 40.214 | 38.656 | −3.38% | −2.98% |
| 引用加减 | 36.531 | 35.323 | −3.66% | −3.37% |
| 临界区与线程号 | 37.542 | 35.802 | −3.68% | −3.48% |
| TLS 三连 | 36.422 | 34.818 | −5.11% | −5.18% |
| 普通双参 InterlockedExchange | 71.016 | 61.328 | −13.64% | −13.75% |

[稳定段样本](../reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json)中对应八类调用共 2,012,446 次，覆盖 43 个间隔。按 44.526 ns/次与 3.96% 线性估算，平均约省 **0.083 ms/间隔**。仅保留调用比例，未回放真实调用顺序、其他客体指令、线程争用和 GPU。不能由此估计整帧帧率。

额外的真实桩墙钟交叉检查每项 6 个独立进程，正反各 3 次，每轮 10 万次。动态 COM 短常量混合组 6.539 → 6.346 ms，4/6 更快，波动较大。三参 D3DXMatrixMultiply 10.544 → 9.555 ms，5/6 更快。矩阵脚本在临时副本内按两侧目录分别载入 startup.mjs，保持 D3DX 实现一致。

## 复现

在仓库根目录运行，使用配套的 `generated/post` 与本机构建。36 项定向回归、四种停点与绑定组合、真实 poll 检查和 218 次调度快照差分通过，快照包含 10 次线程切换。[新增回归](../tests/host/import_frames.test.mjs)覆盖不对齐寄存器及栈、不同参数数量、重试改参、保留旧数组、停点、签名、越界和未提交计数。

```bash
(
set -e
base=$(mktemp -d)
trap 'rm -rf -- "$base"' EXIT
build=build/fps-stack-single/candidate
mkdir -p "$base/third_party/RecompCore" "$base/tools/perf"
git archive 9c0cda2 web | tar -x -C "$base"
cp -R third_party/RecompCore/web "$base/third_party/RecompCore/"
cp tools/perf/com_frames.mjs "$base/tools/perf/"
node --test tests/host/{import_frames,modules,locals,scheduler,threads,critical,com_frames}.test.mjs
node tests/perf/scalar_entry.mjs "$base"
node tests/perf/schedule_snapshots.mjs "$build" "$base" .
node tests/perf/scene_poll.mjs "$build"
for i in 1 2 3 4; do
  node tools/perf/scalar_turns.mjs "$base" . "$build" --walk-mix
  node tools/perf/scalar_turns.mjs "$base" . "$build" --walk-mix --reverse
done
sed -e '/^import {startupHost}/d' -e '/^async function setup(dir) {/a\
  const {startupHost}=await import(pathToFileURL(resolve(dir,"web/host/startup.mjs")));
' tools/perf/host_matrix.mjs > "$base/matrix.mjs"
for i in 1 2 3; do
  node "$base/matrix.mjs" "$build" "$base" .
  node "$base/matrix.mjs" "$build" . "$base"
  node tools/perf/com_frames.mjs "$build" --baseline-host "$base" --registers mixed
  node "$base/tools/perf/com_frames.mjs" "$build" --baseline-host . --registers mixed
done
)
```
