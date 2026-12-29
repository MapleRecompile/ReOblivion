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
