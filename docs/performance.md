# P0 采集接口

在仓库根目录运行 `node --test tests/perf/*.mjs`。合成时钟测试验证统计口径，另有 [Chrome 场景实测](../reports/tes4-1.0.228-cb6aa2fb/frame-network.html)可离线检查请求、读取和帧间隔的对应关系。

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

## 首个三角形列表前的开销

[scene-list 本机冷启动](../reports/tes4-1.0.228-cb6aa2fb/scene-list-streamed.json)使用 balanced 档和回环 HTTP，未连接 R2。引擎 20,552,113 B，资源 132,970,722 B，清单及索引 2,061,619 B，共 155,584,454 B。最大 Range 为 128 KiB。逐页核对物理范围，没有重叠下载。网络计数只涵盖打包传输层。

内存页缓存峰值受 64 MiB 预算限制，采样结束时使用 67,053,855 B。OPFS 保存了 134,944,790 B，超过原 128 MiB 上限 727,062 B。此次没有跳过写入。运行期间恢复 27 页和 16 个索引分片。随后单独回读启动资源，从磁盘恢复 6,578,599 B，网络接收 0 B。

从确认新游戏到列表绘制返回，含最后的读回和剩余请求收尾，共 70,883 ms。这个窗口接收 95,976,890 B，100 ms 峰值 327,680 B，1 s 峰值 2,139,136 B，30 s 峰值 56,492,544 B。106 次加载呈现中，按确认时刻作为起点，有 18 个间隔超过 1 s。第 69 至 70 帧间隔最长，耗时 3,395.2 ms，接收 6,640,128 B，其中执行 764.9 ms，等待 2,628.7 ms。

在全部 36,655.3 ms 的异步等待中，仅有纹理归档读取挂起的时间为 24,363.4 ms，仅有网格归档的时间为 8,110.2 ms。后续预取实验应在相同速率上限比较这两组等待、长间隔和多读字节。测量包含逐帧 GPU 拷贝和回读，尚无交互场景 60 FPS 数据。

[另一轮独立冷启动](../reports/tes4-1.0.228-cb6aa2fb/scene-strip-streamed.json)使用此前 385,895 个基本块的构建，在第一条可编程绘制返回时停止。加载窗口长达 309,071 ms。OPFS 跳过 23 次写入，合计 659,132 B，指定的热读仍未触发下载。两轮的加载时间差异大，运行时还存在其他本机负载，不能从单次结果推算版本提升。

## 527 条场景绘制的 WebGPU 提交开销

[Chrome 冷启动实测](../reports/tes4-1.0.228-cb6aa2fb/scene-527-streamed.json)使用 `--packed --scene-draws 527 --report`。640×480 离屏目标上共提交 387,254 个三角形。第 44 至 527 条合计改变 307,199 个像素，其中 104,858 个的 alpha 改变。第 451、452 条使用空立方体采样槽。27 组新增程序的摘要和三角形数与[本地调用记录](../reports/tes4-1.0.228-cb6aa2fb/scene-type-local-trace.json)一致。

两个常量缓冲区由所有管线共享。按实际打包后的长度和值逐字比较，跳过 371 次相同写入，实际写入 683 次、472,240 B，省去 74,064 B。每条管线只留最后一个绑定组，纹理视图或采样器变化时重建，累计创建 275 个。显式声明两个常量槽，保证没有读取常量的像素程序也可使用相同绑定规则。这里仍然每条绘制单独提交，尚未衡量连续帧的耗时。

本次 balanced 回环 HTTP 共接收 155,667,513 B，单次 Range 最大 131,072 B。确认新游戏后 70,095 ms 内接收 95,976,890 B，1 秒峰值 2,118,144 B。启动资源回读未再次下载。数据包含诊断和读回的时间开销，未在公网 R2 测试。

## 首次场景呈现的网络开销

[本地 balanced 记录](../reports/tes4-1.0.228-cb6aa2fb/scene-present-streamed.json)从冷启动至首次场景呈现累计传输 155,799,446 B，含压缩引擎 20,635,600 B、压缩资源页 133,101,794 B 以及清单和索引 2,062,052 B。Range 上限 128 KiB。热读选定启动资源时从磁盘恢复 6,578,599 B，新增网络传输 0 B。

确认新游戏后至场景呈现及在途请求收尾共 74,359 ms，接收 96,107,962 B。仅此窗口的 1 秒到达量 P95 为 2,052,608 B，峰值为 2,139,136 B。这些数字包含加载、转译与 GPU 读回时间，未测公网 R2 或连续游玩。

## 连续场景呈现基线

通过 `--packed --scene-immediate 12 --report` 在本地 Chrome 复测逐条提交，换成 `--packed --scene-frames 12 --report` 复测批处理。每次原版 Present 返回后立即继续来宾执行，把后台缓冲区与画布分别复制到读回缓冲区，最后统一映射。仅统计相邻 RGB 有变化的画面。每帧两份 640×480 BGRA 复制需要 2,457,600 B 的临时空间，短测试上限为 24 帧。计时为 Worker 的原版 Present 间隔，包含两份复制的提交开销，未测显示器刷新。

[逐条提交基线](../reports/tes4-1.0.228-cb6aa2fb/scene-frames-12-streamed.json)中，12 帧均与各自画布一致，11 次相邻比较均有 RGB 变化。11 个间隔共 1,199.7 ms，约 9.17 FPS，最长 130.4 ms。每帧 531 条可编程绘制，各单独提交。首尾采样间只新增 65,536 B 的传输。最后映射另耗时 17 ms。此短样本用于定位瓶颈，不能代替 1080p 连续游玩测试。

### 合并可编程绘制

[批量提交实测](../reports/tes4-1.0.228-cb6aa2fb/scene-batched-12-streamed.json)沿用同一个 Wasm 和 640×480 诊断配置。两轮每帧都执行了 531 条可编程绘制。批量提交的 11 个间隔共 854.4 ms，约 12.87 FPS，最长 90.3 ms，最后映射另耗时 5.4 ms。每帧均有 RGB 变化，画布与后台缓冲区逐像素一致。两轮的来宾时钟不同，不能根据这些结果断言不同轮次之间的画面完全相同。

12 帧共 6,372 条可编程绘制，累计 631 次渲染提交及 331 次常量上传。计数仅针对可编程通道。常量通过 1 MiB 环形缓冲区的动态偏移绑定，队列上传共 6,549,024 B，包含对齐空隙。有效载荷 5,676,912 B。切换附件、即将修改在用资源、清屏、固定管线绘制、读回或呈现时先提交。每条管线的绑定组可复用，偏移在编码绘制时确定。批量处理减少提交次数，也会增加对齐填充和 CPU 暂存空间。

## 场景基本块与宿主调用采样

用 [scene-blocks.json](../reports/tes4-1.0.228-cb6aa2fb/scene-blocks.json) 中的命令复测。Node 诊断从首个合成场景的 Present 开始，至第 13 个 Present，累计 12 个间隔。加 `--profile-scene` 后仅在该窗口按平均每 128 个基本块一次的几何分布采样。采样分段不提前把控制权交还调度器。记录最后完成的基本块地址。暂停于导入或错误时不记录未完成的块。前 32 项按样本数排序，含覆盖这些块的地址页统计。

本次有 198,379 个样本，覆盖 5,299 个不同入口。00714C37 和 00714C3B 是同一数组搜索循环的两个基本块，合计 26,036 次。006D34B8 是按步长搬运三个 32 位字段的循环，采样 7,894 次。宿主计数器同期记录 465,553 个处理完的调用。临界区进入和退出各 62,636 次，引用计数增减合计 123,386 次，取当前线程号 53,830 次。频次不能直接换算成耗时。此命令使用模拟显示，性能对照仍需 Chrome 实绘。

### 临界区和引用计数

`node tools/perf/scene_imports.mjs` 交替执行带参数数组和预绑定标量的两种宿主路径。每轮 100,000 次真实 Wasm 导入，均匀覆盖临界区进入和退出、当前线程号、引用计数增减。单独验证有竞争时的调用帧以及重试。预热三轮后各取十一轮的中位数。两次结果为 16.15 → 12.40 ms 和 11.36 → 10.35 ms，包含测试用的堆栈设置与结果校验。

[24 帧 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/scene-batched-24-streamed.json)可通过 `--packed --scene-frames 24 --report` 复测。 23 个间隔均有 RGB 变化，共 1,608.4 ms，约 14.30 FPS，P95 为 76.0 ms，最长 96.6 ms。最后映射另耗时 11.1 ms。场景首尾之间新增下载 65,536 B。与此前 12 帧记录相比，预热比例及背景负载不同，不能把全部差值归因于宿主改动。

### 短循环分发实验

`--scene-loops` 是 1.0.228 的可选构建参数。先按通常步骤保留 `build/post`，然后构建实验目录。回归和微基准使用相同的输入与编译选项。

```sh
.venv/bin/python -m tools.export.refine --post-window --scene-loops --source generated/arena1024 --output generated/linked
JOBS=4 ./build.sh wasm --source generated/linked --output build/linked --cache build/obj-cache
node tests/post_window.mjs build/linked
node tools/perf/scene_loops.mjs build/post build/linked
node tools/perf/dispatch.mjs build/post build/linked
```

导出时验证入口、分支、目标和所属翻译单元。只在对应的 4 KiB 代码页检查循环首地址。命中后直接调用同一个翻译单元里的原版基本块，按原有预算逐块计数。遇到侧出口、异常或预算用尽即停止直连，保留最后执行的 PC。普通分发仍能从循环中的任一已知基本块恢复。合成测试包括查找命中与未命中、重叠读写、非对齐地址、负步长、零步长和在任意块边界让出后恢复。两种 Wasm 的 573 次 CPU、内存及停止状态对照均一致。

本机 Node 每轮 524,288 次迭代，预热 3 轮，交替执行 11 轮后取中位数。00714C37 查找由 8.31 降至 2.23 ms，006D34B8 复制由 5.20 降至 2.30 ms。独立的 0042D4C0 扫描对照运行 1,048,576 个块，耗时由 7.28 增至 7.62 ms，反序复测由 7.25 增至 7.62 ms。长循环不能代表游戏内实际迭代次数。该选项默认关闭。

在 `tools.accept_winmain` 使用 `--build build/linked --packed --scene-frames 23 --report`，将输出的 scene-batched-23-streamed.json 单独存为[直连实验记录](../reports/tes4-1.0.228-cb6aa2fb/scene-loops-23-streamed.json)。Chrome 640×480 共执行 12,213 次可编程绘制。22 个帧间隔的 RGB 均有变化，总计 1,625.5 ms，约 13.53 FPS，P95 为 81.8 ms，最长 91.8 ms。首尾之间新增 65,536 B，缓存样本复读新增 0 B。此前 14.30 FPS 的样本来自较早构建，帧数与系统负载也不同。没有证据表明该开关能提高实际场景帧率。

### 将帧间隔与请求、到达、文件读取对齐

在本地 Chrome 执行 1.0.228 打包场景测试。已有[60 帧记录](../reports/tes4-1.0.228-cb6aa2fb/scene-batched-60-streamed.json)时，只运行第二条命令即可离线生成[交互时间轴](../reports/tes4-1.0.228-cb6aa2fb/frame-network.html)和[分桶数据](../reports/tes4-1.0.228-cb6aa2fb/bandwidth.json)。原始记录来自 391,758 块构建，未启用角色确认路线的立方体纹理。复测时可更换帧数，在相邻文件中保存新记录。

```sh
.venv/bin/python -m tools.accept_winmain --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --scene-frames 60 --report
node tools/perf/frame_network.mjs reports/tes4-1.0.228-cb6aa2fb/scene-batched-60-streamed.json
```

从创建流式客户端起，用同一个 Worker 的时钟记录每 100 ms 的请求字节、到达字节、在途峰值、挂载层 readAt 调用次数和取消字节。分桶左闭右开，空闲桶继承未完成请求。加载起点偏移量与原版 Present 时间相加即可对齐。滑动峰值从原始传输事件计算，P95 从每 100 ms 采样的完整窗口计算。缓存复读位于统计区间之后。未启用推测预取，未单独测量网络阻塞时长。

| 本次冷启动与场景采样 | 实测 |
|---|---:|
| 到达总量 / 最大 Range | 156,002,997 B / 128 KiB |
| 1 秒请求峰值 / 5 秒请求峰值 | 2,118,144 B / 10,000,896 B |
| 1 秒到达 P95 / 在途峰值 | 2,029,984 B / 156,899 B |
| 挂载层读取 / 缓存样本新增传输 | 6,650 次 / 0 B |
| 59 个帧间隔 / 平均 Present 频率 | 5,018.7 ms / 11.76 Hz |
| P95 / P99 / 1% low | 105.9 ms / 140.1 ms / 7.14 FPS |

所有相邻画面都有像素变化，所有间隔都超过 50 ms。第 5 帧前收到场景内唯一新增的 64 KiB，当次间隔 88.7 ms。四个超过 100 ms 的间隔均没有新到达量。最慢的第 25 和 49 帧紧随 24 帧读回批次切换，分别用时 140.1 和 125.4 ms。首尾间累计执行 4,583.2 ms，包含 Wasm 与同步宿主调用。显式挂起 5.8 ms，包含定时器等多种等待。其余时间包括检查和批量读回。下一步应单独测量执行热点与去掉读回后的帧间隔。

此记录覆盖角色创建界面，没有测量显示器实际刷新、十秒低谷、连续游玩或公网 R2。当前平均帧率离 60 FPS 仍有较大差距。

### 首尾读回的 120 帧对照

在浏览器运行 `--packed --scene-timing 120 --report`。同一场景仅在第 1 和第 120 次 Present 复制后台缓冲与画布，在最后一次返回后统一映射。第 2 次调用作为计时起点，最后一个时间戳早于末帧复制。中间每次检查提交增量、原版返回值、返回地址和时间顺序。像素检查只覆盖首尾。工具对空白、完全相同或前后台不一致的首尾结果报错。用以下命令复测，第二行可离线重建[计时图](../reports/tes4-1.0.228-cb6aa2fb/timing-frame-network.html)及[带宽数据](../reports/tes4-1.0.228-cb6aa2fb/timing-bandwidth.json)。

```sh
.venv/bin/python -m tools.accept_winmain --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --scene-timing 120 --report
node tools/perf/frame_network.mjs reports/tes4-1.0.228-cb6aa2fb/scene-timing-120-streamed.json
```

[Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/scene-timing-120-streamed.json)使用 391,772 块构建。第 2 至 120 帧共 8,140.2 ms，118 个间隔平均每秒提交 14.50 次，P95 为 75.7 ms，P99 为 77.6 ms，最长 79.9 ms。首尾有 302,623 个 RGB 像素发生变化。中间帧未读回，无法求出实际画面变化次数或显示帧率。样本不足 10 秒。最终映射等待 24.5 ms，位于计时窗口外。

同一窗口同步执行 7,487.7 ms，显式等待 4.9 ms，下载 64 KiB。全部间隔超过 50 ms，即使不做中间帧读回，仍需降低游戏与宿主同步执行开销。完整冷启动累计 156,009,341 B，1 秒到达峰值 2,139,136 B。与上面的 60 帧记录所用的构建和时长不同，不能把两者的速度差全部归因于减少读回。
