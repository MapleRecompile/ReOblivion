# 控制转镜测试前的步行距离

[较早的短视距测试](reduced-graphics.md#短视距)中，两个档位都保持前进键 24 帧。短视距帧率较高，按键生效时间变短，角色少走了约 31 个游戏单位。开始转镜时水平位置偏差 30.27，超过项目的 10 单位容差。附近遮挡、淡出和绘制工作量会随位置变化。

## 方法

[计时工具](../tools/perf/approach.py)只修改临时测试页面。使用同一室外存档，从首个有效场景画面开始，按每 50 ms 一个期限恢复游戏循环。每个期限都相对同一个起点计算。如某帧迟到，后续只等剩余时间。保持浏览器时钟、游戏计时器、音频时钟和输入处理逻辑不变。

- 起点为第 0 帧。第 8 帧按下前进键，第 32 帧松开。仍核验 24 个连续输入轮询，禁止中途丢失输入。
- 共记录第 0 至 36 帧的 37 个恢复时刻，单位为微秒。第 8 至 32 帧的恢复时刻差用于核对节奏。它和实际按键事件的时间可能有细小差异。
- 解除等待后仍有 16 帧用于角色停稳。随后的 120 秒只执行原有转镜脚本，包含首帧、窗口边界和所有长帧。无需改变试玩器。
- [对照工具](../tools/perf/camera_match.py)先核对浏览器、分辨率、存档摘要、输入帧、场景、时间窗、相机朝向和画面检查结果。两轮需要采用相同的步行计时方式。入场和各次转镜检查点水平偏差必须全部小于 10 才报告时长和帧率差值。该条件只限制相机偏差，无法保证每帧都看见相同内容。

## 120 秒实测

同一套 1.0.228 室外存档，1080p，HeadlessChrome 159，`76eefdad55d6` 精简冷入口版，锁缓存、合并提交和异步音乐开启。原画质与短视距各一次独立运行。两轮起点完全相同。短视距关闭高草、水面反射、远景建筑和远景树木，物体淡出倍数降到 1，地形保留。测试页面用一次性 INI 读取覆盖，试玩入口见[画质选项](reduced-graphics.md#短视距)。

| 步行阶段 | 原画质 | 短视距 |
| --- | ---: | ---: |
| 第 8 至 32 帧恢复时刻差 ms | 1,218.9 | 1,202.5 |
| 最大迟到 ms | 20.9 | 11.6 |
| 沿朝向前进距离 | 113.137 | 112.234 |
| 停稳后的 X | 47,161.984 | 47,159.309 |
| 停稳后的 Y | 83,045.562 | 83,043.172 |

五个转镜检查点的朝向分别一致，水平偏差均为 **3.59** 个单位，满足原有容差。保留原有未限速测试的全部记录。步行距离和计时条件与旧测试不同，以下只比较两份新报告。

| 画质 | 间隔 | 平均 FPS | 最慢 1% FPS | 平均 ms | P95 ms | P99 ms | 超 50 ms | 超 100 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [原画质](../reports/tes4-1.0.228-cb6aa2fb/approach-control-120s-1920x1080-76eefdad55d6-local.json) | 4,208 | 35.05 | 16.04 | 28.53 | 32.60 | 40.60 | 19 | 3 | 252.50 |
| [短视距](../reports/tes4-1.0.228-cb6aa2fb/approach-distance-120s-1920x1080-76eefdad55d6-local.json) | 6,336 | 52.79 | 22.24 | 18.94 | 20.60 | 28.50 | 16 | 1 | 263.90 |

短视距平均每帧绘制 362.80 次，原画质为 844.62 次。平均帧耗相差 9.59 ms。短视距下仍有 6,320 个间隔超过 16.67 ms。即使算术上扣掉显式等待和主动让出，平均每帧还需节省约 2.06 ms 才到 60 FPS。两轮最长帧分别出现在第 100.84 和 102.50 秒，对应 231,501 和 257,491 次锁缓存命中。减少绘制量未消除这一尖峰。

两轮音乐最低提前量均为 2,678 ms，欠载 0，未试听。转镜期间原画质与短视距分别收到 13,303,808 和 15,335,424 B 资源页。其中音乐均为 2,883,584 B，差异来自音效页。单帧收页峰值分别为 512 和 640 KiB。这里统计的是游戏 Worker 的收页，不能据此估算 R2 线上带宽。未部署到外部服务。

## 复测

按[冷入口构建说明](cold-spike.md#本机复现)准备精简引擎和独立测试存档。使用两个未占用的输出文件，依次运行，避免在计时窗口内并行压测。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/approach-control.json --sha256 76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822 --seconds 120 --preset control
.venv/bin/python -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/approach-distance.json --sha256 76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822 --seconds 120 --preset distance
.venv/bin/python -B -m tools.perf.camera_match build/approach-control.json build/approach-distance.json
.venv/bin/python -B -m unittest tests.test_approach tests.test_camera_match tests.test_approach_records
```

## 连续十秒与稳定性

[稳定性复核](../tools/perf/stability.py)拼接整轮所有帧间隔。使用与浏览器 `frameMetrics` 一致的滑动窗口规则，计入窗口结束时刻的帧，排除起点帧。仅当起点越过一个帧时刻时，窗口内的帧数才可能减少。因而只需检查从第 0 帧和各帧时刻开始、仍有完整 10 秒的窗口。

逐帧记录按微秒向上取整。把每帧都取记录值可得最低速率的下界，每帧都减 1 微秒可得上界。固定从第 i 帧开始，延长各间隔只会让接下来 10 秒容纳的帧数减少或不变，还可能增加满足剩余时间要求的起点数。工具会先用每个独立 30 秒窗口的浏览器实际值核对两个边界。若数值精度不足以判断目标是否达到，输出 `uncertain`。

| 整轮指标 | 目标 | 原画质 | 短视距 |
| --- | ---: | ---: | ---: |
| 平均 FPS | ≥ 59.4 | 35.05 | 52.79 |
| 最低连续 10 秒 FPS | ≥ 59 | 32.5 | 51.2 |
| P99 帧耗 ms | ≤ 18 | 40.60 | 28.50 |
| 最慢 1% FPS | ≥ 55 | 16.04 | 22.24 |

两份记录的最低连续 10 秒速率上下界分别相等。取整后的下界窗口分别始于约 51.32、52.15 秒，均跨过 60 秒检查点。只在四个 30 秒窗口内分别找最低值会得到 33.3 和 51.7 FPS。两轮的四项指标均未达标，仅针对这个室外场景。该工具不替代正式的多路线、重复测量及软硬件环境核对。

```sh
.venv/bin/python -B -m tools.perf.stability reports/tes4-1.0.228-cb6aa2fb/approach-control-120s-1920x1080-76eefdad55d6-local.json reports/tes4-1.0.228-cb6aa2fb/approach-distance-120s-1920x1080-76eefdad55d6-local.json
.venv/bin/python -B -m unittest tests.test_stability
```
