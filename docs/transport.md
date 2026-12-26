# N1 按需读取

所有 URL 及重试共享一个 `createTransport({ pacing, manifests, timeoutMs, retries, onTransfer })` 实例。pacing 选项见 [请求节奏控制](pacing.md)。接口返回 Promise，成功值为独立的 Uint8Array。

- `readRange(url, start, end, total, options)` 接收半开区间和已知对象总长，按 128 KiB 或更小的档位上限拆单段。只接受匹配的 206，禁止重定向、整包回退和 HTTP 内容变换。调用方应只传实际需要的缺页，结果按请求区间分配内存。
- `readManifest(url, options)` 只允许 manifests 这个 Map 中列出的 URL，值为可信编码字节数，最大 64 KiB。只接受 200 且实际长度须一致。
- options 支持 signal、priority（needed 或 blocking）与绝对毫秒 deadline。同一物理区间合并等待者，最后一个取消时中止。每次尝试默认超时 15 秒，网络异常、超时及临时状态码最多重试两次。协议不符直接失败。
- `onTransfer(kind, bytes, id)` 记录 request、arrival 与 cancel（未到达余额），id 标识物理请求，重试沿用。arrival 按读取到的响应体分块计，超长异常块也记实际大小。部署必须禁用 HTTP 压缩，跨域须暴露 Content-Range、Content-Encoding 和 Content-Length。实际线路开销另需浏览器网络跟踪。

此层不负责缓存、内容哈希、预取预测和 Worker 会话隔离。运行 `node --test tests/r2/transport.mjs` 使用模拟 fetch 验证。
