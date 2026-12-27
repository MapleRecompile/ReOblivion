# N0 只读资源接口

使用 `web/r2/assets.mjs` 的 `await openAssets({base, catalog, catalogBytes, transportOptions, decodeZstd, cacheBytes, pageCache})`。base 是包根 URL，catalog 和 catalogBytes 取自可信发布清单或本地 Python 打包报告。每个实例使用一个共享传输调度器，transportOptions 见 [传输接口](transport.md)。

- `await reader.readAt(path, start, length)` 按目录路径读取，返回独立的 Uint8Array。路径沿用目录中的正斜线，匹配时转小写。空读不取索引，越界直接失败。
- 打开时校验目录 SHA-256，按需校验索引及解压后原始页 SHA-256。相同原始摘要和长度共享在途读取与缓存。只合并同对象物理紧邻的缺页。局部读取不会为验证整个 pack 另行下载无关字节。
- 注入的 `decodeZstd(bytes, {maxOutputLength})` 必须在解码期间限制输出，返回 Uint8Array 或其 Promise。Node 可传入 node:zlib 的 zstdDecompressSync。浏览器缺少解码器时，读取压缩页明确报错。
- `reader.stats()` 给出缓存字节数和在途项数。索引和原始页共用 64 MiB 默认 LRU，cacheBytes 可调为零。目录、在途数据和调用方输出不计入缓存预算。浏览器客户端默认注入 `await openPageCache()`，存储不可用时仍可从网络读取。
- OPFS 的 `reoblivion-pages-v1` 保存传输格式的页和未压缩的索引分片。每次获取并验证当前目录，按目录中的摘要和长度校验索引，缺失或损坏时只下载对应分片。随后根据原始摘要、原始长度、传输长度和编码寻找缓存页，再解压并核验原始摘要。文件路径或 Mod 覆盖关系发生变化时仍以本次目录为准。损坏页只重取该页的范围。
- 磁盘预算为 160 MiB、最多 4,096 个文件。会话内按访问顺序淘汰，重启时初始顺序由目录枚举决定。写入预算为预留 32 MiB 后剩余配额的四分之一。后台写队列上限为 128 项及 4 MiB，超出时跳过写缓存，游戏读取照常返回。进程退出可能丢失尚未落盘的缓存。验收脚本调用 `await reader.flush()` 等待写入结束，游戏不需要在帧内等待。
- `reader.stats().disk` 分别记录页和索引的命中次数及复用字节，还记录成功及跳过的写入次数、跳过的字节数 `droppedBytes`、排队字节和已用空间。详见[同源重启测量](engine-stream.md)。

运行 `node --test tests/r2/assets.mjs`。需要带 Zstd 的 Node 和 Python 3.14。测试在临时目录中使用 Python 打包器生成样例，退出时自动清理，网络由模拟 fetch 提供。
