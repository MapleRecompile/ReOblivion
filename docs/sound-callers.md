# 音效读取的请求边界

**保留逐次读取。** 同一 WAV 在一个显示帧内可以连续触发多个 ReadFile。归档目录提供成员长度，后续是否继续读由调用方决定。现有证据只支持按当前调用已经请求的范围取页。

## 客体调用链

地址是原版 1.0.228 的虚拟地址。[核对脚本](../tools/perf/sound_callers.py)使用固定摘要的可执行文件检查指令和间接分派表。

1. [WinMM](../web/host/wave.mjs)每次向原版 IOProc 请求至多 16 KiB。消息 0 进入 `0x6919cb`，经 `0x6919e9` 调用 `0x42b010`。普通归档成员的回调 `0x42eb50` 通过虚表 `0x9f1bbc` 的 `+0x38` 槽进入 `0x42ab70`。
2. `0x42a520` 将上限设为 128 KiB。`0x42be10` 构造普通成员时将成员大小限制到这一上限并保存为缓冲容量。整件加载模式（参数为 −1）另有分支，不能套用这一结论。
3. `0x42aab0` 先满足缓冲中可用的部分。未满足部分不超过容量时，`0x42ab2e` 调用 `0x42a9f0` 补充一个缓冲，按成员剩余长度裁剪。超过容量时另走 `0x42ab14` 直接读取。两条分支在这次读取后返回，均无按 128 KiB 循环读完整成员的指令。
4. `0x42aa74` 经 `0x70a190` 到 CRT 的 `0x96486d`、`0x964784`。CRT 可以先取流缓冲大小的整倍数，再经 `0x969172` 补齐尾部。两条路经 `0x96f6b2`、`0x96f4d7` 到基本块 `0x96f542`，实际调用 ReadFile 的指令在 `0x96f551`。

## 记录与限制

[120 秒记录](../reports/tes4-1.0.228-cb6aa2fb/lock-reuse-sounds-io3-120s-1920x1080-76eefdad55d6-local.json)含 875 次音效读取。按同帧、地址连续、到达成员末尾即结束分成 311 组，避免把相邻成员拼接。假设从成员起点反复补充 128 KiB，最后余量按 512 字节分成直接读取和尾块，293 组的每个偏移与长度均吻合。其中包含全部 30 组具有异步读取的序列，共 68 次异步调用，没有 512 字节尾块异步等待。另 18 组均为内存命中，从成员中间开始，未按该模型推断。

例如第 165 帧的 176,170 字节成员对应 131,072、45,056、512 字节。末两段合计超出成员 470 字节，符合 CRT 补充整块的行为。不能自行据此扩大请求。即使能消除这一次末尾的独立调度，已命中的尾块也没有网络往返可省。

记录没有上层栈。[测试](../tests/test_sound_callers.py)使用已生成的 Wasm，以合成对象从原版 IOProc 运行到第一次 ReadFile，模拟无竞争的三处加锁，未执行真实资源传输。16 KiB 请求在 176,170 字节成员偏移 131,072 处触发 128 KiB 补充，经裁剪传给 CRT 45,098 字节。测试另覆盖短成员、直接读取、CRT 尾块和返回地址不匹配。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.sound_callers
.venv/bin/python -B -m unittest tests.test_sound_callers tests.test_sound_windows
```

下次带锁诊断时，可在 `sound_windows.instrument(routes)` 后调用 `sound_callers.instrument(routes)`，再以 `sound_callers.summarize(data['reload']['soak'])` 统计。每条 `soundParents` 按完成顺序对应同一窗的 `soundWindows`。阶段 0 至 3 分别表示未确认 CRT 底层、未确认归档读取、未确认缓冲分支、未确认 IOProc 全链或长度约束。阶段 4 和 5 分别核实补充缓冲和直接读取，后四项为 CRT 尾块标记、IOProc 字节数、归档层请求字节数、裁剪后字节数。未匹配的调用保留计数，不据此猜测可合并范围。
