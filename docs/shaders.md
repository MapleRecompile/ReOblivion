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
