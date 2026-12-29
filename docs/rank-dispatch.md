# 单层分派表按访问频率重排

**暂不启用。** 原始冷入口与重排版的 `run` 都是 51,740 字节，均含一张 1,439 项的大型 `br_table`，每项有独立目标，1,441 条直接调用，无间接调用。把高频目标排在一起未能稳定缩短单次分派。

[重排脚本](../tools/perf/rank_dispatch.py)用[动态目标样本](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json)前窗排序，后窗只作验证。1,439 个区的地址映射、函数和空洞在改动前后逐项核对，范围外仍由原路径处理。后窗 294,476 次已知目标里，前 128 个区占 260,622 次（88.5%）。原地址顺序最密的连续 128 个区占 151,686 次（51.5%）。这组旧样本只描述部分间接跳转。

## 独立计时

[微基准](../tools/perf/rank_bench.mjs)只选依赖只读助手的入口，固定寄存器，逐次只运行一个块。一个入口两边均在合成输入下发生相同陷阱，排除后保留 874 个入口。每轮按后窗频率打乱 169,413 次调用。每个进程先预热 10 对，再交换次序计时 24 对，校验返回地址汇总。线程 CPU 时间含寄存器设置和 JS 调用，未重建真实调用顺序和内存局部性。

| 进程 | 原版 ns | 重排 ns | 配对差中位数 ns，正值省时 | 重排更快 |
| --- | ---: | ---: | ---: | ---: |
| 1 | 40.15 | 39.91 | 0.05 | 14/24 |
| 2 | 39.41 | 41.70 | -2.35 | 5/24 |
| 3 | 39.27 | 39.27 | 0.73 | 15/24 |

[Wasm 检查](../reports/tes4-1.0.228-cb6aa2fb/rank-dispatch-checks-local.json)覆盖 100,360 次热入口、18,681 次冷热边界、214 条尖峰路径分支、128 次陷阱相关检查。未发现差异。没有单独进行浏览器帧率测试。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.rank_dispatch --output build/fps-rank-dispatch/candidate
node tools/perf/rank_bench.mjs
```
