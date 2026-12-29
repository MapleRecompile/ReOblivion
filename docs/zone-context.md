# 热区直接访问活动 CPU 窗口

## 目标和约束

[组合配置采样](lock-cache.md#组合开关下的游戏线程采样)里，热区与分派合计约占游戏线程非空闲样本的六成。试验减少入口传参及预算的间接访存。该占比包含了翻译后的游戏逻辑，不能当作可节省的时间。

1. [生成器](../tools/perf/zone_context.py)沿用延后链接的 1.0.228 扫描引擎。保留同一份 512 字节区索引和原函数。按分派表复制当前生效的区函数，包括栈写入、x87、虚调用和引用扫描已有的处理。内部跨区调用仍走原有实现。
2. 新入口接收地址与剩余步数，直接引用当前 Wasm 实例的 `cpu` 和 `previous`。线程切换仍由原驱动保存和恢复。命中时返回剩余步数，未命中返回 `0xffffffff` 并交给原冷分派。循环只在预算非零时进入，而且已先扣一步，合法余量最多为 `0xfffffffe`。预算为零、已有故障及导入停点的处理顺序均不变。
3. 保留特殊地址表所在的 `0x7ff000`、`0x974c00` 和之前有异常现场差异的 `0x723e00`。初版 `0bfa476383ba` 的越界陷阱在 `0x7c6536`、`0x87c8c9` 出现 ECX 差异，在 `0x57f260` 出现 EAX 差异。即使源代码保留原操作顺序，改变内联方式后，异常发生时可见的寄存器也可能不同。修订版让这三个入口所在的整个区使用原函数。最终 1,439 个区中 1,433 个可走试验入口。

## 正确性

[差分记录](../reports/tes4-1.0.228-cb6aa2fb/zone-context-checks-local.json)对照 `ec00c32b8cf3` 和 `b8c804770f2b`。只更换驱动与附加对象，配对版 132,781,349 B，比对照多 4,565,277 B，用于本地实验。两个独立实例的客体、寄存器、上次地址和停止原因内存位置相同。

- 热区 1、2、4、8 步共 100,360 项，另有分派边界检查 88 项。排除 49 个未证明重复次数有界的入口。跨区及冷热交界 18,681 项，包括 140 个相同陷阱和两次故障恢复。两轮最终客体内存逐页相同。样本不能证明所有访问异常均等价。
- [极值测试](../tools/perf/zone_context.mjs)以 RET 为起点，测试七种预算、四种对齐和五种目标，在同一实例切换开关执行 280 次，核对 CPU、最后地址、停止原因和执行计数。最大无符号预算也能正确区分返回、导入、动态桩、未映射及非法地址。

## 同实例帧耗

[本机报告](../reports/tes4-1.0.228-cb6aa2fb/zone-context-pair-1920x1080-b8c804770f2b-local.json)使用原画质 1920×1080 室外转镜，开启合并提交、锁缓存、异步音乐与内联数学。两侧共用缓存和渲染改动。A 为原热区入口，B 为新入口。每个窗口去掉开头 32 帧和末尾不完整组，以每八帧中 A、B 两侧平均耗时的差值取组间中位数，正值表示 B 更快。探针统计启用 B 的 run 调用，包括未到达热区的调用。

| 顺序 | 每侧帧数 | A / B 均值 ms | 组差中位数 ms | B 更快组 | A / B P99 ms | A / B 最慢 1% FPS |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 460 | 30.61 / 31.62 | −0.950 | 20 / 115 | 46.3 / 44.9 | 17.68 / 15.55 |
| BAABABBA | 472 | 30.17 / 30.88 | −0.900 | 20 / 118 | 47.3 / 42.5 | 17.99 / 19.16 |

B 两窗分别进入 25,089,957 和 25,808,716 次。扣除显式等待和让出后，两序组差中位数仍为 −0.950 和 −0.900 ms。P99 略低，均值都更慢。**保留原分派。** 这个试验同时改变了 CPU 寻址方式、预算传递和代码布局，无法分离每项成本。

包含预热和边界的混合时间线共 60.058 秒，1,939 个间隔全部超过 16.67 ms，14 个超过 50 ms，最长 112.1 ms。音乐欠载为 0，最低提前量 2,715 ms，未试听。两侧交替执行，不能当作单独试玩版的持续帧率。

## 本地复测

使用[扫描版输入和室外存档](cold-spike.md#本机复现)，构建和输出目录须可用。下列命令从仓库根目录执行。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.zone_context --output build/fps-context/candidate
set -o pipefail
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --route build/fps-refscan-late/candidate build/fps-context/candidate && node tools/perf/optimized_entries.mjs --route build/fps-refscan-late/candidate build/fps-context/candidate
node tools/perf/zone_context.mjs build/fps-context/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-context/candidate --output build/zone-context-pair.json --sha256 b8c804770f2bebc1aea887694095784653b8ee3a78326249236d5c67184302ff --mode context
.venv/bin/python -B -m unittest tests.test_zone_context tests.test_zone_context_records tests.test_locked_pair
```
