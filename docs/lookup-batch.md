# 两个跨虚调用的整循环实验

[普通帧后窗](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)在 394 帧中对 0x6d8100、0x6d8117、0x6d813b 分别取样 11,390、7,139、1,480 次，对 0x6d8160、0x6d817d、0x6d81a0 分别取样 7,076、6,995、1,454 次。第一组每八轮约五次调用，第二组近乎每轮调用。PC 频数不能证明每次调用的值都相等，也不能识别每轮的活动位组合。

[专用函数](../tools/perf/lookup_batch.inc)从 ESI 为零的循环头开始，预读全部活动位、虚表目标、实参、二级索引和比较值。第一组只接受主列活动或两列均无效，第二组要求主列全部活动。未命中、越界、潜在栈重叠、观察器开启、故障或预算不足均在首次改写前回退。八轮成本为 24 加每个活动位 6 块，五轮成本固定 40 块。当前限定单线程非共享内存。命中时客体对象写回与旧值逐字节相同，各次压栈覆盖同一片 32 字节。保留最后一次压栈、最终寄存器、标志和出口，不模拟中间不可观察的同值写回。

用 `.venv/bin/python -B -m tools.perf.lookup_batch` 复核，需要本地 generated/post、em++ 和 Node。脚本从哈希固定的 regions.cpp 提取四个原区的相关分支，编译临时小模块。两实例对照 3,090 项，含 320 个相同越界陷阱。覆盖全部活动掩码、代表性掩码每个预算切点、错位栈、别名、虚表变化、监视、脏区及跨界访问。比较 CPU、previous、退出、观察记录、16 KiB 测试区和 256 字节表区。未覆盖的间接目标在小模块退出。

| 循环与合成输入 | 块 | 原区 ns | 整循环 ns | 配对节省 ns |
|---|---:|---:|---:|---:|
| 0x6d8100 前五轮活动 | 54 | 199.1 | 37.0 | 161.9 |
| 0x6d8100 全部活动 | 72 | 262.0 | 41.0 | 219.6 |
| 0x6d8160 全部活动 | 40 | 162.4 | 32.7 | 129.6 |

每项三个独立进程，各进程同实例交替预热 6 对，再测 21 对，每批 16,384 次，表中为各进程中位数的中位数。每项 63 对均更快。按两个出口样本乘 512 除 394 帧，假设每次都匹配第一行或第三行，合计约 0.56 ms/帧。实际合格率和回退成本未知。小模块缺少完整分派和栈合并，未测浏览器帧耗。默认构建不变。

## 与 stack-single 配对

`run` 保留原路由，`run_prefix` 仅将 0x6d8000 转给源自同版热块的专用区。循环头既可直接进入，也可从前导块继续。预算包含已扣的首块，成功时若还有预算，原样继续同区尾声。两入口均使用同一 guest arena。额外导出的 `lookup_count(0)` 与 `lookup_count(1)` 分别记录八轮、五轮合格次数，按观测窗取差值，计数成本在 A 内。

```sh
set -o pipefail
base=build/fps-stack-single/candidate
out=build/fps-lookup-batch/pair
.venv/bin/python -B -m tools.perf.lookup_batch_pair --output "$out"
node tools/perf/lookup_batch.mjs "$base" "$out"
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs "$base" "$out"
.venv/bin/python -B -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs "$base" "$out"
```

配对版 `1d1284d3b819b1224192865df4a154f2dc03c84d05463d15f82f779406deabbb` 的 A 入口与独立 d8300c31 对照，3,076 项定向检查一致，含 288 次预期命中和 320 次相同陷阱。监视、脏区的 14 项只在小模块注入。另通过 71,944 项单块及 13,728 项两块检查，分别含 270、271 次相同陷阱。两块覆盖既有静态边集的 1,598 / 1,776，未穷尽客体状态。

## 1080p 同实例转镜

[配对报告](../reports/tes4-1.0.228-cb6aa2fb/quick-lookup-60-1920x1080-1d1284d3b819-batch-local.json)复用 [快速试跑](quick-soak.md) 的缓存与检查，固定 `--batch --alternate --soak 60`。在临时页面每次 Present 读取两个累积计数，确认跨窗连续且所有 B 间隔均无增量。每窗去掉前 32 帧和末尾不完整的八帧组，A、B 各 392 帧。

| 顺序 | A 更快组数 | 组均值 A−B 中位 ms | 扣等待及让出后 ms | 均值 A / B ms | P95 A / B ms | A 每帧八轮 / 五轮命中 |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 80/98 | −1.125 | −1.100 | 35.81 / 37.22 | 39.3 / 42.3 | 1,987 / 1,516 |
| BAABABBA | 76/98 | −0.838 | −0.788 | 36.21 / 36.96 | 39.4 / 40.5 | 1,996 / 1,524 |

两条路径在所有入选的 A 帧都命中。首窗 P99 为 49.1 / 58.1 ms，次窗为 57.2 / 48.1 ms。次窗 A 最长 109.1 ms，其中等待 34.0 ms、让出 37.2 ms，余 37.9 ms 仍含抢占。保留该长帧。总绘制次数两窗 A 比 B 分别多 31 和 20 次。同次读档的相邻帧负载不完全相同，不能据此判断长尾稳定改善。混合两入口全程 27.31 FPS，距 16.67 ms 预算仍远。

```sh
.venv/bin/python -B -m unittest tests.test_lookup_batch_pair tests.test_lookup_soak
.venv/bin/python -B -m tools.perf.lookup_soak --from-wasm "$key" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output build/quick-lookup.json
```

## 同时使用整段查表和虚调用

[生成器](../tools/perf/virtual_lookup.py)先复用虚调用版的 59 个目标和移位内联，再仅对 0x6d8000 区的两个循环头插入整段检查。预检失败时没有任何客体写入，按原来的虚表和返回地址验证继续运行。采用同一个 Wasm run 入口，标量辅助模块直接调用该入口。

* 独立版 e498f94dc7f1 不含每帧开关和计数器，共 128,214,516 字节。
* 对照版 895a29cfee4d 另提供模式选择和计数导出。试验开关初版 a1034cfc930c 的非零初始化改变了客体零地址之前的内容，20 组合成输入出现差异。已废弃该构建。新开关使用零初始化并反转条件，对照版和独立版的客体起点都为 7,252,800，CPU 起点为 1,080,994,712。
* 两个版本分别通过 71,944 组有界单块、13,728 组双块、3,484 组循环和 30 组虚表定向对照。循环测试包含 320 次同陷阱，对照版计到 432 次命中。单块测试仍排除 49 个无界入口，双块覆盖 1,598 / 1,776 条既有静态边。
* [本地分块复验](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-e498f94dc7f1-local.json) 从栈合并版升级时复用 117 / 125 块，请求量 1,204,558 字节，比虚调用版的同基线升级多 815 字节。冷启动为 17,605,204 字节，热启动索引 19,904 字节，另有 60,900 字节解码器。只测了模拟 OPFS、回环资源与真实解码和编译，不含远端网络或游戏资源。
* [服务复验](../tools/perf/check_compact_sidecar.py)在一次性端口核对完整 Wasm、辅助脚本和批处理开关。两项实收脚本差分通过，端口和临时目录退出后已关闭、移除。

以下命令使用已有的 stack-single 和专用测试存档。两个输出目录必须是新路径，若指定现成构建，程序不会替用户删除。

```sh
set -eo pipefail
.venv/bin/python -m tools.perf.virtual_lookup --output build/fps-vlook/candidate
.venv/bin/python -m tools.perf.virtual_lookup --output build/fps-vctrl/candidate --control
base=build/fps-stack-single/candidate
for out in build/fps-vlook/candidate build/fps-vctrl/candidate; do
  sha=$(.venv/bin/python -c 'import sys,json;print(json.load(open(sys.argv[1]))["wasm"]["sha256"])' "$out/objects.json")
  node tools/perf/lookup_batch.mjs "$base" "$out" --single "$sha"
  node tools/perf/virtual_entries.mjs "$base" "$out"
  .venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs "$base" "$out"
  .venv/bin/python -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs "$base" "$out"
done
node tools/perf/engine_reuse.mjs "$base" build/fps-vlook/candidate --stream
.venv/bin/python -m tools.perf.check_compact_sidecar --lookup --build build/fps-vlook/candidate
```

### 相同虚调用和标量辅助模块下的增量

[同实例对照](../reports/tes4-1.0.228-cb6aa2fb/lookup-switch-1920x1080-895a29cfee4d-local.json)固定 1080p 室外转镜和 Wasm 辅助模块。A 先尝试两个整段循环，B 只用虚调用保护。每窗去掉前 32 个间隔和末尾不足一组的部分，保留 107 组，每条路径各 428 帧。

| 顺序 | 组均值 A−B 中位 ms | 扣等待及让出后 ms | 均值 A / B ms | P95 A / B ms | P99 A / B ms | A 每帧八轮 / 五轮命中 |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | −0.425 | −0.475 | 33.60 / 33.84 | 37.2 / 36.4 | 47.1 / 47.1 | 1,980 / 1,511 |
| BAABABBA | −0.650 | −0.625 | 33.23 / 33.66 | 35.4 / 36.1 | 44.6 / 42.7 | 1,985 / 1,516 |

两条循环在入选的 856 个 A 帧均命中，B 无增量。绘制次数两窗 A 比 B 分别多 18 和少 9。全部 1,785 个间隔混合测得 29.72 FPS，13 个超过 50 ms，最长 104.8 ms，音乐欠载计数为零。组差中位数在两窗均有改善，但首窗 P95、次窗 P99 变差。整段命中已经覆盖了一部分虚调用，不能与单独测试的收益相加。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.virtual_lookup_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/lookup-switch.json --build build/fps-vctrl/candidate
```

### 独立版 1080p 计时

[独立计时](../reports/tes4-1.0.228-cb6aa2fb/player-time-1920x1080-e498f94dc7f1-local.json)使用 HeadlessChrome 159、同一个本地 1.0.228 室外存档、e498f94dc7f1 和标量辅助模块，关闭开关、计数导出和 CPU 采样。下表保留检查点后的第一个间隔。

| 区间 | 间隔数 | FPS | P95 / P99 ms | 最慢 1% FPS | 最差 10 秒 FPS | 最长 ms |
|---|---:|---:|---:|---:|---:|---:|
| 前 30 秒 | 801 | 26.66 | 46.3 / 62.5 | 13.06 | 25.2 | 113.3 |
| 后 30 秒 | 816 | 27.19 | 40.3 / 49.3 | 15.10 | 26.9 | 92.1 |

全程 26.93 FPS，平均 37.14 ms，1,617 个间隔全部超过 16.67 ms。37 次超过 50 ms，其中 19 次扣除显式等待及主动让出后仍超过 50 ms。最长的第 11 个间隔只有 0.2 ms 主动让出，没有显式等待。均摊等待和让出为 0.215 和 0.252 ms，扣除后仍比预算多 20.00 ms，包含抢占与验收开销。收到 10,813,440 字节本机页数据，音乐 63 包、欠载 0 次。未验证听感与外网传输。

[虚调用版上一次独立启动](dynamic-edges.md#1080p-独立试玩计时)为 27.93 FPS。两次独立测试的读取量、长帧和运行环境不同，不能据此判定查表影响了多少帧率。双序对照显示小幅组差改善，独立启动未复现整段加速，继续作为可选参数。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.player_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/lookup-time.json --lookup --timing --build build/fps-vlook/candidate
.venv/bin/python -m tools.perf.frame_budget build/lookup-time.json
```
