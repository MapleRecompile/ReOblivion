# 在 Wasm 中执行六种 D3DX 运算

[室外导入样本](../reports/tes4-1.0.228-cb6aa2fb/pan-imports-1920x1080-a7ac99989bec-local.json)的 38 帧有 139,016 次 D3DX 数学提交，平均约 3,658 次。矩阵乘法和转置约占 58.7%。原[状态批处理](state-batch.md)已经允许批内继续运行，每次运算仍需调用 JS 读取栈和操作数据。

[新增模块](../tools/perf/inline_math.py)沿用现有绑定检查和数学开关。按真实导入表将最多 32 个已验证的槽位各映射到一个 4 位操作号，禁止用固定的调用顺序猜测 DLL 入口。一个 slot 只有在固定服务、标准调用约定、参数字数和无让出条件均成立时才有资格。以下六个入口直接执行[数值内核](../tools/perf/inline_math.inc)。

| 方法 | 第一个输入字节 | 第二个输入字节 | 输出字节 |
|---|---:|---:|---:|
| D3DXMatrixMultiply | 64 | 64 | 64 |
| D3DXVec4Transform | 16 | 64 | 16 |
| D3DXMatrixTranspose | 64 | 无 | 64 |
| D3DXVec3TransformNormal | 12 | 64 | 12 |
| D3DXVec3TransformCoord | 12 | 64 | 12 |
| D3DXVec3Normalize | 12 | 无 | 12 |

栈、返回位置和读写范围先行验证，输出不能覆盖当前调用帧。允许输入和输出互相覆盖，写回前读完全部必要数据。转置搬运原始位，包括 NaN 载荷。其余计算沿用 [JS](../web/host/d3dx_math.mjs) 的双精度顺序，关闭浮点收缩，写回时转回 float32。未通过保护条件、非有限计算结果和齐次除数为零等情形都在写入前回退。矩阵求逆和旋转仍由 JS 处理。

成功时更新 EAX、ESP、EIP 和该方法的 64 位计数。原有轮询、批次上限、调度记账和异常前缀均保留。inlineMathCount 是 mathCount 的子集。stats() 从现有符号计数的快照开始，每次只在快照里加上各方法的 Wasm 次数。辅助模块为 4,265 B，摘要前缀 `3547f66c27ce`。检查编译汇编未使用线性栈指针，最终模块没有初始化函数和数据段。主引擎沿用 `ec00c32b8cf3`。

## 正确性

- [独立数值差分](../tests/perf/inline_math_kernel.mjs)覆盖 19,241 组，18,168 组直接命中并与 JS 逐字节一致，1,073 组无写入回退。
- [真实 RET 和导入桩](../tests/perf/inline_math.mjs)验证 618 组配对批次，包括非对齐、别名、边界、错误参数、浮点特殊值和替换服务。按历史第 43 帧各方法次数合成的混合调用中，3,689 次有 3,613 次在 Wasm 完成。另核对陷阱、恢复、32 步量子与 2,048 步窗口。
- [浏览器试验](../tools/perf/reference_soak.py)让两个分支共享同一套主引擎、辅助模块和渲染器。A 在数学批处理里调用 JS，B 尝试六种 Wasm 运算。两侧均保留状态、常量和引用批处理。每次 Present 后切换，预热和不完整组只参与计数检查。

## 本机转镜对照

[同实例报告](../reports/tes4-1.0.228-cb6aa2fb/refscan-inline-1920x1080-ec00c32b8cf3-local.json)用 Chrome 159、1920×1080、原版 1.0.228、专用存档和本地资源。两个方向各测 30 秒，每组八个间隔。先分别计算组内 A 与 B 的四帧均值，A 减 B 为节省时间，再对各组取中位数。时间单位为 ms。

| 顺序 | 每臂帧数 | B 每帧在 Wasm 内完成 | B 更快组数 | 节省中位数 | 扣等待和让出后 | 均值 A / B |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 448 | 3,575.75 | 81 / 112 | 0.825 | 0.850 | 32.64 / 31.69 |
| BAABABBA | 460 | 3,590.10 | 91 / 115 | 0.750 | 0.700 | 31.68 / 31.01 |

| 顺序 | P95 A / B | P99 A / B | 扣暂停后重新排序的 P99 A / B | 原始最慢 1% A / B FPS |
|---|---:|---:|---:|---:|
| ABBABAAB | 43.7 / 39.7 | 67.5 / 65.6 | 66.1 / 63.3 | 12.67 / 13.39 |
| BAABABBA | 35.4 / 34.1 | 48.4 / 49.4 | 37.0 / 43.3 | 16.94 / 14.05 |

908 个入选 B 帧共命中 3,253,383 次，每帧都有命中。两窗 B 比 A 少 12 次和多 3 次绘制。全窗混合 1,889 个间隔平均 31.45 FPS，32 帧超过 50 ms，最长 94.3 ms。音乐欠载 0。两序典型耗时都有改善，反序最慢 1% 仍有退步，先保留为本机可选项。

## 使用与复测

本地试玩命令已包含状态调用、引用扫描和连续批处理，其他引擎选择开关请省略。

```sh
.venv/bin/python -m tools.perf.play_compact --inline-math
```

本地 HTTP 校验通过，使用实收脚本分别验证扫描、状态写入与带 NaN 载荷的矩阵转置。相较于 `--states`，主引擎分块完全相同。三个脚本的 UTF-8 原文共 44,729 B，增加 4,441 B，包含嵌入的辅助模块。逐文件用 Node Brotli 质量 5 离线压缩共 15,912 B，增加 1,667 B。实际本机脚本按原文传输。未部署远端。

复测前按[引用扫描](reference-scan.md#复测步骤)生成延后链接版、准备本地存档，输出文件需使用新路径。

```sh
node --test tests/perf/inline_math_kernel.mjs
.venv/bin/python -B -m unittest tests.test_inline_math tests.test_play_compact tests.test_reference_soak tests.test_reference_tail
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --inline-math --build build/fps-refscan-late/candidate
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/inline-switch.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --inline-math
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/inline-time.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --inline-math --timing
.venv/bin/python -B -m tools.perf.reference_tail build/inline-switch.json build/inline-time.json
```

## 关闭跟踪并全程开启

[全程启用的独立运行](../reports/tes4-1.0.228-cb6aa2fb/refscan-inline-time-1920x1080-ec00c32b8cf3-local.json)中，7,266,402 次已提交的批内数学调用有 7,115,998 次在辅助 Wasm 里完成，占 **97.93%**。60.043 秒包含 1,979 个间隔，平均 **32.96 FPS**。以下滑动 10 秒数据各自限制在对应的 30 秒窗口内。

| 时间段 | 每帧在 Wasm 完成 | 每帧数学提交 | 最差 10 秒 FPS | P95 / P99 ms | 最慢 1% FPS |
|---|---:|---:|---:|---:|---:|
| 前 30 秒 | 3,587.92 | 3,663.92 | 30.5 | 39.4 / 65.2 | 12.17 |
| 后 30 秒 | 3,603.10 | 3,679.10 | 32.7 | 35.1 / 51.9 | 14.24 |

全部间隔超过 25 ms，32 个超过 50 ms，3 个超过 100 ms。最长的第 527 帧用时 127.2 ms，含显式等待 18.3 ms，收到 192 KiB 音效数据。第 614、1,341 帧各用 117.6 和 117.1 ms，等待和让出合计均不到 0.5 ms。平均间隔 30.34 ms，扣除显式等待和让出剩 29.95 ms，仍比 60 Hz 预算多 13.28 ms。音乐最低提前量 2,665 ms，欠载 0，未做扬声器听感检查。

[状态版独立运行](state-batch.md#全程开启的独立计时)此前为 33.24 FPS，仅 7 个间隔超过 50 ms。这两次测试运行在不同进程。当前配对结果支持典型帧节省时间，尚不足以证明独立试玩更流畅。

## 同一实例内的线程 CPU 对照

[带线程跟踪的双序报告](../reports/tes4-1.0.228-cb6aa2fb/refscan-inline-worker-1920x1080-ec00c32b8cf3-local.json)用[同一套计时器](scan-worker.md)按帧标记线程 CPU 和墙钟。第一次因时钟一致性检查失败而舍弃，增加报错明细，未改变原有的 1 ms 限制。独立重测两个子窗中，跟踪间隔与 Present 计时的最大差为 188 和 164 微秒。全窗混合平均 27.98 FPS，有跟踪开销，不能代替关闭跟踪后的独立实测。

按每个 30 秒阶段**首帧**的序号恢复原分组位置。只使用 10–25 秒和 40–55 秒两个子窗口内完整的八帧组，分别舍弃两端合计 6 和 11 个间隔。下表时间单位为 ms，A 走 JS，B 尝试 Wasm。节省列为同组四帧平均值之差的中位数。

| 顺序 | B 的 CPU 更快组数 | CPU 节省 | 墙钟节省 | CPU 均值 A / B | CPU P99 A / B |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 33 / 50 | 0.610 | 0.828 | 35.598 / 34.444 | 53.872 / 47.045 |
| BAABABBA | 39 / 56 | 0.460 | 0.431 | 32.018 / 31.694 | 40.146 / 47.151 |

两个子窗共 865 个间隔，含边缘不完整组。27 个间隔超过 50 ms，其中 7 个线程 CPU 也超过 50 ms，11 个墙钟与 CPU 的差超过 10 ms，4 个与识别到的引擎事件重合超过 1 ms。这三类可交叉。第 311 帧墙钟 92.148 ms，其中 CPU 79.603 ms，主动让出 45.0 ms，GC 事件合并后 15.387 ms。第 1,515 帧墙钟 79.473 ms，CPU 49.871 ms，GC 0.848 ms。全窗最长间隔 273.5 ms 落在子窗之外，没有逐帧 CPU 证据。音乐欠载 0。

反序的 CPU P99 仍回退，不能仅用线程抢占解释。第 1,202 和 1,299 帧都在 B，分别有 17.8 和 40.6 ms 的显式等待。这些等待期间线程也可能执行其他任务。下一轮宜对齐文件读取和宿主回调，不能把整段时间算在矩阵运算上。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.scan_worker --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/inline-worker.json --inline-pair
.venv/bin/python -B -m tools.perf.worker_budget build/inline-worker.json
```
