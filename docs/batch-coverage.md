# 同步调用批处理的下一组候选

优先考虑 `IDirect3DDevice9::SetVertexShaderConstantF` 和 `SetPixelShaderConstantF`。目标是让同步调用完成后在同一批里继续执行客体，保留每次写入、调用计数和错误结果。[短常量拷贝](shader-constants.md)已经优化过。下文先离线估计能减少多少次外层返回，再用浏览器交叉测试验证。

## 1080p 已提交调用

[原始记录](../reports/tes4-1.0.228-cb6aa2fb/pan-imports-1920x1080-a7ac99989bec-local.json)来自虚调用单入口 a7ac99989bec、原 JS 批处理，在 19 次转向后各取第 3 和第 11 帧。[探针](pan-cost.md#帧内导入计数)计入同步调用提交，未开启辅助 Wasm。按完整符号统计，先减去[已有八个标量符号](scalar-sidecar.md)的完成次数。剩余调用包括 Present、绘制及其他不适合继续执行的调用。每列覆盖相同的 19 帧，表内为合计次数。

| 类别 | 第 3 帧 | 第 11 帧 | 占两组合并剩余调用 |
|---|---:|---:|---:|
| 所有轮询尝试 | 1,334,756 | 1,270,260 | — |
| 同步完成 | 1,334,754 | 1,270,138 | — |
| 已有八个标量符号 | 1,022,562 | 957,915 | — |
| 剩余调用 | 312,192 | 312,223 | 100% |
| VS 和 PS 浮点常量 | 141,786 | 141,776 | 45.41% |
| D3DX 八个数学方法 | 69,504 | 69,512 | 22.26% |
| SetSamplerState 和 SetRenderState | 29,148 | 29,128 | 9.33% |

每帧平均 7,462 次浮点常量写入，占全部完成调用的 10.89%。返回地址 0x933ae5 和 0x933b19 至少对应 250,264 次，覆盖常量写入的 88.26%。每帧仅留前 64 个地址，共用地址标为 mixed，不能据此推断连续调用长度。两组相差仅 10 次常量写入，这一方向主要针对持续开销。即使每次都能命中，要达到每帧 0.5 ms 净收益仍需平均每次节省约 67 ns。按[旧短测](shader-constants.md#真实-wasm-动态桩)每次约 65 ns 的整条 COM 处理路径量级看，单独一项能否达到该收益存疑。该短测没有完整外层循环，不能作为节省时间的上限。

## 轮询返回的条件估算

[现有循环](../web/host/runtime.mjs)在批末也处理一次遇到的普通导入。若浮点常量可继续执行，即便下一个导入不支持批处理，仍可少一次外层返回。固定调用序列、每个常量都合格、每次成功提交都消耗一个量子步、多个任务的量子恒为 32 步、禁用低命中冷却且没有额外切换时，只有落在量子或 2,048 步窗口末尾的写入需要立即返回。每帧共 T 步、C 次写入，最多少返回 C 次，最少为 `max(0, C - ceil(T / 32) - ceil(T / 2048))`。量子和窗口起始相位未知，重合时下界保守。最后一项 Present 始终单独返回到外层。

排除轮询尝试数与提交数不同或含显式让出的帧，按上述模型，第 3 帧剩 18 个，平均少返回 5,235–7,465 次。第 11 帧剩 17 个，平均少返回 5,347–7,465 次。[实际控制器](../web/play-poll.mjs)在低命中时跳过七个窗口，[调度器](../web/host/scheduler.mjs)随优先级和任务数调整量子。覆盖变化也可能改变后续冷却决定。上述区间不约束实际控制器，需用同序 A/B 另记实际批次数、冷却轮询和每帧耗时。

## 试验边界

1. 只给批量轮询增加两个固定动态桩，绑定时核对真实 COM 提供者、接口、槽 94 和 109、四个栈参数及 stdcall。只用内置设备和只读设备丢失检查。自定义接收者、可变拦截、单步和观察器保留原路径。禁止按调用者地址放行。
2. 复用 [bindFrame](../web/host/com.mjs)、[设备入口](../web/host/d3d_device.mjs)及 [transfer](../web/host/d3d_shader.mjs)。逐次校验返回地址、接收者存活和虚表，按当前栈帧拒绝越界或重叠。立即拷贝客体内存，保留未对齐读取及 NaN 位模式。下一条客体指令可能改写同一缓冲或读取 HRESULT。设备丢失或参数错误返回数值时照常提交。失效对象等 pending 事件原样返回，避免重复调用。
3. 在[辅助循环](../tools/perf/scalar_sidecar.c)中只在确认可同步提交时继续，每个成功调用只计一次，异常或等待只发布已完成前缀。保留预算、量子、音乐和输入让出点。差分检查相邻及交错写入、源缓冲复用、错误返回、对象释放、调用后立即绘制和 Present。对照需同时核对寄存器、着色器常量、线程状态、每帧入口与绘制计数。
4. 后续可独立试验 [D3DX 数学方法](../web/host/d3dx_math.mjs)，保留输入输出别名、矩阵奇异时的返回和输出栈重叠检查。[采样器与渲染状态](../web/host/d3d_state.mjs)涉及缓存失效和调试事件计数，不能去重。纹理绑定会改变引用生命周期，绘制可能挂起，均排除在这三组之外。

## 离线复现

在仓库根目录执行，无需镜像、构建或浏览器。

```sh
.venv/bin/python -B -m unittest tests.test_batch_coverage
.venv/bin/python -B -m tools.perf.batch_coverage reports/tes4-1.0.228-cb6aa2fb/pan-imports-1920x1080-a7ac99989bec-local.json
```

## D3D9 常量批处理实测

[辅助模块生成器](../tools/perf/constant_batch.py)仅在临时目录扩展标量模块，Wasm 共 1,275 字节。两个 COM 动态桩仍走已有的接收者检查和即时拷贝。命中时在同一批次继续执行，保留每次提交、量子和检查点。内置显示器的 `lost` 只读设备状态，试玩时仅固定读取函数，设备丢失的返回值仍会变化。没有显示器授权、动态拦截、不可识别的接收者等情况不走快速提交。

[真实客体差分](../tests/perf/constant_batch.mjs)使用独立实例，对照逐次 poll。覆盖窗口回调、错位源缓冲复用、常量写入与回读、HRESULT、设备丢失、释放、陷阱、换线程、绘制等待重试和 Present。两个引擎均通过。本机服务验证还使用 HTTP 实收脚本重跑该差分和两项标量测试。验证结束后端口及临时目录均已关闭或清理。

[双序报告](../reports/tes4-1.0.228-cb6aa2fb/constant-batch-1920x1080-e498f94dc7f1-local.json)使用 e498f94dc7f1、1080p 和同一个 1.0.228 室外存档。两边都启用连续标量批处理。A 禁止在常量写入后继续，B 开启。每次 Present 返回后才切换，每窗舍弃前 32 帧及尾部不完整组，保留原始记录。全部入选 A 帧命中为零，B 的 6,722,450 次 VS/PS 浮点常量写入全部命中。

| 顺序 | 每边帧数 | 每帧外层轮询 A / B | 每帧 B 写入 | B 更快组数 | 组均值 A−B 中位 ms | 扣等待及让出后 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 448 | 17,958 / 10,730 | 7,460 | 92 / 112 | 0.750 | 0.725 |
| BAABABBA | 452 | 18,006 / 10,762 | 7,479 | 85 / 113 | 0.875 | 0.700 |

| 顺序 | 均值 A / B ms | P95 A / B ms | P99 A / B ms | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|
| ABBABAAB | 32.66 / 31.61 | 35.8 / 34.4 | 44.4 / 38.8 | 17.37 / 23.82 |
| BAABABBA | 32.39 / 31.55 | 34.7 / 33.7 | 49.3 / 40.3 | 17.87 / 18.85 |

两窗 B 绘制比 A 多 22 和少 16 次。1,870 个混合间隔均超过 25 ms，平均 31.14 FPS，10 个超过 50 ms，最长 85.4 ms，音乐欠载 0 次。B 每帧约少 7,200 次外层返回，落在离线估计范围内。真实帧存在调度和工作量差异，不能按少返回的比例推断加速比例。

```sh
# 先依照 docs/lookup-batch.md 生成独立查表版并准备快测存档
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/constant-pair.json
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/constant-time.json --timing
.venv/bin/python -m tools.perf.check_compact_sidecar --lookup --constants --build build/fps-vlook/candidate
```

### 常量批处理独立计时

[连续启用 60 秒](../reports/tes4-1.0.228-cb6aa2fb/constant-time-1920x1080-e498f94dc7f1-local.json)共 1,838 个间隔，平均 **30.61 FPS**，均值 32.67 ms。前后窗分别为 30.68 和 30.54 FPS，最差 10 秒为 30.3 FPS。P95 为 35.1 / 34.7 ms，P99 为 46.1 / 46.6 ms，最慢 1% 为 15.60 / 16.89 FPS。总计 13,745,598 次合格调用，平均每帧返回外层约 10,858 次。

13 个间隔超过 50 ms。最长 96.1 ms，其中 58.8 ms 在等待。扣除显式等待与主动让出后还有两个间隔超过 50 ms，全部间隔的剩余均值为 32.20 ms，仍超 60 FPS 预算 15.53 ms。音乐到达 62 包，欠载 0 次。收到本机页数据 10,354,688 字节。相较[前次连续标量单跑](scalar-sidecar.md#连续批处理独立计时)，均值改善，两个窗口的 P99 均偏高。两轮独立启动的读取与系统负载不同，保留为选项。

## 在常量批处理上组合 D3DX 数学调用

[数学模块](../tools/perf/math_batch.py)共 1,391 字节。只对固定 PE 导入表中符合原提供者、参数、调用约定与调度要求的八项服务尝试批内继续。保留原有读写顺序、浮点计算、别名处理及奇异逆矩阵返回值。未绑定的入口、可变拦截和图像方法仍按原路径处理。两类调用可以分别启停。试玩选项 `--math` 同时开启常量与连续批处理。

[真实导入桩差分](../tests/perf/math_batch.mjs)覆盖 120 项目标边界和错位布局、后续调用栈被写入、特殊值、逆矩阵失败、预算及回调，另按室外单帧频次组合 3,689 次数学调用进行对照。使用临时服务实际收到的脚本和 e498f94dc7f1 复验已有两项标量、常量与数学差分均通过。

[同实例测量](../reports/tes4-1.0.228-cb6aa2fb/math-batch-1920x1080-e498f94dc7f1-local.json)两边始终启用常量合并，B 增加数学合并。2 个 30 秒窗口各去掉开头 32 帧及不完整组。B 全部入选帧的 3,429,524 次数学调用均以批处理提交，A 对应计数为零。两窗 B 的实际绘制分别比 A 多 13 和少 4 次。

| 顺序 | 每边帧数 | 轮询 A / B | B 每帧矩阵 / 向量 | B 更快组数 | 组均值 A−B 中位 ms | 扣等待及让出后 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 460 | 10,768 / 7,227 | 2,222 / 1,434 | 79 / 115 | 0.500 | 0.525 |
| BAABABBA | 476 | 10,797 / 7,236 | 2,233 / 1,438 | 86 / 119 | 0.475 | 0.425 |

| 顺序 | 均值 A / B ms | P95 A / B ms | P99 A / B ms | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|
| ABBABAAB | 31.69 / 31.22 | 34.8 / 33.3 | 42.7 / 44.3 | 17.27 / 17.70 |
| BAABABBA | 30.60 / 30.00 | 33.1 / 31.4 | 45.5 / 39.3 | 18.44 / 21.68 |

混合 1,941 个间隔为 32.33 FPS，12 个超过 50 ms，最长 87.8 ms，音乐欠载计数为零。首窗 P99 变差，其他三项长尾统计在两窗中的变化不能替代多场景持续验证。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/math-switch.json --math
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/math-time.json --math --timing
.venv/bin/python -m tools.perf.check_compact_sidecar --lookup --math --build build/fps-vlook/candidate
```

### 数学与常量组合独立计时

[独立运行](../reports/tes4-1.0.228-cb6aa2fb/math-time-1920x1080-e498f94dc7f1-local.json)采用 e498f94dc7f1 和 `--math`，全程保留连续批处理。1,907 个间隔平均 **31.75 FPS**，平均帧时间 31.50 ms，前后窗 P95 为 35.5 / 33.0 ms，P99 为 46.8 / 44.2 ms，最慢 1% 为 17.19 / 16.82 FPS，最差 10 秒为 31.2 FPS。共提交常量 14,284,771 次、数学 7,001,085 次，返回外层 13,810,332 次。13 个间隔超过 50 ms。最长 90.3 ms 位于第二窗检查点之后。音乐 63 包，欠载 0 次。扣掉等待与让出仍需 31.14 ms，较 60 FPS 预算多 14.47 ms。

## 锁操作与下一次线程号查询

在[室外导入记录](../reports/tes4-1.0.228-cb6aa2fb/pan-imports-1920x1080-a7ac99989bec-local.json)的每个保留帧内，查找 EnterCriticalSection 的返回地址 p 以及 GetCurrentThreadId 的返回地址 p + 6。两项都必须有明确名称。按每帧、每地址分别取两个次数的较小值，再累计。38 帧累计 220,569 次，平均 5,804.45 次。

| 返回地址 p | 对应线程号返回地址 | 同帧较小计数累计 |
|---|---|---:|
| 0x6f1a3f | 0x6f1a45 | 88,560 |
| 0x6dfb1c | 0x6dfb22 | 64,704 |
| 0x43093c | 0x430942 | 33,790 |
| 0x444d4b | 0x444d51 | 33,515 |

在本地生成的 regions.cpp 核对这四个入口，首条均为通过地址 0x9eb0d0 的间接调用。每帧仅保留最高频的 64 处，不能据此断言实际连续执行次数。即使以上全部可合并，单靠这四处要节省 1 ms/帧仍需每次净省约 172 ns。下一次实验应在成功加锁之后才检查剩余调度额度、实际导入目标、观察器、栈写入和陷阱。必须保留线程号查询各自的计数、返回地址和停止位置。

```sh
.venv/bin/python -B -m unittest tests.test_batch_coverage
.venv/bin/python -B -m tools.perf.batch_coverage --threads reports/tes4-1.0.228-cb6aa2fb/pan-imports-1920x1080-a7ac99989bec-local.json
```
