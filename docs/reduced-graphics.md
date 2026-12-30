# 试玩器的简化画质实验记录

> 以下启动命令和数据记录早期性能实验。当前试玩器忽略这三个画质参数，按[个人设置](play-settings.md)运行。

在同一室外存档的 1080p 转镜测试中，简化画质这轮平均 **41.67 FPS**，原画质这轮为 **34.72 FPS**。两轮都出现了 17 个超过 50 ms 的间隔，简化画质这轮最长停顿达 256.70 ms。**尚未达到稳定 60 FPS。**

## 开启与回退

按 [README 的本机交互试玩说明](../README.md#本机交互试玩)准备好构建和 emsdk，在仓库根目录运行下面的命令。简化画质默认关闭，可单独给 `play_compact` 加上 `--reduced-graphics`。下面同时选用本次测量所用的[精简冷入口引擎](cold-spike.md)和音频、绘制选项。

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --cold-spike --lean-engine --budget balanced --reduced-graphics
```

打开终端显示的试玩地址，页面顶部应显示「简化画质」。回退时停止本地服务，去掉 `--reduced-graphics` 重新启动，再重新载入页面。无需删除浏览器数据或更换存档。该开关不改变分辨率。

## 哪些设置只在本次生效

[个人 INI 服务](../web/vfs/profile.mjs)只调整个人 `Oblivion.ini` 里已有的三项。游戏首次读取时使用下表的值。

| 节 | 键 | 本次试玩的初始值 | 画面变化 |
| --- | --- | --- | --- |
| Display | `bDoTallGrassEffect` | 0 | 关闭高草效果 |
| Water | `bUseWaterReflections` | 0 | 关闭水面反射 |
| LOD | `fLODFadeOutMultObjects` | 大于 3 时降至 3.0000 | 远处物体可能更早淡出 |

原来的物体淡出倍数等于或低于 3 时保留原值。缺失的键继续使用游戏提供的默认值。安装目录下的 INI、原始模板、Mod 配置指纹和存档位置不变。

游戏在运行期间成功写入这三项后，本次读取会得到新值，即使新倍数高于 3。写入其他设置时仍会保存到当前个人配置，保存的字节保留这三项原来的值。例如，原倍数为 5，本次启动读到 3，游戏内调成 4 后本次读到 4。即使此时另存其他选项，关闭简化画质重启后仍读到 5。

## 两轮 120 秒室外转镜

[原画质记录](../reports/tes4-1.0.228-cb6aa2fb/cold-spike-lean-120s-1920x1080-76eefdad55d6-local.json)与[简化画质记录](../reports/tes4-1.0.228-cb6aa2fb/reduced-120s-1920x1080-76eefdad55d6-local.json)均使用原版 1.0.228、HeadlessChrome 159 和 1920×1080。主 Wasm 摘要前缀为 `76eefdad55d6`，辅助模块为 `b052af1bc694`。两轮均开启锁缓存、渲染通道合并和异步音乐首包。

测量使用 [opt_soak](../tools/perf/opt_soak.py) 的 `--preset control` 与 `--preset combined`。测试工具在一次性个人配置的读取环节注入固定值，三项各读取一次、写入零次，实际读值分别为 `1 / 1 / 5.0000` 和 `0 / 0 / 3.0000`。这两份记录衡量的是这组读值下的表现。实际试玩使用 `--reduced-graphics`，还需处理已有低值和会话写入，这些行为由[个人配置测试](../tests/vfs/profile.mjs)覆盖。

两轮使用相同存档和移动输入帧。起始及每 30 秒的检查点朝向逐一相同。由于移动受经过时间影响，转镜起点的水平位置相差 8.19 个游戏单位，随后四个检查点均相差 4.02，低于验收阈值 10。每档只有一次独立运行，视野和工作量可能有差异。

以下统计取自 `summary.frames` 的 `all`，保留每个窗口开头的帧和所有长帧。FPS 按相邻 Present 间隔数除以总秒数计算。整轮百分位合并所有间隔后重新排序。最慢 1% FPS 使用最慢 1% 间隔的平均时长换算，样本数向上取整。

| 时段 | 画质 | 间隔数 | FPS | P95 ms | P99 ms | 最慢 1% FPS | 超 50 ms | 最长 ms | 收到的资源页字节 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0–30 秒 | 原画质 | 1,026 | 34.16 | 32.10 | 44.00 | 16.92 | 7 | 78.80 | 5,373,952 |
| 0–30 秒 | 简化 | 1,202 | 40.01 | 27.80 | 36.80 | 20.25 | 5 | 79.40 | 5,373,952 |
| 30–60 秒 | 原画质 | 1,048 | 34.92 | 31.10 | 39.30 | 20.38 | 3 | 79.10 | 4,456,448 |
| 30–60 秒 | 简化 | 1,231 | 41.05 | 26.90 | 35.40 | 21.72 | 3 | 77.70 | 3,801,088 |
| 60–90 秒 | 原画质 | 1,044 | 34.81 | 31.60 | 37.20 | 20.35 | 4 | 85.70 | 2,883,584 |
| 60–90 秒 | 简化 | 1,309 | 43.62 | 25.10 | 31.40 | 24.01 | 3 | 82.30 | 2,621,440 |
| 90–120 秒 | 原画质 | 1,049 | 34.98 | 30.80 | 37.40 | 15.66 | 3 | 239.90 | 1,507,328 |
| 90–120 秒 | 简化 | 1,260 | 41.99 | 25.90 | 32.70 | 16.17 | 6 | 256.70 | 1,769,472 |
| 全程 | 原画质 | 4,167 | 34.72 | 31.60 | 38.60 | 17.74 | 17 | 239.90 | 14,221,312 |
| 全程 | 简化 | 5,002 | 41.67 | 26.70 | 34.20 | 19.76 | 17 | 256.70 | 13,565,952 |

平均间隔由 28.81 ms 降到 24.00 ms，每帧可编程绘制次数由约 843 次降到 608 次。两轮所有间隔都超过 16.67 ms，各有一次超过 100 ms，均发生在最后一个窗口。

表中末列是转镜期间客体收到的资源页字节，排除 Continue 和转镜前的预热。两轮音乐页均为 2,883,584 字节，音效页分别为 11,337,728 和 10,682,368 字节。差额来自音效页。该计数不能直接换算为压缩后的网络流量或 R2 带宽收益。

两轮音频时钟均以 44.1 kHz 运行，记录到循环环境音和非零音乐解码，各异步启动音乐两次，缓冲欠载均为零。音乐最低提前量分别为 2,697 ms 和 2,700 ms。自动检查没有验证实际听感。

## 短视距

[统一步行节奏的复测](approach.md)已将原画质与短视距的最大水平偏差从 30.27 降至 3.59。新一组原画质 35.05 FPS，短视距 52.79 FPS，最慢 1% 分别为 16.04 和 22.24 FPS。下面保留此前未控制步行节奏的独立运行记录。

想进一步减少场景绘制，可把 `--reduced-graphics` **替换为** `--short-distance`。两项互斥，默认都关闭。网页顶部会显示「短视距」。这个档位继续关闭高草和水面反射，将物体淡出倍数初始上限降到 1.0000，并把已有的 `[LOD]` 节中的 `bDisplayLODBuildings` 和 `bDisplayLODTrees` 置零。远处树木和建筑会消失，靠近时才出现。保留地形，不改活动区域大小或角色可见性设置。上述五键同样遵守仅本次生效、较小倍数保留和游戏内写入优先的规则。

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --cold-spike --lean-engine --budget balanced --short-distance
```

[独立运行](../reports/tes4-1.0.228-cb6aa2fb/distance-120s-1920x1080-76eefdad55d6-local.json)使用相同引擎、存档、分辨率与 24 帧按键输入，依旧通过一次性个人 INI 测试钩子覆盖五项。游戏实际读到了这五个值。短视距下前进 61.306 单位，原画质下前进 92.010 单位。五次观测的朝向一致，水平位置偏差为 30.27，超过 10 单位容差。**这次只报告独立运行的结果，不作同位置配对。**

| 120 秒完整间隔 | 平均 FPS | 最慢 1% FPS | 平均 ms | P95 ms | P99 ms | 超 16.67 ms | 超 50 ms | 最长 ms |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 6,398 | 53.30 | 20.68 | 18.76 | 20.90 | 29.60 | 6,010 | 22 | 256.60 |

每帧平均 367.44 次绘制。最长帧在第 103.42 秒，绘制 380 次，锁缓存命中 236,886 次。即便扣掉全部显式等待和主动让出，平均帧耗仍比 60 FPS 所需预算多 1.87 ms。音乐异步起播 3 次，最低提前量 2,704 ms，欠载 0。游戏 Worker 共收到 14,538,167 字节的资源页，含音效 11,665,408 字节和音乐 2,872,759 字节。没有看到稳定减少传输量的证据。

复测沿用[精简冷入口构建步骤](cold-spike.md#本机复现)，测试输出路径需为空。将最后一个参数改为 `combined` 可单独复测简化画质，改成 `control` 可测原画质。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.opt_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/short-distance-trial.json --sha256 76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822 --seconds 120 --preset distance
```

## 简化光照

在本地试玩命令后加 `--reduced-lighting`，可独立使用，也可与短视距叠加。它仅在本次启动时把个人 INI 中已有的三项初始值设为 0。它们分别是 `[Display]` 的 `bDoCanopyShadowPass`、`bDoSpecularPass` 和 `[Water]` 的 `bUseWaterDepth`。树冠阴影、镜面高光和水深效果会改变。它保留远景地形，不替换着色器。保存其他设置时不会把这三个临时值写回。去掉选项再启动即可恢复个人设置。

下表比较 1.0.228 的两次 1080p 户外转镜，各 120 秒。均使用短视距、后台寻路、异步音乐、合并渲染通道和精简引擎，未开启音乐页恢复优先级。五处观测的水平位置最大相差 1.31 个单位。两次采集时间和宿主代码版本不同，帧率差仅供参考。

| 设置 | 绘制次数/帧 | 常量上传字节/帧 | 平均 FPS | 最慢 1% FPS | P95 / P99 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [短视距](../reports/tes4-1.0.228-cb6aa2fb/path-phases-1-distance-120s-1920x1080-76eefdad55d6-local.json) | 362.35 | 397,865 | 48.79 | 20.81 | 25.0 / 32.5 | 143.2 |
| [再加简化光照](../reports/tes4-1.0.228-cb6aa2fb/path-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json) | 307.57 | 260,035 | 51.48 | 21.41 | 22.7 / 31.2 | 143.5 |

每帧绘制减少约 15%，常量上传减少约 35%。简化光照后最慢十秒为 48.5 FPS，6,179 帧中仍有 6,154 帧超过 16.67 ms，超 100 ms 的帧从 1 次增至 3 次。两次音乐最低提前量分别为 2,677 和 2,699 ms，均未报告欠载。游戏 Worker 收到的资源页分别为 14,286,848 和 15,400,960 字节，这项统计不能代表 R2 网络流量。

复测使用[精简引擎](cold-spike.md#本机复现)，把 `--build` 指向实际构建目录。可从 `--effects` 后删去其中一两项，单独测量各项影响。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.view_trial --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --phases --effects canopy specular waterDepth --output build/lighting.json
.venv/bin/python -B -m unittest tests.test_view_trial tests.test_play_compact
```

## 离线复核

可在仓库根目录运行[报告核对测试](../tests/test_reduced_records.py)与个人配置测试，无需重新启动浏览器。

```sh
.venv/bin/python -B -m unittest tests.test_reduced_records tests.test_distance_records
node --test tests/vfs/profile.mjs
```

## 资源页与普通帧的超时量

[按资源页拆分的测试](../tests/test_frame_budget.py)先校验逐帧记录和配置，按 Present 编号连接稀疏资源页记录，再计算每一帧超出 1/60 秒的时间。短帧不抵消长帧。每帧扣除的显式等待和主动让出最多等于该帧的超时。下表最后一列取未接收资源页、耗时不超过 50 ms 的帧，计算扣除上述暂停后仍超时的合计占全部原始超时的比例。

| 1080p 转镜 120 秒 | 收页帧 / 总帧数 | 总超时 ms | 无页普通帧剩余超时 ms | 占比 |
| --- | ---: | ---: | ---: | ---: |
| [短视距加简化光照](../reports/tes4-1.0.228-cb6aa2fb/path-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json) | 82 / 6,179 | 17,053.41 | 14,516.85 | 85.13% |
| [相同设置交替测试 D3D9 传参](../reports/tes4-1.0.228-cb6aa2fb/setter-pair-lighting-120s-1920x1080-76eefdad55d6-local.json) | 79 / 5,952 | 20,832.69 | 17,308.05 | 83.08% |

即使按算术扣除所有帧的显式等待和让出，两轮平均帧时间仍比目标多 2.50 和 3.21 ms。应优先减少普通帧重复执行的工作，同时单独追踪尖峰。无页仅表示该间隔游戏 Worker 没有收到新页，期间可以有在途请求或异步解码。这个分组不能判定 GPU、主线程和其他 Worker 各自耗时，也不能估计网络带宽峰值。网络侧需另看[按请求发起时间统计的滑动窗口](audio-window.md#试玩器压缩引擎与音效页联测)。

```sh
.venv/bin/python -B -m unittest tests.test_frame_budget
```

## 简化光照与音乐恢复联测

1.0.228、1920×1080、本机无头 Chrome，先按统一步行节奏进场，再计 120 秒转镜。两次都使用短视距、简化光照、后台寻路、异步音乐、精简冷入口、锁缓存和合并通道，五处水平位置最大偏差 4.305 个单位。后一次加入音乐页到达时的任务优先级恢复，宿主也包含新的缓冲槽、视口、纹理跟踪和音效转换。两次来自独立进程，无法据此拆分各项改动的收益。

| 启动设置 | 平均 FPS | 最差十秒 FPS | 最慢 1% FPS | P95 / P99 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| [先前光照测试](../reports/tes4-1.0.228-cb6aa2fb/path-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json) | 51.48 | 48.5 | 21.41 | 22.70 / 31.20 | 143.5 |
| [合并测试](../reports/tes4-1.0.228-cb6aa2fb/path-resume-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json) | 58.02 | 54.9 | 23.49 | 19.40 / 29.30 | 134.2 |

四个 30 秒窗口为 56.09、58.33、58.70 和 58.95 FPS。6,964 帧中有 3,788 帧超过 16.67 ms，19 帧超过 50 ms，全部四项[稳定性指标](../tools/perf/stability.py)均未通过。逐帧扣除显式等待和让出后，平均仍需 17.03 ms。两个超过 100 ms 的间隔来源不同。

- 第 5,010 帧 101.3 ms，显式等待 81.4 ms，收到 393,216 B 音效页。主线程两次较长的 `ReadFile` 唤醒分别为 65.1 和 14.1 ms。
- 第 5,932 帧 134.2 ms，未收页、显式等待为零，提交 170 次，进入一次后台搜索。该帧仍需单独优化游戏逻辑。

两次均在 44 帧收到了音乐页，这些帧中让出时间超过 20 ms 的由 5 帧变为 2 帧，最长从 55.7 ms 降至 25.9 ms。后一次音乐最低提前量为 2,688 ms，未报告欠载，未试听。游戏 Worker 在计时段共收到音效 10,944,512 B、音乐 2,872,759 B。未模拟公网延迟或 R2 流量。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_resume --reduced-lighting --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/lighting-resume.json
.venv/bin/python -B -m unittest tests.test_path_resume
```
