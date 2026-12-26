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
