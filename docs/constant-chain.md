# 连续 D3D9 常量写入间的客体分支

[先前的五块条件链](branch-prefix.md)只处理查表成功之后的条件判断。[旧转镜记录](batch-coverage.md)显示两个返回点合计每帧至少出现约 6,586 次，但没有记录下次写入是否紧邻。这里直接统计从一次返回到下一次 CALL 的完整路径，保留每次 D3D9 调用。

## 执行约束

[内核](../tools/perf/constant_chain.inc)只从 0x933ae5 和 0x933b19 进入。检查 HRESULT 符号、剩余预算、内存映射、脏区与观察状态。读取栈上的当前索引、表长、下一项指针、启用位、寄存器、常量类型及着色器阶段。任何读取越界、索引回绕、延迟写入可能影响读取或中途离开这条路径，都原样执行之前的代码。

| 进入的原 CALL 块 | 入口已扣一块后再扣 | CALL 前的上一块 |
|---|---:|---|
| 0x933ac4 顶点 | 9 | 0x933abc |
| 0x933af8 像素 | 10 | 0x933af3 |

仅在所有检查通过时提交 ESP+0x10 与 ESP+0x40 的写入、三个寄存器和最后一次相等比较的标志。由[生成器](../tools/perf/constant_chain.py)恢复上一块并转至原 CALL，保留实际虚表解析、参数压栈、失败、陷阱和宿主提交。每次折叠都包含 CALL 块预算。若刚好耗尽预算，只到达调用目标，下一次有预算时才分类 NeedsHost。

## 正确性和二进制布局

- [真实 Wasm 差分](../tests/perf/constant_chain.mjs)在两个独立实例中比较完整 CPU、停点、上一块、观察记录以及构造的内存区。可切换版 932 项，其中 120 次命中。无开关版直接对照原引擎，928 项。两版各含 144 次相同陷阱，80 次明确核对 CALL 目标和五个栈字。覆盖两类返回和调用的四种组合、预算边界、错位、部分重叠、无效对象、负 HRESULT 和虚表改向。
- [通用入口对照](../tools/perf/driver_entries.mjs)另按 1、2、4、8 块预算检查 100,360 项。622 次陷阱一致，1 GiB 客体内存最终逐页一致。排除已有的 49 个无界 REP 风险入口。这些短预算不足以命中新分支，需要与专项测试一起运行。
- 仅写 C++ inline 时，编译器仍生成了独立函数，564 个已有驱动函数的字节变化，其中 563 个大小不变。强制展开后，1,477 个具名驱动函数中只有 `stack_zone_00933a00` 变化，大小从 6,482 B 增至可切换版 7,834 B、无开关版 7,777 B。

## 1080p 室外交替

[对照记录](../reports/tes4-1.0.228-cb6aa2fb/constant-chain-pair-1920x1080-afaadb208844-local.json)固定开启[合并提交](merge-passes.md)、数学内联和同步音乐。A 为原路径，B 折叠成功的返回链。两组各 30 秒，每组舍弃前 32 帧和末尾不完整的 8 帧组。按每组四帧均值的 A−B 差取中位数。两窗 B 共 964 帧，每帧都有命中。

| 顺序 | 每边帧数 | B 命中/帧 | B 更快组数 | A−B 中位 ms | 扣等待和让出后 ms | 平均 A / B ms | P99 A / B ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 480 | 4,456 | 61 / 120 | 0.0375 | 0.05 | 29.989 / 30.137 | 39.6 / 47.8 |
| BAABABBA | 484 | 4,464 | 65 / 121 | 0.0500 | 0.15 | 29.936 / 29.896 | 41.3 / 45.6 |

[去掉计数器和模式开关](../reports/tes4-1.0.228-cb6aa2fb/constant-chain-time-1920x1080-38a46aadc1f3-local.json)后连续 60 秒为 **33.53 FPS**。2,013 个间隔全部超过 16.67 ms，12 个超过 50 ms，最长 109.5 ms。P99 分别为 40.4 和 45.4 ms。扣除等待和让出后每帧仍有 29.53 ms。音乐最低提前 2,669 ms，欠载 0 次。交替试验两窗 P99 都回退，组差小，保留为实验。

## 缓存与复测

[本机分块加载](../tools/perf/engine_reuse.mjs)从 ec00c32b8cf3 升级，旧版和新版都按 stack-single 选边界。以下是主 Wasm 的逻辑请求字节，包含清单，不含启动器、资源、HTTP 头或线上网络成本。

| 构建 | 可复用块 / 全部 | 冷启动 B | 升级 B | 热启动 B |
|---|---:|---:|---:|---:|
| 独立函数与计数器 | 6 / 124 | 17,611,480 | 14,914,278 | 19,760 |
| 强制展开与计数器 | 116 / 126 | 17,606,765 | 1,373,720 | 20,051 |
| 强制展开且无计数器 | 121 / 126 | 17,606,698 | 829,364 | 20,051 |

按[引用扫描](reference-scan.md#复测步骤)先准备存档和生成文件。使用尚不存在的目标目录。以下命令从仓库根目录运行。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.constant_chain --output build/fps-constant-chain/candidate
.venv/bin/python -B -m tools.perf.constant_chain --output build/fps-chain-inline/candidate --inline
.venv/bin/python -B -m tools.perf.constant_chain --output build/fps-chain-fixed/candidate --inline --fixed
node tests/perf/constant_chain.mjs build/fps-chain-inline/candidate
node tests/perf/constant_chain.mjs build/fps-refscan-late/candidate build/fps-chain-fixed/candidate
for build in build/fps-constant-chain/candidate build/fps-chain-inline/candidate build/fps-chain-fixed/candidate; do
  .venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs "$build"
  node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate "$build" --stream --anchor build/fps-stack-single/candidate
done
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.plane_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-chain-inline/candidate --output build/constant-pair.json --sha256 afaadb208844b54c0cf6adfb98939d49236c6c2cfe5886195139e2383c0471c0 --chain
.venv/bin/python -m tools.perf.ini_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-chain-fixed/candidate --output build/constant-fixed.json --sha256 38a46aadc1f305d738e3df1358d5d8bf85b32fa6b046863bb6aef4080f063dba --preset control --merge-passes
```
