# 本机 Wasm 与资源响应共用发送预算

[发送模块](../tools/play_wasm_stream.mjs)为使用 Node HTTP 的本机试玩提供可选限速。沿用原有的整文件 200 响应，浏览器可以继续调用 `WebAssembly.instantiateStreaming`。打开限速后，原版 Wasm 仍须完整传输一次。限速调整传输节奏，无法减小冷启动文件体积。浏览器命中可复用的 ETag 时继续走原来的 304 路径。

## 接入位置

在创建服务时按配置决定是否创建一个 `createPlayStream`。同一服务的 Wasm 请求和游戏资源请求必须使用同一实例才能共享发送速率。未启用时保留原来的文件流和 `res.end(bytes)`。

```js
import {createPlayStream} from './play_wasm_stream.mjs';

const streamer = limit ? createPlayStream({
  profile: 'balanced',
  onError: ({kind, error}) => console.error(kind, error.message)
}) : undefined;
```

1. 在 [play.mjs](../tools/play.mjs) 中保留 [acquire](../tools/play_build.mjs) 校验、ETag、`X-ReOblivion-Wasm`、Cache-Control 及 304 分支。提前断开和 304 仍由路由关闭文件。200 分支写好 `Content-Type: application/wasm`、`Content-Length: size` 后，在原来的 `file.createReadStream` 前加入以下判断。

   ```js
   if (streamer) return streamer.wasm(res, verified);
   ```

   `verified` 是同一次 `acquire()` 得到的对象，至少含 `file` 和 `size`。调用后由模块负责结束或销毁响应并关闭文件。不要重新按路径打开、调用原来的 pipe、再次结束响应或再次关闭文件。读取从绝对位置 0 开始。即使旧句柄刚刚用于校验，或构建文件在传输中被新构建替换，读取仍指向已经打开的那份内容。

2. 如需限制与资源页的重叠，在 `/asset/…` 分支保留版本检查、挂载读取、缓存和 Content-Type 头。在原 `res.end(bytes)` 前加入以下判断。

   ```js
   if (streamer) {
     res.setHeader('Content-Length', bytes.byteLength);
     return await streamer.asset(res, bytes);
   }
   ```

   每份 `bytes` 是 1 至 65,536 字节的 Uint8Array。调用方继续通过原 `finally` 释放挂载句柄。必要时可传第三个参数 `{priority: 'blocking'}` 让关键音频页优先获得下一个许可。默认 `needed` 与其他资源页和 Wasm 按排队先后取得许可。未接入该分支时，模块只限制 Wasm。

## 速率与取消

模块复用 [令牌桶](../web/r2/pacing.mjs)。`economy`、`balanced` 和 `fast` 的默认速率分别为 0.5、2 和 4 MiB/s。可传 `maxRate` 覆盖速率，单位为 B/s。`concurrency` 可选 2 至 4，默认 4。

每个 Wasm 响应最多准备一个 64 KiB 块，最后一块按实际长度扣费。等待期间不会读取更多文件。获得许可后同步调用 `res.write`，若返回 false 则等到 drain 再释放在途许可、读取下一块。每次发送都从实际许可时刻重新计算下一次最早发送时间。长时间阻塞或暂停不会积累可一次补发的时间片。客户端断开会立即取消排队或 drain 等待。已有的磁盘读取最多等当前一次读取结束，然后释放句柄。

两个方法均返回 `Promise<boolean>`。响应完成且成功关闭句柄时为 true，中途断开或失败为 false。读取不足或写入失败时销毁响应并通知 `onError({kind,error})`。可选的 `onSend({kind,bytes,at,offset})` 在调用 write 后记录发送，`kind` 为 wasm 或 asset，`at` 为本进程单调时钟毫秒，`offset` 为该响应内的起始字节。回调宜保持轻量。

`streamer.stats()` 返回档位、B/s 速率、等待许可的任务数 `queued`、当前与最高占用的许可字节 `flight` 和 `peakFlight`、累计写入的 `wasmBytes` 和 `assetBytes`、分块数 `chunks`、完成数 `completed`、中断数 `cancelled` 和错误数 `errors`。这些指标衡量应用调用 HTTP 写入的节奏，包含中途断开前已写入的分块。内核缓冲、实际网络到达和浏览器编译进度应另测。可与[浏览器资源限速](play-pacing.md)一起使用，浏览器请求调度和服务器发送各自计时。两侧都启用时需检查额外排队时间。

## 无端口测试

```sh
node --test tests/host/play_wasm_stream.test.mjs tests/host/play_build.test.mjs tests/r2/pacing.mjs
```

[测试](../tests/host/play_wasm_stream.test.mjs)使用内存 Writable、虚拟时钟和连接内存 Duplex 的 ServerResponse。覆盖尾块、部分读取、长停顿、并发资源优先级、回压、排队与 drain 取消、短文件、套接字错误、文件关闭、原有 MIME、长度和 ETag。不需要联网、开放端口或部署。

## 在试玩服务中启用

`node tools/play.mjs 8937 --simulate-budget balanced` 在指定端口启用服务进程共用的 2 MiB/s 发送预算。也可选择 `economy` 或 `fast`。常规试玩省略 `--simulate-budget balanced`，不限制下载速度。旧命令中单独传入的档位名会被忽略。启用时一般直接访问根地址即可，无需同时在浏览器打开 `#balanced`。旧服务需重启才会读取新参数。注意同一端口对应同一个浏览器存储来源。

运行 `node tools/accept_play_stream.mjs` 会在临时端口 18963 启动测试服务，结束后自动关闭。真实回环测试先取消一条下载，再并发接收完整 Wasm 和 32 个不同的 64 KiB 资源页，最后验证 ETag 对应的 304 无响应体。实测 a559c930 的 124,405,793 字节与本机清单摘要一致。总计 126,502,945 字节，资源页在 1.17 秒时读完，Wasm 在 64.08 秒时结束。客户端观察到滚动 100 ms 和 1 秒峰值分别为 320 KiB 和 2 MiB。该结果包含 TCP 和事件调度造成的分组，未统计 HTTP 头或先前取消的下载。
