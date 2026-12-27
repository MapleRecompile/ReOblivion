# G0 着色器回归

在仓库根目录运行。需要 Python 3.11+、Node 22+、Naga 和受信任的本地 BF 翻译器。可用 `--game-dir` 代替 `--image`，用 `--naga`、`--chrome` 指定程序。Chrome 默认为 macOS 的标准安装路径。

```sh
python3 -m tools.analyze.sdp --image ../retro-gaming-site/game/oblivion.img --pipeline ../Battlefield2_Recompile/web/gpu/d3d9_shader_pipeline.js --check reports/tes4-1.0.228-cb6aa2fb/shaders-offline.json
python3 -m tools.analyze.browser_shaders --image ../retro-gaming-site/game/oblivion.img --pipeline ../Battlefield2_Recompile/web/gpu/d3d9_shader_pipeline.js --offline reports/tes4-1.0.228-cb6aa2fb/shaders-offline.json
node --test tests/browser_shaders.mjs
```

第一条检查包长度、字节码去重、反射及 WGSL 内容摘要，逐条交给 Naga。需要逐条查看时给第一条加 `--keep`，在本地 `build/shaders/shader-corpus.json` 按包号和从零开始的序号找到名称、首 DWORD 和 SHA-256，再按哈希查反射、诊断、原字节码与 WGSL。默认使用临时目录，退出后清理。

第二条独立重跑离线检查，通过摘要比对才启动沙箱内的无头 Chrome。浏览器使用临时配置、本地空白文件和匿名调试管道。每个模块分别检查 `createShaderModule`、`getCompilationInfo` 和 validation 错误作用域。模块失败时，标准错误列出引用它的包、序号、名称及哈希。无适配器会以失败退出。

[离线结果](../reports/tes4-1.0.228-cb6aa2fb/shaders-offline.json) 与 [浏览器结果](../reports/tes4-1.0.228-cb6aa2fb/shaders-browser.json) 通过 `outputsSha256` 对应。本机 970 个独立模块全部通过。尚未验证实际 VS/PS 组合、资源绑定与绘制结果，相关字段保留为 `null`。

## v86 和 d3d9proxy 对照

```sh
pipeline=../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js
image=../retro-gaming-site/game/oblivion.img
baseline=reports/tes4-1.0.228-cb6aa2fb/shaders-v86-offline.json
.venv/bin/python -m tools.analyze.sdp --image "$image" --pipeline "$pipeline" --check "$baseline"
.venv/bin/python -m tools.analyze.browser_shaders --image "$image" --pipeline "$pipeline" --offline "$baseline"
node --test tests/host/d3d_shader.test.mjs
```

[v86 转译器](../../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js) 在本机 Node 下的版本字符串为 `node`，用[源文件 SHA-256](../reports/tes4-1.0.228-cb6aa2fb/shaders-v86-offline.json)锁定实现。19 个包中的 10,942 条记录去重为 970 个模块。两份翻译器的输出和反射摘要相同，Chrome 159 复测结果也与[已有记录](../reports/tes4-1.0.228-cb6aa2fb/shaders-browser.json)一致。它们共享代码，不能作为相互独立的像素正确性证据。

- [d3d9proxy](../../retro-gaming-site/glbridge/d3d9proxy/d3d9_proxy.c) 的 `shader_token_count` 处理没有长度的创建参数。[shaderSpan](../web/host/d3d_shader.mjs) 同时限制传入视图与 65,536 个 DWORD，跳过注释、常数和指令操作数。离线测试要求每个流的 END 边界精确命中 SDP 记录尾部。宿主接入时仍需检查来宾地址、阶段、实际指令及生命周期。
- [d3d9_executor](../../v86/src/browser/glbridge/d3d9-webgpu/d3d9_executor.js) 提供声明类型到 WebGPU 格式的映射、VS/PS 语义连接与变体选择。先记录来宾实际选择的声明、流步长和 shader 对，再调用 `linkShaderSemantics` 和 `specializeShader`。D3DCOLOR 与 UBYTE4N 使用相同顶点格式，必须保留前者的 BGRA 语义。
- [管线缓存](../../v86/src/browser/glbridge/d3d9-webgpu/d9wg_pipeline_state.js) 和[提交](../../v86/src/browser/glbridge/d3d9-webgpu/d9wg_frame_replayer.js) 供首帧实现参考。管线键要覆盖布局、着色器变体、附件格式、混合及深度状态。按实际使用缓存，不预建全部组合。ReOblivion 的 COM 宿主可直接接收参数，运行时无需 DLL 或虚拟机传输层。

## 从来宾 CreateShader 到 WebGPU

[实测启动记录](../reports/tes4-1.0.228-cb6aa2fb/programs-streamed.json)使用经典英文版 1.0.228。按[渲染初始化](renderer.md)准备 post 产物和浏览器环境。使用本地 v86 源文件，测试进程校验其 SHA-256。Node 运行真实转译，浏览器另外验证设备上的模块。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
chrome="/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
node tests/host/input.mjs --mock-programs --bc
node tests/host/input.mjs --mock-programs --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --programs
node tools/trace.mjs build/post generated/post/initializers/initializers.json --master --mock-renderer --d9wg
```

1. [启动验证](../tests/host/input_boundary.mjs)重组第 3 线程返回的 shaderpackage002.sdp，检查全部 533 条记录的边界并索引其内容摘要。第一批 CreateVertexShader 和 CreatePixelShader 分别经过设备槽 91 和 106，返回 008B1081 和 008B1802。验证器检查每个字节码确实来自此包，按实际顺序拼接小写十六进制摘要后再取 SHA-256。该索引和逐条校验仅供测试。
2. [宿主](../web/host/d3d_shader.mjs)验证阶段、源和输出范围，保留 GetFunction 的私有副本。每次成功创建都获得独立 COM 身份，持有设备引用，最后一次释放时归还。失去设备、缺少转译器或模块验证失败时不会发布有效对象。
3. [模块缓存](../web/gpu/shaders.mjs)按设备隔离。D9WG 的哈希用于查找，命中后逐 DWORD 核对。缓存最多保留 1,024 条，按最近使用顺序淘汰，仍被 COM 对象持有的模块可以继续使用。首次创建需等待 WebGPU 校验完成再重试同一次调用，重试不算缓存命中。后续语义连接和采样器特化需另建管线键。
4. 此次验证覆盖 296 次顶点、237 次像素创建。共 533 个独立对象、470 次转译、470 个通过 Chrome 编译检查的模块、63 次命中。每次创建从第 2 号包的内容计数表扣减一条，最终余量为零。第 237 次和第 262 次各有独立的顺序断言。原版释放了两个顶点着色器，剩余 531 个对象。按需使用的 470 个模块与整个游戏 970 个离线模块的统计范围不同。该检查点停在第 533 次成功创建后。还未验证绑定与绘制。

本机回环的引擎、资源、清单和索引合计 20,624,764 B，单个 Range 最大 131,072 B，最大在途 131,072 B，滚动 1 s 峰值 2,051,594 B，复读新增 0 B。额外的 v86 JS 为 161,942 B，和测试宿主脚本一样由本地路由单独提供，未计入传输窗口。当前路径仍需本地同级 v86 仓库，线上打包需要将固定版本的依赖纳入客户端清单并重新计量。这些数据不代表公网吞吐或画面帧率。

### 启动路径

上述 trace 命令在本次 323,546 个入口的构建中继续到 006E5DB0。TallGrassShader 在 0088DD12 调用引用计数递减，结果为 0 后在 0088DD26 经 EDI 所指对象调用槽 0，返回地址为 0088DD28。该对象的表地址为 00A38F78。跟踪器同时列出 00A38F30 + 0x48，两种解释指向同一存储地址，实际调用使用的偏移是 0。此后已核对两个构造时的表写入和三个连续的删除析构函数边界。新版通过此处，运行到第 533 次创建后，主线程经过 28 个槽的初始化循环，在 008523E4 释放加载任务，清空 00B4F3A8 后进入离屏纹理初始化。

### 首个场景程序对

```sh
.venv/bin/python -m tools.accept_program_pair --image ../retro-gaming-site/game/oblivion.img --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
node --test tests/host/programmable.test.mjs
```

[跟踪记录](../reports/tes4-1.0.228-cb6aa2fb/shader-parameters-local-trace.json)中的摘要匹配第 2 号 SDP 包从零计数的第 70 和 193 项，分别是 SLS2023.vso 和 SLS2031.pso。验证器只向本地 Chrome 提供这两个程序，并按摘要检查转译器。着色器输入按 usage 和 usageIndex 连接，流 0 偏移顺序为 0、48、60、12、40，跳过未消费的颜色。像素程序使用三个 2D 纹理和采样器。

[Chrome 读回](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)使用 32×32 的 BGRA 目标，合成三角形条带、常量和单像素纹理。原版程序组合成功，中心红色，外部蓝色。这个测试不覆盖原版顶点、游戏纹理或整帧场景。

### 从新游戏跟踪回放实际输入

```sh
.venv/bin/python -m tools.accept_program_pair --image ../retro-gaming-site/game/oblivion.img --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --replay
```

需要当前 `build/post`、`generated/post`、原版镜像、同级 v86 转译器及支持 BC 纹理的浏览器。验收工具重跑 Check.esp 新游戏诊断，核对正在构建的 Wasm 摘要，要求两个程序的摘要和[绘制参数](../reports/tes4-1.0.228-cb6aa2fb/program-strip-local-trace.json)一致。它通过内存管道取出该次绘制所需的顶点和索引、两阶段常量和三个纹理的 mip 数据。普通跟踪默认不会保留这些数据。Chrome 为这一次绘制单独清屏并调用与显示后端相同的 `programRenderer`。回放没有重建前序绘制写入的颜色或深度。

[真实输入读回](../reports/tes4-1.0.228-cb6aa2fb/program-replay.json)只记录绘制参数、摘要和像素统计。验收要求没有 WebGPU 验证错误，且发生变化的像素数介于 0 和 307,200 之间，不含两端。覆盖面积随相机、场景时间和设备变化，不能将某次计数当作逐像素基准。未作 Windows 原版对照。

### 可编程条带的 Alpha 测试

[第二次调用](../reports/tes4-1.0.228-cb6aa2fb/alpha-compare-local-trace.json)沿用第 70 和 193 项。顶点数 22，条带含 24 个三角形。状态 15、24、25 分别为 1、100、5。开启测试后，像素着色器写出的 Alpha 先限制到 [0,1] 并四舍五入为 8 位值，只有大于 100 的片元能通过。

[实现](../web/gpu/programmable.mjs)使用工作区 v86 的 `specializeShader`、`alphaTestUniform` 和 `alphaTestDiscard`。按像素程序缓存一个开启测试的变体。关闭测试和 ALWAYS 共用原程序。比较函数减一得到三位掩码，低至高对应小于、等于、大于。每次绘制只需在像素常量尾部的 16 B 中更新参考值和掩码，改变参考值或比较方式不必重新编译。

[合成输入验收](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)先用大于 255 的条件拒绝近处片元，中心保持蓝色。再改为小于等于 255，远处片元通过深度测试，中心变为红色。测试复用了同一条开启 Alpha 测试的管线。报告中的 modules 统计由原始程序编译器生成的两个模块，不含运行时变体。

### 条带与列表

[启用 Alpha 测试后的本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/scene-alpha-local-trace.json)模拟完成 4 条条带，共 909 个三角形，其中 2 条使用 Alpha 测试。接下来的调用使用类型 4，978 个顶点，1,720 个三角形。16 位索引需要读取 5,160 项。类型 5 条带读取的索引数为三角形数加二。

两种拓扑使用不同的 WebGPU 管线，只有条带指定 stripIndexFormat 并排除可能触发重启的索引。合成几何验收用六个索引绘制两个朝向相反的三角形，保留原深度，核对中心像素和管线复用。

### 第 44 条绘制的程序组合

[分支表修复后的跟踪](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-local-trace.json)在第 44 条绘制提交前观察到新的程序组合。它使用 167 个三角形、两个 512×512 DXT5 纹理和一张 128×128 XRGB 纹理。顶点常量区为 464 B，像素常量区为 112 B。

给 `tools.accept_program_pair` 增加 `--next-pair` 可以复测[第二组程序](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-pair.json)。像素程序为包内第 460 项 PAR2016.pso。顶点程序选用第 428 项 PAR2020.vso，并逐字节核对与第 390 项 SKIN2012.vso 相同，仅凭字节码无法确认游戏采用的资源名。此次使用合成输入测试条带、列表、丢弃和深度。后续本地模拟按两个阶段的摘要配对，禁止混用其他组合。

### 追踪未经浏览器验证的程序组合

[第二组实际分支](../reports/tes4-1.0.228-cb6aa2fb/secondary-local-trace.json)在第 64 次绘制前停下。该次条带有 2,329 个三角形，顶点程序与上一组字节码相同，像素程序已更换。默认 `--trace-scene` 仍只模拟已记录的组合。增加 `--link-scene` 会让 Node 跟踪调用与 WebGPU 相同的 `programLayout`、`alphaProgram` 和 `packConstants`。对未记录的组合，另记 `frames.simulated.cpuLinks`，包括两个 SHA-256、首次绘制序号、调用数和三角形数。校验失败时在该次提交前停止。CPU 检查不含设备管线创建和像素输出。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene
```

### 88 B 蒙皮顶点与 D3DCOLOR

[第 66 次绘制](../reports/tes4-1.0.228-cb6aa2fb/skin-input-local-trace.json)在 006CC1D3 经 DrawIndexedPrimitive 提交 1,410 个三角形，返回点 006CC1F8。像素程序是之前的 SLS2031.pso，顶点程序切换到第 71 项 SLS2024.vso，常量缓冲为 4,144 B。顶点流的前 12 B 为位置，接下来 12 B 为三个权重，偏移 24 处的四个索引使用 D3DCOLOR。其余输入为法线、UV、切线和副切线。声明中偏移 40 的颜色未被该程序读取。

[程序布局](../web/gpu/programmable.mjs)参考工作区 v86 的 `d3d9_executor.js`。D3DCOLOR 由 WebGPU 的 `unorm8x4` 读取。按声明语义找到的第 6 号输入通过 `bgraInputLocations` 在顶点入口交换红蓝分量。转换随管线缓存，不复制顶点缓冲。此路径拒绝尚未支持的 UBYTE4 和超出流步长的属性。

### 可编程加法混合

[蒙皮输入修复后的本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/skin-stream-local-trace.json)模拟了 116 次绘制，共 92,341 个三角形。下一次条带以 372 为基准顶点，使用 45 个顶点提交 109 个三角形，关闭深度写入，启用 ONE 加 ONE，写掩码为 RGB。

后端仅在 ADD 模式且未指定独立 Alpha 运算时接受 D3DBLEND 枚举值 1 至 10。混合因子与深度写入、颜色掩码分别参与管线缓存键。对特殊因子和其他运算仍返回诊断。[合成验收](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)先保留蓝色背景，再叠加红色三角形，中心读回 FFFF00FF，关闭混合后再次绘制为红色。

### 重绘同一深度

[第 117 次之后](../reports/tes4-1.0.228-cb6aa2fb/scene-add-local-trace.json)，原版设置状态 23 为 3。第 118 次提交以 417 为基准顶点，22 个顶点构成 24 个三角形。它继续使用 ONE 加 ONE，关闭深度写入，只在深度等于目标中已有值时通过。当前可编程路径支持全部八种比较方式，并把该状态纳入管线缓存键。

[合成验收](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)先写入 0.5 深度，清除颜色并保留深度。使用 EQUAL 绘制较近的三角形，中心保持蓝色。恢复原视口深度范围，三角形加到背景上得到品红色。切换回 LESS_EQUAL 时必须使用另一条管线。

### VS 1.1 与 PS 2.1 混用

[切换深度比较后的跟踪](../reports/tes4-1.0.228-cb6aa2fb/depth-equal-local-trace.json)完成 172 次模拟绘制，其中 56 次开启混合，23 次使用 EQUAL。下一组程序对应第 0 项 SLS1000.vso 和第 123 项 SLS1003.pso。转译器报告版本分别为 1.1 和 2.1，只用到偏移 0 的位置和偏移 40 的 UV。顶点常量区 112 B，像素常量区 48 B。该组合使用普通二维纹理，语义可直接连接。新路径接受 VS 1.1，继续校验每个语义、布局、采样器和颜色输出。

### 未绑定的立方体采样器

[第 451 次绘制](../reports/tes4-1.0.228-cb6aa2fb/legacy-material-local-trace.json)使用 SLS2039.vso 和 SLS2045.pso，采样器 0 是 2D，1 是 cube。宿主区分空绑定、忙碌资源和已绑定纹理。仅当 `textures.sample(1)` 返回 null 时才使用未绑定路径。参照工作区 v86 的 `viewForStage` 和 `fallbackViewFor`，每个渲染器按需创建一张 1×1×6 的不透明黑色立方体，避免额外请求。忙碌或类型不符时停下，尚未实现一般立方体资源的创建或上传。

[再次模拟](../reports/tes4-1.0.228-cb6aa2fb/cube-sample-local-trace.json)在 451、452 两次绘制的槽 1 均观察到空绑定，随后到达第 527 条绘制及 256×256 的仅颜色清屏。该次清屏已由显示后端支持，模拟设备也需允许这一组合。

### 室外自动档的立方体纹理

从帝都下水道外的自动档继续游戏时，调用点 `0x6cbf07` 的 PS 2.1 在槽 0 绑定了 256×256 的 A8R8G8B8 立方体，原始反射将该槽标为二维。参照工作区 v86 的 D3D9 WebGPU 执行器，按本次绑定用 `legacySamplerTypes` 特化采样指令。宿主保留原来的反射，按槽号创建 16 位掩码，着色器和管线的缓存键都包含该掩码。变体必须保留槽位、纹理和采样器绑定编号。忙碌资源、回读当前渲染目标以及声明为立方体却绑定二维图的情况仍会停下。

[Chrome 像素检查](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)用本地着色器和合成输入，在 alpha 测试与 mip 偏置均开启时，从二维切到立方体再切回二维。透明与不透明的立方体分别留下蓝底和红色，恢复二维后切换 mip 也依次得到蓝、红。此测试检查维度和缓存复用，六个面颜色相同，不能验证面朝向。
