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

### 分块和脚本增量

`--states` 与 `--scan` 的主 Wasm 摘要相同，已有完整缓存的用户没有新增主引擎分块。辅助 Wasm 已嵌在 runtime 中。用 [private_scripts](../tools/perf/play_compact.py) 在两个新临时目录分别生成两种模式，按 [本地服务器](../tools/play.mjs)实际提供的三个 UTF-8 脚本计数。

| 模式 | runtime B | startup B | locals B | 合计 B |
|---|---:|---:|---:|---:|
| scan | 16,919 | 14,803 | 5,933 | 37,655 |
| states | 17,726 | 16,629 | 5,933 | 40,288 |

全量脚本增加 2,633 B。逐文件以 Node Brotli 质量 5 离线压缩，合计由 13,666 B 增至 14,245 B，增加 579 B。本机脚本路由直接发送原文。压缩数字仅用于估计，不含 HTTP 报头，未在远端部署或测量。

## 全程开启的独立计时

[独立报告](../reports/tes4-1.0.228-cb6aa2fb/refscan-states-time-1920x1080-ec00c32b8cf3-local.json)在进入转镜之前激活状态批处理，关闭逐帧切换和 V8 跟踪。60.046 秒、1,996 个 Present 间隔，平均 **33.24 FPS**。两个 30 秒窗口内最差滑动 10 秒分别为 32.4 和 33.0 FPS。未计算跨检查点的滑动窗口。音乐最低提前量 2,694 ms，最长读取 60 ms，欠载 0。未进行扬声器听感检查。

| 窗口 | 每帧状态提交 | 每帧外层轮询 | 每帧逻辑步 | P95 ms | P99 ms | 最慢 1% FPS |
|---|---:|---:|---:|---:|---:|---:|
| 前 30 秒 | 1,653.1 | 5,682 | 67,317 | 33.9 | 42.2 | 19.75 |
| 后 30 秒 | 1,653.2 | 5,697 | 67,398 | 32.3 | 40.4 | 19.68 |

全窗仍有 1,996 个间隔超过 25 ms，86 个超过 33.3 ms，7 个超过 50 ms。最慢的第 998 帧是后窗首帧，81.2 ms，含检查点开销。全窗平均 30.083 ms，减去显式等待与让出仍有 29.789 ms，距 60 Hz 预算差 13.122 ms。剩余时间含采图、调度和抢占。排除预热及采图的 1,930 个普通间隔中，5 个超过 50 ms，扣除显式暂停后均低于或等于 50 ms。

[重排双序报告](../tools/perf/reference_tail.py)的每个间隔时，先逐帧扣除显式等待和让出，再分别求两臂 P99。正序 A / B 为 36.2 / 34.3 ms，反序 36.2 / 36.2 ms。原始 P99 两窗的收益包含暂停分布变化，不能全部归功于批处理。独立启动的帧率也不能用于直接计算净加速。保留本地开关。
