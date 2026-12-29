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

## 绘制状态校验缓存

[试验补丁](../tools/perf/draw_validation.patch)只应用到临时副本。按设备和深度附件是否存在复用可编程渲染状态的校验结果。render state 更新时失效。显式取出可变状态视图后，对应设备永久回到逐项校验。每次绘制分别生成独立描述符，继续检查缓冲、纹理、附件、上传错误和视口。开关、缓存查询及失效写入均未进入普通试玩。

[双序记录](../reports/tes4-1.0.228-cb6aa2fb/draw-validation-pair-1920x1080-ec00c32b8cf3-local.json)使用同一个基线主模块。校验尝试数等于命中加未命中数。另在目标返回成功后统计提交数，要求 B 每帧与绘制计数严格一致，A 每帧三个试验计数均为零。第一次实测要求尝试数与成功数相等，校验失败，未计入以下结果。复测第 1,828 帧有 673 次命中、169 次未命中及 841 次成功提交。测试已覆盖上传重试等情形，浏览器只记录次数，不能判断这次额外尝试的具体原因。

| 顺序 | 各侧帧数 | B 命中 / 尝试 | B 较快组 | 组差 | 扣等待让出后 | 均值 A / B | P95 A / B | P99 A / B |
| --- | ---: | ---: | ---: | ---: | ---: | --- | --- | --- |
| ABBABAAB | 492 | 326,618 / 410,565 | 56 / 123 | −0.1750 | −0.150 | 29.391 / 29.417 | 32.4 / 32.5 | 44.5 / 42.0 |
| BAABABBA | 520 | 347,020 / 435,984 | 63 / 130 | −0.0125 | 0 | 27.817 / 27.852 | 30.9 / 31.3 | 39.6 / 42.2 |

两窗各侧成功提交 410,549 / 410,565 和 436,001 / 435,983 次。共 673,638 次命中，命中率 79.57%。两窗平均和 P95 都变慢。即使 A 也执行了试验代码中的共享查表，B 仍未观察到稳定收益。整段 2,093 个间隔中 11 个超过 50 ms，最长 84.7 ms，音乐欠载 0 次，最低提前量 2,681 ms。

```sh
node --test tests/host/d3d_draw_cache.test.mjs
.venv/bin/python -B -m unittest tests.test_locked_pair tests.test_reference_tail
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/draw-trial.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --mode draw
.venv/bin/python -B -m tools.perf.reference_tail build/draw-trial.json
```

## 链接顺序对升级流量的影响

为比较同一组新函数的放置方式，保留原 u16 索引和双序开关。初版把新函数放在驱动翻译单元，后面的 Wasm 函数索引会随之改变。加 `--late-zones` 把 59 个副本放到游戏分片及 libc 之后的末尾目标文件。由原翻译单元提供已有的外部调用目标和唯一的客体内存数组。复制必要的内联函数、指令助手和查表模板。构建完成后重新核对比较、预算、停点、陷阱及内存。两个版本通过相同的 88 个边界及 100,360 项执行对照。延后版摘要 `8761c330a813`，新增区函数体共 296,143 B。

[本地分块加载报告](../reports/tes4-1.0.228-cb6aa2fb/zone-priority-engine-reuse-local.json)使用相同扫描引擎 `ec00c32b8cf3` 作为已缓存版本。两个候选和已缓存版均沿用栈合并版 `d8300c31d256` 的分块边界。使用本地存储测试夹具、平衡档调度、Zstd 校验、编译和实例化。所有流量均包含目录元数据，单位为字节，仅计算主 Wasm 包。未连接 R2。

| 新函数位置 | 原始 Wasm | 冷启动 | 升级可复用块 | 升级下载 | 升级请求 | 完全命中后下载 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 驱动 | 128,566,080 | 17,659,454 | 6 / 124 | 14,962,252 | 171 | 19,762 |
| 末尾目标文件 | 128,571,167 | 17,677,426 | 116 / 126 | 1,444,381 | 18 | 20,056 |

延后版冷启动增加 17,972 B，升级少下载 13,517,871 B（90.35%）。两版升级的最大单段均为 131,072 B。延后版升级 100 ms 内最大发起量 325,714 B，1 秒内最大 1,443,869 B。未沿用旧边界的固定切分均复用 0 块。这项收益依赖已有缓存、相同分块策略及对应版本。未来增加辅助代码时优先验证末尾链接，同时比较冷启动字节数、升级字节数与每帧用时。

```sh
.venv/bin/python -B -m tools.perf.zone_priority --output build/fps-priority-late/candidate --late-zones
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --route build/fps-refscan-late/candidate build/fps-priority-late/candidate
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-priority-late/candidate --stream --anchor build/fps-stack-single/candidate
```

### 延后版的独立双序复测

[延后版原始记录](../reports/tes4-1.0.228-cb6aa2fb/zone-priority-pair-1920x1080-8761c330a813-local.json)沿用相同开关、场景及舍弃规则。该次只在延后版内部比较 A 与 B。两种链接方式运行在不同浏览器进程，不能将进程间差值归因于链接顺序。

| 顺序 | 各侧帧数 | B 的 run 次数 | B 较快组 | 组差 | 扣等待让出后 | 均值 A / B | P95 A / B | P99 A / B |
| --- | ---: | ---: | ---: | ---: | ---: | --- | --- | --- |
| ABBABAAB | 500 | 27,296,578 | 48 / 125 | −0.225 | −0.225 | 28.698 / 29.052 | 31.9 / 32.6 | 37.7 / 37.1 |
| BAABABBA | 508 | 27,775,638 | 55 / 127 | −0.075 | −0.150 | 28.514 / 28.402 | 31.4 / 30.8 | 41.2 / 36.5 |

绘制次数分别为 416,996 / 416,976 和 425,678 / 425,684。全程 2,088 个间隔，9 个超过 50 ms，最长 85.2 ms，音乐最低提前量 2,698 ms，欠载 0。四个窗口的原始 P99 都降低，但四个组差中位数均为负值。后续可复用末尾链接的方法，试玩器保持原来的区内 switch。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-priority-late/candidate --output build/priority-late-trial.json --sha256 8761c330a813d0e933a729e07e0a736c53f42f6034b7c912280c7ef534240a49 --mode priority
.venv/bin/python -B -m tools.perf.reference_tail build/priority-late-trial.json
```
