# 从第一次纹理上传到创建线程的请求

本页接续[设备创建](devices.md)。使用本地经典版 1.0.228、默认英文配置和 1 GiB 客体布局。首次完成本页全部检查点的 `post` 从 277,625 个入口的快照补译 7,201 个入口，修改 53 个编译单元，共 284,826 个入口。浏览器通过 WebGPU 读回三张由客体填写的纹理。尚未出现原版场景绘制或 Present。

## 复现

先按[宿主构建步骤](host.md#h1-首次设备调用)生成 `generated/post` 和 `build/post`。更新证据后在干净的输出目录依次生成 refined、arena1024、post，保持清单成对，避免使用旧布局。所有命令从项目根目录运行。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node --test tests/host/d3d*.test.mjs
node tests/host/input.mjs --mock-texture --bc
node tests/host/input.mjs --mock-renderer
node tests/host/input.mjs --mock-facegen --vanilla
node tests/host/input.mjs --mock-thread --bc
node tests/host/input.mjs --mock-thread --vanilla
node tools/trace.mjs build/post generated/post/initializers/initializers.json --master --mock-renderer
```

Node 的模拟显示设备检查分配、重试和上传数据。默认插件列表仅含 Oblivion.esm，`--vanilla` 省略列表。跟踪命令继续到首个未支持的调用。输出的 `candidates` 只说明寄存器指向的对象附近存在匹配地址，可能跨过相邻虚表，不能直接作为补译证据。

Chrome 需要[分块测试依赖](browser-assets.md)。每次选一个检查点，后面的包含前面的断言。以下命令验证全部检查点，换成 `--texture`、`--renderer` 或 `--facegen` 可提前停下。加 `--report` 写入对应的统计报告。临时资源包、回环服务器和浏览器配置在结束时清理。

```sh
chrome="/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
.venv/bin/python -m tools.accept_graphics --chrome "$chrome"
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --thread
```

## 检查点和前置条件

1. **取得表面后建立托管纹理。** 原版查询 80 次格式支持，创建 2×1、单层、X8R8G8B8 的纹理。获取第 0 层，调用 [LockRect](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3dtexture9-lockrect)，行距为 8。解锁后宿主提交上传，释放表面后纹理仍保留一个引用。[首次读回](../reports/tes4-1.0.228-cb6aa2fb/texture-streamed.json)逐字节比较颜色通道，未使用的 X 位按不透明处理。
2. **配置渲染状态。** 在相邻的 Battlefield2_Recompile 可用时，Node 比对 ReBF2 的 454 个渲染、纹理阶段和像素采样器默认值。实际执行到这里有 112 次渲染状态、56 次纹理阶段、40 次采样器设置。单独处理一次 [DEBUGMONITORTOKEN](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3ddebugmonitortokens)，其余 207 次写入中 9 次改变值。核对观察矩阵、投影矩阵和 [640×480 视口](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-getviewport)。这些计数还不能证明绘制时的管线行为。
3. **核对客体决定。** 宿主只允许在内存写入限定路径的 RendererInfo.txt。客体关闭文件后检查 732 B 的[诊断结果](../reports/tes4-1.0.228-cb6aa2fb/renderer-streamed.json)，确认选择了 BSSM_SV_2_0、vs_2_0、ps_2_0 和第 2 号着色器包。这里仅确认选择，后续仍需验证 SDP 读取与管线绑定。
4. **跳读 FaceGen。** [GetFullPathNameA](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-getfullpathnamea) 在虚拟 Windows 目录内解析。客体从 Misc 归档取出控制文件。两个 ReadFile 结束后，核对完整结果与源镜像中的范围、网络请求和缓存复用。详见[跳读统计](browser-assets.md#纹理渲染配置与第一次归档跳读)。
5. **转换两张 32×32 纹理。** 调用点 006D8B7D 使用 00A3EFF0 的第 3 槽，目标 00739460。两个类的构造写入与各自的删除析构函数界定 18 槽。后续 30 个分支将 28 个不同回调写入同一栈槽。0073D05E 的调用前，两个辅助函数各清理 8 字节，栈上净增 32 字节。补译工具核对写入、汇合点、参数和调用后的栈清理。原版在这条路径上使用 0073B660。
6. **停在第一次 CreateThread。** [完整读回](../reports/tes4-1.0.228-cb6aa2fb/thread-streamed.json)比较三张纹理共 8,200 B。两张大纹理每行有效 128 B，读回时跨过每行末尾的 WebGPU 对齐填充。线程入口参数为 00475D30，返回地址为 00475DE2，线程 ID 输出指向参数对象加 0x10。验收在调用前保留栈和 PC，没有返回模拟句柄。

## 边界与后续依赖

- 目前支持 usage 为 0 的托管池和系统内存池。托管层复用 RecompCore 的副本管理，按脏矩形更新。独立[合成测试](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)覆盖六种格式共 79 B，包含 BC1。该测试修改源缓冲后再读回，与上述客体纹理验收分别统计。
- 首次线程入口尚需以创建调用、入口栈约定和对象分派为证据补译。接着验证线程独立的寄存器、浮点状态、TEB、TLS、栈及等待，再核对实际轮转和句柄回收。现有线程入口检查点应继续保留，以隔离线程实现造成的回归。
- 进入菜单和场景后再测 60 FPS、场景切换和 Mod 覆盖。启动阶段传输量、合成绘制及 GPU 读回均不能代替场景帧时间测试。
