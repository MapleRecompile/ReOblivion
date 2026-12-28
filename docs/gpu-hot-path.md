# WebGPU 可编程绘制的 CPU 准备时间

[室外 Chrome 分项记录](../reports/tes4-1.0.228-cb6aa2fb/walk-costs.json)的抽样段每间隔约 719 次绘制，绘制后端同步工作约 4.69 ms。这里单独复测 [WebGPU JS 模块](../web/gpu/programmable.mjs)中的准备工作。[原有夹具](../tools/perf/program_fixture.mjs)提供模拟设备，使用[室外记录](../tests/perf/fixtures/program_walk.json)中 30,377 次绘制的管线编号顺序和采样器数量。常量值、材质、顶点偏移和状态描述符为合成数据。所有管线已经预热，约每十次绘制主动提交一次。

## 重用浮点常量的源视图

每条管线的顶点和像素阶段各自记录浮点源数组和本次需要的前缀视图。在源数组或有效长度改变时重建视图，原地修改时继续读取当前字节。每次仍复制到暂存区，随后按原顺序处理着色器默认值、视口、透明度和采样偏置。动态偏移计算、缓冲复用、容量回绕与提交顺序保持原样。源数组每次都会重新检查容量。

Node v25.6.0，每个进程对两个版本交替预热三轮、计时十三轮，取各版本墙钟中位数，再取各进程结果和耗时比的中位数。两个版本的加载顺序正反各半。同机有其他任务，耗时有波动。以 b7d6676 为基线，临时目录只需解开 web/gpu。

```sh
base=$(mktemp -d)
git archive b7d6676 web/gpu | tar -x -C "$base"
for i in 1 2 3 4; do
  node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json
  node tools/perf/program_pass.mjs . "$base" 10 @tests/perf/fixtures/program_walk.json
done
node --test tests/host/{program_cache,programmable,d3d_shader,d3d9}.test.mjs
```

| 顺序 | 每轮绘制 | 旧 ms | 新 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|---:|
| 室外编号顺序 | 30,377 | 24.336 | 22.311 | −7.7% | 8/8 |
| 每条切换，256 种管线，4 个采样器 | 5,300 | 4.438 | 4.126 | −7.5% | 5/6 |

第二行将最后两个参数替换为 `10 4 1 256`，正反各三次。室外顺序每轮两侧都是 5,203 次管线设置、30,377 次绑定组设置和绘制、15,205 次顶点缓冲设置、3,066 次索引缓冲设置、视口设置、上传和提交。校验统计和、绘制计数和渲染器统计一致。100 项定向测试通过，覆盖非零字节偏移、同一缓冲上的不同数组视图、原地覆盖、区域变化、整批越界拒绝与动态上传快照。

模拟设备每 44 个间隔节省约 2.03 ms，粗略折合每间隔 0.046 ms。没有计入真实 WebGPU 调用、GPU 执行和完整游戏帧，不能用这个百分比缩放 Chrome 的后端耗时。
