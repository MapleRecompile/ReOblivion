# 本机试玩按需读取 N0 资源

在仓库根目录准备可运行的试玩构建和一份[已校验的 N0 输出目录](packing.md)。本机服务器仍需挂载原镜像，供旧入口使用。下面的命令只读取现有目录，不生成资源包。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
REOBLIVION_PACKS=build/packs-v1 \
node tools/play.mjs 8937 balanced
```

打开 [本机试玩页](http://127.0.0.1:8937/#balanced-engine-io3-packed)。末尾的 `balanced` 启用本机[共享发送预算](play-wasm-stream.md)。不用服务器限速时可省略该参数。移除 `REOBLIVION_PACKS` 后，`/profile` 无 `packed` 字段，`/packs/` 请求返回 404。原有 `/asset/`、`/game.wasm`、`/stream/` 入口继续可用，原镜像读取范围仍受 `tools/image/profile_index.py` 限制。这里没有配置 R2 或公开部署。

## 验证与成本

1. [服务器](../tools/play.mjs)从仓库内的 [N0 报告](../reports/tes4-1.0.228-cb6aa2fb/packs.json)读取唯一可信目录摘要、长度和计数。配置为空、文件缺失或内容不匹配会阻止启动。成功时 `/profile` 仅增加 `packed: {catalog, catalogBytes}`。本机绝对路径、对象清单、物理偏移均不发给浏览器。
2. [加载器](../tools/play_packs.mjs)先核验目录 SHA-256，再逐项比对输入锁中 65 个 `playerAssets` 文件的路径、角色、大小、FAT 时间和摘要。读取并核验 325 片索引，检查记录边界、去重一致性、对象覆盖范围和发布总数。只保留已核验的目录与索引数据，共 5,860,313 字节，另有路由表等内存开销。这部分读取发生在本机磁盘，浏览器按需获取。
3. 启动时固定 272 个已引用对象的大小和文件身份。每个对象首次收到合法 Range 时分块计算完整 SHA-256，最多额外读取 16 MiB 本机数据。并发首读共享这次校验。以后从已核对身份的文件句柄只读所需区间，读前后都检查设备、inode、大小、mtime 和 ctime。损坏或替换的对象返回 409，修复目录后重启。启动时不会对全部 4.47 GB 对象重新计算摘要，也不会重新解码全部游戏文件。原文件内容与目录的对应关系来自 N0 构建校验，浏览器继续核验解码后的逐页摘要。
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
