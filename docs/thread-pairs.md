# 加锁后直接执行线程号查询

[室外 38 帧的静态配对估计](batch-coverage.md#锁操作与下一次线程号查询)发现四处高频调用。这里在 [Wasm 数学批处理](inline-math.md)上增加一次可开关的延续执行，测量能否减少返回主循环的成本。锁仍由原 JS 服务管理。

## 执行条件

1. [构建时](../tools/perf/thread_engine.py)检查生成文件的摘要和四个翻译块。只接受 0x6f1a3f、0x6dfb1c、0x43093c 和 0x444d4b。新函数和已有扫描函数一起放在链接尾部。
2. [辅助模块](../tools/perf/thread_pair.py)确认加锁已成功，线程环境可用，本批及量子还容得下另一次调用。先公开加锁后的快照，保证后续异常仍可恢复。加锁失败或发生竞争时交回原调度器。
3. 主引擎检查预算至少为两步，分别供间接 CALL 和识别导入桩使用。要求停在宿主调用、无故障和观察器、当前线程号有效。加锁后重新读取 0x9eb0d0，确认目标仍是 0xc002f0。栈写入须在客体范围内且与该槽不重叠。拒绝时不写任何字节。
4. 成功后保留 CALL 写入的四字节返回地址，ESP 净变化为零，EAX 接收线程号，EIP 前进六字节，last 留在 CALL。调用与锁分别消耗一次轮询。线程号计数已计入标量调用，新计数只用于测量配对覆盖率。

[差分测试](../tests/perf/thread_pair.mjs)覆盖 158 个常规批次，其中命中 55 次，另有 22 次导出拒绝无写入。还比较 30 和 31 步前缀、主线程与竞争线程恢复、导入改绑、注入异常和后续真实越界陷阱。辅助 Wasm 从 4,265 B 增至 4,501 B。

## 复测

按[前置步骤](reference-scan.md#复测步骤)准备本地存档和生成文件。构建输出需要新目录，报告需要新路径。仅在本机执行。

```sh
.venv/bin/python -B -m tools.perf.thread_engine --output build/fps-thread-pair/candidate
.venv/bin/python -B -m unittest tests.test_thread_pair_helper tests.test_thread_pair tests.test_reference_soak tests.test_reference_tail
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-thread-pair/candidate --output build/thread-pairs.json --sha256 1d61988667c14d0a15ae1acf300d6a0ed244a72fda6a4b4ec8265b96c4b86cc5 --thread-pairs
.venv/bin/python -B -m tools.perf.reference_tail build/thread-pairs.json
```

## 1080p 实测

[双序对照](../reports/tes4-1.0.228-cb6aa2fb/thread-pairs-1920x1080-1d61988667c1-local.json)使用同一 Chrome 实例、原版 1.0.228、室外自动存档、连续转镜和本机资源。A 禁用配对，B 开启，其余批处理选项相同。每窗去掉前 32 帧与最后不足八帧的组，每组分别取四个 A 和四个 B 的均值相减。正数为节省，单位 ms。

| 顺序 | 每臂帧数 | B 平均命中 | B 更快组数 | 组差中位数 | 扣等待和让出后 | 均值 A / B |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 464 | 5,613.15 | 46 / 116 | −0.188 | −0.138 | 31.13 / 31.37 |
| BAABABBA | 416 | 5,632.35 | 53 / 104 | 0.050 | 0.000 | 34.38 / 34.58 |

| 顺序 | P95 A / B | P99 A / B | 扣暂停后重排 P99 A / B | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|
| ABBABAAB | 34.9 / 34.6 | 44.7 / 51.0 | 36.8 / 35.7 | 20.78 / 16.94 |
| BAABABBA | 47.9 / 49.2 | 87.3 / 79.3 | 83.7 / 67.5 | 8.71 / 7.53 |

880 个入选 B 帧合计命中 4,947,558 次，A 为零。两窗 B 分别多 5 和 11 次绘制。全程混合 1,831 个间隔平均 30.49 FPS，所有间隔都超过 25 ms，其中 46 个超过 50 ms，5 个超过 100 ms，最长 260.5 ms。音乐收到 62 包，最低提前量 2,684 ms，欠载为零。未做扬声器听感检查。

B 的均值和最慢 1% 两序均退步，扣掉显式暂停后没有一致的典型帧收益。合并仍需从辅助模块调用主引擎并校验条件。此次只验证了命中次数和整体效果，不能给各项检查单独分配耗时。保留为测量工具，不加入试玩选项。

## 版本间下载量

本地对比扫描版与本实验版，主 Wasm 从 128,216,072 B 增至 128,216,420 B。固定分块失去全部复用。按原引擎锚点切分后可复用 119 / 125 块，使用实际限速加载器成功重建并实例化。

| 场景 | 含目录的请求量 | 说明 |
|---|---:|---|
| 新版冷缓存 | 17,610,945 B | 平衡档 2 MiB/s，单个 Range 最大 128 KiB，接收端 1 秒滑动峰值 2,149,613 B |
| 从扫描版升级 | 632,613 B | 8 次 Range 请求，复用 16,978,332 B |
| 新版热缓存 | 19,901 B | 只验证目录与版本信息 |

以上仅计主引擎，未计加载脚本、音频和地图资源。数据源在本机，未部署 R2。限速控制请求发起节奏，实际到达峰值还受网络延迟影响。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-thread-pair/candidate --stream
```

## 四槽锁缓存内联线程号查询

[新实验](../tools/perf/lock_query.inc)沿用原四个调用点。固定主引擎为 `ec00c32b8cf3`，JS 处理的 Enter 和 [Wasm 缓存](lock-cache.md)命中的 Enter 都走同一批次尾部。加锁后再检查剩余轮询额度、执行预算、线程环境、入口地址、原 32 位栈指针、回绕和 IAT 重叠、当前导入槽值。若不满足条件，下一次调用由原 run 执行。成功时在栈上留下 CALL 写入的返回地址，更新 EAX、EIP 和上一个执行点，同时保留 ESP。两次调用仍各计一次调度。

辅助模块额外读取此版本的内部状态。用 LLVM 反汇编核实 `recomp_rep_bulk` 中的基址指针为线性地址 7,252,784，三项观察器在客体末尾 +4、+8、+12，`run` 入口的故障值位于末尾 +80。地址布局或摘要改变时禁止复用。对照脚本在启动浏览器前验证主引擎。运行中每次合并前还核对寄存器基址、客体起点、容量、停点和观察器。辅助 Wasm 从 5,285 增至 5,716 B，增加 431 B，无新增导入，主引擎不需要下载新的分块。

[真实调用测试](../tests/perf/thread_pair.mjs)在独立实例对比普通轮询和启用缓存的批处理。165 组中配对 58 次，110 次锁操作由缓存完成。包括缓存未命中、监视器开启、栈与锁记录别名、导入槽重叠、量子切换、竞争唤醒、监视陷阱及恢复。旧版独立主引擎导出也复测了 158 组，55 次配对，另有 22 次拒绝且无写入。

[1080p 监狱外旋转镜头原始记录](../reports/tes4-1.0.228-cb6aa2fb/lock-query-pair-1920x1080-ec00c32b8cf3-local.json)使用相同主模块、辅助模块及工作线程，开启锁缓存、内联数学和通道合并，音乐保持同步。每窗去掉起始 32 帧和末尾不完整的组，每组各取四帧计算 A 均值减 B 均值。A 为原查询，B 为辅助模块内联。时间单位为毫秒。

| 顺序 | 各分支帧数 | B 更快的组数 | 每帧配对 | 组差中位数 | 均值 A / B | P95 A / B | P99 A / B | 最慢 1% FPS A / B |
| --- | ---: | ---: | ---: | ---: | --- | --- | --- | --- |
| ABBABAAB | 492 | 64/123 | 5,625.62 | +0.075 | 29.324 / 29.313 | 32.4 / 32.7 | 41.2 / 46.3 | 18.06 / 18.51 |
| BAABABBA | 508 | 61/127 | 5,643.69 | −0.050 | 28.318 / 28.368 | 30.3 / 30.6 | 36.7 / 38.4 | 22.68 / 22.13 |

两窗各分支绘制次数分别为 410,313 / 410,316 和 425,654 / 425,687。B 的 1,000 帧完成 5,634,804 次配对。扣除显式等待和让出后，组差中位数为 +0.075 / −0.075。两窗实际 P99 均变慢，收益方向不一致，保留为实验，不加入试玩配置。

包括预热的 2,076 个帧间隔中，8 次超过 50 ms。最长帧 1023 为 105.2 ms，未记录资源读取，显式等待仅 0.2 ms。帧 497 读取 512 KiB 音效，等待合计 58.7 ms。帧 1745 读取 64 KiB 音乐，主动让出 38.4 ms。仅凭同帧记录无法确定因果。音乐欠载 0 次，最少提前 2,668 ms，单次读取最长 34 ms。

复现依赖[扫描引擎](reference-scan.md)既有的生成输入和浏览器专用测试存档。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.lock_query --build build/fps-refscan-late/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.lock_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/query-pair.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --inline-query
.venv/bin/python -B -m tools.perf.reference_tail build/query-pair.json
```
