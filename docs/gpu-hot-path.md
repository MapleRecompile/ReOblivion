# WebGPU 可编程绘制的 CPU 准备时间

[室外 Chrome 分项记录](../reports/tes4-1.0.228-cb6aa2fb/walk-costs.json)的抽样段每间隔约 719 次绘制，绘制后端同步工作约 4.69 ms。这里单独复测 [WebGPU JS 模块](../web/gpu/programmable.mjs)中的准备工作。[原有夹具](../tools/perf/program_fixture.mjs)提供模拟设备，使用[室外记录](../tests/perf/fixtures/program_walk.json)中 30,377 次绘制的管线编号顺序和采样器数量。常量值、材质、顶点偏移和状态描述符为合成数据。所有管线已经预热，约每十次绘制主动提交一次。

## 重用浮点常量的源视图

每条管线的顶点和像素阶段各自记录浮点源数组和本次需要的前缀视图。在源数组或有效长度改变时重建视图，原地修改时继续读取当前字节。每次仍复制到暂存区，随后按原顺序处理着色器默认值、视口、透明度和采样偏置。动态偏移计算、缓冲复用、容量回绕与提交顺序保持原样。源数组每次都会重新检查容量。

Node v25.6.0，每个进程对两个版本交替预热三轮、计时十三轮，取各版本墙钟中位数，再取各进程结果和耗时比的中位数。两个版本的加载顺序正反各半。同机有其他任务，耗时有波动。以 b7d6676 为基线，临时目录只需解开 web/gpu。

```sh
base=$(mktemp -d)
git archive b7d6676 web/gpu | tar -x -C "$base"
prefix=$(mktemp -d)
git archive 2fd6b22 web/gpu | tar -x -C "$prefix"
for i in 1 2 3 4; do
  node tools/perf/program_pass.mjs "$base" "$prefix" 10 @tests/perf/fixtures/program_walk.json
  node tools/perf/program_pass.mjs "$prefix" "$base" 10 @tests/perf/fixtures/program_walk.json
done
node --test tests/host/{program_cache,programmable,d3d_shader,d3d9}.test.mjs
```

| 顺序 | 每轮绘制 | 旧 ms | 新 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|---:|
| 室外编号顺序 | 30,377 | 24.336 | 22.311 | −7.7% | 8/8 |
| 每条切换，256 种管线，4 个采样器 | 5,300 | 4.438 | 4.126 | −7.5% | 5/6 |

第二行将最后两个参数替换为 `10 4 1 256`，正反各三次。室外顺序每轮两侧都是 5,203 次管线设置、30,377 次绑定组设置和绘制、15,205 次顶点缓冲设置、3,066 次索引缓冲设置、视口设置、上传和提交。校验统计和、绘制计数和渲染器统计一致。100 项定向测试通过，覆盖非零字节偏移、同一缓冲上的不同数组视图、原地覆盖、区域变化、整批越界拒绝与动态上传快照。

模拟设备每 44 个间隔节省约 2.03 ms，粗略折合每间隔 0.046 ms。没有计入真实 WebGPU 调用、GPU 执行和完整游戏帧，不能用这个百分比缩放 Chrome 的后端耗时。

## 比较最近一次使用的管线

每次绘制按值记录着色器、顶点声明、输入格式、深度、混合、模板及其他状态。首先与上一个管线描述符逐项比较。只有全部字段相同才复用上次查询到的行。若不同，仍用数字字段选取 512 个桶之一，再逐项比较，保留 256 条全局先进先出上限。模板引用值继续在绘制时动态设置。管线尚在编译或链接失败时，同一行内的待定和错误状态仍然生效。

使用上节的 `$prefix` 作为基线，当前工作树作为候选。沿用相同的两个加载次序，三种参数都跑八次。最后一列使用舍入前的每进程中位数计算。

| 顺序 | 末尾参数 | 旧 ms | 新 ms | 配对墙钟变化 | 更快进程 |
|---|---|---:|---:|---:|---:|
| 室外编号顺序 | `10 @tests/perf/fixtures/program_walk.json` | 24.289 | 22.969 | −5.2% | 7/8 |
| 每条切换，256 种 | `10 4 1 256` | 4.228 | 3.957 | −6.0% | 8/8 |
| 每条切换，8 种 | `10 4 1 8` | 5.006 | 4.889 | −3.6% | 6/8 |

在临时副本中将夹具时钟换成 Node 当前线程的 CPU 时间，另外复测室外顺序。保持当前候选，分别与 2fd6b22 和最初的 b7d6676 比较。每轮保持相同的预热和交错次序。

```sh
cp tools/perf/program_pass.mjs "$base/"
sed 's/performance.now()/cpuNow()/g' tools/perf/program_fixture.mjs > "$base/program_fixture.mjs"
cat >> "$base/program_fixture.mjs" <<'JS'
function cpuNow() {
  const t=process.threadCpuUsage();
  return (t.user+t.system)/1000;
}
JS
for old in "$prefix" "$base"; do
  for i in 1 2 3 4; do
    node "$base/program_pass.mjs" "$old" . 10 @tests/perf/fixtures/program_walk.json
    node "$base/program_pass.mjs" . "$old" 10 @tests/perf/fixtures/program_walk.json
  done
done
```

| 基线 | 旧 CPU ms | 新 CPU ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 已重用浮点源视图 | 24.780 | 23.210 | −3.5% | 8/8 |
| 两项改动前 | 28.274 | 23.167 | −14.9% | 8/8 |

合并对照粗略折算约 0.116 ms/间隔。耗时绝对值受同时运行的其他任务影响，应比较同一组内的数据。另一次临时逐项检查记录模拟设备的通道命令名、参数、对象编号、动态偏移、上传范围和每次上传的实际字节。三版共用相同的 30,377 次绘制顺序，逐版记录的 96,493 条命令和 33,050,416 字节上传内容完全一致。未检查 GPU 像素。103 项定向测试通过。新增用例逐项改变管线字段并恢复，检查着色器特化失败、异步链接重试和原地更新的混合及模板状态。原有用例继续覆盖同桶冲突与淘汰。复现后可移除由本页 `mktemp` 创建的 `$base` 和 `$prefix`。
