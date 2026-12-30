# 在来源区内复制跨区后继

[私有生成器](../tools/perf/direct_region.py)以七项组合版为基线。沿用 512 字节区边界和原路由。区别于[合并整区](trace-groups.md)、[跨区函数调用](zone-hop.md)、[动态尾调用](dynamic-tail.md)和[调用固定入口](source-fixed.md)，此次在来源函数内直接跳到复制的目标标签，省去再次查区和进入另一个 Wasm 函数的成本。代价是更多代码和入口处的选择分支。

## 选择与语义

从[静态来源样本](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)和[动态边样本](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json)前窗选跨区热边。至少 32 次，动态目标还需占该来源的 80%。静态 CALL 只取被调地址。排除已有虚调用来源和配对返回、专门路由、跳表、已知陷阱敏感区以及包含嵌套区调用的来源。每区按训练次数高者优先复制，连同原有区内分支可达的全部标签，每区最多 16 个额外标签。空间不足则跳过整条边。复制标签不新增外部 case。

原块先执行并更新 prev。预算耗尽、出现故障或实际 EIP 不匹配时仍按原路径退出。命中时扣除下一个块的预算，先用 volatile 写入其地址以保留陷阱现场，再跳到标签。CALL 和 RET 仍执行原本的客体栈操作。没有引入宿主递归。

共改写 308 区，复制 2,710 个标签，含副本内部共 973 条连接。按 576 个独立原始来源统计后窗，静态跨区热边匹配 52,249 / 87,847，动态边匹配 51,608 / 310,360，其中间接调用 15,673、返回 34,286、间接跳转 1,649。两轮旧采样分别统计。当前七项版可能先走已有快路径或耗尽预算，实际命中未计数。

## 验证与复现

使用已有私有生成源、样本、stack-single 参考和对象缓存，在仓库根运行。构建输出需使用新目录。

```sh
.venv/bin/python -B -m unittest tests.test_direct_region
base=build/direct-region-base
trial=build/direct-region-trial
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output "$base"
.venv/bin/python -B -m tools.perf.direct_region --output "$trial"
.venv/bin/python -B -m tools.perf.direct_region_check "$base" "$trial" "$trial/direct-region.json"
node tools/perf/direct_region_bench.mjs "$trial"
```

本地在同一份七项生成源上先构建基线，再执行 patch 并重建。385 个对象中只有 driver.cpp 发生变化。基线 128,363,278 字节，SHA-256 为 `f4c42011dceca18860385acbdc348c39edd2aedcdde7cef06e68321c2259f314`。候选 130,776,232 字节，增加 2,412,954 字节，SHA-256 为 `2dcf10909a392722dd8c5914e7a7f15124c6add0dea717547dd5917d28b7f955`。

同一实例默认关闭，用 route_select(0/1) 在 run 前切换。route_count() 累计所有开启时发起的 run，含零预算和观察模式。按无符号 32 位差值检查调用数。存在观察区、脏区或逐帧观察时仍走原版。该计数不表示命中次数。

完整模块核对 88 次开启时的路由调用，另有默认关闭和切换检查。常规入口沿用有界 REP 筛选，100,360 次对照无差异。

| 块预算 | 入口 | 检查 | 陷阱 |
|---:|---:|---:|---:|
| 1 | 8,993 | 71,944 | 270 |
| 2 | 3,035 | 24,280 | 234 |
| 4 | 488 | 3,904 | 110 |
| 8 | 29 | 232 | 8 |

另从 576 个来源构造出 556 组安全输入。开关两侧各 3,230 次，预算 1 或 2，含动态目标失配。2,194 次到达预期目标，1,006 次确认失配回退，含 16 次陷阱。开启时首个种子在 547 个不同来源上无陷阱完成两块。逐次比较退出状态、PC、最后块、停止原因、CPU、低页变化和 12 KiB 工作区，最终核对整个 1 GiB 客体内存，无差异。结果不能覆盖所有间接目标和长链。

Node 线程 CPU 短测选取八条固定输入路径，每次 2 到 5 块，每侧 32,768 次，交替顺序 20 对，去掉前五对。混合路径两侧中位数分别为 85.144 和 73.395 ns，15 对中快 14 对，配对节省中位数 11.597 ns。单路径配对节省中位数在 2.747 至 7.782 ns。包含 JS 驱动循环，未测真实帧收益或全局代码增长导致的缓存成本。

## 分块传输

已保留[完整模块差分](../reports/tes4-1.0.228-cb6aa2fb/direct-region-full-2dcf10909a39-local.json)和[本地分块加载](../reports/tes4-1.0.228-cb6aa2fb/direct-region-stream-2dcf10909a39-local.json)。在同一七项完整引擎上调用 `node tools/perf/engine_reuse.mjs "$base" "$trial" --stream`。使用当前构建顺序，带探针的候选首次请求 17,886,277 B，比原来增加 247,842 B。与原版相比，125 个分块没有可以直接复用的块。升级到这份候选须重新请求整个引擎，之后完整复用只需 18,919 B 元数据。若进入试玩，需单独验证移除选择分支、避免改变原函数编号后的精简构建。

## 真实游戏线程计时

[Chrome 同次启动切换](../reports/tes4-1.0.228-cb6aa2fb/direct-region-pair-1920x1080-2dcf10909a39-local.json)使用 1080p 和短视距。两段各 30 秒，每段去掉前 32 帧与结尾不足 8 帧的部分。A 关闭，B 开启。每八帧分别计算各四帧的均值，下表的组差为 A 减 B 的中位数，负数表示开启后较慢。

| 顺序 | 组数 | B 的 CPU 更快组数 | CPU 组差 ms | 帧耗组差 ms | 扣除暂停的组差 ms | 平均帧耗 A → B ms | P99 A → B ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 196 | 96 | −0.009 | 0.000 | −0.025 | 18.732 → 18.562 | 33.6 → 31.7 |
| BAABABBA | 200 | 95 | −0.062 | −0.075 | −0.088 | 18.346 → 18.307 | 28.9 → 26.8 |

开启时两段分别累计 20,531,188 和 21,003,783 次 run，未统计其中有多少次跨区直连。音乐最低缓冲 2,641 ms，调度欠载 0 次。两段平均帧耗和 P99 均下降，但常规帧没有稳定改善。结合升级流量代价，维持原试玩路径。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.paired_clock --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --mode direct-region --build "$trial" --output build/direct-region-pair.json
.venv/bin/python -B -m unittest tests.test_paired_clock tests.test_direct_region
```
