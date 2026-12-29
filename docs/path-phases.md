# 后台寻路首帧的分段计数

[后台记录](../reports/tes4-1.0.228-cb6aa2fb/path-trace-1-distance-120s-1920x1080-76eefdad55d6-local.json)里，第 5,215 帧的缓存命中为 74,747。此前 78 帧中位数 5,498，最大 6,026。随后 78 帧各有一次搜索入口，中位数 7,223，最大 35,799。已有数据没有给出第一帧进入搜索时的计数，不能将 74,747 全部归于初次搜索。

[独立探针](../tools/perf/path_phases.py)沿用[原试验](path-burst.md)的存档、120 秒路线和校验。在原复现命令中将模块改成 `tools.perf.path_phases`，输出改用新路径。只需重新编译小型辅助 Wasm。运行 `.venv/bin/python -B -m unittest tests.test_path_phases` 可离线检查真实辅助模块、注入后的 JS 语法及计数分段。

| 范围 | 临界区 | 进入时栈顶、上层 | 离开时栈顶、上层 |
| --- | --- | --- | --- |
| 提交函数内 | 0xae5180 | 0x497b2a、0x66d46a | 0x401027、0x66d67c |
| 路径搜索内 | 0xae4f80 | 0x669f9d、无需上层 | 0x401027、0x66a142 |

`0x401010` 尾跳进入导入，`0x401020` 压入 ECX 再调用导入。上层地址均从锁操作前的 ESP+8 读取，避免镜像写回覆盖栈。只有成功的缓存操作或批处理 JS 回退才触发边界。进入和离开按客体线程配对，另以原搜索计数核对。未配对时拒绝结果。

`pathPhases.firstSearch.parts` 与 `mostLocks.parts` 按顺序给出微秒、缓存命中（进出合计）、其中从 0x41cd8e 返回的 0xad5b00 加锁次数。每个区间包含终点的锁操作。只在有标记的帧分段。嵌套或交错时优先计入搜索。统计包含其他线程和调度的墙钟时间，无法直接代表单一线程 CPU 用时。

- `before` 高时应先追查首个标记之前的游戏更新。若此前已有提交，检查 `phases` 中提交结束到首次搜索之间的间隔。
- `submit` 高时按提交次数和每次区间长度区分集中入队与个别任务的准备工作。
- `search` 高且查找集中时再针对[候选代价链](frontier.md)优化。
- `outside` 汇总首个区间之后的空隙及帧尾。原始标记依次记录帧内微秒、类型（1/2 提交起止，3/4 搜索起止）、线程号、帧内累计命中、帧内累计查找。

## 120 秒分段实测

两轮均使用同一份 1.0.228 室外存档、精简 Wasm `76eefdad55d6`、辅助模块 `5d9cd78a03ed`、短视距、后台寻路、异步音乐和合并提交。主程序读取个人 INI，地形试验只将 `LOD.bDisplayLODLand` 从 1 改为 0 一次，未写回。默认模板里虽有 `Display.fFarDistance`，在该版本程序中未找到对应的注册字符串，同时试改两个键的一轮没有通过读取校验，未纳入结果。未改变玩家的默认画质。

[保留地形](../reports/tes4-1.0.228-cb6aa2fb/path-phases-1-distance-120s-1920x1080-76eefdad55d6-local.json)与[关闭地形](../reports/tes4-1.0.228-cb6aa2fb/path-phases-land-1-distance-120s-1920x1080-76eefdad55d6-local.json)在两个独立 Chrome 进程中先后实测。先测关闭，再测保留。两轮都固定使用 `7f828849` 的 WebGPU 渲染代码，各在第一个超过 3,500 帧的检查点从原有回读中另取一张本地缩略图检查画面。提取开销计入后续帧，报告和仓库均不保存图像。命令可复现常规计数，不提取缩略图。两轮水平位置最大偏差 4.77 个游戏单位，五个检查点朝向相同。关闭地形后画面检查中远山消失，平均帧率高 1.55 FPS，最慢 1% 低 5.20 FPS。两档各测一次，不能据此确定长帧变化的原因。未将该选项接入试玩器。

| 指标 | 保留远景地形 | 关闭远景地形 |
| --- | ---: | ---: |
| 平均 FPS | 48.79 | 50.33 |
| 最低连续 10 秒 FPS | 43.7 | 46.1 |
| 最慢 1% FPS | 20.81 | 15.61 |
| P95 / P99 帧耗 ms | 25.0 / 32.5 | 24.2 / 38.6 |
| 最长帧 ms | 143.201 | 257.4 |
| 平均每帧绘制 | 362.35 | 339.33 |
| 转镜期间收到的资源页字节 | 14,286,848 | 14,745,600 |
| 音乐最低提前量 ms / 欠载次数 | 2,677 / 0 | 2,698 / 0 |

## 首个发生搜索的帧

| 计数 | 保留远景地形 | 关闭远景地形 |
| --- | ---: | ---: |
| 帧号 / 帧耗 ms | 4,996 / 143.201 | 5,154 / 142.301 |
| 提交区间开始次数 | 170 | 169 |
| 首个标记前 ms | 5.4 | 5.9 |
| 提交区间 ms | 18.4 | 18.0 |
| 搜索区间 ms | 1.1 | 1.3 |
| 相邻任务区间之间 ms | 100.5 | 100.1 |
| 最后释放后至 Present ms | 17.801 | 17.001 |

分段统计按墙钟，搜索和提交重叠时归入搜索。多次提交可能是轮询同一个任务。关闭地形时，间隔中锁命中最多的一段有 42,098 次，耗时 8.5 ms。单看命中次数无法解释剩余间隔。下一步可在提交返回后追踪物品遍历及其上层调用，特别是 `0x481c80`、`0x47d6a0` 到 `0x41e5d2` 与 `0x41cb73` 的两个加锁点。旧采样存在这些位置，新数据还不能把间隔归因于它们。

[离线计算](../tools/perf/path_gaps.py)将含有标记或跨越未结束区间的整帧耗时设为零，帧数保持不变。其余帧每帧再扣除 1 微秒，覆盖向上取整误差。保留地形时最多 49.66 FPS，关闭地形时最多 51.24 FPS。这个上界只针对其余帧耗时不变的假设，连同相关帧内正常绘制、等待和其他工作也一并扣掉。它说明仅把这部分工作移到 Worker 无法解决普通帧的预算缺口。实际 Worker 还要付出同步开销。

## 复核命令

先按[寻路复现步骤](path-burst.md#复现)准备存档、镜像和两份引擎。复测时两个进程依次执行。自动验收检查音乐缓冲与解码，未试听。收到的资源页字节不代表公网传输量。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_phases --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --background 1 --output build/phase-control.json
.venv/bin/python -B -m tools.perf.view_trial --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --phases --output build/phase-land-off.json
.venv/bin/python -B -m tools.perf.path_gaps build/phase-control.json build/phase-land-off.json
.venv/bin/python -B -m unittest tests.test_view_trial tests.test_path_phases tests.test_path_gaps
```

## 物品数据锁集中在哪些间隔

[新探针](../tools/perf/path_inventory.py)在每个标记和 Present 处额外保存三组累计加锁计数。只统计临界区 `0xad5b00` 在辅助 Wasm 缓存中成功进入的操作，无法看见 JS 未命中回退。返回点分别为 `0x41e5d2`、`0x41cb73`、`0x41e513`。这些函数处理额外数据，物品遍历可以经过这些函数，其他调用方也可能经过。计数不能证明上层调用方。

[此次 120 秒记录](../reports/tes4-1.0.228-cb6aa2fb/path-inventory-1-distance-120s-1920x1080-76eefdad55d6-local.json)保留远景地形。首个发生路径搜索的帧是第 4,015 帧，148.6 ms，提交区间开始 169 次，后台搜索进入一次。只取提交结束后直接到下一次提交开始的间隔，排除中间有搜索边界或仍在搜索的情况。

| 相邻提交间隔 | 数量 | 合计 ms | 锁缓存命中数，含释放 | 三处加锁次数 |
| --- | ---: | ---: | ---: | --- |
| 命中至少一处 | 2 | 13.7 | 63,045 | 13,505 / 13,083 / 3,640 |
| 均未命中 | 164 | 89.4 | 31,235 | 0 / 0 / 0 |

命中最多的间隔位于帧内 89.4–97.4 ms，首尾均为客体线程 1。它包含 41,942 次锁缓存命中，三处加锁分别为 9,042、8,774、2,428 次。其余 4,679 帧里仅 6 帧出现这三处加锁，合计 42 次。即使完全消除这两个间隔的全部工作，首个搜索帧仍需 134.9 ms。下一步优先采集其余 164 个间隔共同的调用点，保留线程切换、任务投递和原版返回逻辑。

本轮共 4,680 个帧间隔，平均 38.99 FPS，四窗分别为 37.57、42.78、41.13、34.47 FPS。音乐最低缓冲 2,695 ms，欠载为零。增加了每次加锁的判定以及逐帧和逐标记的记录，单次运行无法区分系统负载与探针开销。这些额外计数只用于定位，不加入试玩器。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_inventory --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --background 1 --output build/path-inventory.json
.venv/bin/python -B -m unittest tests.test_path_inventory
```

## 提交间隔中的共同调用点

[此次采样](../reports/tes4-1.0.228-cb6aa2fb/path-sites-1-distance-120s-1920x1080-76eefdad55d6-local.json)的首个搜索帧为第 4,043 帧，共 167.1 ms，发生了 171 次提交。扣除包含搜索过程或上述三处额外数据加锁的间隔后，余下 166 个间隔共 98.8 ms。[采样器](../tools/perf/path_sites.py)只统计客体主线程上成功批处理的导入返回点，排除释放操作与边界事件。每段保留前 48 项，26,890 次命中中有 81 次未列入分项。下表为命中次数下限。多个调用点可以出现在同一间隔，不能将间隔时长当成单个函数耗时。

| 导入返回地址 | 上层返回地址 | 间隔数 | 命中次数 | 原版 1.0.228 中的操作 |
| --- | --- | ---: | ---: | --- |
| `0x4529b2` | 未采集 | 166 | 7,201 | `GetCurrentThreadId` 返回后与保存的线程号比较，读取对象标志位 0 或 18 |
| `0x497b2a` | `0x66ca59` | 166 | 166 | 经 `0x497b20` 进入临界区，随后调用 `0x6e0f60` |
| `0x401a67` | `0x5db967` | 165 | 1,235 | `0x401ea0` 返回，成功时清空对象前两项 |
| `0x401d11` | `0x5dba14` | 165 | 1,235 | `0x401ec0` 返回，随后退出函数 |

下一步可先从 `0x66ca59` 处按调用边界分段计时，对照 `0x6e0f60` 前后的耗时。线程号在调度切换后可能不同，不能把比较结果跨线程复用。带采样的全程平均为 38.69 FPS，最长帧达 951.3 ms，音乐最低提前量 2,699 ms，欠载为零。这组数据只用来定位调用点。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_sites --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --background 1 --output build/path-sites.json
.venv/bin/python -B -m unittest tests.test_path_sites
```

## 取完结果到下一次提交

在 `0x66ca30` 取结果时，[新探针](../tools/perf/path_collect.py)记录同一把锁 `0xae5180` 的进入与释放。进入时上层返回点为 `0x66ca59`，返回真、假时释放的上层返回点分别为 `0x66cb06` 和 `0x66cb47`。返回值只代表本次取结果的分支，不能用来判断角色是否到达目的地。

[本次 1080p 短视距记录](../reports/tes4-1.0.228-cb6aa2fb/path-collect-1-distance-120s-1920x1080-76eefdad55d6-local.json)的第 4,784 帧耗时 151.801 ms，提交 171 次，取结果 171 次，真 92 次、假 79 次。表中相邻间隔要求两端来自同一客体线程且没有其他标记。搜索与其他区间重叠时优先计入搜索，避免重复相加。计时包含调度开销，单个短间隔受浏览器时钟精度限制。

| 区间 | 合计 ms | 锁缓存命中 | 查找入口命中 |
| --- | ---: | ---: | ---: |
| 提交 | 22.200 | 15,988 | 218 |
| 搜索 | 1.900 | 272 | 68 |
| 取结果 | 6.500 | 9,278 | 62 |
| 提交结束到取结果，169 段 | 0.300 | 169 | 0 |
| 取结果结束到下一次提交，169 段 | 96.700 | 64,237 | 3,744 |
| 其余，含帧首尾 | 24.201 | 6,283 | 238 |

**约 64% 的帧时间落在取完结果之后、下一次提交之前。** 接下来沿四处[提交与取结果的调用方](path-burst.md#可检验的游戏设置)追踪返回后的工作，分别看普通间隔和锁命中集中的少数间隔。只加速取结果函数即使节省全部 6.5 ms 也无法消除尖峰。

全程 120 秒共 5,586 个间隔，平均 46.53 FPS，最长帧就是首个搜索帧。音乐最低提前量 2,676 ms，欠载为零。这次开启后台寻路，未加简化光照，探针仅用于定位。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_collect --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/path-collect.json
.venv/bin/python -B -m unittest tests.test_path_collect
```

## 哪些调用方在重复提交

[调用方记录](../reports/tes4-1.0.228-cb6aa2fb/path-callers-1-distance-120s-1920x1080-76eefdad55d6-local.json)的首个搜索帧为第 4,735 帧，154.2 ms。165 次提交中 164 次返回 `0x631dee`，另一次返回 `0x631160`。原版在 `0x631dae` 检查后台寻路开关，从 `0x631de9` 调用提交函数，然后从 `0x631dff` 调用取结果函数，返回 `0x631e04`。90 个相邻间隔从这里取到结果后又回到同一提交点，71 个未取到结果后回到同一提交点，另有两次跨调用点。即使上层地址相同，也不能据此断定目标角色和任务相同。

按[探针](../tools/perf/path_callers.py)记录的 `0x5f614e` 线程查询返回次数，将取结果结束到下一次提交之间的间隔分组。排除与搜索重叠的区间后，163 段合计 102 ms。遇到三处物品数据锁之一便停止该段的活动采样，单独列出这两段。时长按起止标记计算，不随中途停采截断。

| 每段查询次数 | 间隔数 | 查询总次数 | 锁缓存命中 | 合计 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| 0 至 4 | 92 | 183 | 5,660 | 25.9 | 1.3 |
| 5 至 14 | 45 | 366 | 5,702 | 25.8 | 2.9 |
| 至少 15 | 24 | 672 | 10,333 | 35.5 | 4.7 |
| 物品数据锁 | 2 | 27 | 63,274 | 14.8 | 8.1 |

- 1,248 次查询后，接下来两个采到的标记都是临时链表分配、释放。两标记之间合计只有 1.6 ms。本次记录使用首版探针，链表上层地址偏移有误，离线复核忽略这列，后续探针已修正。计数仅依赖已核对的 `0x5db967` 和 `0x5dba14`。
- `0x63474d` 对应的队列检查共 1,181 次，1,177 次随后出现同一分支 `0x63475d` 的移除标记。检查、移除两组锁内标记的时间合计约 2 ms。标记间仍包含未采样的逻辑。
- 下一步优先分析 `0x631dae` 所在函数的上层循环与 `0x5f614e` 到下一轮检查之间的重复工作，核对本帧访问了多少不同对象。不得仅凭调用点重复就复用结果或跳过任务。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_callers --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/path-callers.json
.venv/bin/python -B -m unittest tests.test_path_callers
```

## 同一帧内的对象是否重复

[复测报告](../reports/tes4-1.0.228-cb6aa2fb/path-identities-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json)使用简化光照和音乐页恢复，与[前一轮](reduced-graphics.md#简化光照与音乐恢复联测)采用相同选项，新增调用方和帧内编号采样。两次进场后的水平位置最大相差 1.337 个单位。本次 120 秒共 6,836 帧，平均 56.95 FPS，最慢十秒 54.2 FPS，P99 28.1 ms，最慢 1% 为 24.24 FPS。最长帧为第 5,848 帧，141.301 ms。音乐最低提前量 2,675 ms，欠载为零。新增的观测会消耗时间，不能将两轮差值归因于某个开关。

`0x5f6143` 从全局地址 `0xad7800` 加载 ECX，随后进 `0x4529a0` 查询线程号。查询时读取栈上保存的调用方 ESI，即栈顶加 8 字节处。提交时读取栈顶加 44 字节的首个参数，取结果、检查和移除时均取栈顶加 32 字节处。探针只比较这些值的相等关系，检查点只输出帧内编号。地址可能被复用，不能推断稳定角色 ID，也不能跨帧使用。

| 最长帧内采到的事件 | 次数 | 不同编号 | 同时出现在提交集合中的编号 |
| --- | ---: | ---: | ---: |
| 提交 | 168 | 168 | 168 |
| 取结果 | 168 | 168 | 168 |
| 调用方 ESI | 1,277 | 1,277 | 168 |
| 队列检查 | 1,208 | 1,208 | 99 |
| 队列移除 | 1,202 | 1,202 | 93 |

全部提交与取结果的编号顺序相同。每次队列检查、移除的参数都等于之后第一个采到的调用方 ESI。表中统计整帧捕获到的活动，包含与搜索重叠的部分。排除重叠后，166 个相邻间隔合计 91 ms，包含 1,267 组线程查询与临时链表标记。探针没有覆盖所有客体指令，物品锁命中也会截断当前间隔的记录。

单次提交集合中没有发现可按地址去重的对象。下一步从 `0x634748` 检查点之前回溯上层遍历，确认这一帧集中处理的触发条件。优化时应保留原版更新次数、对象顺序以及调度和输入语义。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_callers --combined --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/path-identities.json
.venv/bin/python -B -m unittest tests.test_path_callers
```
