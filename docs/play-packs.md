# 本机试玩按需读取 N0 资源

在仓库根目录准备可运行的试玩构建和一份[已校验的 N0 输出目录](packing.md)。本机服务器仍需挂载原镜像，供旧入口使用。下面的命令只读取现有目录，不生成资源包。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
REOBLIVION_PACKS=build/packs-v1 \
node tools/play.mjs 8937 balanced
```

打开 [本机试玩页](http://127.0.0.1:8937/#balanced-engine-io3-packed)。末尾的 `balanced` 启用本机[共享发送预算](play-wasm-stream.md)。不用服务器限速时可省略该参数。移除 `REOBLIVION_PACKS` 后，`/profile` 无 `packed` 字段，`/packs/` 请求返回 404。原有 `/asset/`、`/game.wasm`、`/stream/` 入口继续可用，原镜像读取范围仍受 `tools/image/profile_index.py` 限制。这里没有配置 R2 或公开部署。

## 验证与成本

1. [服务器](../tools/play.mjs)从仓库内的 [N0 报告](../reports/tes4-1.0.228-cb6aa2fb/packs.json)读取可信目录摘要、长度和计数。若配置目录中没有该版本的目录文件，依次查找[差分包](../reports/tes4-1.0.228-cb6aa2fb/packs-sound.json)和[双块差分包](../reports/tes4-1.0.228-cb6aa2fb/packs-sound-compact.json)对应的目录文件。命中旧版目录但校验失败时直接拒绝，不能回退到其他目录。配置为空、文件缺失或内容不匹配会阻止启动。成功时 `/profile` 仅增加 `packed: {catalog, catalogBytes}`。本机绝对路径、对象清单、物理偏移均不发给浏览器。
2. [加载器](../tools/play_packs.mjs)先核验目录 SHA-256，再逐项比对输入锁中 65 个 `playerAssets` 文件的路径、角色、大小、FAT 时间和摘要。读取并核验 325 片索引，检查记录边界、去重一致性、对象覆盖范围和发布总数。只保留已核验的目录与索引数据，共 5,860,313 字节，另有路由表等内存开销。这部分读取发生在本机磁盘，浏览器按需获取。
3. 启动时固定 272 个已引用对象的大小和文件身份（差分包为 269 个，双块差分包为 268 个）。每个对象首次收到合法 Range 时分块计算完整 SHA-256，最多额外读取 16 MiB 本机数据。并发首读共享这次校验。以后从已核对身份的文件句柄只读所需区间，读前后都检查设备、inode、大小、mtime 和 ctime。损坏或替换的对象返回 409，修复目录后重启。启动时不会对全部 4.47 GB 对象重新计算摘要，也不会重新解码全部游戏文件。原文件内容与目录的对应关系来自 N0 构建校验，浏览器继续核验解码后的逐页摘要。
4. 请求只查询精确匹配的 URL 表，文件名来自已核验摘要与固定分组。根目录解析为实际路径，子目录和文件不得经过符号链接。额外文件、无关摘要、查询串和路径跳转不进入路由。

| GET 路径 | 条件与响应 |
| --- | --- |
| `/packs/catalog/<hash>.json` | 无 Range，200，原始 JSON |
| `/packs/index/<hash>.bin` | 无 Range，200，原始二进制索引 |
| `/packs/assets/<group>/<hash>.pack` | 必须显式指定单个 `Range: bytes=start-end`，含首尾且最长 131,072 字节。返回 206 和精确的 `Content-Range`、`Content-Length` |

目录或索引收到 Range 时返回 416。对象范围缺失、开放、越界、超长或包含多个区间时返回 416 和 `Content-Range: bytes */总长`。服务器不会回退为整包下载。所有响应沿用本地同源限制。启用限速时，资源目录、索引、压缩区间、原镜像页与 Wasm 共用一个发送队列。128 KiB 区间分两次申请最多 64 KiB 的许可，等待写入回压消退后再发下一段。音频文件引用的索引和对象使用阻塞优先级，允许已排队音频在两个数据段之间发送。

## 回归

```sh
node --test tests/host/play_packs.test.mjs tests/host/play_wasm_stream.test.mjs
```

测试在独立临时目录构造合成页，覆盖 Zstd 与原始页相邻读取、跨页摘要、并发首读、错误请求、文件替换及音频抢先发送。真实 N0 本机 HTTP 抽查中，目录为 34,459 字节，音效首片索引为 20,992 字节，返回的 `bytes 100-131171/16719177` 与本地对象相同区间逐字节一致。此抽查仅覆盖服务端路由，不代表整局吞吐或帧率。

## 浏览器中的压缩资源与引擎

仅启用 [平衡档](http://127.0.0.1:8937/#balanced-engine-io3-packed)、[省流档](http://127.0.0.1:8937/#economy-engine-io3-packed) 或 [高速档](http://127.0.0.1:8937/#fast-engine-io3-packed) 时进入这条路径。服务器若同时限速，实际流量受两端共同约束。可在相同地址使用[本地 Mod 管理器](http://127.0.0.1:8937/?mods=1#balanced-engine-io3-packed)。

- [独立读取 Worker](../web/page-worker.mjs)将引擎 Range、资源目录、索引分片、Zstd 和原始页放进同一个限速会话。游戏进程保留 2,048 个解码页的 LRU，单次客体读取最多同时请求三页。编译完成后，游戏 Worker 接收已编译模块并自行实例化。
- [资源适配器](../web/play-packed.mjs)核对整个目录与启动配置的路径、长度、摘要和 FAT 时间。按路径映射 ID，不要求文件顺序相同。播放流的索引、首读和缓存损坏后的补读均走高优先级。目录不匹配、完整 200 代替 Range、解压失败、摘要错误都会报错，不回退到整文件或原始资源页。
- OPFS 复用[现有压缩缓存](../web/r2/page_cache.mjs)，试玩模式上限 320 MiB、5,120 项，独立诊断默认仍为 160 MiB、4,096 项。只为实际使用的数据写入，不预留整块空间。独立 Worker 内索引与页面缓存共 8 MiB。缓存缺失正常重取，命中仍检查解码后的页哈希。此模式与[IndexedDB 原始页缓存](player-page-cache.md)使用不同的存储空间，浏览器可能因配额驱逐缓存。注意同一设备多档位共享站点存储。
- 游戏状态栏的资源下载量包含资源目录与索引，不包含引擎和本地命中。鼠标悬停可查看引擎、持久页和索引的复用情况。Mod 预检只在管理器展示时使用独立会话，启动后关闭。选中的 Mod 文件仍在本机读取。

### 资源目录复用

压缩试玩器把资源目录和索引放在同一个有大小上限的 OPFS 缓存中。只允许按当前挂载给出的 SHA-256 和长度查找。读出后重新核对摘要、结构、全套文件身份和顺序映射。缺失、截断或摘要不符会回到正常限速下载并修复缓存。每次读取的实际目录流量记入服务端 `catalog`，本地恢复单列为 `restoredCatalogBytes`，不能同时记两次。动态引擎版本检查和引擎目录仍走网络。通用读取器默认不开启这项复用。

[本机压缩首帧记录](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-io3-packed-76eefdad55d6-local.json)使用精简版 76eefdad55d6、音效差分包、三页并发和平衡档。在同一临时站点关闭 Chrome 再启动，服务端使用 no-store。首次到首帧实际发起 20,481,428 B，其中资源目录、索引和页共 4,243,598 B。重启到首帧只发起 17,245 B，包含 512 B 版本记录和 16,733 B 引擎目录。压缩引擎块、资源目录、索引和页均无网络请求。OPFS 恢复了 34,459 B 目录、11 份索引和 202 个资源页。两次首帧所需的页集合略有差别。此轮只说明首帧，未覆盖后续室外需求或公网传输，统计未包含 JS 与 HTTP 头等。与另一回放的准备阶段同时运行，耗时不作性能对照。

### Chrome 159 冷暖首帧（加入资源目录复用前）

以下三组使用 1.0.228、WebGPU、同一份 124,405,793 B 原始 Wasm。每组启动全新临时配置，重启 Chrome 后保留该组站点存储，禁用 HTTP 缓存。验收服务移除原始数据端点，按实际 Range 和清单响应核对 Worker 的计数。测量截至首个 Present，未计入静态 JS、解码器、/profile、HTTP 头等。每档单次采样，计时受本机并行负载影响。

| 档位 | 冷首帧 s | 暖首帧 s | 冷启动一秒请求峰值 B | 冷启动合计 B | 暖启动合计 B |
|---|---:|---:|---:|---:|---:|
| [省流](../reports/tes4-1.0.228-cb6aa2fb/play-engine-economy-io3-packed-local.json) | 54.970 | 5.730 | 571,313 | 25,663,680 | 52,511 |
| [平衡](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-io3-packed-local.json) | 17.226 | 5.655 | 2,022,962 | 25,663,680 | 52,511 |
| [高速](../reports/tes4-1.0.228-cb6aa2fb/play-engine-fast-io3-packed-local.json) | 11.599 | 7.053 | 3,636,194 | 25,663,680 | 52,511 |

冷启动只用到 71,091 个逻辑页中的 203 页。交给游戏的 13,201,746 B 对应 4,033,366 B 数据、199,014 B 索引和 34,459 B 目录。与[原始页实验](play-engine.md)比，含目录的游戏页下载量减少 67.68%，连同压缩引擎后总量减少约 25.8%。这组资源包含可压缩的菜单和启动数据，许多归档已经压缩，不能把该比例套用到全程。

暖启动时个人设置已存在，202 页及 11 片索引全命中。还需取回 34,459 B 目录和 18,052 B 引擎索引。两次都没有请求完整资源包。另在实际 Node 试玩服务上用客户端和服务端双平衡档复测，包含首次动态引擎打包、浏览器进程启动和状态上报，冷暖分别约 18.05 和 5.88 秒，流量一致。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.pack.assets --image "$REOBLIVION_IMAGE" --output build/packs-v1
.venv/bin/python -m tools.accept_play_engine --pace balanced --io-window --packs build/packs-v1 \
  --report --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

### Mod 配置启动

[管理器验收](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-io3-packed-local.json)在隔离 Chrome 配置中删除原始游戏资源及整文件 Wasm 路由。预检测试包、检查 ESS 依赖、验证包变更和恢复、重新排列插件后，试玩页从同一份 N0 包和分块引擎启动，首帧确认三个插件及锁指纹。到验收页面观察首帧为止，服务器共收到 205 个资源 Range 和 236 个引擎 Range。管理器检查与游戏启动会分别申请读取，不能将此请求数直接套入上表。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_mod_play \
  --pace balanced --io-window --packs build/packs-v1 --report \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

### 城外自动存档和连续转向

[独立 Chrome 报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-6b26739e6a78-packed-io3-local.json)在 723 区试验构建上使用相同的三页 Worker，将 `/probe.wasm` 和所有原始页路由撤掉。首次从闸门前快存出门，关闭进程，撤掉测试存档接口。重新启动 Chrome 后从自己写入的自动档 Continue，行走及转向一分钟。各轮结束后等待持久写入排空，分别核对服务器返回的每一段 Range、目录、索引和 Worker 限速计数。计量边界沿用上面的首帧验证。这两段路线的实际资源需求不同。

| 场景 | 交付资源 B | 引擎含索引 B | 数据 Range 数 | 资源数据 B | 目录与分片索引 B | 下载合计 B | 一秒请求峰值 B |
|---|---:|---:|---:|---:|---:|---:|---:|
| 首次过门 | 260,453,817 | 21,795,722 | 3,928 | 219,401,166 | 2,903,147 | 244,100,035 | 2,087,381 |
| 重启与转向 | 238,237,113 | 18,343 | 260 | 15,354,203 | 63,979 | 15,436,525 | 1,835,008 |

首次过门后 OPFS 保存 4,072 项共 222,269,854 B，超过原 160 MiB 的诊断上限。重启期间从 OPFS 取回 3,377 页、257 次分片索引，另写入 262 项。两轮没有丢弃写入，音乐调度欠载均为零，浏览器输出静音。两轮的引擎 Range 数分别为 239 和 0。

重启后行走的 44 个提交间隔平均为 46.25 ms。转向 60.083 秒有 1,346 个间隔，约 22.40 FPS，最低十秒 21.1 FPS。两个半分钟窗口 P95 分别为 48.0 和 52.5 ms，最长帧分别为 265.4 和 245.6 ms。测试时另有并行回放，不能把不同路线的 FPS 差归因于压缩或缓存。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_exterior \
  --persistent-io3 --packs build/packs-v1 --soak-seconds 60 --dispatch build/fps-wide/candidate \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --report --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

## 试玩器启动时并行扫描本地缓存

[读取 Worker](../web/page-worker.mjs)接到编译请求后，立即在后台打开一次已有的资源缓存。这个阶段只检查本机存储，不下载资源目录、分片索引或资源页。直到首笔有效读页请求，[读取器](../web/play-packed.mjs)才开始初始化解码器，同时等待前面启动的缓存扫描。未请求编译时，首次有效读取仍可独立完成初始化。缓存打开失败时，本次挂载按网络路径读取，下载预算不变。

[并发和回退测试](../tests/host/packed_pages.test.mjs)覆盖初始化时序和故障处理。并行化的耗时收益需要在排除其他负载后进行配对计时。

## 选择音效差分包

按[新格式打包步骤](packing.md#可选的逐页音效差分)生成独立输出目录，使用以下命令。请打开[本地压缩引擎与音效优先页面](http://127.0.0.1:8937/#balanced-audio-engine-io3-packed)，确认地址以 `-packed` 结尾。没有该后缀时仍会按散页读取。旧版目录和新版目录分开放置，目录同时存在两个版本时原版本优先。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
REOBLIVION_PACKS=build/packs-sound .venv/bin/python -B -m tools.perf.play_compact \
  --lock-cache --merge-passes --async-music --music-timer --cold-spike \
  --background-pathing --lean-engine --short-distance --reduced-lighting --budget balanced-audio
```

新编码只在构建阶段尝试，游戏启动时不做全包扫描下载。试玩器仍需在本地挂载镜像以支持原有入口。恢复旧格式只需切换 `REOBLIVION_PACKS` 指向旧版输出，重新启动服务器。
