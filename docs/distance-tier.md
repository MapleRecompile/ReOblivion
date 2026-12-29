# 短视距室外普通帧的分派开销

## 用相同路线定位

[游戏线程采样](../reports/tes4-1.0.228-cb6aa2fb/approach-cpu-733-distance-da2c52a25e88-local.json)使用 1.0.228、带函数名的冷入口版、短视距、1920×1080、合并提交、异步音乐和锁缓存。沿用[进场控制](approach.md)，实际按键 1,202.3 ms，进场定时结束后留出 16 帧再开始转镜。[采集器](../tools/perf/approach_cpu.py)在两个 30 秒窗口中各采第 10–25 秒，间隔设置为 733 µs。下列比例只算非空闲样本，按栈顶归类，每个样本只计一次。开启采样会影响运行速度。

| 窗口 | 帧间隔数 | 非空闲样本 | 热区 | run、dispatch | 冷区单元 | 冷区译块 | JS |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 前窗 | 708 | 15,825 | 46.60% | 12.34% | 6.04% | 10.14% | 13.36% |
| 后窗 | 731 | 15,932 | 46.60% | 12.08% | 5.74% | 10.29% | 13.80% |

两个窗口的前三个热区均为 `0x41cc00`、`0x717000`、`0x499000`。run 有 1,608 / 1,562 个样本，dispatch 有 345 / 362 个，cold_spike 有 109 / 119 个。cold_spike 归在其他主模块函数中。仅处理冷区时仍要经过 run 的主索引。不能把所有分派样本都算成预期收益。

## 复用冷区入口

[试验生成器](../tools/perf/distance_tier.py)以[此前的普通帧直方图](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)为输入。那是另一版构建、另一套画质的退役块采样。前窗至少两次、同时避开已有 9,042 个热入口、559 个峰值入口和特殊区，得到 5,553 个候选，覆盖留出窗 33,596 个非主区样本中的 24,413 个。新路线的命中情况单独实测。

- A 走原冷入口函数。B 在同一次 512 字节区号查找中选择普通入口和原峰值入口。共 1,383 个新增候选区与 77 个原区，两组有重叠。两边沿用原热区优先级和未匹配时的冷页处理。索引在首次选 B 时写入静态零初始化内存。
- 保留原分片的 fn 函数。只有目标 EIP 匹配、尚有预算且无故障时才走区内连接。跳转前扣一次预算并发布目标 PC，共生成 2,723 个连接点。监视或脏区记录开启时回退。按目标文件核对，385 个对象中只有 prefix.cpp 改变，配对构建多 450,959 B。
- [真实 Wasm 差分](../reports/tes4-1.0.228-cb6aa2fb/tier-distance-entries-9487ba5a374c-local.json)共 76,201 项，覆盖全部 5,553 个入口，含 5,256 项多步、134 项候选陷阱和 42 项回退陷阱。对 44 个 REP 入口核对源码摘要，38 个入口使用常量次数，另外六个限制计数输入。两轮结束时比较整个 1 GiB 客体区。回退区另有 84 个未经证明次数有界的入口未执行。
- [对照程序](../tools/perf/distance_tier_soak.py)在同一个进程内启用原画面提交、批处理和异步音频，在 Present 所属轮询完成后切换。每窗跳过前 32 帧和末尾不足八帧的部分，但逐帧核对全部计数。每组四帧 A 与四帧 B，组差为 A 平均帧耗减 B 平均帧耗的中位数，正值表示 B 更快。命中与未命中只统计 B 侧的新增候选。未命中后仍可进入原峰值入口。计数开销没有从 B 扣除。

## 同实例转镜结果

[原始数据](../reports/tes4-1.0.228-cb6aa2fb/tier-distance-1920x1080-9487ba5a374c-local.json)保留全部 3,076 个帧间隔。两种配置交替时共 60.036 秒，51.24 FPS，最长 90.7 ms。该值只描述混合运行。测试结束早于前次约第 102 秒的峰值，不能据此判断峰值是否消失。转镜阶段收到资源页 9,764,864 B，音乐欠载 0 次，最小提前量 2,700 ms。无头 Chrome 静音运行，未试听。

| 顺序 | 每侧帧数 | 每帧 B 处理块数 | 命中率 | 每次命中处理块数 | B 较快组数 | 组差 ms | 扣等待和让出后组差 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 744 | 23,993 | 67.52% | 1.434 | 89 / 186 | −0.0125 | +0.0125 |
| BAABABBA | 756 | 23,949 | 66.84% | 1.431 | 97 / 189 | +0.0750 | +0.0500 |

| 顺序 | 平均 A / B ms | P95 A / B ms | P99 A / B ms | 1% Low A / B FPS |
| --- | ---: | ---: | ---: | ---: |
| ABBABAAB | 19.648 / 19.592 | 22.6 / 22.2 | 33.1 / 29.9 | 21.63 / 20.38 |
| BAABABBA | 19.364 / 19.330 | 21.6 / 21.7 | 33.5 / 32.0 | 22.83 / 24.62 |

B 每次命中后平均只多连走约 0.43 块。两窗均值和 P99 略有改善，但组差方向不一致，B 仅在 186 / 375 组更快。继续保留原试玩入口。下次优先测量热区内的重复指令与访存，尤其是两窗共同排名第一的 0x41cc00，避免只增加分派范围。

## 复测

按[冷入口版](cold-spike.md)准备本地构建、依赖和室外存档。采集与实测分进程顺序运行，并为每个输出提供新路径。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.approach_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-spike/candidate --output build/distance-cpu.json
.venv/bin/python -B -m tools.perf.distance_tier --output build/fps-distance-tier/candidate
node tools/perf/ordinary_tier.mjs build/fps-distance-tier/candidate
.venv/bin/python -B -m tools.perf.distance_tier_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-distance-tier/candidate --sha256 9487ba5a374cd2803cb0dbe8ac3915f1bf33e7010d57e274df57a08fbdc95ccb --output build/distance-tier.json
.venv/bin/python -B -m unittest tests.test_approach_cpu tests.test_distance_tier tests.test_tier_soak
node --test tests/perf/ordinary_tier.test.mjs
```
