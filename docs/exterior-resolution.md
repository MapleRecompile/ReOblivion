# 室外验收分辨率

`tools.accept_exterior` 默认沿用 640×480。可选 `--resolution 1280x720` 或 `--resolution 1920x1080`。尺寸只在本次临时服务中生效。虚拟显卡保留原有模式并追加所选模式，只有个人 INI 读取时的 Display / iSize W 和 iSize H 被覆盖。不会改写镜像、试玩页、用户配置或现有数据库。其余画质项仍为默认值。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-stack-single/candidate --resolution 1280x720 --report --restart --soak-seconds 30 --poll-soak --frame-io
```

Continue 和确认框通过原有菜单对象及按钮的父级位置计算目标坐标。界面垂直坐标采用 960 个单位，水平范围跟随宽高比。出口对话框仍须对上悬停、焦点、点击和关闭事件。重启后的任务提示以实际屏幕中心为水平基准。自动化只给菜单发送相对位移，行走和镜头操作保持原值。

启动时画布尚未初始化，按请求尺寸预留读回空间。每个验收点检查颜色纹理与当前画布纹理尺寸，按 256 字节行对齐复制，跳过行尾填充再逐像素比较。单个读回缓冲上限为 56.25 MiB。720p 和 1080p 每张图分别核验 921,600 和 2,073,600 个像素。脚本仅在通过运行时、存档、移动、音频以及完整画面检查后写报告，文件名包含尺寸。

## 720p 实测

[完整记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1280x720-d8300c31d256-wakes-pages-poll-local.json)使用 Chrome 159 WebGPU 和栈合并版 `d8300c31d256`。出门与重启各五次画面校验，每张比较 921,600 个像素。首轮步行 44 个间隔为 17.03 FPS，重启读自动档后 44 个间隔为 23.49 FPS。首轮及读档期间另有编译任务，故短途数据只确认流程。

重启后单独转镜 30.046 秒，共 779 个间隔，平均 25.93 FPS、38.57 ms。P99 为 68.0 ms，最慢 233.7 ms，最慢十秒 25.5 FPS。全部间隔都超过 33.3 ms，19 个超过 50 ms，3 个超过 100 ms。三处长帧都没有记录到直接等待。全段显式等待 210.4 ms，均摊约 0.27 ms。仅减少这些等待无法接近每帧 16.67 ms。首轮与重启静音 Web Audio 的音乐欠载均为零。

## 1080p 实测

[完整记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1920x1080-d8300c31d256-wakes-pages-poll-local.json)沿用相同版本和命令，将参数改为 `--resolution 1920x1080`。出门和重启共十个画面检查点，每张比较 2,073,600 个像素。首次步行 44 个间隔为 21.30 FPS，重启后为 23.37 FPS。载入期间并行运行过回归测试，转镜前已结束。

转镜 30.062 秒，共 819 个间隔，平均 27.24 FPS、36.71 ms。P99 为 64.2 ms，最长 108.2 ms，最慢十秒 26.9 FPS。全部间隔都超过 16.67 ms。17 个超过 50 ms，2 个超过 100 ms。首次和重启的静音音乐欠载均为零。

两次高清测试各自运行于独立的 Chrome 进程，镜头轨迹、资源到达和编译时机都有差别。这次 1080p 的帧率高于 720p，不能由此推断提升分辨率可以提速。仅检验默认画质的指定尺寸，未覆盖高画质或全流程。

## 等待与每帧预算

[帧耗时分析](../tools/perf/frame_budget.py)读取含 `--frame-io` 的完整记录，按总时间和总间隔数计算。以其他工作耗时不变为前提，扣除已记录的显式等待和主动让出，将剩余时间与 60 FPS 的 16.67 ms 比较。剩余时间仍包含游戏、宿主、绘制提交和系统调度等开销，不能直接当作 CPU 时间。下表每帧时间单位为 ms。

| 尺寸 | 时长 | 实测 FPS | 每帧 | 等待 | 主动让出 | 扣除后 | 距 60 FPS 仍差 | 超过 50 ms 的帧数，扣除前 → 后 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| [640×480](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-samplers-local.json) | 120 s | 28.46 | 35.14 | 0.14 | 0.25 | 34.75 | 18.09 | 40 → 20 |
| 1280×720 | 30 s | 25.93 | 38.57 | 0.27 | 0.29 | 38.01 | 21.34 | 19 → 12 |
| 1920×1080 | 30 s | 27.24 | 36.71 | 0.26 | 0.18 | 36.27 | 19.60 | 17 → 12 |

每个超过 50 ms 的帧都有单独记录，未记录的短帧仍计入平均值。逐帧扣减使用微秒取整值，临界处可能差数微秒。等待包含不同的异步操作，主动让出可供浏览器推进其他工作，真实执行时不能假设二者可以消失。资源 Worker 的效果应另测带宽峰值、阻塞和欠载。持续帧率仍需优先降低[游戏主线程](guest-workers.md)和[热区分派](walk-cpu.md)开销。

```sh
.venv/bin/python -m tools.perf.frame_budget reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-samplers-local.json reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1280x720-d8300c31d256-wakes-pages-poll-local.json reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1920x1080-d8300c31d256-wakes-pages-poll-local.json
```
