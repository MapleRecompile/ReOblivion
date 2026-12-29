# 复用上次绘制的三个编号

[可编程绘制](../web/gpu/programmable.mjs)在构造管线查询条件时，分别比较顶点着色器、原始像素着色器和顶点声明的对象身份。与最近一次选取的对象相同时，取该行已经保存的数字编号，否则查询原来的 WeakMap。每个渲染器额外保留三个最近的引用，下一次选中管线时替换，关闭时释放。管线行内的编号仍为数值，保留原有的诊断接口和桶索引。

[完整键比较](gpu-hot-path.md)依旧执行。每次绘制都按值读取混合因子、模板掩码、步幅等可变字段。特化失败时不发布新的编号对应关系。新增[失败重试测试](../tests/host/program_cache.test.mjs)分别替换这三个对象，模拟特化抛错、重试、链接等待和恢复原对象，检查原管线与新管线各自命中。

## 本机 CPU 对照

基线 `831a55e2`，Node v25.6.0。用[可编程绘制夹具](../tools/perf/program_pass.mjs)按[室外匿名管线编号和采样器数量](../tests/perf/fixtures/program_walk.json)回放 30,377 次绘制，批次长度 10。每进程预热 3 次，交替测量 13 轮，每个实现取 CPU 时间中位数再配对。每组正反加载顺序各半。两侧校验和、各类命令次数、上传及渲染器统计一致。表中三列中位数分别计算。

| 输入 | 基线 ms | 复用 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 室外顺序，第一轮 | 18.864 | 18.694 | −2.48% | 5/8 |
| 室外顺序，第二轮 | 18.261 | 17.719 | −3.95% | 6/8 |
| 变化采样器，第一轮 | 19.363 | 18.541 | −4.77% | 5/6 |
| 变化采样器，第二轮 | 18.659 | 18.317 | −2.24% | 6/6 |
| 256 种管线逐条切换，5,300 次绘制 | 3.392 | 3.312 | −3.10% | 6/6 |

回放只记录管线编号与采样器数量，使用模拟 GPU、合成常量及材质。夹具共享顶点着色器和声明，像素着色器按采样器数量共享。真实对象命中率未知，不能按这些比例预测游戏帧率。逐次替换全部三个对象时仍要查三次 WeakMap。

复测时以本次提交为当前工作树，前两项各重复 8 和 6 次，每次交换前两个路径。第三项用 `10 4 1 256` 替换编号回放的两个参数。

```sh
base=$(mktemp -d)
git archive 831a55e2 web/gpu tools/perf/program_pass.mjs tools/perf/program_fixture.mjs | tar -x -C "$base"
node "$base/tools/perf/program_pass.mjs" "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands
node "$base/tools/perf/program_pass.mjs" "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands --vary-samplers
node --test tests/host/{program_cache,programmable,trace_program}.test.mjs tests/perf/program_uniforms.test.mjs
```

结束后清理本次创建的 `$base` 目录。
