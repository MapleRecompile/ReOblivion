# P0 采集接口

在仓库根目录运行 `node --test tests/perf/*.mjs`。测试使用合成时钟，只验证统计口径，尚无游戏帧率、网络或采集开销实测。

- 每个场景创建 `createTelemetry({ build, profile, environment, trace })`（`web/telemetry.mjs`）。环境记录 CPU、GPU、浏览器版本、供电、刷新率、DPR、实际渲染尺寸、画质、路线及缓存模式。默认时钟是 `performance.now()`，自定义 `clock` 必须返回同一时间轴的单调毫秒数。正式测量和完整追踪分开跑，并对照关闭采集的开销。
- 每次实际呈现调用 `frame(frameId, visibleFrame, {scene, cell})`。观测号严格递增。游戏内容编号只在独立新画面时递增，重显沿用旧号，空帧、插值和页面动画传 `null`。调用时刻记为 present，需要用浏览器呈现轨迹核验。开启 trace 可附加 inputTime、guestBegin、submit、ioWait（毫秒）、uploadBytes、queueDepth。
- 调用 `io(frameId, kind, bytes, {cache, requestId})`，异步完成沿用发起帧号。read 记录逻辑读取与缓存状态。request 记录每次发起的编码载荷（含重试），arrival 记录每段实际到达的编码字节，cancel 记录未到达的剩余字节。trace 另保留 asset、offset。在途量按全局收支统计，调用方需正确配对各请求。
- 场景结束后将 `snapshot()` 传给 `tools/perf/metrics.mjs` 的 `frameMetrics` 和 `ioMetrics`。默认保留 16384 次呈现与 32768 个 I/O 事件。按需指定 frameCapacity、ioCapacity。覆盖后快照记录 dropped，统计函数拒绝不完整历史。长路线需另做分批导出。
- 平均帧率使用整个采集区间 (start, end]，起点帧作基准。最差 10 秒包含尾部停顿。帧间隔仅统计相邻独立新帧，1% low 取最慢 1%（向上取整）的平均间隔换算，连续漏刷按最长间隔和 60 Hz 估算。网络窗口单位为字节，除以窗长秒数得到 B/s。峰值按事件精确计算，P95 每 100 ms 取完整的左闭右开窗口，样本不足返回 null。

## 进入 WinMain 后首次窗口查询的成本

在构建补译候选后，指定 `REOBLIVION_IMAGE` 并运行 `node tools/bench/startup.mjs`。每次启动五个独立 Node 进程，逐个执行。先把验证过的模板载入内存并完成 Wasm 实例化，再计时到窗口查询通过断言。包括初始化、协作让出、配置读取及校验，排除了编译和磁盘读取。该测试无法衡量帧率。

本机 Node v25.6.0，候选 Wasm SHA-256 前缀 `31e70a3660bb`，前后均到达同一目标，818,569 次已处理事件，50 个不同符号或 CPU 查询。

| 版本 | 五次耗时（ms） | 中位数（ms） |
|---|---|---:|
| 逐次查找提供者 | 1382、1393、1378、1390、1374 | 1382 |
| 预绑定静态调用并简化参数读取 | 1146、1176、1181、1329、1324 | 1181 |

本次中位数下降约 14.5%。普通运行的服务集合随实例固定。调试器如需在执行中切换拦截点，声明 `mutableBindings: true`，每次按当前状态解析。堆、TLS、临界区、未实现调用的停点和栈校验仍由原处理器负责。

## 分派器的本地对照

最终 `--post-window` 导出按 4 KiB 客体代码地址页选择翻译单元。跨单元页再比较分界地址，连续单一归属页共享分支体。分片内部仍用完整 VA 匹配入口。未映射的指令、页内空洞和边界外地址保持原停止语义。分派页只影响 CPU 控制流，与资源传输使用的 64 KiB 页无关。

从相同的 arena 快照生成两个独立候选，输出目录选用尚不存在的路径。只读导出会拒绝覆盖既有不同快照。

```sh
.venv/bin/python -m tools.export.refine --post-window --baseline --source generated/arena1024 --output generated/binary
.venv/bin/python -m tools.export.refine --post-window --source generated/arena1024 --output generated/paged
./build.sh wasm --source generated/binary --output build/binary --cache build/obj-cache
./build.sh wasm --source generated/paged --output build/paged --cache build/obj-cache
node tools/perf/dispatch.mjs build/binary build/paged
```

- 构建器按实际编译单元和源码映射重建应有的分页分派表，拒绝不一致的代码和交叠区间。独立测试见 [test_page_dispatch.py](../tests/test_page_dispatch.py)，用编译后的分派与顺序区间判断逐地址对照。
- 本机 333,536 块、281 个翻译单元的对照快照，除清单外仅 `dispatch.inc` 不同。共核对 6,146,380 个地址。固定执行 1,048,576 次 0042D4C0 字符串扫描循环，交替顺序运行两版本。跳过 3 次预热后，各取 11 次的中位数。两轮分别为 46.39 → 7.50 ms、47.01 → 7.86 ms。检查计数耗尽处和读到终止符后的 PC、指针与低字节结果。
- 同版本本地镜像启动均运行到 004FDFE0，停止时八个通用寄存器和栈顶八个字相同。两次读取主文件均为 2,827 次、28,701,293 B，涉及 722 个页。模拟 Present 请求分别为 8 次和 5 次，受加载耗时影响。未由这些数字推算场景帧率或整段启动加速比。

## 新游戏加载中的线程局部存储

[跟踪工具](../tools/trace.mjs)在确认新游戏以及跟踪停止时各读取一次运行时累计调用数。两次快照的差值写入 `build.loadingCalls`，列出最常见的 12 项和其余调用数。该指标用于排序，不能直接推断耗时比例。

[重叠事件构建的模拟加载](../reports/tes4-1.0.228-cb6aa2fb/overlap-local-trace.json)记录 74,065,187 次宿主调用，其中 GetLastError、TlsGetValue 和 SetLastError 共 70,503,333 次，约占 95.2%。原版 00968038 先保存错误码，取出线程局部数据，再恢复错误码。运行时现在复用刚创建的返回事件，固定绑定的三项调用通过标量传参。保留原有签名、栈范围、返回地址、线程调度及逐次计数。动态拦截仍走通用路径。

在 Node v25.6.0 下，使用同一份 91efd74 对应的 Wasm，交替执行该版本与 efdc68b 的宿主。运行 `node tools/perf/tls.mjs build/post`，每个进程预热 3 轮，再取 11 轮的中位数，每轮执行 100,000 次原版 getter。每次检查返回值，结束时核对错误码及三项调用总数。对照时将 efdc68b 中的测试脚本也用于旧宿主。

| 宿主版本 | 进程一 (ms) | 进程二 (ms) | 进程三 (ms) | 中位数 (ms) |
|---|---:|---:|---:|---:|
| 91efd74 | 97.62 | 93.72 | 96.19 | 96.19 |
| efdc68b | 48.47 | 49.23 | 48.86 | 48.86 |

该微基准含寄存器复位和宿主调度，排除编译、线程局部存储分配和初始化。耗时减少约 49.2%。它不测 WebGPU、网络和场景帧耗时，不能据此判断 60 FPS 是否达标。

## 逐帧加载和分块接收

本地 Chrome WebGPU 通过 `--packed --loading-assets` 验证 16 次加载呈现。每次 Present 成功时记录自 New Game 开始的微秒数 `atUs` 和加载阶段已收到的累计字节数 `bytes`，同一次调用的异步重试不重复记账。`readbackUs` 从呈现成功开始，含复制、映射、像素比对和颜色统计。两次提交之间还可能执行其他线程，不能把扣除回读后的时间都算成网络等待。

| 构建 | 第 14 到 15 帧间隔 | 其间接收 | 第 15 到 16 帧间隔 | 其间接收 |
| --- | ---: | ---: | ---: | ---: |
| [矩阵](../reports/tes4-1.0.228-cb6aa2fb/matrix-pair-streamed.json) | 2,556.2 ms | 3,921,822 B | 2,456.6 ms | 4,802,560 B |
| [世界计时器](../reports/tes4-1.0.228-cb6aa2fb/world-timer-streamed.json) | 2,549.1 ms | 3,921,822 B | 2,476.1 ms | 4,802,560 B |

两次测试都使用 balanced 档，单次 Range 最大 128 KiB。100 ms 到达峰值 320 KiB，1 s 峰值 2,118,144 B。两段较长间隔收到的字节数占这 16 帧期间总量的约 78%。前一帧回读均小于 4 ms。应优先区分关键文件等待、解码与运行时执行时间，再用相同带宽上限验证提前读取能否缩短间隔。加载画面提交间隔不代表游戏交互帧率。

[插值器构建](../reports/tes4-1.0.228-cb6aa2fb/bool-pose-streamed.json)开始记录两个累计计时值。用相邻提交之差看单次间隔。runUs 统计 Worker 在 rt.run 内的墙钟时间，含 Wasm、宿主和图形命令提交。waitUs 只统计 Worker 在异步暂停处等待恢复的时间，可能含文件、定时器和 GPU 回读。readbackUs 可能与上述时间重叠，不能再次相加。其余差值包括调度和测量开销。

第 14 到 15 帧间隔 3,009.3 ms，执行 1,190.9 ms，等待 1,818.1 ms。第 15 到 16 帧间隔 2,034.3 ms，执行 679.1 ms，等待 1,354.1 ms。两段时间都有大量执行工作。报告无法单独归因给网络、GPU 或解压。

## 暂停时的文件读取

[时间回调构建](../reports/tes4-1.0.228-cb6aa2fb/scene-delta-streamed.json)在每次 Worker 等待恢复前，对尚未完成的虚拟文件读取按文件名去重。每段等待只计入一组。仅有一个归档时记录归档名，有多个文件时计入 multiple，没有挂起读取时计入 none。其他路径归入 other。统计从进入 New Game 到最后一次采样呈现，排除捕获完成后等待剩余读取结束的时间。

本地 HTTP、balanced 档、16 次呈现。累计执行 3,621.6 ms，等待 4,098.4 ms。分组结果为纹理归档 1,324.9 ms、网格归档 1,218.1 ms、多个文件 1,545.9 ms、无文件 9.5 ms。最后一次提交时已接收 11,386,719 B，全部读取结束时共 11,517,791 B。两者相差 128 KiB，不能把最后到达的这一段算入画面提交前的下载量。

挂起读取可能包括解压、缓存和本地文件操作，也可能与 GPU 回读、定时器等待重叠。这项统计适合挑选预取实验对象，不能用于直接推算网络耗时。
