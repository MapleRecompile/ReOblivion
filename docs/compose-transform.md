# 合并连续五块的几何变换

[普通帧采样](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)中，0x532410 的两个窗口命中 858 和 896 次。按每 512 块一次、各 398 和 394 帧估算，约为每帧 1,104 和 1,164 次。独立的 [x87 入口样本](../reports/tes4-1.0.228-cb6aa2fb/fpu-entries-1920x1080-d8300c31d256-local.json)里，两个窗口共 1,595 次到达此入口，均为 TOP 0，控制字 0x23f。

[候选计算](../tools/perf/compose_transform.inc)从 0x532410 的两个变换记录各读 13 个 float，执行完整的旋转矩阵乘法、向量变换、缩放和平移。三次 REP MOVSD 原来要从栈上重新读取刚写入的数据。现在直接把同一份结果写到三个栈位置与输出。所有输入在首次写入之前读取，允许两个输入和输出互相覆盖。

| 块 | 需要保留的行为 |
|---|---|
| 0x532410 | 保存寄存器、缩放相乘、分配临时区 |
| 0x716f30 | 九个点积分别沿用原加法顺序，结果转单精度 |
| 0x532438 | 再复制矩阵，准备第二次调用的参数 |
| 0x7170c0 | 向量三个分量先转单精度，再交给缩放步骤 |
| 0x532455 | y 和 z 缩放后再次转单精度，x 保留双精度到平移后。恢复栈，发布返回地址和整数标志 |

## 适用条件

进入首块时只扣过一次预算。剩余不足四块、有故障、内存基址改变、观察或脏区跟踪开启、反向复制、浮点栈顶非零时，继续原区函数。PC 精度位限 10 或 11，两者在本版 x87 助手中都按 double 计算。舍入方式限最近舍入，禁用浮点乘加收缩。每个输入的绝对值须小于 2 的 30 次方，确保中间各次单精度转换不会溢出。非有限值和超限输入保留原指令路径。

检查栈区间 [ESP−184, ESP+12) 和三个 52 字节的记录都在私有客体内存内，且各记录与栈区间没有重叠。全部条件通过才写回。保留最深两次压栈、两次函数调用重叠后的最后一组栈参数、所有临时区和最终四个弹空的 x87 物理槽。最后扣减四块，previous 为 0x532455。后续控制交回原循环。

## 小型 Wasm 差分与计时

[生成器](../tools/perf/compose_transform.py)从同版 generated/post 取出五块和原 REP 实现，对照侧沿用已有七段点积优化。[测试](../tools/perf/compose_transform.mjs)在两个独立实例中比较完整 CPU、含栈和输入输出的 2 KiB 页面、观察和脏区状态、上一块及剩余预算。4,568 组通过，1,605 组进入合并计算。覆盖预算 0 至 6 和最大无符号值、非对齐覆盖、方向标记、特殊浮点数和有大数抵消的点积。未穷举所有内存异常或线程交错。

Node 关闭 Liftoff 和 Wasm 分层升级，两个进程各测两轮，每轮交替运行 25 对，每侧每批 20,000 次，舍弃前十对。表内为每次调用耗时中位数，单位 ns。进程间波动明显。基准反复使用相同的输入地址和完整预算，未模拟游戏内其他区的执行。

| 进程和轮次 | 原五块含点积优化 | 合并 |
|---|---:|---:|
| 1 第一轮 | 201.78 | 67.48 |
| 1 第二轮 | 200.37 | 67.67 |
| 2 第一轮 | 364.96 | 172.99 |
| 2 第二轮 | 366.52 | 99.26 |

```sh
.venv/bin/python -B -m unittest tests.test_compose_transform
.venv/bin/python -B -m tools.perf.compose_transform --bench
.venv/bin/python -B -m tools.perf.compose_transform --output build/fps-compose-transform/candidate
```

最后一条命令专用于同实例切换的私有引擎。默认关闭，`route_select(1)` 开启，`route_select(0)` 关闭。`route_count()` 统计开启期间的 run 次数，`compose_attempts()` 统计开启期间路由到 0x532410 的次数，`compose_hits()` 统计通过所有检查并完成五块计算的次数。三者均为无符号 32 位累积值。

## 完整游戏模块的执行对照

[验证结果](../reports/tes4-1.0.228-cb6aa2fb/compose-transform-wasm-74bf76f979db-local.json)取自独立加载的后期引用扫描版和可切换版本。只改变 driver.cpp，增加 4,465 字节，客体布局相同。88 次路由边界对照、100,360 次通用执行对照均无差异。通用检查会排除未确证长度的 REP，单独用[定向测试](../tools/perf/compose_check.mjs)补足。

- 282 种输入，分别打开和关闭合并，给 0 至 6 块共七档预算，合计 3,948 组。每组比较完整 CPU、4 KiB 局部内存、下一地址、上一入口、停机状态及返回值。全部执行完后比较完整 1 GiB 客体内存。
- 256 种随机输入覆盖对齐和非对齐、输出覆盖左输入或右输入、偏移一至两字节的部分重叠。其他输入覆盖栈内别名、非零 TOP、不同控制字、方向标志、负零、次正规数、数值界限与非有限数。
- 开启时 1,692 次到达，1,128 次预算不足，36 次因输入或状态回退，528 次使用合并。预算 5 停在原返回点，上一入口保持 0x532455。预算 6 由原执行器识别合成的非法返回地址。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --late --output build/fps-locks/ref
.venv/bin/python -B -m tools.perf.compose_transform --output build/fps-locks/compose
.venv/bin/python -B -m tools.perf.compose_check --reference build/fps-locks/ref --trial build/fps-locks/compose --output build/compose-check.json
```

## 1080p 浏览器交替对照

[本机 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/compose-transform-distance-pair-1920x1080-74bf76f979db-local.json)使用短视距和后期引用扫描版引擎，异步音乐开启。A 关闭合并，B 开启。连续两个 30 秒窗口，各去掉前 32 帧及末尾不足八帧的组。每组分别求四个 A 和四个 B 的均值，再取 A 减 B 的中位数。CPU 指游戏 Worker 线程，墙钟为实际呈现间隔。逐帧两个计时源最大偏差 175 µs。

| 顺序 | B 命中 / 尝试 | CPU 更快的组 | 平均 CPU，A → B | CPU 组差 | 墙钟组差 | 墙钟 P99，A → B |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 702,893 / 702,893 | 103 / 164 | 21.484 → 21.261 ms | 0.169 ms | 0.238 ms | 43.8 → 48.5 ms |
| BAABABBA | 647,074 / 647,074 | 95 / 151 | 22.892 → 22.477 ms | 0.361 ms | 0.300 ms | 43.6 → 38.5 ms |

每个 B 帧平均约 1,071 次合并，两窗均降低了平均 CPU 耗时。第一窗 P99 增加且所有纳入对照的帧都超过 16.67 ms CPU 预算。两种配置交替的整段平均 43.12 FPS，不能当成单独开启后的帧率。音乐最低余量 2,677 ms，欠载为零。下一步使用固定开启、去掉计数器的精简冷入口版单独验证。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.paired_clock --chrome "$CHROME" \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --mode compose --build build/fps-locks/compose --output build/compose-pair.json
.venv/bin/python -B -m unittest tests.test_locked_pair tests.test_paired_clock
```

## 精简冷入口版

[构建脚本](../tools/perf/compose_cold.py)先生成原有冷路径和 559 个低频入口，再在 0x532410 插入同一个带检查的五块变换。固定开启省去了开关与四个试验导出。未更改常规构建的默认设置。精简步骤同时核对完整模块、驱动对象、末尾 prefix.cpp 及输出模块的摘要。

[固定版验证](../reports/tes4-1.0.228-cb6aa2fb/compose-cold-wasm-6fcf1f2d509b-local.json)仅有 driver.cpp 的目标文件发生变化。精简后共 119,394,642 B，较原精简冷入口版增加 3,706 B。对 282 组输入各跑七档预算，1,974 次寄存器、栈、局部内存、返回状态和最后的全量内存比较均通过。报告中 expected 仅为测试用例的预期分布，固定版内部没有命中计数器。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-locks/cold-full
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-locks/cold-full --output build/fps-locks/cold
.venv/bin/python -B -m tools.perf.compose_cold --output build/fps-locks/transform-full
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-locks/transform-full --output build/fps-locks/transform
.venv/bin/python -B -m tools.perf.compose_check --fixed --reference build/fps-locks/cold \
  --trial build/fps-locks/transform --output build/compose-cold-check.json
.venv/bin/python -B -m tools.perf.outdoor_io --engine compose --music-timer --chrome "$CHROME" \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-locks/transform --output build/compose-outdoor.json
```

## 固定开启的 120 秒转镜

[室外原始记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-compose-timer-io3-120s-1920x1080-6fcf1f2d509b-local.json)使用本机无头 Chrome、1.0.228、1920×1080、短视距、简化光照、后台寻路、异步音乐及计时唤醒。三页读取与持久缓存启用，单独启动，未安装锁来源与分配器探针。以下是此配置的绝对结果。先前的双序试验用另一份引擎和图形设置，不能直接相减来估计改动带来的 FPS 变化。

| 指标 | 实测 | 目标 |
|---|---:|---:|
| 平均 | 39.81 FPS | ≥ 59.4 FPS |
| 最差连续十秒 | 34.2 FPS | ≥ 59 FPS |
| P99 帧耗时 | 71.6 ms | ≤ 18 ms |
| 最慢 1% | 7.81 FPS | ≥ 55 FPS |

共 4,779 帧，四个窗口分别为 41.03、38.82、40.33、39.07 FPS。每帧平均 25.118 ms。扣掉显式等待 0.683 ms 和主动让出 0.240 ms，还需缩短 7.528 ms 才能达到 60 FPS。按每帧超出预算的正值累计，40.39 秒中有 32.00 秒来自未收页、原始间隔不超过 50 ms 的帧扣去等待和让出后仍超预算的部分。仅消除尖峰不足以达标。

- 第 435 帧耗时 293.1 ms，等待 255.8 ms，收到 12 页音效。第 4,041 帧结束于 102.447 秒，记录 95,053 次缓存锁进出，耗时 218.7 ms，收页和显式等待均为零，主动让出 2.0 ms。
- 转镜期共请求 14,276,023 B，音效占 11,403,264 B。全程请求峰值为 256 KiB/100 ms、2 MiB/s，到达峰值为 384 KiB/100 ms、2.0625 MiB/s。限速约束请求发起，不能保证相同的到达峰值。
- 音乐最低余量 2,659 ms，解码 13,226,112 帧，欠载为零。未做主观听感评价。

四项均未达标。保留候选和原回退路径，继续优先处理普通帧重复计算，并独立压低音效等待和寻路尖峰。
