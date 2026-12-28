# 可编程绘制的采样器与缓冲引用

[渲染器](../web/gpu/programmable.mjs)按 U、V 寻址方式选取 9 个数组之一。每个数组用 min、mag、mip 三个过滤位选取最多 8 个采样器，实际遇到时才创建。未识别的寻址模式仍经原有的 Map 查找，并将原值交给设备。过滤规则保持原样。禁用 mip 和最近邻 mip 可使用同一个采样器，前者只绑定单级视图。

同一渲染通道内，已绑定的主顶点和索引缓冲已经登记在资源集合里。只有底层 GPUBuffer 改变时才再次登记这两个缓冲。换出的资源保留到提交，新通道从空状态开始。后续顶点流和每个纹理仍逐次登记。试验中发现仅根据绑定组身份省去纹理登记无法覆盖两个包装器共享视图的情况，放弃了该做法。

[回归](../tests/host/program_cache.test.mjs)覆盖三种寻址方式的 108 组组合、未知寻址、非标准过滤值、单级视图和多级视图、包装器原地替换缓冲、不同纹理共享模拟视图、按资源提交、通道重开、绑定组淘汰及管线淘汰。五个测试文件共 121 项通过。

## 复现

使用 Node v25.6.0，两个版本共用同一份[夹具](../tools/perf/program_fixture.mjs)，各自创建模拟设备和渲染器。每个独立进程交替预热三轮，计时十三轮。用每侧中位耗时与两者之比，再分别跨进程取中位数。正反载入各四次。命令在仓库根目录运行。

```bash
(
set -e
base=$(mktemp -d)
trap 'rm -rf -- "$base"' EXIT
git archive 4f0e42a web/gpu | tar -x -C "$base"
trace=@tests/perf/fixtures/program_walk.json
for mode in cpu varied wall
do
  flags=(--same-commands)
  if [[ $mode != wall ]]; then flags+=(--cpu); fi
  if [[ $mode == varied ]]; then flags+=(--vary-samplers); fi
  for i in 1 2 3 4
  do
    node tools/perf/program_pass.mjs "$base" . 10 "$trace" "${flags[@]}"
    node tools/perf/program_pass.mjs . "$base" 10 "$trace" "${flags[@]}"
  done
done
node --test tests/host/{program_cache,programmable,d3d_shader,d3d9,d3d_state}.test.mjs
)
```

## 结果

室外记录仅提供 30,377 次绘制的管线顺序和采样器数量。材质、常量和偏移为合成值。普通组始终使用 repeat 和线性过滤，变动组在 32 种材质与各采样器之间轮换两轴寻址、两种过滤和三种 mip 模式。所有管线提前完成链接。每十次绘制主动提交，暂存区耗尽时会额外提交。

| 回放 | 原版 ms | 优化后 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 普通组线程 CPU | 20.603 | 18.812 | −8.85% | 8/8 |
| 变动组线程 CPU | 21.141 | 19.381 | −9.40% | 8/8 |
| 普通组墙钟 | 20.764 | 18.907 | −8.93% | 8/8 |

每轮检查命令计数、校验和和渲染器统计一致。两侧均有 30,377 次绘制与绑定组设置、5,203 次管线设置、15,205 次顶点缓冲设置、3,066 次索引缓冲设置、视口设置、上传与提交。普通组线程 CPU 差值按原记录 44 个间隔平摊约 0.041 ms/间隔。测试未提交真实 WebGPU 工作，未测浏览器整帧和实际像素。

在临时代码副本上另做极端切换检查，将 `10 "$trace"` 分别替换为 `10 0 1 256` 和 `10 4 1 256`，每次绘制切换管线。每轮 5,300 次绘制，单组 6 个进程，零采样器时 CPU 中位比值降低 1.32%，5/6 更快，四采样器时降低 9.52%，6/6 更快。前一组差异很小，主要用于检查退化。

## 独立浏览器回放

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.draw_waits --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/sampler-links.json
```

[Chrome 159 室外实测](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-samplers-local.json)使用默认 `d8300c31d256`，640×480 WebGPU，本机分页、原始 Wasm。出门、自动存档、重启 Continue 和移动校验通过。持续转镜 120.099 秒共 3,418 个间隔，平均 35.137 ms，合 28.46 FPS。全部间隔超过 16.67 ms，有 40 帧超过 50 ms，6 帧超过 100 ms。两轮静音音乐缓冲欠载均为零。

| 秒 | FPS | 段内最差 10 秒 FPS | P99 ms | 1% low FPS |
|---|---:|---:|---:|---:|
| 0–30 | 29.28 | 28.7 | 45.3 | 16.91 |
| 30–60 | 27.77 | 26.8 | 62.5 | 9.22 |
| 60–90 | 28.19 | 27.4 | 52.2 | 11.73 |
| 90–120 | 28.60 | 27.9 | 46.5 | 11.45 |

第 2,940 帧最长，323.6 ms，没有异步等待或页传输，主动让出 0.4 ms。整个窗口发现 6 个未就绪管线 Promise，合计 11.8 ms，无单次超过 8 ms。[上次同路线](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-repeat-local.json)平均 28.70 FPS。不同进程的这两次结果无法证实整帧收益。保留这项有独立绘制对照和状态回归支持的 JS 优化。
