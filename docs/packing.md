# N0 本地资源包

在仓库根目录使用带 `compression.zstd` 的 Python 3.14。基准环境为 Python 3.14.0、libzstd 1.5.7。跨压缩库版本可能产生不同对象哈希。

```sh
python3.14 -m unittest discover -s tests -p 'test_pack*.py'
python3.14 -m tools.pack.sample --image ../retro-gaming-site/game/oblivion.img
python3.14 -m tools.pack.assets --image ../retro-gaming-site/game/oblivion.img --check
```

`--check` 在 `build/` 下创建两份独立临时包，预留 10 GiB，完成后自动清理。用 `--output build/packs-v1` 替换 `--check` 可保留一份校验过的包，目标目录必须不存在。也可用 `--game-dir PATH` 替换 `--image PATH`。只处理当前 S1 锁中标记为 `playerAssets` 的文件，路径和时间沿用锁中记录。读取前核对大小，写入前核对所有输入 SHA-256。使用原版锁，勿把个人安装目录重新建锁后作为发布输入。

打包按规范路径、逻辑页顺序扫描。每页按原始 SHA-256 去重，跨组重复页归入 shared，组内按首次遇到的顺序写入。对象独立分组，存储上限 16 MiB，末对象可小于 8 MiB。每页独立尝试 Zstd 级别 1，仅在更小时采用。每个文件的最后一页不补齐，不拼接其他文件。组内改动可能影响后续对象，跨组重复关系变化时也会影响 shared 及对应组。

## JS 读取协议 v1

1. 从可信的资源清单取得目录 SHA-256 及字节数。所有路径中的摘要都是小写十六进制 SHA-256。先核对实际长度和摘要，再解析目录与索引。目录为 `catalog/<hash>.json`，UTF-8，无额外压缩，最多 65,536 字节。字段为 `schema=1`、`groups`、`pageBytes=65536`、`indexPages=256` 和 `files` 数组。每个文件包含 S1 锁的路径、角色、长度、FAT 时间、摘要及有序的 `indexes` 哈希数组。
2. 在文件范围内用 `p = Math.floor(offset / pageBytes)` 定位页，取 `indexes[Math.floor(p / 256)]` 对应的 `index/<hash>.bin`。每片无头，长度为 `82 * Math.min(256, Math.ceil(file.bytes / pageBytes) - 256 * shard)`。空文件不取索引。文件身份与逻辑起点由所属目录项和页序号确定。跨片请求拆开处理。
3. 记录起点为 `82 * (p % 256)`。以下偏移相对于记录起点，所有 u32 用 `DataView.getUint32(offset, true)` 读取。

| 偏移 | 类型 | 含义 |
|---:|---|---|
| 0 | 32 字节 | 原始页哈希 |
| 32 | 32 字节 | 对象哈希 |
| 64 | u32 | 对象总字节数 |
| 68 | u32 | 存储偏移 |
| 72 | u32 | 存储长度 |
| 76 | u32 | 原始长度 |
| 80 | u8 | groups 数组下标 |
| 81 | u8 | 0 原始，1 单帧 Zstd |

4. 在 `assets/<group>/<objectHash>.pack` 上只请求所需区间。验证对象总长和区间，限制解压输出至原始长度，拒绝尾随数据，核对原始页长度和摘要后再裁剪、拼接。Python 的 `Reader.read_at` 用于本地校验，严格拒绝越界，调用层需先处理 EOF。

## 实测

[两次构建结果](../reports/tes4-1.0.228-cb6aa2fb/packs.json)中 65 个文件共 4,657,115,919 字节，生成 272 个对象。根目录 34,459 字节，325 片索引中最大 20,992 字节。两次均从目录重新打开全部文件，按逻辑顺序逐字节比对源文件并重算文件、索引、对象摘要，检查无多余输出。根目录摘要覆盖所有索引引用，索引记录覆盖对象摘要。

下表在每个文件内等距选至多 64 个 128 KiB 窗口，含尾窗，按候选页大小分别压缩，未去重。64 KiB 作为首轮统一规格。BSA 样本中它的索引开销最低，ESM 的 128 KiB 页略省存储。实际按需流量与首帧延迟仍需结合访问轨迹验证。本阶段未部署或接入浏览器。

| 类型及页大小 | 样本字节 | 存储字节 | 索引字节 |
|---|---:|---:|---:|
| BSA 16 KiB | 48,709,396 | 40,565,120 | 244,032 |
| BSA 32 KiB | 48,709,396 | 40,585,531 | 122,098 |
| BSA 64 KiB | 48,709,396 | 40,573,288 | 61,254 |
| ESM 64 KiB | 8,311,023 | 6,614,687 | 10,414 |
| ESM 128 KiB | 8,311,023 | 6,595,209 | 5,248 |

### Natural Caverns 加载门的离线取页对照

先按 [第五次快存](saves.md)生成带有 doorRanges 的保存回放。用同一份第四次 F5 副本单独再走一次。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.trace_cavern --repeat --report \
  --from-wasm 1a3a43d396178f6a70058f4eff87d28c7ca1a072a0fc585b2ba4a9d51d79d4de
.venv/bin/python -m tools.perf.door_demand
```

[第一次](../reports/tes4-1.0.228-cb6aa2fb/passage-cavern-save-local.json)和[第二次](../reports/tes4-1.0.228-cb6aa2fb/passage-cavern-repeat-local.json)分别在第 3,120 和 3,039 帧按键，从此刻到 HUD 恢复，进程首次读到 452 和 467 页，其中 447 页相同。第二次按 N0 编码和内容去重后为 30,333,448 字节。为复现这个数字，工具离线分块校验所涉及的本地原文件，再单独编码选中的页。不会生成整包，也不访问 R2。

[模拟结果](../reports/tes4-1.0.228-cb6aa2fb/cavern-pacing-local.json)使用 web/r2/pacing.mjs。假定目录和索引常驻，第一次的页序只用于预测，第二次的需求页均在按键时到期。按键前 3 秒开始，预取上限 2 MiB，每个独立页占用一个请求槽固定 RTT，发起受令牌桶限制。按键时提升在途命中并取消无关任务，取消前已发起的请求按整页收费。忽略其他流量、请求合并、CPU 解码和逐帧依赖。表中是按键后剩余的模拟服务时间，单位为毫秒，不能作为浏览器加载时间或实测到达带宽。

| 档位与 RTT | 不预取 | 从预测首页顺读 | 沿上次首次使用顺序 | 只预测网格和纹理 |
| --- | ---: | ---: | ---: | ---: |
| economy，150 ms | 57,881 | 57,592 | 57,485 | 57,756 |
| balanced，80 ms | 14,513 | 14,441 | 13,973 | 13,950 |
| fast，30 ms | 7,246 | 7,210 | 6,788 | 6,778 |

balanced 下顺读浪费 1,150,489 字节，按上次顺序浪费 131,072 字节，占预取量 10.38%，略高于计划的 10% 目标。只取网格和纹理在 economy 下浪费了三分之二。当前不在试玩页默认启用。应再采更多独立过门和中途转身轨迹，对照实际索引、缓存和音频请求，在相同速率预算内确认收益。

### 第二扇门与声音、网格预取

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.door_demand --transition subterrane
.venv/bin/python -m tools.perf.door_demand --transition cavern
```

[第一次进入 Imperial Subterrane](../reports/tes4-1.0.228-cb6aa2fb/passage-subterrane-save-local.json)和[用药后独立重走](../reports/tes4-1.0.228-cb6aa2fb/passage-subterrane-repeat-local.json)按键到 HUD 恢复分别新增 534 和 532 页，其中 531 页相同。第二次编码后共 34,728,224 字节，包括 315 页纹理、205 页网格和 12 页声音。第一轮预测多出的三页纹理恰在首次读序的第 4 至 6 页，直接照搬读序会把这部分流量提前到按键前。

新增 `soundMesh` 对照只使用第一轮声音和网格页的首次出现顺序，纹理仍按需请求。沿用前述提前 3 秒、最多预取 2 MiB 的离线模型。下表来自[第二扇门模拟](../reports/tes4-1.0.228-cb6aa2fb/subterrane-pacing-local.json)。前三列时间均为按键后模拟服务时间，单位为毫秒。

| 档位 | 无预取 | 上次读序 | 仅声音和网格 | 仅声音和网格预取字节 | 无用字节 |
| --- | ---: | ---: | ---: | ---: | ---: |
| economy | 66,282 | 66,010 | 65,885 | 208,108 | 0 |
| balanced | 16,613 | 16,105 | 16,011 | 1,262,218 | 0 |
| fast | 8,296 | 7,855 | 7,808 | 2,048,650 | 0 |

balanced 档中，按上次读序提前请求的 1,262,218 字节里有 196,608 字节未命中。只取声音和网格使用相同预算，按键后等待比无预取减少 602 ms，任意一秒内发起的请求总量峰值仍为 2,160,971 字节。[第一扇门](../reports/tes4-1.0.228-cb6aa2fb/cavern-pacing-local.json)同档等待从 14,513 降至 13,904 ms。两扇门的三档模拟均未浪费声音和网格预取，但策略选择参考了这批轨迹。需要独立留出数据和中途折返样本才能评估泛化，维持试玩页现有默认设置。

### 下水道井盖的独立预取对照

先按[梯子快存流程](saves.md)生成带有页范围的保存回放，再从第十一次 F5 独立重走。不对开锁提示做预测，统计窗口从激活井盖 0x270E2 开始，到下水道 HUD 恢复为止。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.trace_sewer --repeat --report
.venv/bin/python -m tools.perf.door_demand --transition sewer
```

[保存回放](../reports/tes4-1.0.228-cb6aa2fb/passage-sewer-save-local.json)首次使用 439 页，[独立回放](../reports/tes4-1.0.228-cb6aa2fb/passage-sewer-repeat-local.json)使用 437 页，交集 427 页。第二次共 53 页声音、151 页网格、233 页纹理。编码后为 27,959,909 字节。沿用前两扇门的预取参数，没有用第二次回放调整顺序。

[离线模拟](../reports/tes4-1.0.228-cb6aa2fb/sewer-pacing-local.json)中，balanced 档提前 3 秒仅预测声音和网格，发起 1,270,930 字节，全数命中。按键后模拟服务时间从 13,403 降至 12,796 ms，任意一秒内最多发起 2,161,056 字节。同档直接沿用上次读序浪费 131,072 字节，顺读浪费 1,179,544 字节。对照支持继续优先测试声音和网格，但没有覆盖中途折返、并发音频流、HTTP 合并及真实到达速率。试玩页未默认开启预取。
