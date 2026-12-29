# 用完整 PC 复核的冷入口表

[游戏 Worker 四窗采样](outdoor-cpu.md)的 51,619 个非空闲样本中，3,479 个落在 unit 函数，5,640 个落在 fn 函数。每个 unit 内含一张按 PC 选择译块的 switch。实验只缩短从最终 dispatch 到原有 fn 的路径，译块本身不变。

## 生成与回退

[链接后处理器](../tools/perf/cold_map.py)只接受七项完整引擎的精确摘要，输出独立的本地测试模块。训练集来自[普通帧直方图](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)的第一窗，排除主热区的 9,042 个入口与补充的 559 个低频入口。计算槽号时取 PC 与 0x9e3779b1 乘积的低 32 位，再取其中高 14 位。同槽取训练命中数最多者，平手时取较小的地址。第二窗只用于复核。

| 入选数 | 前窗覆盖 | 留出窗覆盖 |
|---:|---:|---:|
| 7,026 | 29,676 / 33,558 | 24,986 / 31,833 |

模块增加私有 64 KiB 的第二块线性内存，用于存放完整 PC。另加 16,384 个位置的私有函数表。函数索引取自固定版本的名称节，核对签名为单 i32 参数、无返回值。未重排原函数，未改变游戏使用的内存、寄存器、上一块地址或现有导出。计数器和开关是三个额外的 Wasm 全局变量。

原有的停止判断、预算扣除、previous 更新、热区和补充入口仍然优先。只有运行到最后的 dispatch 且开关开启时才查表。键完全相等才调用原 fn 并返回成功。空槽放置不会映射到自身的键，任何不匹配都执行原有 dispatch。该实验依赖浏览器的 Wasm 多内存支持，未接入默认构建或试玩启动器。

## 核对

[Node 对照](../reports/tes4-1.0.228-cb6aa2fb/cold-map-entries-c3333469cd90-local.json)从相同初态的独立实例比较开与关。排除 49 个尚未证明次数有界的 REP 入口。其余 6,977 个入口各有 8 种初始状态，每侧 55,816 次，含 104 次双方一致的陷阱。另测同槽未映射地址、全部 9,358 个空槽、在槽 9,030 冲突的真实 RET、零预算、停止点和关闭后恢复。共 242,400 次，三次全量比较均无客体内存差异。

[分块传输验证](../reports/tes4-1.0.228-cb6aa2fb/cold-map-stream-c3333469cd90-local.json)用本地 Node 的实际引擎加载逻辑进行编译和实例化。带调试节的原始 Wasm 增加 105,188 B。按旧版边界分块，首次传输从 17,638,435 B 变为 17,694,897 B，增加 56,462 B。升级复用 119 / 126 块，需要 1,241,375 B，完整命中后只需 20,053 B 元数据。此处仅统计引擎。没有发布资源或模拟公网。

## 复测

先准备[七项组合版所需缓存](combined.md)。在仓库根目录执行，输出目录须未占用。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/cold-map/seven-full
.venv/bin/python -B -m tools.perf.cold_map --base build/cold-map/seven-full --output build/cold-map/trial
.venv/bin/python -B -m tools.perf.cold_map --entries | node tools/perf/cold_map_check.mjs build/cold-map/seven-full build/cold-map/trial
node tools/perf/engine_reuse.mjs build/cold-map/seven-full build/cold-map/trial --stream
.venv/bin/python -B -m unittest tests.test_cold_map
```
