# 音频页的带宽调度与帧等待

## 使用

启动本地 `node tools/play.mjs` 后可选择[平衡档音频调度](http://127.0.0.1:8937/#balanced-audio-io3)、[同时使用压缩引擎与持久页](http://127.0.0.1:8937/#balanced-audio-engine-io3)或[本地 Mod 管理器](http://127.0.0.1:8937/?mods=1#balanced-audio-io3)。回到 `#balanced-io3` 或 `#balanced-engine-io3` 并刷新即可恢复原有时序。切换时只保留一个游戏实例。状态栏悬停可核对当前档位。普通平衡档仍保留逐请求间隔。

[Chrome 159 本地 Mod 验收](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-audio-io3-local.json)使用模拟 Mod 目录和独立存档，验证档位传递、插件顺序、存档恢复和游戏首帧。Node Worker 测试另用测试模块验证压缩引擎和原版页共用一个调度器。

## 本地服务器共同限速

按[本机交互试玩](../README.md#本机交互试玩)准备镜像与构建后，可给 `tools.perf.play_compact` 加 `--budget balanced-audio`，打开启动器打印的 `#balanced-audio-engine-io3` 地址。直接启动可用 `node tools/play.mjs 8937 balanced-audio` 和[同一地址](http://127.0.0.1:8937/#balanced-audio-engine-io3)。浏览器和服务器各自记账，服务器的额度由所有客户端共用。仅切换浏览器地址时，使用 `--budget balanced` 的服务器仍将满页发送隔开至少 31.25 ms。两端都切回 `balanced` 可恢复原时序。

[服务器模拟时钟测试](../tests/host/play_wasm_stream.test.mjs)让空闲一秒的服务器同时收到七个已请求的 64 KiB 音效页。按 1 ms 步长，普通档的第 3、4、7 页分别在 64、96、192 ms 开始发送，音频档为 0、0、101 ms。两档均发送 448 KiB。该测试只量服务器排队，不包含浏览器窗口、串行读取、传输或解码。

[室外寻路跟踪](path-burst.md)中关闭后台寻路时，第 1863、3096、4163 帧分别收到 3、4、7 页音效，显式等待分别为 80.8、74.6、79.9 ms。记录没有逐请求的入队和发送时刻，不能把这些等待归因于限速。开启后台寻路时首帧收到 8 页音效，126.801 ms 中仅等待 8.7 ms。用以下命令复核，两次记录扣除全部等待与主动让出后仍分别为 20.81 和 19.42 ms/帧。调整限速只能缓解部分长帧。

```sh
node --test tests/host/play_wasm_stream.test.mjs tests/r2/audio_window.mjs
.venv/bin/python -B -m tools.perf.frame_budget reports/tes4-1.0.228-cb6aa2fb/path-trace-*-distance-120s-1920x1080-76eefdad55d6-local.json
```

## 限速规则

`balanced-audio` 沿用 2 MiB/s 平衡档，起始 64 KiB，最多积累 256 KiB。普通读取和预取仍按上一条请求长度间隔放行。优先级为 blocking 且至多 64 KiB 的需求可使用积累的额度，包括音效、语音、音乐，也包括满足条件的引擎元数据。仍须满足可用令牌、并发和在途字节限制。降速期间恢复原间隔。每次请求前检查过去 100 ms 和 1 秒的发起量，上限分别为 256 KiB 和 2 MiB。为了让历史表大小固定，按 4 KiB 向上取整计入两个窗口，普通令牌扣实际字节。窗口边缘留 1 微秒避免浮点舍入。重试重新计费，取消不返还额度。接收时间受网络和浏览器任务调度影响，响应可能集中到达。

没有预取，未指定固定音效清单，也没有改变原版播放时间或跳帧。代价是空闲之后可能在数毫秒内启动多次音效请求，短时流量比逐页间隔更集中。

## 同请求回放

复用[已有室外需求序列](../reports/tes4-1.0.228-cb6aa2fb/page-recovery.json)中的 `groups` 和 `intervals`，共 44 个间隔、47 次请求、3,080,192 字节。对照使用相同的逻辑读取范围、模拟时钟和缓存状态。下表为 `replay` 的累计前台等待、最大单帧等待和 `periodic` 的最慢音乐包，单位 ms。音乐单独按 192 kb/s、128 种到达相位模拟。

| 往返 | 旧累计 | 新累计 | 旧最大 | 新最大 | 旧音乐最大 | 新音乐最大 |
|---:|---:|---:|---:|---:|---:|---:|
| 5 | 768.750 | 347.744 | 223.750 | 138.321 | 94.679 | 87.571 |
| 40 | 1171.250 | 760.002 | 285.000 | 220.001 | 131.190 | 96.775 |
| 80 | 1811.250 | 1320.002 | 445.000 | 340.001 | 168.523 | 94.513 |
| 150 | 2931.250 | 2400.000 | 725.000 | 600.000 | 239.345 | 150.000 |

`node --test tests/r2/audio_window.mjs` 验证取消、变速、重试、混合大小、同需求对照与 512 组相位测试。模拟中无一组前台总等待增加。实际游戏会随时间与位置选择音效，每次请求的内容可能不同。

## 室外逐帧核对

本机 Chrome、640×480、1,439 区版 `ad8d5668`、原始 Wasm 单独传输。先出门存档，重启后 Continue，再转镜 90 秒。两个配置都使用独立读取 Worker、三页窗口和持久缓存。每轮用独立浏览器目录。分别运行下列命令，普通档去掉 `--audio-window`。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --persistent-io3 --poll-soak --frame-io --audio-window --soak-seconds 90 \
  --dispatch build/fps-visits/candidate --report
```

| 指标（转镜阶段） | [普通平衡档](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-ad8d5668558d-pages-poll-persistent-io3-local.json) | [音频调度](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-ad8d5668558d-audio-window-pages-poll-persistent-io3-local.json) |
|---|---:|---:|
| 间隔数 | 2,141 | 1,943 |
| 平均 FPS | 23.76 | 21.57 |
| 分段最低 10 秒 FPS | 21.1 | 15.0 |
| 读取等待 ms | 3,842.7 | 2,171.5 |
| 缺页补入字节 | 11,064,759 | 12,451,840 |
| 其中 Sounds.bsa 字节 | 8,912,896 | 10,289,152 |
| 收到音效页的间隔数 | 26 | 31 |
| 这些间隔的读取等待 ms | 3,788.7 | 2,104.7 |
| 最长间隔 ms / 其中读取等待 ms | 500.5 / 398.3 | 379.0 / 288.5 |
| 超过 100 ms | 28 | 38 |
| 其中收到音效页且等待至少占一半 | 19 | 13 |
| 扣除等待仍超过 100 ms | 8 | 25 |

首次启动与重启的滚动请求峰值中，普通档最高为 256 KiB / 100 ms 和 1,920 KiB / 秒，新档为 256 KiB / 100 ms 和 2,048 KiB / 秒。新档的实际接收峰值为 2,112 KiB / 秒，超过发起预算一页。重启到结束的网络请求分别为 18,404,791 和 21,823,488 字节。两档两轮静音测试的音乐欠载均为零，未做扬声器听感验收。

两次运行都与其他浏览器任务部分重叠，且请求序列不同。新档的第二个 30 秒仅 18.52 FPS，最后一段恢复到 24.22 FPS。实测可见等待缩短，整段帧率与长帧数量却变差，暂时只提供手动选择。应使用上面的同请求回放评估限速算法，并单独分析游戏计算和渲染。

`--frame-io` 用于 30 至 120 秒的室外测试。每 30 秒的 `demand.rows` 仅记录耗时至少 50 ms、有前台等待或收到资源的间隔。八列依次为帧序号、间隔微秒、前台等待微秒、主动让出微秒、音效字节、语音字节、音乐字节和其他字节。以游戏 Worker 完成缺页填充的时间归类，包含持久缓存读回，同页并发合并只计一次，内存命中不计。后台读取也可能在某帧完成，不能仅凭同帧到达判定停顿来源。

## 追踪唤醒来源

`--frame-io` 还会按线程、调用地址、导入名和等待类型统计调度器空闲时间，结果在每个 30 秒窗口的 `demand.wakes`。多个线程等待时，记录最早完成的异步操作或最先到期的定时器。这里统计从等待开始到 JS 继续执行的墙钟时间，包含浏览器调度延迟。某次操作可能早在调度器空闲前就已经发出。没有处于空闲等待的帧仍可能受长时间同步调用或进程抢占影响。

`sites` 包含每个来源的次数、累计微秒、最大单次微秒和对应帧。`slow` 为至少 8 ms 的单次等待，记录帧号、来源序号和微秒。检查器核对窗口总等待、最大值和逐帧明细。试玩时将鼠标悬停在帧率上可查看最近 120 个间隔中最慢一帧的最长单次等待及唤醒来源。计时器和文件操作分开记录。

### 120 秒无模拟限速复测

[实测记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-0f8d6e443928-wakes-pages-poll-local.json)在 1.0.228、点积版 `0f8d6e44`、Chrome 159、640×480、WebGPU 上完成。首轮和重启的 Worker 按各自启动时间加载本机脚本，重启后计时使用 `bf53c8cd` 的布局缓存。使用原始 Wasm 和网页直接读取页面，关闭持久页与同步内存命中路径，无并行游戏或编译。未按计划 P1 的 1080p 多轮条件验收。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --poll-soak --frame-io --soak-seconds 120 --dispatch build/fps-dot-single/candidate --report
```

| 线程 | 导入 | 调用地址 | 次数 | 总等待 ms | 最长 ms |
|---:|---|---|---:|---:|---:|
| 1 | ReadFile | 0x96f542 | 933 | 314.8 | 33.0 |
| 1 | Sleep | 0x491a38 | 9 | 44.2 | 9.6 |
| 1 | DrawIndexedPrimitive | 0x6ce225 | 1 | 5.8 | 5.8 |
| 3 | ReadFile | 0x96f542 | 1 | 0.0 | 0.0 |

3,388 个提交间隔平均 28.22 FPS，最差分段 10 秒为 26.9 FPS。26 个间隔超过 50 ms。唯一超过 100 ms 的第 2,929 帧耗时 341.6 ms，无异步等待、无资源页到达，主动让出 0.4 ms。上次独立版的两次长等待没有复现，无法追溯归因。合计 944 次唤醒、364.8 ms，另有主动让出 832.8 ms。全部扣除后仍约 35.08 ms/帧。两轮静音音乐欠载均为零。

## 试玩器压缩引擎与音效页联测

按[本机试玩](../README.md#本机交互试玩)准备依赖，指定本地原版镜像。下列验收命令自动开启临时端口，结束后释放端口和专用构建。已有完整冷入口构建时可追加 `--build build/fps-cold-spike/candidate`。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --check-stream --lock-cache --merge-passes --async-music --music-resume --cold-spike --background-pathing --lean-engine --short-distance
node --test tests/perf/http_stream.test.mjs tests/host/engine_worker.test.mjs tests/host/play_page_cache.test.mjs
```

[实测记录](../reports/tes4-1.0.228-cb6aa2fb/balanced-audio-http-76eefdad55d6-local.json)使用压缩精简版和 2 MiB/s 的 `balanced-audio`。两次冷启动均将 119,390,936 B 的 Wasm 按块加载。每次验收先冷启动，再用同一份块缓存和页缓存重启读取会话。原版音效归档从偏移 1 读 128 KiB，恰好跨三页。读取与引擎初始化同时发起，二者共用请求队列。测试随后比较内存命中和会话重启后的完整返回字节。

| 项目 | 冷缓存 | 缓存重用 |
| --- | ---: | ---: |
| 引擎压缩数据 B | 16,221,481 | 0 |
| 版本和目录 B | 18,458 | 18,458 |
| 引擎 Range 次数 / 最大 B | 175 / 131,072 | 0 / 0 |
| 音效页次数 / 总 B | 3 / 196,608 | 0 / 0 |
| 合计请求 B | 16,436,547 | 18,458 |
| 100 ms / 1 秒滑动峰值 B | 262,144 / 2,085,380 | 18,458 / 18,458 |

[验收工具](../tools/perf/http_stream.mjs)通过真实回环 HTTP 服务器读取数据，在 Node 使用试玩器的双端消息处理、压缩块校验和 WebAssembly 实例化。缓存使用内存夹具模拟跨会话持久化，解压使用 Node Zstd，没有运行游戏主循环。峰值按请求发起时间统计，只计压缩引擎、目录和这三页音效。未包含网页、脚本、解码器、HTTP 头或进入存档所需的其他资源。未连接 R2 或 VPS。

## 重叠两层本地查询

只在 `balanced-audio` 同时使用带版本号的散页、浏览器 HTTP 缓存和持久缓存时启用。第一次 HTTP 未命中并取得磁盘读取器后，后续音频需求可以在 `only-if-cached` 查询期间启动同一页的 IndexedDB 读取。最多三个未完成的提前查询。没有提前申请网络额度或下载相邻页。普通资源、其他限速档和压缩包不走此分支。

- HTTP 命中时只计浏览器缓存，丢弃磁盘结果。代价是可能多一次本地数据库访问。此时不计算磁盘摘要，也不因丢弃的读取失败而禁用磁盘。
- HTTP 未命中才消费磁盘结果，保留待写副本优先、版本和长度检查、SHA-256 复核，以及从确认 HTTP 未命中开始的 20 ms 等待上限。磁盘也未命中再向限速器申请。三个提前查询都阻塞时，其他页仍走原有串行流程。
- [受控测试](../tests/host/play_page_cache.test.mjs)让 HTTP 查询保持未完成，核对三页音频已启动本地读取而普通资源仍在等待。四页中一页 HTTP 命中、两页磁盘命中、仅一页请求网络。另验证丢弃的查询失败以及阻塞时的提前查询上限。此处未测公网延迟和实际游戏收益。

```sh
node --test tests/host/{play_assets,play_page_cache,play_pacing,play_wasm_stream}.test.mjs tests/r2/{audio_window,pacing,assets}.mjs
```

## 1080p 三页限速与户外长帧

从同一份本地存档继续，在自动行走后完整测量 120 秒转镜。每轮独立浏览器目录，启用短视距、简化光照、后台寻路、音乐恢复、合并渲染通道、锁缓存、三页并发、驻留页读取及持久缓存。入口准备见[精简引擎](combined.md#复现顺序)。[测试工具](../tools/perf/outdoor_io.py)只在启动前锁定本轮 JavaScript 内容。原始 Wasm 从回环地址独立加载，未走限速器或计入以下数字。各次均从本机镜像按需加载 64 KiB 散页，限速在浏览器执行。没有连接 R2 或 VPS。

[时钟探针记录](../reports/tes4-1.0.228-cb6aa2fb/path-clock-io3-120s-1920x1080-76eefdad55d6-local.json)使用脚本摘要 `2c8b91867cf4…`，早于单页短读优化及两层缓存重叠查询。第 5,677 帧处理了[刚过一小时的角色](path-clock.md)，203.801 ms 中显式等待为零，主动让出 0.6 ms。此帧不能用音频补页解释。另有 30 帧收到音效页，显式等待合计 3,252 ms。其中四帧各收到 640 KiB，涉及多次读取。若十个完整页同时冷缺失，即使令牌已满，每 100 ms 最多发起四个请求，第九页也要等约 200 ms。每帧接收量无法单独证明请求时间、缓存来源或文件边界。

每个 30 秒窗口取差分，统计读取 Worker 随响应上报的累计请求字节。准备阶段包括加载存档、行走和进入转镜前的全部资源请求。跨界请求可能稍晚计入。最终排空写队列后核对请求、到达、两层缓存和实际交给游戏的页字节。此表给出限速器记账的请求量，未计协议开销。

| 测量 | 准备 B | 0–30 s | 30–60 s | 60–90 s | 90–120 s | 转镜合计 B |
|---|---:|---:|---:|---:|---:|---:|
| 时钟探针 | 215,302,721 | 5,659,419 | 2,621,440 | 2,949,120 | 2,293,760 | 13,523,739 |
| [读取后恢复](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-io3-120s-1920x1080-76eefdad55d6-local.json) | 217,006,657 | 4,980,736 | 3,729,868 | 3,014,656 | 2,621,440 | 14,346,700 |
| [提前恢复实验](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json) | 215,499,329 | 5,177,344 | 3,932,160 | 4,063,232 | 2,490,368 | 15,663,104 |

三轮计时前分别由磁盘提供 1,245,184、1,179,648、1,179,648 B。转镜时三轮均无 HTTP 或磁盘命中，新增接收字节全部是音效和音乐。整轮请求峰值均为每 100 ms 256 KiB、每秒 2 MiB。相应接收峰值分别为 320 / 384 / 448 KiB 和 2,048 / 2,176 / 2,112 KiB。响应可集中到达。冷启动从命令发起至转镜起点包括约 205–207 MiB 的页面请求和本地处理，三次分别耗时 204.0、210.3 和 209.9 秒。不能把准备开销算成转镜时的均匀流量。

| 120 秒全量统计 | 时钟探针 | 读取后恢复 | 提前恢复实验 |
|---|---:|---:|---:|
| FPS | 53.91 | 50.54 | 52.46 |
| 最慢十秒 FPS | 41.8 | 45.8 | 48.3 |
| P99 毫秒 | 32.700 | 42.601 | 32.301 |
| 最慢 1% FPS | 9.08 | 9.30 | 10.88 |
| 最长帧毫秒 | 413.401 | 254.400 | 342.101 |
| 超过 100 毫秒帧数 | 32 | 28 | 23 |
| 音乐让出总毫秒 | 1,194.4 | 1,500.4 | 537.2 |
| 单次音乐让出超过 20 毫秒 | 11 | 13 | 4 |
| 最长音乐让出毫秒 | 187.7 | 231.4 | 64.0 |
| 音乐最小提前量毫秒 | 2,702 | 2,703 | 2,707 |
| 音乐欠载次数 | 0 | 0 | 0 |

后两轮使用相同引擎和更新后的缓存逻辑，起点一致，检查点最大水平偏差 6.335，朝向相同。[提前恢复](scan-worker.md#只在音乐缓冲充足时提前恢复)每窗触发 9、10、10、8 次。前一轮第 5,705 帧耗时 254.400 ms，其中一次音乐让出占 231.4 ms。实验轮音乐等待较短，但多了一项音效观察，实际资源需求和操作系统调度也不同。另一次读取后恢复尝试在第三个窗口中断，未留下完整错误和有效报告，使用独立目录重试成功。仅有一组成功对照，暂不改变默认设置。

[音效读取跟踪](../tools/perf/sound_reads.py)在实验轮的 34 帧中记录 93 次异步读取。第 500 帧耗时 342.101 ms，显式等待 317.9 ms。六次读取分别耗时 21.2、83.7、4.3、102.2、41.4、65.4 ms，前四次偏移连续，后两次在另一段连续范围。同期分别收到 3、2、2、2、3、2 页，独立帧计数确认共 14 页（896 KiB）。并发读可能观察到同一页，通用统计应以帧计数为准。即便去掉所有显式等待和主动让出，按本轮总时长计算仍比 60 FPS 预算多 1.736 ms/帧。优先压缩普通帧 CPU，并检查能否在已知音效需求后提前调度，不扩大请求额度。

### 复测三页读取

在同一份精简冷入口构建和户外检查点就绪后依次执行。当前代码复测时会包含此后的宿主更新。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.outdoor_io \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-compare-lean/candidate \
  --output build/path-clock-io3.json
.venv/bin/python -B -m tools.perf.outdoor_io \
  --engine cold \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-compare-lean/candidate \
  --output build/outdoor-io3.json
.venv/bin/python -B -m tools.perf.sound_reads \
  --engine cold \
  --music-timer \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-compare-lean/candidate \
  --output build/outdoor-timer-io3.json
.venv/bin/python -B -m unittest tests.test_outdoor_io tests.test_path_clock tests.test_path_resume tests.test_sound_reads
```

## 音效差分和压缩引擎共用带宽

[本机 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-timer-delta-io3-120s-1920x1080-76eefdad55d6-local.json)在同一份户外存档上运行 120 秒，分辨率 1920×1080，开启简化灯光、短视距、后台寻路、音乐定时恢复和三页并发。此处用[版本 2 资源包](packing.md#可选的逐页音效差分)，不提供散页或原始 Wasm 路由。启动时浏览器读取 Worker 按范围下载引擎和数据，共用 `balanced-audio` 调度器。使用独立的空缓存和本机回环服务器，未测公网或 R2。测试服务器只对客户端限速，不叠加试玩器的服务端发送预算。

| 阶段 | 调度器请求 B | 说明 |
|---|---:|---|
| 启动至转镜前 | 195,213,218 | 包含引擎及其元数据 16,237,830 B，准备耗时 204.65 秒 |
| 0–30 秒 | 2,819,724 | 从读取 Worker 已上报的累计值取差分 |
| 30–60 秒 | 3,798,760 | 同上 |
| 60–90 秒 | 1,917,091 | 同时从磁盘恢复 41,984 B 索引，未计入网络 |
| 90–120 秒 | 1,800,105 | 结束后排空未增加请求 |
| 合计 | 205,548,898 | 引擎 16,237,830 B、目录 34,459 B、索引 2,678,366 B、资源载荷 186,598,243 B |

转镜期间请求 10,335,680 B，交给游戏的是解码后的 14,807,960 B，其中音效 11,796,480 B、音乐 3,011,480 B。整轮发起峰值为 262,144 B / 100 ms、2,005,012 B / 1 s。接收峰值为 398,906 B / 100 ms、2,031,616 B / 1 s。统计不含 JS、解码器和协议开销。冷启动仍涉及大量游戏主动读取，未做到即时进入存档。

与[同样开启音乐定时恢复的散页记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json)相比，相机起点和朝向相同，检查点最大水平差 1.276。两轮需求量、引擎加载方式和调度器实现有差异。表中是同路线观测，不能把两者差额都归因于压缩。

| 指标 | 散页 | 版本 2 包 |
|---|---:|---:|
| 平均 FPS | 52.46 | 51.51 |
| 最慢十秒 FPS | 48.3 | 46.3 |
| 最慢 1% FPS | 10.88 | 14.03 |
| P99 毫秒 | 32.301 | 37.401 |
| 最长帧毫秒 | 342.101 | 165.000 |
| 超过 100 毫秒的帧 | 23 | 11 |
| 收到音效页的帧数 | 34 | 41 |
| 这些帧的显式等待总毫秒 | 3,083.4 | 1,308.2 |
| 音乐让出超过 20 毫秒的次数 | 4 | 2 |
| 音乐欠载次数 | 0 | 0 |

本轮单独复算 88 次音效读取触及的 186 页。对完全相同的页，旧包需 9,225,512 B，新包需 7,502,726 B。实际出现 180 个页到达，按已有缓存身份不确定的上下界计算，超过每 100 ms 预算的帧数由散页 17 帧、旧包 13 帧变为新包 8 帧。该复算只比较编码长度，未计索引、到达抖动和解码时间。

最长帧第 5,346 帧没有收页，锁计数 94,966，显式等待为零，主动让出 0.9 ms。扣除全部显式等待及让出，整轮平均仍需减少约 2.36 ms/帧。优先继续分析普通帧 CPU 和[相邻角色访问](path-handoff.md)。保持选择性启用，不把压缩版当作稳定 60 FPS 配置。

### 复现联合测试

先准备[精简冷入口构建](combined.md#复现顺序)、[独立的差分包目录](packing.md#可选的逐页音效差分)及户外检查点。使用以下命令，测试会在私有目录重新分块引擎，结束时自动清理引擎包。试玩时用[带 packed 后缀的地址](play-packs.md#选择音效差分包)。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.sound_reads \
  --engine cold \
  --music-timer \
  --packs build/packs-sound \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-compare-lean/candidate \
  --output build/packed-trial.json
.venv/bin/python -B -m tools.perf.sound_codec build/packed-trial.json
.venv/bin/python -B -m unittest tests.test_outdoor_io tests.test_sound_reads
```
