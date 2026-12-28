# 在同一轮室外转镜中对齐 CPU 样本和慢帧

[slow_cpu.py](../tools/perf/slow_cpu.py)用于调查[长帧报告](long-frames.md)里连续出现的慢段。既有报告缺少同一轮完整的时间戳和 CPU 样本，无法事后补齐。当前验证仅覆盖模拟时间线、探针组合及校验逻辑，没有实机采样结论。

## 复测

```sh
.venv/bin/python -m unittest tests.test_slow_cpu tests.test_spike_cpu tests.test_soak_cpu tests.test_long_frames
```

[模拟用例](../tests/test_slow_cpu.py)给出两段各 749 个间隔的窗口。其中第 256–257 帧与第 254–255 帧配对，第二段对应第 1005–1006 帧与第 1003–1004 帧。第一段两帧共 120 ms，去掉时钟偏移不确定范围及两端余量后还有 108 ms 可归类。跨边界的模拟 GC 样本未计入任何一侧。第二段一帧内部没有命中，保留 54 ms 的空档。

实机命令需要同版本本地构建、镜像和私有闸门检查点，以及尚不存在的输出路径。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -m tools.perf.slow_cpu --from-wasm "$key" \
  --build build/fps-stack-single/candidate --resolution 1920x1080 \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --interval 173 --output build/slow-cpu.json
```

## 读报告

- 复用[隔离浏览器采样](../tools/perf/chrome_cpu.py)和[双时钟锚点](../tools/perf/spike_cpu.py)，采用 [soak_cpu](../tools/perf/soak_cpu.py) 的每 30 秒窗口第 10–25 秒采样策略。仅在临时路由插入标记。开启采样后第一段间隔包含约 10 ms 的起始标记，单列为 `anchorFrame`。结束标记位于最后一个测量时间戳之后。两段窗口独立对齐，缺少任一窗口、帧号不连续、样本时间倒退、锚点不一致均拒绝出报告。
- `first`、`last` 是可分析的绝对帧号。每帧仅使用所有可能的时钟偏移下都属于该帧的样本，再从两端各收窄 1 ms。无法确定的边界样本被舍弃，帧内部没有命中的情况计入 `emptyFrames`。
- `slow` 统计扣除显式等待和主动让出后仍超过 50 ms 的间隔，包含单帧和连续慢段。按时间顺序从紧邻的前后两侧寻找长度相等、每帧原始时长不超过 50 ms、总可编程绘制数相差不超过 5% 的对照段。优先绘制数更接近的一侧，相等时优先前段。对照帧不重复使用。每条 `pairs` 依次记录慢段起始帧、对照起始帧和各自长度。`unmatched` 是没配上的慢帧数。
- `matchedSlow` 和 `control` 分别累计配对双方的时间和命中数。时间字段均为微秒，`elapsed` 为完整间隔，`wait`、`park` 为显式等待与让出，`submit` 为整个 `display.present()` 调用的墙钟时长，`interior` 为可归类区间总长。`maxGap` 是单帧可归类区间内含首尾边界的最大样本空档。`pages` 为同帧到达的资源字节数。
- 先比较两侧每帧的 `submit`、`maxGap` 和样本密度，再检查 `hits` 和 `top` 的独占命中。慢帧的记录时长本来就更长，比较热点占比时应除以各自的 `samples`。没有配对或没有样本时无法比较。等待时间只用于筛选慢帧，缺少逐次等待的边界，故样本仍可能包含等待期间的空闲。样本空档不能单独证明线程失去调度，`submit` 也无法独立测量 GPU 工作时间。
