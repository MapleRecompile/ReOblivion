# 继续执行同步 D3D9 状态调用

[私有辅助模块](../tools/perf/state_batch.py)基于[引用扫描](reference-scan.md)，在同一轮询批次里接受五种同步调用。主引擎仍为 `ec00c32b8cf3`，辅助 Wasm 为 `ba78a2f547ce`，共 1,717 字节。每个符合条件的调用仍经过一次 JS 回调，按原顺序提交并计一次调度步。目标是减少退回外层轮询的次数。批次上限、线程切换、2,048 步检查、音乐补给、等待和 Present 边界保持不变。

| 槽位 | 方法 | 含接收者的栈参数字数 |
|---:|---|---:|
| 57 | SetRenderState | 3 |
| 67 | SetTextureStageState | 4 |
| 69 | SetSamplerState | 4 |
| 92 | SetVertexShader | 2 |
| 107 | SetPixelShader | 2 |

只选内建 COM 服务的私有、已验证、不会让出的 stdcall 桩。按首个入选地址计算槽号，64 位掩码和 16 字节对齐同时匹配后才能进入。显示器须显式声明只读检测且 lost 为不可重写、不可配置的自有函数。每次沿用原来的接收者、栈和返回地址检查及设备方法。错误 HRESULT 仍算一次提交。无效接收者返回待处理状态。可能释放最后一份资源引用的纹理、顶点流与索引绑定留在原路径。

[真实引擎差分](../tests/perf/state_batch.mjs)用独立实例对照逐次轮询，覆盖重复写入和调试 token、设备丢失、着色器解绑与读回、COM 释放、异常前缀、线程切换、绘制等待与重试以及 Present。检查 CPU、栈、事件、设备状态和完成计数。辅助模块默认关闭新增路径。

## 复测

先按[引用扫描](reference-scan.md#复测步骤)生成延后链接版并准备专用存档。以下测试需要现有私有引擎。使用新的报告路径。

```sh
.venv/bin/python -B -m unittest tests.test_state_helper tests.test_state_batch tests.test_reference_soak
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/states.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --states
```

两个 30 秒窗口各自切换顺序，每窗前 32 帧和末尾不满八帧的组不计入配对。A 与 B 固定开启连续批处理、数学、常量和引用扫描。B 额外启用这五个调用。每帧记录提交数，连同预热和尾帧一起校验，A 必须为零。帧内所有辅助操作合计不得超过实际客体轮询步数。

## 1080p 同实例对照

[双序报告](../reports/tes4-1.0.228-cb6aa2fb/refscan-states-1920x1080-ec00c32b8cf3-local.json)使用 Chrome 159、1.0.228 室外存档和本地资源。两序各有 464 / 460 个入选 B 帧，全部命中，总计 1,532,963 次。原版 A 沿用一般的设备状态调用处理。时间为毫秒，正值表示 B 省时。每组用四个 A 帧和四个 B 帧的均值相减，再对各组差值取中位数。

| 顺序 | B 每帧提交 | B 更快组数 | 组差中位 | 扣等待和让出后 | 均值 A / B | P99 A / B | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 1,658.85 | 64 / 116 | 0.150 | 0.025 | 31.17 / 30.92 | 48.9 / 44.9 | 17.04 / 19.49 |
| BAABABBA | 1,659.25 | 68 / 115 | 0.200 | 0.175 | 31.41 / 31.06 | 49.7 / 43.2 | 14.54 / 19.45 |

两窗总绘制量 B 比 A 多 6 / 13 次。混合窗口 1,923 个间隔，平均 32.03 FPS，13 帧超过 50 ms，最长 90.4 ms。最低音乐提前量 2,669 ms，欠载 0。首窗剔除显式等待和让出后收益很小，仍需在换区、低命中率和 Mod 场景复测。

## 本地试玩

```sh
.venv/bin/python -m tools.perf.play_compact --states
```

此开关包含 `--scan` 的全部功能，两者互斥。复用同一个主引擎、已有分块边界和带宽调度。启动器只为本次会话装入扩展辅助模块和三个临时脚本。辅助模块编译或摘要验证失败时保留 JS 批处理并打印原因。使用已有构建复测服务和全程计时可运行以下命令。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --states --build build/fps-refscan-late/candidate
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/states-time.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --states --timing
```

HTTP 验证读取并核对引擎摘要和三个脚本，用实收代码执行一次成对扫描、两次状态提交以及标量、常量、数学和调度回归。检查结束后端口已关闭，临时会话目录已删除。
