# 本机试玩的按需资源限速

[普通读取器](../web/play-assets.mjs)保持原来的按需读取与缓存行为。[可选读取器](../web/play-pacing.mjs)使用同一套 64 KiB 分页、相对路径、版本 URL 和内存 LRU，为一个挂载内的所有资源文件共用一份预算。单个读取器不控制 Wasm、脚本、个人 Mod、其他标签页或其他 Worker。这里没有部署 R2，也没有对服务器出口限速。

## 调用与调参

```js
import {assets} from './play-assets.mjs';

const source = limit
  ? (await import('./play-pacing.mjs')).pacedAssets(files, fetch, 2048, assetVersion, {
      profile: 'balanced',
      concurrency: 4,
      retries: 0
    })
  : assets(files, fetch, 2048, assetVersion);

const bytes = await source.readAt(file.path, offset, count);
const {received, hits, pages, pace} = source.stats();
```

普通模式无需下载调度模块。限速模式的额外依赖只有 `web/play-pacing.mjs`、[transport.mjs](../web/r2/transport.mjs) 和 [pacing.mjs](../web/r2/pacing.mjs)。每个试玩会话应复用同一个 `source`。用 `profile` 选择初始档位，可用正数 `maxRate` 覆盖速率，单位为 B/s，保留该档的在途字节限制。并发数 `concurrency` 可在 2 到 4 之间取整数。超时默认 15 秒，可用 `timeoutMs` 调整。默认不自动重试，可用 `retries` 设置最多 5 次临时故障重试。

| 档位 | 默认速率 | 满页最短发起间隔 | 令牌上限 | 在途载荷上限 |
| --- | ---: | ---: | ---: | ---: |
| economy | 0.5 MiB/s | 125 ms | 64 KiB | 128 KiB |
| balanced | 2 MiB/s | 31.25 ms | 256 KiB | 512 KiB |
| fast | 4 MiB/s | 15.625 ms | 256 KiB | 512 KiB |

1. 对照 [N1.1](plan/ReOblivion-static-recompilation-plan.md#pacing)，只在游戏需要时排队，不推测预取。LRU 命中直接返回，并发读取同一页共用一次传输。排队中被 LRU 淘汰的任务也可以合并。默认最多驻留 2,048 页，满页合计 128 MiB。失败页不留在缓存中。
2. 对带版本号的 URL，支持的浏览器默认先以 `same-origin` 和 `only-if-cached` 查询私有缓存。接受长度匹配、无额外编码的完整 200 响应。有效命中不扣网络配额。缺页或无法查询才进入调度队列。可用 `probeCache: false` 关闭查询，受调度的 fetch 仍允许 HTTP 缓存。自定义 fetch 适配器默认不主动查询，只有能保证缓存查询绝不联网时才应显式启用。
3. 原版页服务每个 URL 返回独立的完整页，正好适用传输器的已知长度整对象接口 `readManifest`。只在请求期间登记这一页的 URL 和长度。末页按实际长度扣费。每次发起后，下一次至少等本次字节数除以速率的时间。调度器长暂停后不补发。重试仍需重新排队并扣费。没有下载到本地后人为延迟返回的步骤。
4. 排队的 MP3、WAV、LIP、原版 Sounds 和 Voices1/2 BSA 使用 `blocking` 优先级。其他文件使用 `needed`。优先级只决定下个许可给谁，不能中断在途任务或透支配额。主线程、音频播放时钟与引擎逻辑未由本模块修改。关键资源冷缺页仍会导致等待，完整听感和游戏帧时间需要与未限速版本实测。

## 统计口径

原有 `received` 表示从下层成功取得的逻辑页字节，含 HTTP 缓存命中。`hits` 包含复用内存页和合并在途读取，`pages` 表示 LRU 当前条目数。只有启用限速时才增加 `stats().pace`。

| 字段 | 含义 |
| --- | --- |
| `profile`、`rate` | 档位与速率上限 B/s |
| `flight`、`peakFlight` | 当前及历史最高在途许可字节，每页到请求结束时才释放 |
| `requests`、`requested` | 已发起的受调度请求次数及其预期载荷字节，包含重试 |
| `arrived`、`cancelled` | 受调度的响应体流交给读取器的字节，以及失败或取消时缺少的预期载荷字节 |
| `cacheHits`、`cachedBytes` | 版本 URL 缓存专用查询的成功次数和字节 |
| `requestPeak100ms`、`requestPeak1s`、`requestPeak5s`、`requestPeak30s` | 发起量滚动窗口峰值，单位 B |
| `arrivalPeak100ms`、`arrivalPeak1s`、`arrivalPeak5s`、`arrivalPeak30s` | 逐响应块到达量滚动窗口峰值，单位 B |

峰值按事件发生时刻计算，取左开右闭窗口。可通过 `onTransfer(kind, bytes, id, at)` 记录同一时钟下的 request、arrival、cancel 事件，`at` 为毫秒。单个请求的多个响应块共用 ID。长会话仅保留滚动计算所需的近期事件。需要分位数或时间轴时，在验收工具里用 [ioMetrics](../tools/perf/metrics.mjs) 和原始事件计算。

HTTP 缓存查询不能覆盖所有浏览器内部复用。常规 fetch 也可能命中 HTTP 缓存。这里统计的是应用看到的载荷，实际网络或服务器流量还要和[服务端发送计数](browser-assets.md)对照。浏览器调度和缓冲可能使多个响应同时到达。限速只直接约束请求发起，不能保证相同的到达峰值。

## 可复核测试

```sh
node --test tests/host/play_assets.test.mjs tests/host/play_pacing.test.mjs tests/r2/pacing.mjs tests/r2/transport.mjs
```

[虚拟时钟测试](../tests/host/play_pacing.test.mjs)在平衡档从两份文件交替请求 192 个满页，合计 12 MiB，按 32 ms 推进时钟。滚动 100 ms、1 秒、5 秒的发起峰值分别为 256 KiB、2 MiB、9.8125 MiB。另一次模拟使三份响应集中到达，100 ms 发起峰值为 64 KiB，到达峰值为 192 KiB。测试还覆盖重试、文件尾页、音频优先、缓存复用、长停顿后恢复、非法范围和在途上限。上述数字来自确定性模拟，未测量真实远端网络。

## 试玩入口和浏览器验证

在打开页面前追加 `#economy`、`#balanced` 或 `#fast`，例如 [平衡档](http://127.0.0.1:8937/#balanced) 和 [选择本地包](http://127.0.0.1:8937/?mods=1#balanced)。档位在初始化时读取。若只修改已有标签页的片段标识，需刷新才能生效。端口与 Mod 配置不变时沿用原来的存档。页面右下角显示当前限速值。悬停查看峰值和命中 HTTP 缓存的累计字节。限速档的资源下载速率会剔除 HTTP 和本地缓存命中，悬停可查看累计读取量。

[管理器实测](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-local.json)使用 `--pace balanced` 跑完配置预检、恢复、变更保护和 Worker 首帧，同时验证界面限速统计。管理器与游戏先后创建读取器，统计分别计算。下面两条命令分别验证管理器与出口场景。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
chrome='/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
.venv/bin/python -m tools.accept_mod_play --chrome "$chrome" --pace balanced --report
.venv/bin/python -m tools.accept_gate_cache --chrome "$chrome" --pace balanced --report \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
```

出口测试在临时站点使用私有检查点。两个进程在同一站点先后冷暖启动，独立存档库，重走同一路线。资源页以该次测试的文件清单摘要分隔缓存。除记录 Worker 发起和接收字节外，测试服务还逐响应记录实际发送的游戏资源字节。Wasm 独立计数。

[平衡档实测](../reports/tes4-1.0.228-cb6aa2fb/exterior-pace-balanced-local.json)在同机有其他回放和构建时完成。两次测试均通过音乐、画面、任务与存档检查。冷启动的资源峰值低于[原先三次未限速测试](browser-assets.md)的 25.94–28.69 MiB/s。按需玩法仍需等待原版引擎的同步读取，冷加载耗时较长。

旧报告的总用时含 Chrome 退出，暖启动另含关闭服务的时间。新版工具在收到完整结果时截止。传输量、滑动峰值和音频统计均不依赖这一计时边界。

| 缓存 | 启动至测试收尾 s | 实发资源 MiB | 实发 Wasm MiB | 100 ms 峰值 KiB | 1 秒峰值 MiB | 直接缓存命中页 | 音乐欠载 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 冷 | 216.45 | 242.20 | 118.64 | 256 | 1.94 | 42 | 0 |
| 暖 | 102.95 | 9.81 | 0 | 256 | 1.56 | 3,752 | 0 |

峰值仅计算原版资源页的响应体，未包含 Wasm。两个会话内调度器记录的最大在途载荷分别为 128 KiB 和 64 KiB。要连 Wasm 一起限速，可选择[服务进程的共享预算](play-wasm-stream.md)。
