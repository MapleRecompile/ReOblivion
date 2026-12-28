# 室外绘制的设备端 JS 耗时

[Chrome WebGPU 采样](../reports/tes4-1.0.228-cb6aa2fb/walk-chrome-cpu.json)中，100 µs 冷、暖和 173 µs 冷、暖四组的 `d3d_device.mjs` 栈顶分别有 313、297、170、164 个样本，`d3d_draw.mjs` 分别有 197、221、106、128 个样本。它们都进入四组的 JS 前十。这是 Worker 内的 CPU 采样，无法反映 GPU 执行时间。未采样时两组各 40 个间隔完成 27,301 和 27,465 次可编程绘制。

## 避免每次纹理采样扫描全部贴图层

[主机纹理实现](../web/host/d3d_texture.mjs)通过同一个 LockRect 和 UnlockRect 入口管理纹理、立方体各面和它们的表面别名。现在每份资源保存一个未解锁计数，成功上锁时加一，在对应层的锁实际清除时减一。采样、脏区更新和显存驱逐只需检查这个计数。各层的独立锁、使用区域、标志和失败重试逻辑继续生效。一次失败的上传不会提前放开资源。没有缓存采样结果，后续绘制仍会读取当前绑定、LOD 和 GPU 对象。

[小型回放](../tools/perf/draw_device.mjs)把[室外记录](../tests/perf/fixtures/program_walk.json)中的 30,377 条绘制、2,371 段状态顺序和 83,741 个采样器位置用于两套 JS 宿主。经过实际的 COM 接收者与参数读取、设备方法、着色器选择、索引绘制和纹理采样。每段开头设置一次像素着色器，每次提交累计图像数量、纹理编号、层数和 LOD，每轮检查绘制数和总和。使用合成的 64×64 纹理、顶点、着色器反射和替身显示端，无 Wasm、浏览器或 GPU 提交。记录没有逐次纹理类型和锁历史，故分别给出五种条件。

复现时在仓库根目录准备旧宿主副本。两个参数是各自包含 web 和 third_party 的根目录。下例只在临时目录内解开 JS 文件，固定候选版本以隔离后续分派优化。

```sh
base=$(mktemp -d)
candidate=$(mktemp -d)
git archive 3ebbe30 web | tar -x -C "$base"
git archive 16b5c8a web | tar -x -C "$candidate"
for root in "$base" "$candidate"; do
  mkdir -p "$root/third_party/RecompCore"
  cp -R third_party/RecompCore/web "$root/third_party/RecompCore/"
done
for i in 1 2 3 4; do
  node tools/perf/draw_device.mjs "$base" "$candidate"
  node tools/perf/draw_device.mjs "$base" "$candidate" --reverse
done
node --test tests/host/d3d{9,_state,_shader,x}.test.mjs
```

Node v25.6.0，每进程交替执行两个版本，先让两侧经历全部五种形态预热四轮，再计时 13 轮。早期只预热当前形态时，刚从空绑定切换到单层纹理的结果有明显次序偏差，故改为交错预热和计时。表内毫秒值为每 30,377 条绘制的线程 CPU 时间，先取各进程中位数再跨八个进程取中位数。变化率在每对内先除以基线，再依次取两级中位数。

| 采样条件 | 旧 ms | 新 ms | CPU 变化 | 墙钟变化 | CPU 下降进程数 |
|---|---:|---:|---:|---:|---:|
| 全空绑定 | 7.054 | 7.083 | +1.3% | +2.8% | 3/8 |
| 单层二维 | 9.300 | 9.113 | −1.7% | −0.9% | 6/8 |
| 七层二维 | 10.541 | 9.095 | −13.3% | −13.3% | 8/8 |
| 七层二维，计时前逐层锁定并解锁 | 10.646 | 9.186 | −13.3% | −13.4% | 8/8 |
| 第一槽为七层立方体，其余为七层二维 | 13.301 | 9.197 | −30.3% | −31.2% | 8/8 |

全空绑定会在读取锁数之前返回，未看到这一对照组受益。按该序列原先 44 个间隔粗略折算，七层二维节省约 0.033 ms/间隔，含立方体的合成负载约 0.093 ms/间隔。实际分布未知，未据此推断 FPS。

[设备测试](../tests/host/d3d9.test.mjs)覆盖纹理与表面别名、多个层或面同时上锁、重复失败、只读与不标脏、嵌套解锁、上传异常后重试、锁定期间绘制拒绝以及最后一次解锁后的驱逐。设备、渲染状态、着色器和 D3DX 共 82 项通过。

## 优先分派常量、纹理和采样器更新

[稳态室外采样](../reports/tes4-1.0.228-cb6aa2fb/walk-steady.json)中，30,763 次索引绘制对应 180,077 次 VS 浮点更新、78,925 次 PS 浮点更新、40,207 次纹理绑定和 39,452 次采样器写入。每次绘制前后平均有 11 次这类调用。[设备分派](../web/host/d3d_device.mjs)现在先识别这四种方法，按需取两个或三个参数。其余方法继续走完整分派。保留完整的 COM 校验、原生字节复制和设备丢失时的处理，采样器状态仍可写入。试验中，只将六个参数缩减为三个常用参数，未看到稳定收益。

小型回放的 `--updates` 选项将四种调用的总数按 30,377 次绘制缩放到 177,817、77,934、39,702 和 38,956，均匀插入同一室外顺序。VS 每 25 次使用 19 个单寄存器写入、1 个三寄存器写入和 5 个四寄存器写入，PS 使用单寄存器，近似[短写入分布](host-performance.md#短矩阵常量上传)。使用含 NaN 负载的非对齐数据，检查写后读回的原始字节。六个槽轮流重新绑定已有七层二维纹理，放大过滤在点和线性间切换，每轮检查采样器写入数。排序、地址和绑定内容为合成数据。对照组也会执行绘制、设置像素着色器和读取纹理。

复现时沿用上节的 `$candidate` 作为基线，比较版本固定在 1a5ba6a。

```sh
dispatch=$(mktemp -d)
git archive 1a5ba6a web | tar -x -C "$dispatch"
cp -R "$candidate/third_party" "$dispatch/"
for i in 1 2 3 4; do
  node tools/perf/draw_device.mjs "$candidate" "$dispatch" --updates
  node tools/perf/draw_device.mjs "$candidate" "$dispatch" --updates --reverse
done
node --test tests/host/d3d{9,_state,_shader,x}.test.mjs tests/host/com{,_frames}.test.mjs tests/host/program_cache.test.mjs
```

沿用上节的计时和统计方法。各行只改变指定的调用组，另三列变化率和进程数按成对结果分别统计。

| 每轮额外更新 | 旧 ms | 新 ms | CPU 变化 | 墙钟变化 | CPU 下降进程数 |
|---|---:|---:|---:|---:|---:|
| 无 | 9.093 | 9.120 | −0.2% | −0.2% | 4/8 |
| VS 和 PS 常量 | 28.266 | 27.620 | −2.7% | −2.8% | 8/8 |
| 纹理和采样器 | 16.751 | 16.492 | −1.7% | −1.7% | 7/8 |
| 两组均启用 | 35.989 | 34.806 | −3.8% | −4.0% | 8/8 |

混合组每 44 个间隔节省约 1.18 ms 线程 CPU 时间，粗略折算约 0.027 ms/间隔。107 项定向测试通过，包含调用栈末字节重叠、设备恢复后读回原始值和边界非法的采样器。未计入 GPU 执行和完整游戏帧。

## 可编程绘制直接检查渲染状态

[索引绘制](../web/host/d3d_draw.mjs)已用 `Uint32Array` 保存当前渲染状态。直接检查深度模式与六个不支持的开关，可以省去每次可编程绘制中的数组字面量、`includes` 和 `some` 回调。仍按原顺序检查附件和模板状态。测试逐项打开不支持的开关，用高位非零的 DWORD 验证拒绝提交，再清除并立即重新提交。连同 `tests/host/programmable.test.mjs`，共 118 项定向测试通过。

沿用第一节回放与统计，以第二节的 `$dispatch` 对照三项改动均已生效的 260e8d1。

```sh
final=$(mktemp -d)
git archive 260e8d1 web | tar -x -C "$final"
cp -R "$candidate/third_party" "$final/"
for i in 1 2 3 4; do
  node tools/perf/draw_device.mjs "$dispatch" "$final"
  node tools/perf/draw_device.mjs "$dispatch" "$final" --reverse
done
```

| 采样条件 | 旧 ms | 新 ms | CPU 变化 | 墙钟变化 | CPU 下降进程数 |
|---|---:|---:|---:|---:|---:|
| 全空绑定 | 6.982 | 6.660 | −4.0% | −4.1% | 8/8 |
| 单层二维 | 8.927 | 8.589 | −3.5% | −3.5% | 8/8 |
| 七层二维 | 8.988 | 8.604 | −4.3% | −4.8% | 8/8 |
| 七层二维，计时前逐层锁定并解锁 | 8.947 | 8.585 | −3.4% | −3.1% | 8/8 |
| 第一槽为七层立方体，其余为七层二维 | 8.919 | 8.594 | −3.6% | −3.6% | 8/8 |

这部分在合成负载下每 44 个间隔节省约 0.32–0.38 ms 线程 CPU 时间，约合 0.007–0.009 ms/间隔。各节的负载有重叠，百分比不能相加。

## 三项合并对照

使用相同的七层二维纹理和第二节更新顺序，直接比较 3ebbe30 和 260e8d1 的设备路径。加载的宿主模块中仅设备分派、纹理和索引绘制三份文件不同。两个临时版本都没有加入常量复制实验。

```sh
for i in 1 2 3 4; do
  node tools/perf/draw_device.mjs "$base" "$final" --updates
  node tools/perf/draw_device.mjs "$base" "$final" --updates --reverse
done
```

| 每轮额外更新 | 旧 ms | 新 ms | CPU 变化 | 墙钟变化 | CPU 下降进程数 |
|---|---:|---:|---:|---:|---:|
| 无 | 9.527 | 8.779 | −8.4% | −7.8% | 8/8 |
| VS 和 PS 常量 | 28.834 | 26.936 | −6.4% | −6.7% | 8/8 |
| 纹理和采样器 | 17.426 | 16.154 | −7.1% | −7.2% | 8/8 |
| 两组均启用 | 36.214 | 34.407 | −5.4% | −5.7% | 8/8 |

混合组在 30,377 次绘制中节省约 1.81 ms 线程 CPU 时间，折合约 0.041 ms/间隔。这个结果只涵盖被测的设备端 JS 工作，未测游戏帧率。复现后可移除四个由 `mktemp` 新建的目录 `$base`、`$candidate`、`$dispatch` 和 `$final`。
