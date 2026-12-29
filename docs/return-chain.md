# 三个相邻的函数返回

[动态边采样](dynamic-edges.md)中的三个返回点位于不同的 512 字节区域。尝试在第一个块 `0x6d6fa1` 一次确认整个返回序列，避免为后两个块重新找区域。这个试验不改变游戏画质和同步策略。

## 条件

[生成器](../tools/perf/return_chain.py)从固定的扫描版复制包含虚调用的活动区域，保留原虚调用和返回到本区的继续执行路径。选择器关闭、存在观察器、异常或内存基址变化时仍调用原区域。从虚调用回来后再检查一次观察状态。

[合并逻辑](../tools/perf/return_chain.inc)在第一块预算已经扣除的前提下，要求剩余预算至少为两块、36 字节栈范围可读，并确认 ESP 加 4、24、32 处的返回地址依次是 `0x6d70cd`、`0x6d724d`、`0x6c46c3`。任何前提失败都执行原来的返回指令。成功时保留第三次弹出的 ESI 和修改后的 AL，恢复第二块加法产生的六个算术标志。ESP 增加 36，上一块为 `0x6d724d`，扣掉余下两块，下一地址仍交给原分派。

## 复核

[真实 Wasm 对照](../reports/tes4-1.0.228-cb6aa2fb/return-chain-checks-local.json)使用 `ec00c32b8cf3` 和 `2309a4636cc5`，只有驱动和最后一个附加对象改变。通用热入口 100,360 项与其他入口 18,681 项均通过，最终客体内存逐页相同。保留 49 个无界重复指令入口的排除项。

[专项脚本](../tools/perf/return_chain.mjs)包含 1,802 个样例、2,901 次检查和 50 次相同异常。实际合并 1,069 次，尝试后回退 658 次。覆盖三处目标不符、虚调用返回、拆分预算、未对齐栈、寄存器和栈别名、写监视、脏区、客体地址边界和线性内存末尾。

三个 Node 进程各测 16 对，每批 65,536 次。表中为独立进程中位数的中位数，单位为线程 CPU 纳秒，包含设置入口和调用 Wasm 的成本。测量时有另一个 Chrome 进程在准备场景。

| 栈与返回地址 | 原扫描版 | 计数版 | 配对节省 | 候选更快对数 |
| --- | ---: | ---: | ---: | ---: |
| 对齐且匹配 | 23.85 | 17.13 | 6.45 | 44 / 48 |
| 偏移 1 字节且匹配 | 24.39 | 17.76 | 6.88 | 45 / 48 |
| 第三个地址不同 | 24.44 | 27.26 | −2.65 | 0 / 48 |

## 1080p 整帧结果

[真实转镜记录](../reports/tes4-1.0.228-cb6aa2fb/return-chain-pair-1920x1080-2309a4636cc5-local.json)在一份主模块和同一游戏状态内轮换原区域 A 与计数版 B。1.0.228 原画质，批量扫描、锁缓存、合并提交、异步音乐一直开启。前 30 秒按 ABBABAAB 排列，后 30 秒反转。每个窗口去掉开头 32 帧及尾部不满 8 帧的组。每组计算四帧 A 的平均耗时减四帧 B 的平均耗时，表中节省取各组差值的中位数。正数表示 B 更快。

| 顺序 | 每侧帧数 | B 合并次数 | B 未合并 | B 更快组 | 节省 ms | 扣除等待和让出后节省 ms | P99 A / B ms | 最慢 1% A / B FPS |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 476 | 598,943 | 0 | 57 / 119 | −0.050 | −0.100 | 49.0 / 45.8 | 13.59 / 20.86 |
| BAABABBA | 524 | 659,266 | 0 | 64 / 131 | −0.025 | −0.050 | 38.1 / 42.4 | 21.64 / 20.22 |

两窗平均每个 B 帧成功合并 1,258.28 和 1,258.14 次，所有进入探针的尝试都匹配。这个比例只覆盖选中的三个块。按对齐微测粗估每帧约省 0.008 ms，小于本次观察到的耗时差。真实运行还包含分派选择、计数和二进制布局的影响。两序组差中位数均未改善，尾部指标方向相反。**保留原试玩分派。** 后续优先处理更大范围的公共开销。

音乐欠载 0，最低提前量 2,679 ms，未试听。计时内游戏侧收到 7,471,104 B 音效页与 1,441,792 B 音乐页。该实验使用相同状态下的交替帧，无需跨进程比较位置，时长和画质也不应与[跨进程测试](approach.md)混合统计。

## 复测

在已准备[原始扫描版输入与室外存档](cold-spike.md#本机复现)的仓库中运行。使用新的构建与报告路径。开关沿用内部 `list_select` 和 `list_count` 接口，计数按 `returns` 规则校验，每次合并必须恰好覆盖三个块。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.return_chain --output build/fps-return-chain/candidate --control
node tools/perf/return_chain.mjs build/fps-refscan-late/candidate build/fps-return-chain/candidate --bench
set -o pipefail
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-return-chain/candidate && node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-return-chain/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-return-chain/candidate --output build/return-chain-pair.json --sha256 2309a4636cc5e100a32cc05595357b507dc574f2fc9ae2fd67964df1583a705e --mode returns
.venv/bin/python -B -m unittest tests.test_return_chain tests.test_return_chain_records tests.test_locked_pair
```
