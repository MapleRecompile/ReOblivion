# 按纹理槽复用 WebGPU 视图与采样器

[原画质实测](../reports/tes4-1.0.228-cb6aa2fb/sampler-pair-1920x1080-76eefdad55d6-local.json)的两种帧序列没有一致收益。**保持试玩版渲染路径不变。**

## 试验

[候选补丁](../tools/perf/draw_hot.patch)为每个采样位置保留上次解析的视图和采样器。视图要核对纹理对象、LOD、立方体布局和是否只使用一个 mip 层。采样器另行比较寻址与过滤设置。纹理改变时仍可重用原采样器，偏置继续通过 uniform 更新。提交后清除视图引用，资源登记、绑定组、状态切换与实际绘制照常进行。

[搭建脚本](../tools/perf/sampler_pair.py)只给一次性测试页面的模块副本打补丁。A 使用原查找逻辑，B 使用按位置复用的逻辑。两者共用普通缓存，切换只在 Present 和窗口结算之后发生。每个 B 帧都核对完成的绘制数。仅在视图和采样器都跳过原查找时计作一次命中。只有 B 采集逐槽计数，结果包含这部分开销。

## 1080p 室外转镜

原版 1.0.228，精简冷入口版，锁缓存、合并提交、异步音乐首包开启。每窗 30 秒，丢弃前 32 帧及最后不足 8 帧的组。每组分别对 A、B 四帧求均值，再对各组差值取中位数。正值表示 B 更快。余量一列扣除了显式等待与主动让出。

| 顺序 | 每侧帧数 | B 更快组 | B 绘制数 | 双命中 / 槽数 | A − B ms | 余量 A − B ms | P99 A / B ms | 最慢 1% A / B FPS |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 516 | 50 / 129 | 429,787 | 668,525 / 1,148,707 | −0.175 | −0.175 | 37.8 / 37.5 | 22.72 / 22.08 |
| BAABABBA | 536 | 75 / 134 | 448,583 | 694,501 / 1,193,399 | 0.075 | 0.075 | 37.5 / 37.5 | 20.99 / 21.69 |

双命中率都约 58.2%。[受控测试](../tests/perf/draw_hot.test.mjs)中，9 次相同双槽绘制的视图和采样器查询分别从 18 次降到 2 次。真实场景仍需要逐槽比较，实际耗时应以整帧对照为准。音乐欠载 0，缓冲最低提前量 2,680 ms。未做听感验收。转镜期间游戏 Worker 收页峰值 576 KiB，仅反映游戏端接收时间。

## 复测

沿用[精简冷入口的构建和存档](cold-spike.md#本机复现)，给输出文件选一个未占用的路径。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/sampler-trial.json --sha256 76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822 --mode sampler
node --test tests/perf/draw_hot.test.mjs
.venv/bin/python -B -m unittest tests.test_locked_pair tests.test_sampler_records
```
