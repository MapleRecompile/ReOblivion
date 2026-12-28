# 试玩资源页跨重启复用

[平衡档三页模式](http://127.0.0.1:8937/#balanced-engine-io3)、`#fast-engine-io3` 和 `#economy-engine-io3` 在独立读取 Worker 内启用。沿用 [Wasm 分块传输](play-engine.md)，引擎缓存继续使用 OPFS。已有的整文件 Wasm、单 Worker、`#balanced-io3` 和 `#balanced-recovery-io3` 模式不变。首次启动只写游戏实际请求的基础资源页，不后台遍历归档。

## 读取、版本和完整性

1. 游戏 Worker 先检查持有的 2,048 页 LRU 和在途请求。同一页只发一次。子 Worker 收到缺页后先探测同源 HTTP 缓存，探针使用 `only-if-cached`。命中立即返回，不额外写入持久库。
2. HTTP 缺页才查询独立的 IndexedDB 数据库 `ReOblivion-player-pages-v1`。主键为挂载版本、文件序号和页号，直接查键。读取时核对期望长度、记录主键及包含主键、长度和完整页内容的 SHA-256。版本不同的记录不可混用。发现损坏只重新请求这一页。
3. 本地缺页仍走同一发送预算，音频继续使用阻塞优先级。音频页的数据库查找等待上限设为 20 ms，普通页设为 500 ms。浏览器线程被挂起时，定时器本身也可能推迟。普通查找超时或数据库失效后，此次会话回到原有 HTTP 路径。
4. 通过原有 HTTP 响应检查的网络页立即转给游戏端。后台写入使用独立副本，避免 ArrayBuffer 转移后内容失效。重新读取尚未写完的页也使用副本。清除缓存后重新按需获取。已进入本次会话内存的页可以继续使用。

[本机版本](../tools/profile_source.mjs)绑定锁文件中按序排列的资源清单及声明摘要、页长、镜像设备号、inode、大小、mtime 和 ctime。更改镜像后应重新启动本机服务取得新版本。服务在每次镜像读取前后检查文件身份，覆盖同一 inode 上等长改写后还原 mtime 的情况。已有会话保持原版本。这里没有在启动时重新散列整个镜像。页校验用于发现本地缓存损坏和错页，不能证明服务器响应或主动篡改后重算的摘要可信。正式 R2 发布仍需独立锁定可信目录和页摘要。

## 容量与回收

[持久库](../web/play-page-cache.mjs)最多容纳 5,120 页，每页至多 64 KiB，合计载荷最多 320 MiB，浏览器元数据另计。打开时无需枚举页文件。新页写入、淘汰和计数在同一读写事务内完成，浏览器为同源窗口串行处理这些事务。先回收其他版本的页，再回收最早写入的页。覆盖同键不额外占用名额。

写入开始前估算可用配额，留出 64 MiB 后只用剩余空间的一半。后台最多排队 4 MiB 或 128 页，先到者为准。队列满时放弃本次写入。配额不足、事务中止或拒写时仍可读取已验证的记录。用户存档、设置和 Mod 均不进入此库。若要手工释放空间，只删除上面的专用库。清除整个站点数据还会删除存档。

## 验证与计数

`pace.cachedBytes` 只计 HTTP 缓存，`pace.disk` 记录持久库状态。未重试、无取消、所有请求都完成时，`pace.arrived + pace.cachedBytes + pace.disk.bytes` 应等于 `received + pace.engine.requested`。引擎的本地命中另由 `pace.engine.cached` 表示。

| 字段 | 含义 |
|---|---|
| hits、bytes | 命中页数和字节数，含排队写入中的私有副本 |
| written、queued | 已提交页数和未完成写入字节数 |
| invalid、dropped、evicted | 损坏记录数、放弃写入数和事务淘汰页数 |
| available | 当前可用的读取状态，只读降级时仍可为真 |

统计随响应传回，最后一页到达时该页可能还在写入。首帧不用等待。诊断可在所有读页完成后调用 `await source.flushPages()` 等待现有写入并更新统计。强制关闭标签可能中断最后的写入，未提交的页会按需再取。

```sh
node --test tests/host/{play_page_cache,worker_assets,engine_worker,play_pacing,profile_identity}.test.mjs
node tests/host/play_page_cache_stress.mjs
```

[独立压力测试](../tests/host/play_page_cache_stress.mjs)用模拟时钟、内存后端和 3,760 个可区分的 64 KiB 测试页。首次传输 246,415,360 B，重新创建挂载后 3,760 页全部命中，零网络请求。每 48 页等待写入，检验的是跨会话内容复用，无法据此推断浏览器存储吞吐或真实游戏的命中率。真实 Chrome 冷暖结果见[首帧报告](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-io3-local.json)。
