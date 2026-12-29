# 高频入口与绘制状态的双序对照

两项试验使用[同一计时脚本](../tools/perf/locked_pair.py)。原版 1.0.228、Chrome、1920×1080 原画质，读取专用室外自动档并转动镜头。锁缓存、内联数学、引用扫描、状态批处理、合并提交以及音乐异步首包在两侧都开启，保持原有音乐调度优先级。每次只测试一个变化。A 为关闭，B 为开启。在 Present 返回后切换，30 秒检查点取走上窗数据后再切换次序。去掉每窗前 32 帧和末尾不足八帧的部分。每组分别取四帧均值，A 减 B 为正表示 B 更快。表中时间单位为毫秒。混合运行帧率不能作为单独启用时的试玩速度。

## 热区内的优先入口

[生成器](../tools/perf/zone_priority.py)按[动态边](dynamic-edges.md)训练窗的落点计数排名，同数优先取较低地址。选择至少八个入口、至少一百个有效动态目标样本、最多两个最高频目标合计至少覆盖 80% 的区，排除两个跳板区和已知异常区。59 个区共 108 个 PC。留出窗这批 PC 命中 108,407 / 111,952 个入选区动态样本，占全部已知热目标样本的 36.81%（108,407 / 294,476）。不含静态转移，无法据此预估节省的时间。

- 保持外层 u16 索引。选中区在原 switch 前比较完整 PC，命中时进入原标签。失配分支的空汇编用来阻止编译器合并比较。LLVM 反汇编核对全部 108 个常量、比较顺序及条件分支。59 个新增函数占 291,771 B，含函数体长度前缀。
- 以 `ec00c32b8cf3` 为基准，配对版 `e1b9d7cee43f` 的客体起点、寄存器和容量相同。88 个路由边界与 100,360 项有界执行对照通过，622 次陷阱一致，最终 1 GiB 客体内存逐页一致。保留 49 个无界重复指令入口的测试排除项。
- [双序记录](../reports/tes4-1.0.228-cb6aa2fb/zone-priority-pair-1920x1080-e1b9d7cee43f-local.json)的 B 计数是进入试验版 run 的次数，包括未走到目标区的调用。表中组差和扣除显式等待与主动让出后的组差均取组间中位数。

| 顺序 | 各侧帧数 | B 的 run 次数 | B 较快组 | 组差 | 扣等待让出后 | 均值 A / B | P95 A / B | P99 A / B |
| --- | ---: | ---: | ---: | ---: | ---: | --- | --- | --- |
| ABBABAAB | 496 | 27,083,891 | 55 / 124 | −0.0875 | −0.100 | 29.055 / 29.106 | 31.6 / 32.6 | 41.9 / 39.9 |
| BAABABBA | 500 | 27,328,351 | 51 / 125 | −0.1750 | −0.175 | 28.831 / 28.799 | 31.8 / 31.4 | 39.4 / 37.3 |

两窗每侧绘制量分别为 413,658 / 413,612 与 418,977 / 418,964。原始 P99 都有改善，扣等待让出后的 P99 却为 36.6 / 35.3 和 34.7 / 35.6。两窗典型组都更慢，保持原分派。全程 2,067 个间隔，10 个超过 50 ms，最长 82.9 ms。音乐欠载 0，最低提前量 2,644 ms。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.zone_priority --output build/fps-priority/candidate
.venv/bin/python -B -m tools.perf.zone_priority --check build/fps-priority/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --route build/fps-refscan-late/candidate build/fps-priority/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-priority/candidate --output build/priority-trial.json --sha256 e1b9d7cee43f30accc5cc7eadc13238146555c43f0d37a8b4d2bfb493fb3f779 --mode priority
.venv/bin/python -B -m tools.perf.reference_tail build/priority-trial.json
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-priority/candidate --stream --anchor build/fps-stack-single/candidate
```
