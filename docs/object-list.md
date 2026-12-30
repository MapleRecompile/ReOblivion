# 室外对象查询与链表合并版

## 本机试玩

沿用[链表版](list-miss.md)的私有构建依赖和 1.0.228 输入镜像。下面的命令会临时构建完整引擎，生成精简版，启动本地试玩器，退出后清理本次构建。去掉 `--object-chain` 可切回链表版。若要复用构建，`--build` 必须指向与所选模式一致的完整引擎目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --object-chain --budget balanced-audio
```

## 执行条件和回退

1. [构建器](../tools/perf/object_list.py)先调用原链表生成器，核对七项驱动摘要，保留原有的末尾链接对象。接着只在 0x4d8220 的内联入口和外层调度入口插入[对象查询](../tools/perf/object_chain.inc)。使用与[开关实验](object-chain.md)相同的判断，不导出计数器。
2. 每次检查当前虚表的两个槽、对象标志与类型、位图查找结果、访存范围和栈别名。监视、脏区记录、故障、预算不足或对象状态不匹配时，执行原译块。查询结果不跨对象或帧保存。通过全部检查后才写入栈、寄存器、标志、下一指令和剩余块预算。
3. 精简版仍须识别 12,185 个写监视合并位置。启动器同时验证驱动、链表前缀、父构建、处理模式和精简摘要，拒绝混用两个版本的对象。
4. 相对链表精简版，[专项差分](../reports/tes4-1.0.228-cb6aa2fb/object-list-cases-f7d07887f563-local.json)完成 2,124 组检查，包括 43 次陷阱、9 组地址重叠和调用方切入。261 组符合快路径前提，发布构建没有实测命中计数。[通用差分](../reports/tes4-1.0.228-cb6aa2fb/object-list-entries-f7d07887f563-local.json)完成 100,360 组入口、88 组路由和 2,968 组写入检查。两项测试均核对最终 1 GiB 客体内存，通用测试沿用原有的 49 个无界入口排除项。

## 升级带宽

从上一版精简引擎 `7059923b76d0` 升级到 `f7d07887f563` 时，驱动在文件开头增加了 1,655 B。逐字节检查发现，从旧文件偏移 1 MiB 到结尾的内容与新文件偏移 1 MiB + 1,655 B 到结尾完全相同。原来的两级分块在后部才找到相同内容，前面的大量分块整体错位。

[分块修正](../tools/perf/reference_build.mjs)只用于这对已锁定的完整与精简摘要，验证原先的 115 块布局，把第 108 块中的 1,655 B 长度移到第一个 MiB 之后单独成块。引擎字节顺序、客户端解码和摘要检查均不变。客户端不需要旧版完整引擎。后续构建需重新测量布局。

| 本机引擎下载 | 首次请求 | 完整缓存 | 从链表版升级 | 复用块 |
|---|---:|---:|---:|---:|
| [原分块](../reports/tes4-1.0.228-cb6aa2fb/object-list-stream-f7d07887f563-local.json) | 16,253,050 B | 18,306 B | 13,279,554 B | 7 / 115 |
| [修正分块](../reports/tes4-1.0.228-cb6aa2fb/object-list-shifted-f7d07887f563-local.json) | 16,252,483 B | 18,453 B | 146,386 B | 114 / 116 |

修正后升级发起两个数据范围请求，最大 127,246 B。表内含目录，不含解码器与游戏资产。另在本地试玩器用 `balanced-audio` 检查冷、热启动。冷启动取引擎和三页资产共 16,449,091 B，热启动没有数据范围请求。

## 复现

在仓库根目录使用空闲输出路径。下列命令依次生成父构建和精简构建，执行两种差分，最后用实际分块加载器验证缓存。原分块数据对应提交 `91bd4de8`。

```sh
.venv/bin/python -B -m tools.perf.list_miss --output build/units-probe/inlined
.venv/bin/python -B -m tools.perf.store_release --list-miss --build build/units-probe/inlined --output build/units-probe/inlined-lean
.venv/bin/python -B -m tools.perf.object_list --output build/units-probe/objects
.venv/bin/python -B -m tools.perf.store_release --list-miss --object-chain --build build/units-probe/objects --output build/units-probe/objects-lean
node tools/perf/object_chain.mjs build/units-probe/inlined-lean build/units-probe/objects-lean --release
node tools/perf/store_pair_check.mjs build/units-probe/inlined-lean build/units-probe/objects-lean --object-chain
node tools/perf/engine_reuse.mjs build/units-probe/inlined-lean build/units-probe/objects-lean --stream --anchor build/fps-stack-single/candidate --parent build/units-probe/objects --previous-parent build/units-probe/inlined
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.check_compact_sidecar --build build/units-probe/objects --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --object-chain --check-stream
```

## 1080p 室外实测

[本地 Chrome 159 回放](../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-compact-sound-io3-120s-1920x1080-f7d07887f563-local.json)使用冷缓存、压缩资源、三路分页、音乐定时提升、短视距、简化光照和后台寻路。进场 193.58 秒，之后转镜 120 秒。音乐补页和声音资源的读取均保持开启。浏览器回放使用自己的打包入口，前文升级缓存另由试玩器验证。

| 全部 7,053 帧间隔 | 实测 | 验收 |
|---|---:|---:|
| 平均 FPS | 58.76 | ≥ 59.4 |
| 最差连续 10 秒 FPS | 54.1 | ≥ 59 |
| P99 帧间隔 | 30.20 ms | ≤ 18 ms |
| 1% low FPS | 12.95 | ≥ 55 |

四个连续 30 秒窗口分别为 59.06、57.37、58.33 和 60.29 FPS。与[早先的链表回放](sound-compact-turn.md)相机路径匹配，最大水平偏差 0.686 以内。两次宿主脚本摘要和音效页需求不同，本轮还包含提交前复用 2D 纹理视图的 WebGPU 改动。只有一次新回放，无法归因单项优化的帧率增益。

### 长帧与音乐

[逐帧归类](../tools/perf/turn_delays.py)将一帧内所有音乐补页让出时长相加，从总让出中扣掉，再与其他让出、显式等待和剩余墙钟比较。同一帧只计一次，相同最大值单列。它能定位等待阶段，无法判断这段时间内浏览器在执行什么。

- 28 帧超过 50 ms，18 帧超过 100 ms。其中 9 帧以显式等待为主，全部收到音效页。第 6,686 帧总计 247.301 ms，等待 228.4 ms，收到 5 页音效。
- 8 帧以音乐让出为主。第 6,552 帧为全程最长的 287.401 ms，音乐让出占 270.6 ms。全程音乐让出 69 次共 2,095.8 ms，其中 13 次超过 20 ms。最低音乐余量 2,665 ms，音乐欠载计数为零。未做外放试听。
- 另 1 帧出现在第 6,024 帧，115,820 次锁命中，未收到资源页。扣除等待和让出后仍有 117.701 ms。全程扣掉两项后平均 16.446 ms，仍有 2,271 帧超过 1/60 秒。这一剩余时间含宿主调度等开销。
- 下一步优先在音乐补页中分开记录读页完成、任务进入与游戏恢复。保留同步音效读取时就绪线程的执行机会。风声和鸟鸣的原版记录仅给目录，避免为一次随机选择下载整个目录。

### 资源流量

进场请求 194,320,680 B，之后转镜至排空另请求 9,026,141 B。滚动请求峰值为 262,144 B / 100 ms 和 1,999,768 B / 秒，到达峰值分别为 424,697 B 和 2,079,639 B。本机回环 HTTP 的到达峰值不能用作公网保证。84 次异步音效读取分布在 36 帧，交付 170 个不同页。按同一批页重算，原差分 7,016,446 B，双块差分 6,343,329 B。该载荷比较不包含目录或音乐请求。

已有上述构建时，使用未占用的输出路径重测。回归测试读取入库记录并可额外核对临时压缩包。

```sh
.venv/bin/python -B -m tools.pack.assets --image ../retro-gaming-site/game/oblivion.img --sound-compact --output build/turn-sound-compact
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.sound_reads --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine object-list --music-timer --build build/units-probe/objects-lean --output build/units-probe/turn.json --packs build/turn-sound-compact
.venv/bin/python -B -m tools.perf.sound_receipts build/units-probe/turn.json --packs build/turn-sound-compact
REOBLIVION_COMPACT_PACKS=build/turn-sound-compact .venv/bin/python -B -m unittest tests.test_turn_delays
```
