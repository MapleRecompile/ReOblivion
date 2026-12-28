# WebGPU 首次创建管线时复用顶点模块和布局

[蒙皮输入记录](../reports/tes4-1.0.228-cb6aa2fb/skin-input-local-trace.json)有一个打包颜色输入，位置编号为 6，需要 D3DCOLOR 的 BGRA 转换。原先切换剔除、混合、深度等状态，只要创建一条新管线，就会重新特化同一顶点程序、创建着色器模块，再重新创建绑定组布局和管线布局。像素变体已经单独按程序和变体选项复用。

## 可复用范围

[可编程渲染器](../web/gpu/programmable.mjs)把以下两份缓存放在单个渲染器内，关闭时清除。两份各自最多 256 项，按插入顺序淘汰。

- 顶点模块按顶点着色器身份和所有 BGRA 输入位置的顺序匹配，并核对转译器与原始结果对象。无打包颜色时直接使用原始模块。输入声明仍独立校验，步长、偏移和数据格式随每条管线提交。
- 显式布局由两个常量缓冲、动态偏移模式，以及按序排列的纹理绑定编号、采样器绑定编号和视图维度确定。绑定组继续针对每条管线解析实际缓冲区大小、视图、采样器和动态偏移。创建绑定组时直接使用对应的显式布局。

仅在 `createRenderPipelineAsync` 成功后共享上述资源。通道状态不同仍创建各自的管线，失败保留原诊断。多个不同状态在首次编译结束前同时到达时仍可能重复创建资源。原先完全相同的待定管线共用一次请求，行为不变。

## 小型对照

[独立脚本](../tests/perf/program_link.mjs)使用[室外记录](../tests/perf/fixtures/program_walk.json)中 49 种状态各自的采样器个数。状态值和着色器均为合成输入。每种状态仅首次请求一次，依次等待异步响应。顶点程序用本机 D9WG 转译，输入为位置及一组颜色。两组对照分别用 float4 和 D3DCOLOR 表示颜色。像素反射和 WebGPU 设备为模拟对象，设备只保存创建参数，不模拟 GPU 编译耗时。每轮将两版的全部管线描述符作深比较，覆盖 WGSL、顶点输入、布局、光栅化和深度状态。

```sh
base=$(mktemp -d)
git archive b6aadb0 web/gpu | tar -x -C "$base"
for i in 1 2 3 4; do
  node tests/perf/program_link.mjs "$base" .
  node tests/perf/program_link.mjs . "$base"
done
node --test --test-concurrency=1 tests/host/{program_cache,programmable,d3d_shader}.test.mjs
```

第三个可选位置参数指定 D9WG 脚本，默认读取相邻 v86 工作树中的 `src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js`。复现后可清理 `mktemp` 所建的 `$base`。

| 每 49 条新管线 | 原始版本 | 复用版本 |
|---|---:|---:|
| D3DCOLOR 组顶点特化及模块创建 | 各 49 | 各 1 |
| float4 组顶点特化及模块创建 | 各 0 | 各 0 |
| 两组各自的绑定组布局和管线布局创建 | 各 49 | 各 6 |
| 两组各自的异步渲染管线创建 | 49 | 49 |

Node v25.6.0，每进程交错预热 3 轮、计时 13 轮。分别取线程 CPU 毫秒和每轮配对比值的中位数，再取正反各四个进程的中位数，反向时对换两列并取比值倒数。

| 颜色输入 | 旧 ms | 新 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| D3DCOLOR | 0.715 | 0.210 | −70.8% | 8/8 |
| float4 | 0.246 | 0.2445 | +4.4% | 1/8 |

普通 float4 组在零成本设备上按配对比值看有小幅回退，只有布局创建次数明确下降。不同列独立取中位数，所以表内两列之比可能与配对结果方向不同。该实验不能推断浏览器 GPU 等待、整帧性能或实际游戏的打包输入占比。

[回归测试](../tests/host/program_cache.test.mjs)包括同一顶点程序跨状态复用、BGRA 位置变化、着色器身份变化、纹理维度与绑定编号变化、不同设备、首次链接失败和第 257 项淘汰。连同输入布局及着色器测试，46 项通过。

## Chrome 读回

在 `bf53c8cd` 上复跑 `tools.accept_program_pair` 和 `--next-pair`，使用本机着色器与合成几何。对比改动前的[第一组](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)及[第二组](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-pair.json)，两份报告只有渲染器源码摘要发生变化。单流与拆分顶点流中心、深度、混合、Alpha 和各自已有的纹理采样检查均通过。这些采样不覆盖每个游戏像素。
