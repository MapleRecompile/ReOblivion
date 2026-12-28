# 按入口热度拆分 Wasm 分派

[1080p CPU 采样](walk-cpu.md#栈合并版-1080p-采样)中分派约占 13% 的栈顶样本。原索引把 1,439 个 512 字节区映射到一个大 switch。[试验生成器](../tools/perf/zone_split.py)保留 u16 直接索引和原区函数，把前 128 区放进第一层 switch，其余 1,311 区交给不内联的第二层。索引越界、空槽及区内精确地址检查沿用原行为。两层都使用直接调用。

## 排序依据

使用[栈合并版普通帧记录](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)。在 9,042 个入口里选取 3,936 个没有已知同区直连前驱的入口。静态 CALL 的返回地址不算直接前驱。按区累计首窗 5–20 秒计数，降序排列，同数按地址升序。后窗 35–50 秒只用来验证覆盖范围。

| 窗口 | 入口样本 | 前 128 区 | 比例 |
|---|---:|---:|---:|
| 训练 | 432,735 | 346,268 | 80.02% |
| 留出 | 428,368 | 342,803 | 80.03% |

这是对分派入口热度的估计。一个有本区直连前驱的地址也可能经间接分支到达，因此不等于实际经过分派器的样本比例，更不等于整帧节省量。

## 构建和差分

配对模块 `13cb5483ea80` 为 128,255,091 字节。A 为 `run_prefix`，第一次有预算时填充零初始化的索引表。B 为原有 `run`。相对栈合并版 `d8300c31d256`，两个模块的客体起点均为 7,252,800，寄存器起点均为 1,080,994,712，配对版线性内存多一页。没有切换单入口构建。

[全热区差分](../tools/perf/arena_entries.mjs)在独立实例中核对 8,993 个入口，共 71,944 项。其中 71,646 项预算耗尽、270 项匹配陷阱、28 项其他相同退出。排除 49 个未约束重复次数的入口。[生成器单测](../tests/test_zone_split.py)另测分层、保留原入口、校验和拒绝错误区号。

```sh
.venv/bin/python -m tools.perf.zone_split --paired --output build/fps-split/pair
.venv/bin/python -m unittest tests.test_zone_split
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-split/pair
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-split/pair --resolution 1920x1080 --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
```

## 室外实绘

[Chrome 159 配对报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-13cb5483ea80-wakes-pages-paired-poll-local.json)使用本地 1.0.228 镜像，原生 1080p，默认画质和同一份[常量暂存优化](gpu-hot-path.md#批量常量只保存一份)。加载期有短测和回归测试，计时前均已结束。出门、存档、重启读档和行走检查通过。两次启动音乐缓冲欠载为零，使用静音输出。转镜共 60.052 秒，1,578 个间隔，混合 26.28 FPS。所有间隔均超过 16.67 ms，21 帧超过 50 ms，2 帧超过 100 ms。

每个 30 秒窗口按 ABBABAAB 交替，在同一实例的 Present 之间切换。排除每窗前 32 帧和末尾未满组。下表均为毫秒。组差取每组四个 A 的均值减四个 B 的均值。

| 窗口 | 组数 | A 均值 | B 均值 | 组差中位数 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|
| 首窗 | 93 | 38.413 | 38.544 | 0.000 | 44.6 / 42.3 | 77.6 / 64.6 |
| 次窗 | 95 | 37.601 | 37.434 | −0.025 | 42.1 / 40.4 | 49.4 / 47.4 |
| 全部 | 188 | 38.002 | 37.983 | −0.025 | 43.2 / 41.3 | 52.2 / 56.1 |

两端各 752 帧，间隔中位数均为 37.1 ms，均有 1 帧超过 100 ms。驱动调用 A 50,881,462 次，B 50,876,348 次。可编程绘制 A 627,152 次，B 627,132 次。两窗均值差异方向相反，A 的两个窗口 P95 都较长。合并 P99 按所有保留间隔重新排序，与单窗分位数方向不同。未观察到稳定改善，保留原版分派。临时配对模块已清理。
