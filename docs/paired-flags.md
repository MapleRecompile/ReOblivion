# 合并相邻 x86 标志写入

## 范围和前置条件

[试验生成器](../tools/perf/paired_flags.py)基于[内联组合版](combined.md)的 1.0.228 驱动。先检查生成源摘要，只改已识别的 8、16、32 位逻辑运算和与零比较。覆盖 2,722 处逻辑运算和 33 处与零比较，其中 1,302 处紧接着判断 ZF。这里是静态匹配数量，不能用来推断一帧实际命中次数。

- CF 和 ZF 共用一次 64 位写入，SF 和 OF 共用另一次。通过固定布局和字节复制避免非对齐访问及指针别名问题，目标是小端 wasm32。
- PF 由低字节的偶校验得出。逻辑操作保留原译码器的 AF，和零比较时 AF 清零并与 PF 合写。直接使用结果的零值判断进入紧随的 JE 或 JNE，仍向 CPU 结构写出标志。其他跳转和原始内存读取不变。
- 实验不改实时调度、客体步数或游戏设置。精简版核对完整构建、唯一驱动对象、末尾对象和输出摘要。

[本机单测](../tests/test_paired_flags.py)覆盖各操作宽度、符号边界、原 AF、分支和不应匹配的样式。[真实引擎差分](../reports/tes4-1.0.228-cb6aa2fb/paired-flags-checks-local.json)通过 100,360 次热入口、18,681 次冷入口和 128 次故障检查，覆盖 214 个分支和原组合版六项共 63,159 次专项检查。

## 120 秒独立转镜

[本次运行](../reports/tes4-1.0.228-cb6aa2fb/paired-flags-distance-120s-1920x1080-1e5fe5d0c44b-local.json)采用同一条 1080p 短视距路线、原始寻路设置、合并提交、锁缓存和异步音乐，未启用额外计数器。[历史冷入口对照](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)通过摄像机对齐检查，水平位置偏差最大 0.29。两轮为独立运行，不能孤立出标志写入优化的因果效果。

| 构建 | 平均 FPS | P95 | P99 | 最慢帧 |
| --- | ---: | ---: | ---: | ---: |
| 历史冷入口 | 53.74 | 20.2 ms | 27.2 ms | 239.6 ms |
| 标志合并 | 53.70 | 21.1 ms | 30.0 ms | 227.1 ms |

6,445 个间隔中有 6,233 个超过 16.67 ms，最差十秒 51.0 FPS。第 5,536 帧锁缓存命中 248,277 次，绘制 376 次，无文件等待或补页，主动让出 0.4 ms。扣除显式等待与让出后平均每帧仍有 18.40 ms。音乐最低缓冲 2,700 ms，欠载为零，收到游戏资源页共 13,565,952 B。尚未对标志版与其直接父版本做同实例对照，不进入默认试玩路径。

[分块复用](../reports/tes4-1.0.228-cb6aa2fb/paired-flags-stream-local.json)使用内联组合的精简版作为旧缓存。精简 Wasm 从 119,399,045 B 降至 119,356,776 B。平衡档冷启动 16,241,207 B，升级复用 110 / 115 块，请求 881,293 B，完整缓存后仅请求 18,309 B 元数据。数据段不超过 128 KiB。

## 复现

先准备原版镜像、工具链和 stack-single 构建。浏览器计时须与编译和其他计时错开。以下命令先建立分块对照构建，再生成候选，复用已有构建时可跳过对应命令。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.combined --inline-helpers --output build/fps-combined-inline/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-combined-inline/candidate --output build/fps-combined-inline-lean/candidate
.venv/bin/python -B -m tools.perf.paired_flags --output build/fps-paired-flags/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-paired-flags/candidate --output build/fps-paired-flags-lean/candidate
node tools/perf/engine_reuse.mjs build/fps-combined-inline-lean/candidate build/fps-paired-flags-lean/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-paired-flags-lean/candidate --output build/pfapp-local.json --sha256 1e5fe5d0c44bd06cd1c5d829cdb02a81c9c267e648543fb2c643ac04673f5f72 --seconds 120 --preset distance
.venv/bin/python -B -m unittest tests.test_paired_flags tests.test_lean_engine tests.test_engine_combination
```
