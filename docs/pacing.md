# 请求节奏控制

`web/r2/pacing.mjs` 只分配发起许可，不联网。所有大请求和重试共用一个 `createPacer()` 实例。调用方负责跨 Worker 共享、缓存查询、切分 Range、接收量测量和校验。profile 可选 economy、balanced（默认）、fast，参数见计划 11.2。maxRate 以 B/s 覆盖档位速率，setRate 可在此上限内调整。时钟 clock 使用单调毫秒，默认 performance.now。

1. 缓存未命中后调用 `enqueue(id, bytes, {priority, deadline, expires})`。字符串 id 标识同一段内容，编码长度不得超过实例的 burst。优先级依次为 blocking、needed（默认）、prefetch。同级按绝对截止时间排列。预取必须传未来 4 秒内的 expires。预取容量不足、过期、已有未消费内容或同名任务仍在中止时返回 false。对真实需求需复查缓存或在中止结束后重排。
2. 每次状态变化后调用 `poll()`。若返回 id、bytes、signal，立即用该 signal 发起一个请求并再次调度。若返回 wakeAt，按此绝对毫秒预约下一次调度，null 表示只等外部事件。更早的需求到来时重新调度。
3. 每个真实等待者退出时调用一次 `cancel(id)`。仅最后一个退出时中止传输。每次发起都必须在完成或中止后调用一次 `finish(id, verified)`，成功校验传 true。已验证的预取在首次使用或淘汰时调用 `consume(id)`。
4. 切换场景用 `clearHints()` 清空无人等待的提示，后台或积压期间用 `pausePrefetch(true)` 停止新增与发起预取。恢复时传 false。stats() 返回队列提示数、排队与在途预取字节、已验证未消费字节及总在途字节。

运行 `node --test tests/r2/pacing.mjs` 验证合成时序。测试不代表实际浏览器接收曲线。
