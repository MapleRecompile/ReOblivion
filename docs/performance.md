# P0 采集接口

在仓库根目录运行 `node --test tests/perf/*.mjs`。测试使用合成时钟，只验证统计口径，尚无游戏帧率、网络或采集开销实测。

- 每个场景创建 `createTelemetry({ build, profile, environment, trace })`（`web/telemetry.mjs`）。环境记录 CPU、GPU、浏览器版本、供电、刷新率、DPR、实际渲染尺寸、画质、路线及缓存模式。默认时钟是 `performance.now()`，自定义 `clock` 必须返回同一时间轴的单调毫秒数。正式测量和完整追踪分开跑，并对照关闭采集的开销。
- 每次实际呈现调用 `frame(frameId, visibleFrame, {scene, cell})`。观测号严格递增。游戏内容编号只在独立新画面时递增，重显沿用旧号，空帧、插值和页面动画传 `null`。调用时刻记为 present，需要用浏览器呈现轨迹核验。开启 trace 可附加 inputTime、guestBegin、submit、ioWait（毫秒）、uploadBytes、queueDepth。
- 调用 `io(frameId, kind, bytes, {cache, requestId})`，异步完成沿用发起帧号。read 记录逻辑读取与缓存状态。request 记录每次发起的编码载荷（含重试），arrival 记录每段实际到达的编码字节，cancel 记录未到达的剩余字节。trace 另保留 asset、offset。在途量按全局收支统计，调用方需正确配对各请求。
- 场景结束后将 `snapshot()` 传给 `tools/perf/metrics.mjs` 的 `frameMetrics` 和 `ioMetrics`。默认保留 16384 次呈现与 32768 个 I/O 事件。按需指定 frameCapacity、ioCapacity。覆盖后快照记录 dropped，统计函数拒绝不完整历史。长路线需另做分批导出。
- 平均帧率使用整个采集区间 (start, end]，起点帧作基准。最差 10 秒包含尾部停顿。帧间隔仅统计相邻独立新帧，1% low 取最慢 1%（向上取整）的平均间隔换算，连续漏刷按最长间隔和 60 Hz 估算。网络窗口单位为字节，除以窗长秒数得到 B/s。峰值按事件精确计算，P95 每 100 ms 取完整的左闭右开窗口，样本不足返回 null。
