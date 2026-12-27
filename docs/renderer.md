# 从第一次纹理上传到加载界面首帧

本页接续[设备创建](devices.md)。使用本地经典版 1.0.228、默认英文配置和 1 GiB 客体布局。早期纹理检查点使用的 `post` 从 277,625 个入口的快照补译 7,201 个入口，修改 53 个编译单元，共 284,826 个入口。浏览器通过 WebGPU 读回三张由客体填写的纹理。后续 329,903 个入口的构建已经提交[首个加载界面帧](#加载界面首帧)。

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

## 离屏纹理

在[来宾着色器](shaders.md)检查点后，原版连续三次从 006C6153 调用 CreateTexture。尺寸 640×480，单层 A8R8G8B8，使用默认池和 [D3DUSAGE_RENDERTARGET](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dusage)。每次依次核对 QueryInterface、AddRef、GetSurfaceLevel、GetDesc 和 Release。三张纹理各保留三个引用，每个表面保留一个引用。表面存活期间纹理不能销毁，默认池资源仍被引用时禁止 [Reset](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-reset)。

```sh
node tests/host/input.mjs --mock-targets --bc
node tests/host/input.mjs --mock-targets --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --targets
```

[Chrome 验收](../reports/tes4-1.0.228-cb6aa2fb/targets-streamed.json)使用设备的 BC 支持。三张纹理的逻辑大小合计 3,686,400 B，未创建来宾像素副本，上传仍为 39 次、295,480 B。[分块资源](browser-assets.md)仍为 66 个 Range，热读增加 0 B。启动计时结束后测试代码分别清成红、绿、蓝，再读回每张的左上及右下角，按 BGRA 核对六个像素。这项测试覆盖分配和隔离。原版场景的渲染目标切换、绘制和帧率需另行验收。

## 加载界面资源

[浏览器验收记录](../reports/tes4-1.0.228-cb6aa2fb/loading-menu-streamed.json)对应 329,065 个入口的经典英文版构建，包含[片头不可用诊断](threads.md#片头线程与媒体缺失诊断)。运行下列命令前按前文准备本地 v86 转译器、镜像和浏览器环境。

```sh
node tests/host/input.mjs --loading-menu --bc
node tests/host/input.mjs --loading-menu --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --loading-menu
```

1. **静态翻译。** 0057B340 按请求编号减去 1001，检查结果不大于 50。比较和条件跳转之间写入 FS 的异常处理链。51 个表项中有 4 个通向默认分支。其余 47 个分支连续分配并构造对象，分别核对异常清理状态、失败出口和返回指令。默认分支与分配失败共用返回代码，从 0057BD58 开始。拆分后仍保留默认分支在 0057BD55 的栈调整。
2. **运行时登记。** 根据构造函数中的虚表写入和 MSVC 类型信息核对 47 个 Menu 子类的编号方法。此路径实际调用 LoadingMenu 的构造函数，随后 00584DC1 通过偏移 0x34 得到 1007，写入对象偏移 0x20。其余 46 个类只通过静态检查。
3. **纹理。** 五张字体图集先由客体锁定表面并写入。界面使用的六张 DXT3 或 DXT5 贴图只有一层。[默认 D3DX 调用](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxcreatetexturefromfileinmemory)请求[完整层级和盒式滤波](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxcreatetexturefromfileinmemoryex)。宿主把不完整的贴图解为 BGRA，保留文件中已有的各层，在同一块托管内存中依次生成其余层。完整压缩链仍可直接上传。BGRA 路径增加驻留内存，尚未验证与原生 D3DX 压缩结果的逐像素一致性。
4. **验收边界。** 逐张核对原版提供的 DDS 摘要，用独立的缩小算法与 GPU 读回比较。5 张图集和 6 张界面贴图新增 55 次上传。支持 BC 的 Chrome 累计验证 7,232,080 B、94 次上传，另有 3 张离屏纹理。统计到原版首次调用 [SetRenderTarget](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-setrendertarget) 为止。[流量表](browser-assets.md)记录加载成本。后续[索引绘制检查](#首次索引绘制)继续执行，另行记录上传和绘制。

### 首次渲染目标绑定

006D2029 调用设备槽 37，在 006D2038 返回成功。验收核对表面类型、槽位 0 和 640×480 视口。参考本地 [D3D9 代理的视口处理](../../retro-gaming-site/glbridge/d3d9proxy/README.md)及 [v86 执行器](../../v86/src/browser/glbridge/d3d9-webgpu/d3d9_executor.js) 分开跟踪纹理和层号。这里直接在宿主登记 COM 表面，绑定时保留纹理层，切换后释放旧引用。交换链后缓冲与当前渲染目标分别查询。尺寸检查按绑定的层级执行。

当前设备只公布一个颜色槽。支持[解除和恢复隐式深度表面](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-setdepthstencilsurface)。部分区域清屏、深度与颜色尺寸不一致的联合清屏和独立深度纹理尚未实现。三张离屏纹理的合成验证使用宿主 Clear 清屏，按 BGRA 读回红、绿、蓝及不同透明度。该验证在计时结束后执行。原版在 006C94DA 前通过隐式深度对象取得表面。当前帧已缓存该表面，未重复调用设备槽 39。

### 首次深度清屏与光照

[Chrome 验收](../reports/tes4-1.0.228-cb6aa2fb/lighting-streamed.json)使用 329,517 个入口的构建。沿用片头不可用诊断，继续检查首次绑定后的 16 次设备调用。执行命令如下。

```sh
node tests/host/input.mjs --lighting --bc
node tests/host/input.mjs --lighting --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --lighting
```

- 客体向 [Clear](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-clear) 传入覆盖完整视口的矩形和标志 6。只清除深度和模板。计时结束后将该表面作为只读附件，在独立的颜色纹理上探测四角。深度 1、模板 0 的两次测试通过，深度改为 0.5 或模板改为 1 时均无颜色写入。这四个像素由测试着色器生成。
- 经 NiAlphaAccumulator、几何管理器和 NiTriShapeData 类型查询后，程序设置材质并在槽 0 启用沿正 X 方向的白色方向光。宿主分别保存 [SetLight](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-setlight) 的定义和 [LightEnable](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-lightenable) 的开关。验收止于环境光设为黑色，尚未验证实际光照输出。

### 首次索引绘制

[Chrome 验收记录](../reports/tes4-1.0.228-cb6aa2fb/draws-streamed.json)对应 329,740 个入口的构建。沿用片头不可用诊断。两个批次均从 006CBF07 调用 [DrawIndexedPrimitive](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-drawindexedprimitive)，返回地址为 006CBF2A。

```sh
node tests/host/input.mjs --draws --bc
node tests/host/input.mjs --draws --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --draws
```

1. **缓冲与绑定。** 参考本地 [D3D9 代理](../../retro-gaming-site/glbridge/d3d9proxy/d3d9_proxy.c) 分开计数应用持有的 COM 引用及设备的绑定引用。客体申请 2,048 B 动态顶点缓冲。第一次[锁定](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3dvertexbuffer9-lock)丢弃旧内容，第二次以 [NOOVERWRITE](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dlock) 在偏移 80 追加。每次只写 80 B，分别配一个含 6 个 16 位索引的托管缓冲。两个批次的起始顶点分别为 0 和 4。
2. **固定功能管线。** [FVF](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dfvf) 为 0x102，步长 20。第 0 阶段直接取漫反射颜色和透明度，无纹理采样。保留原始 UV 字节，尚未验证其语义。参考 v86 的 [固定功能着色器](../../v86/src/browser/glbridge/d3d9-webgpu/d9wg_ffp.js) 与 [管线状态](../../v86/src/browser/glbridge/d3d9-webgpu/d9wg_pipeline_state.js) 处理矩阵顺序、半像素偏移、剔除和混合。此布局不含法线或顶点颜色，采用材质的环境光、自发光和漫反射透明度。只支持当前布局和部分状态组合，未覆盖的组合保留待处理调用。
3. **独立验证。** Chrome 在实际绘制命令两侧插入遮挡查询，两个批次均有样本通过。再从 GPU 读回全部 184 B 与客体上传比较。第一批白色且透明，第二批黑色且不透明。遮挡查询不证明像素已显示，两次绘制都早于 Present。当前每批提交一次命令，避免后续队列写入提前覆盖顶点和常量。合批前须先验证动态范围及常量快照，再按场景测量帧时间。

### 加载界面首帧

[Chrome 首帧记录](../reports/tes4-1.0.228-cb6aa2fb/first-frame-streamed.json)与[中间图层记录](../reports/tes4-1.0.228-cb6aa2fb/layers-streamed.json)来自同一个 94,327,846 B 的 Wasm。以下检查都继承片头不可用诊断。真实解码时须重测。

```sh
node tests/host/input.mjs --first-frame --bc
node tests/host/input.mjs --first-frame --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --first-frame
```

| 原版调用 | 处理和验收 |
|---|---|
| 第 1 至 2 批 | 控制深度、混合和颜色写掩码。两次遮挡查询都通过，见上节。 |
| 第 3 至 5 批 | 透明批次之后，[SetTexture](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-settexture) 先后绑定 512×512 与 256×256 的 BGRA 纹理。第 4 批使用整张纹理，第 5 批只选部分 UV。两次均为线性过滤，地址限制在边缘，无跨层插值。 |
| 第 6 至 10 批 | 交替提交 20 B 和 36 B 顶点。FVF 0x152 的法线位于偏移 12，BGRA 顶点颜色位于 24，UV 位于 28。采用重复寻址。第 9 批为 40 个顶点、20 个三角形。主菜单有 0.75 倍缩放。法线采用世界矩阵线性部分的逆转置，按渲染状态 143 决定是否归一化。已核对旋转、非均匀缩放、单个方向光和指定材质来源。奇异或投影世界矩阵仍保留诊断。 |
| EndScene 与 Present | 006C712D 结束场景，006D22E0 以四个空参数调用设备槽 17，返回 006D22F1。累计 10 次索引绘制、20 次几何上传。GPU 读回 2,452 B，逐段与上传内容一致。 |

**如何检查画面。** 用 `--layers` 可停在第 5 批。验收将第 5 批的后缓冲保存在临时 GPU 纹理中，按世界和投影矩阵反算两张贴图的坐标，用独立的 CPU 双线性过滤和透明混合对比 1,813 个点。RGB 每通道允许误差 3，107 个点相对单独背景变化超过 8。首帧验收还会在原版 Present 同一轮事件中复制画布和最终后缓冲。两者 640×480 共 307,200 个像素完全一致，其中 2,182 个像素的 RGB 与第 5 批后不同。报告只记录计数，测试结束后销毁读回副本。此检查验证原版呈现链路，仍缺与 Windows 原版截图逐帧对照。

**性能与范围。** [本机流量表](browser-assets.md)记录到达首帧的累计流量。计时包括验收插桩，无法据此推算 60 FPS。用 `node tools/perf/draw_state.mjs` 可隔离测量同步解码成本。每组执行 10,000 次，不含 Wasm、GPU 提交和网络。绘制前同步读取状态表，仅将该批需要的数据交给后端，避免在每次绘制时复制数百个状态项。测试检查后续修改材质、矩阵、视口不会改变已提交参数。

### 第二帧与天空模型

[天空模型检查](../reports/tes4-1.0.228-cb6aa2fb/atmosphere-streamed.json)对应 330,533 个入口的构建。它先完成首帧像素检查，再释放测试用的上传和呈现钩子。第二次 Present 由原版调用。报告的 `draws` 和 `geometryBytes` 只统计首帧，`presents` 统计整个检查。第二帧未做逐像素对照。

```sh
node tests/host/input.mjs --atmosphere --bc
node tests/host/input.mjs --atmosphere --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --atmosphere
```

1. **物理读取。** 原版定位到 Meshes.bsa 中的 `meshes/sky/atmosphere.nif`，从偏移 685,478,637 读取两次 4,096 B。验收核对句柄、区间和原始字节摘要。离线参考只解压 6,767 B 成员中的有效数据，跳过 4 B 长度字段，得到 15,746 B。客体自行读取和解压。
2. **分派。** 0070F6DE 查找字符串，0070F73C 按 16 位编号调用工厂。静态校验按文件类型名匹配注册调用、构造函数和 NiRTTI，区分共用同一工厂的 NiCollisionSwitch 与 NiNode。检查覆盖 NiNode、NiTriStrips、NiMaterialProperty、NiTriStripsData，及流读取、链接、后处理所用的方法。没有放开任意文件中的函数指针。
3. **对象图。** 后处理前后检查同一根节点，离开临界区时核对唯一子节点及三角带数据。位置、法线、颜色和索引四段合计 15,232 B。浏览器将客体中各段的摘要与离线解压后偏移 473、4,520、8,581、13,986 的字节逐段核对。带中 876 个索引对应 874 个候选三角形，仍需单独验证绘制。

### 云层模型与纹理

[云层检查](../reports/tes4-1.0.228-cb6aa2fb/clouds-streamed.json)对应 331,004 个入口的构建，沿用上面的首帧和天空模型检查。

```sh
node tests/host/input.mjs --clouds --bc
node tests/host/input.mjs --clouds --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --clouds
```

1. **连续读取。** `meshes/sky/clouds.nif` 紧跟前一个模型，偏移 685,485,404，压缩成员 19,984 B，解压后 34,780 B。原版复用了 1,425 B，沿用同一句柄再读 16,384 和 4,096 B。检查覆盖累计 28,672 B 的摘要和两次读取之间没有重新定位的条件。[传输统计](browser-assets.md)单独记录实际联网字节。
2. **两张纹理。** 在 Textures - Compressed.bsa 内先后读取 `textures/sky/CloudsClear.dds` 和 `textures/sky/CloudsCloudy.dds`。偏移分别是 982,322,621 和 975,138,540，压缩成员为 1,181,087 和 1,132,986 B。各自解压后为 1,398,256 B，含 128 B 文件头。核对 1024 × 1024 DXT5 到 1 × 1 的 11 级数据。Chrome 的 BC 路径累计创建 29 张纹理、上传 116 层，核对 10,028,336 B 客体数据。
3. **链接。** 在 NiStream 退出临界区时核对根节点的两个 NiTriStrips 子节点，分别含 289、145 个顶点。数据头记录的三角形数为 771 和 342。检查覆盖加载和链接，尚未确认云层绘制。

### Havok 初始化

[Chrome 检查](../reports/tes4-1.0.228-cb6aa2fb/havok-streamed.json)对应 331,098 个入口的构建。它在云层模型加载后继续执行，检查 Havok 的注册和内存初始化。该阶段还没有验证物理模拟、碰撞或场景帧率。

```sh
node tests/host/input.mjs --havok --bc
node tests/host/input.mjs --havok --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --havok
```

1. **分配器与对象。** 0078D310 安装对齐分配器。009DC300 与 009DC320 注册同一工厂，但使用不同结果地址。验收核对 9 个对象的地址互异、16 B 对齐、大小和虚表。静态证据和异常输入测试见 [allocator.py](../tools/analyze/allocator.py) 与 [test_refine.py](../tests/test_refine.py)。
2. **三张注册表。** 00835F10 从两个以空指针结束的数组逐项注册，先处理 94 个类描述和 76 个类型记录，再配对 76 项。验收按输入指针独立构造预期键值，线性扫描三张容量各为 256 的表，检查错配、重复和缺失。没有调用客体的散列或查询函数。
3. **线程内存。** 从主线程 TEB 找到静态 TLS 向量和偏移 0x19C 的分配器，校验它与全局备用实例不同且虚表一致。客体配置的半开区间为 [0xAE8080, 0xB48080)，大小 384 KiB。验收在观察到区间已配置后停止。

### 物理世界与网格

[世界初始化检查](../reports/tes4-1.0.228-cb6aa2fb/world-streamed.json)对应 332,669 个入口的构建。它沿用前面的诊断配置，从 Havok 线程内存区就绪后开始按基本块单步推进，核对短暂的返回值和对象关系。只有验收脚本使用单步，耗时不适合估算帧率。

```sh
node tests/host/input.mjs --world --bc
node tests/host/input.mjs --world --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --world
```

1. 在 006F4A62 核对 bhkWorld 的 +8 指向物理世界。首个刚体指回该世界。世界持有 128 B 的三轴扫描对象、初始化时间对象和替换后的碰撞过滤器。四个时间字段都为 33.0。
2. 在 006F7497 核对首次坐标偏移后仍指向相同世界，引用数从 2 降为 1。三个空间轴的偏移为零，边界分别为 −10,534.015625 和 +10,534.015625。
3. 在 0047CA34 验证网格边长由 5 + 2 × 25 得到，计数前缀等于 3,025，逐项检查 16 B 元素的 +4 引用为空。随后在 004B4AA9 验证三张独立的表，各有 37 个空槽。

接下来进入[插件扫描](mod-preview.md#原版插件扫描)。物理世界初始化未覆盖碰撞响应和模拟步进。

## 刚体运动对象

[Chrome Worker 验收](../reports/tes4-1.0.228-cb6aa2fb/motion-streamed.json)使用 332,723 个基本块的构建。`--motion` 包含前述世界检查和只读测试 ESP 扫描。沿用片头不可用的诊断设置。

```sh
node tests/host/input.mjs --motion --bc
node tests/host/input.mjs --motion --graphics
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --motion
```

1. 进入 00751032 时验证运动类型为 6，分支索引为 5。构造器返回后，在 00751914 核对对象按 16 B 对齐、分配大小为 256 B、虚表地址为 00A4BC00。
2. 从初始化参数的 +0x30、+0x40 保存两个向量。在 0072B1F0 和 0072B210 分别核对接收对象和源指针。即使初始速度全为零，跳过其中一次调用也无法通过检查。
3. 在 00751969 验证刚体 +0x50 指向该对象，+0x1C 指向对象内的 +0x10。将 +0xD0 和 +0xE0 中的 32 B 与调用前的副本逐字节比较。

[后续记录检查](mod-preview.md#主文件全局变量)继续经过 00751247，验证虚表 00A45F80 的 +0x0C 调用 BoxShape 边界计算。单位变换、零容差时，按三个半尺寸分别加上边距推导上下界，再以三轴长度独立核对运动半径，误差小于 0.000001。另检查 bhkAvoidBox 未关联物理世界时仍保持未挂接状态。这一阶段只检查物理世界和网格。

## 边界与后续依赖

- 除上述默认池路径，还支持 usage 为 0 的托管池和系统内存池。托管层复用 RecompCore 的副本管理，按脏矩形更新。独立[合成测试](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)覆盖六种格式共 79 B，包含 BC1。该测试修改源缓冲后再读回，与上述客体纹理验收分别统计。
- 后续已通过[线程与异步读取](threads.md)验证两个子线程的真实交接。保留创建前检查点，以便隔离线程实现引入的回归。
- 进入菜单和场景后再测 60 FPS、场景切换和 Mod 覆盖。启动阶段传输量、合成绘制及 GPU 读回均不能代替场景帧时间测试。

## HUD 控件绑定

菜单类的编号方法和绑定方法取自同一份虚表。先检查构造中的虚表写入、MSVC 类型信息、Menu 基类及菜单编号，再按编号顺序验证 47 个绑定槽的摘要。共恢复 45 个不同的入口。0057CB90 沿控件的 +0x10 回溯，检查根的类型 0x389，从 +0x44 取出所属菜单。0057D2B9 调用该对象虚表 +4 的绑定方法。

[独立测试](../tests/host/menu_tiles.mjs)用合成树驱动原版 TileMenu、HUDMainMenu、MainMenu 和 OptionsMenu 虚表。对有、无所属菜单各测试编号 -1 到 127，检查调用前后的栈及 128 字节对象。HUD 的 13 个可识别编号应各自写入一个字段，其他字段保持不变。编号 91 对应 +0x4C。主菜单接受编号 2 到 8，其中 +0x2C 保留。选项菜单接受 2 和 5 到 9。此项不涉及屏幕绘制或输入命中。

接下来的 NiStream 实例提供了 18 个工厂入口。已有 9 项来自天空模型加载路径。其余 9 项覆盖 BSXFlags、控制器管理、多个目标变换、控制器序列、插值器、变换数据、字符串表、文本关键帧和对象表。逐项验证注册字符串、NiRTTI、分配大小、构造函数和 0、1、7、8、15 号槽。NiTransformData 与旧名 NiKeyframeData 共用工厂，不能单凭入口地址判断原始文件中的名称。

[本地加载跟踪](../reports/tes4-1.0.228-cb6aa2fb/forms-local-trace.json)的 `hud` 在停止后扫描一次布局文件的堆范围。找到编号 1004 的一个 HUDMainMenu，根 TileMenu 的 +0x44 指回该对象。13 个字段各自指向不同控件，沿父链均回到这个根。报告的编号按原绑定方法的字段顺序推断。该次运行使用模拟显示和不可用的视频接口，尚未验证可交互主菜单。

动画序列在 +0x14、+0x18 保存两个数组，头部记录数量，元素宽度均为 16 字节。变换关键帧的缩放、位置、旋转三组各有六个槽位。验证了 13 个具体读取入口与读取后的处理回调。旋转类型 4 使用 72 字节元素，按三个轴读取。后续跟踪已通过 NiDefaultAVObjectPalette 对象登记和控制器采样。

## 动画控制器与菜单

- [对象表测试](../tests/host/palette.mjs)运行 Wasm 的查找及登记方法。构造 37 个桶，让 A 与 f 冲突，验证未命中、链表查找及同名替换。替换保留原有条目数。
- [控制器测试](../tests/host/controllers.mjs)检查空列表和多控制器的调用顺序、两个目标变换和写入掩码、浮点混合与缓存。序列状态 2 和 5 分别控制两项权重的淡入，3 和 4 控制淡出。状态 6 只验证分支和交接前的权重。原有 13 个采样入口已静态编译。粒子流增加了 20 字节颜色键及 8 字节布尔键。按五个时刻检查标量、三维向量、RGBA 的线性与阶梯插值，以及布尔阶梯插值。共核对 35 个输出及周边哨兵。尚未逐项验证所有旋转插值。
- 后一个动画流用到 24 类工厂，比已覆盖的类型集合多出 7 类。主菜单出现后，接下来的六组模型先后加入了 28 个工厂，覆盖粒子系统、控制器、发射器、修饰器、深度及模板属性、广告牌节点和三角形网格。当前已验证 54 个类型的注册及流方法。BSShaderPPLightingProperty 另由运行时虚表确定，41 个槽位以 `Edge Falloff` 字符串为末端边界。
- 菜单侧已按虚表和对象参数恢复 47 个删除析构方法。00576D29 沿列表取出控件，查找所属菜单后调用 +0x2C。47 个菜单共用 28 个不同更新入口。[菜单测试](../tests/host/menu_tiles.mjs)覆盖空列表节点、无主控件和多个菜单混排，核对接收对象、返回地址、栈及保留寄存器。
- 设备槽 75 和 76 设置和读取有符号裁剪矩形。开启渲染状态 174 后，按视口与目标范围求交，随每个索引绘制包提交给 WebGPU。切换渲染目标后恢复全目标矩形。空区域清除不写入，局部清除仍停在诊断边界，防止误清整个附件。
- 主菜单通过 `version.dll` 查询原版模块资源 16/1/1033 的 `ProductVersion`。运行 `node tests/host/file_version.mjs build/post` 可验证从复制的版本块得到 `1.0.228` 和末尾空字符，总长 8 字节。测试同时检查非对齐地址、缓冲区边界和损坏的长度字段。

## 主菜单帧检查

```sh
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --menu-frame
```

[Chrome Worker 记录](../reports/tes4-1.0.228-cb6aa2fb/menu-frame-streamed.json)使用 351,379 个基本块的构建。测试先完成 [ESP 覆盖](mod-preview.md#esp-记录覆盖)，再继续执行原版程序。在隐式后备缓冲区完成一次颜色、深度和模板清除之后，等待实际绘制和 Present。此时检查 MainMenu 的七个控件及根节点归属。浏览器包中没有挂载松散音乐文件，未触发 FilterGraph 不可用诊断。两条路径仍使用片头不可用测试配置。

- [取样代码](../tests/host/menu_frame.mjs)在同一次 Present 内复制原始后备缓冲区与画布的交换纹理，随后停在该调用，防止读取下一帧。两个 640 × 480 图像的全部 307,200 个像素一致。原始像素只在测试期间留在内存中。
- 该帧有 19 次索引绘制，307,023 个非黑像素。RGB 各取高 4 位，共占用 233 个颜色分组，最大组为 91,999 个像素。颜色分布用于排除空白画面。还需对照原版参考图检查控件位置和文字。
- `menuFrame.presents` 和 `scissored` 分别统计从 ESP 检查点到取样时的呈现请求和启用裁剪的绘制。此处 97 次请求包含加载画面。额外的堆扫描及 GPU 读回仅供验收使用。此处只检查单帧，连续帧结果见下节。
- [本地镜像跟踪](mod-preview.md#主菜单对象检查)继续使用模拟显示，能检查后续后台资源加载。两项测试以同一 Wasm 的 SHA-256 关联，停止位置和资源集合不同。

## 连续 120 帧

```sh
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --menu-run
```

[Chrome 实测](../reports/tes4-1.0.228-cb6aa2fb/menu-run-streamed.json)与[本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/menu-run-local.json)使用同一 Wasm。两者都从原版代码创建的 MainMenu 开始计数。首次找到菜单根节点后，逐帧核对同一菜单、根节点反向引用和七条控件父链。运行时因异步读回重试 Present 时只完成上次请求。中途缺少绘制、菜单关系失效、纯色图像或交换图像不符都会中止验收。

Chrome 在 ESP 检查点后的第 97 至 216 次 Present 完成 2,280 次索引绘制。每一帧都读回 640 × 480 的后备缓冲区和画布纹理，36,864,000 对像素逐一相等。单帧最少有 306,916 个非黑像素，最少占用 216 个 RGB 分组。相关的[分块流量与缓存数据](browser-assets.md)按本次运行实际访问的资源统计，后台加载进度会影响取样截止时的页数。

[图层测试](../tests/host/menu_layers.mjs)在指定绘制前后复制颜色附件，只统计 RGB 变化。报告中的每一行依次记录含端点的左、上、右、下边界及改变的像素数。坐标原点在画布左上角。

- 第 20 帧，左下角版本文字的 7 个字形改变 154 个像素。底部 5 批字形分别改变 268、244、253、433、398 个像素。这里核对了字体纹理尺寸、三角形数与可见像素，仍需核对字符串内容和实际点击范围。
- 光标使用 32 × 32 纹理。第 20 帧采样后通过输入接口发送相对位移 (64, −36)，第 60 帧采样后发送反向位移。绘制矩阵的两个平移量从 (0, 0) 到 (128, 72)，再回到 (0, 0)。第 20、60、100 帧光标的首个可见列和行从 (320, 240) 移至 (385, 204)，再回到 (320, 240)。像素边界允许 1 像素取整误差。

此路径保留 ESP 和片头不可用的诊断配置。输入从 Worker 的运行时接口送入，未测试真实浏览器焦点、Options、New Game 或设置持久化。逐帧读回会同步等待 GPU，连续交换计数无法证明显示器实际刷新率、每帧内容均不同或稳定 60 FPS。

## Options 和 Gameplay 交互

```sh
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --options
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --gameplay
```

两项检查都从独立的空配置启动，沿用上节的 ESP 和媒体诊断配置。[输入跟踪器](../tools/menu_input.mjs)在指定菜单帧向 Worker 发送相对鼠标位移、左键按下和松开。它在输入期间以单基本块为单位观察 Wasm，保留每次调度原有的基本块预算。报告中的 `options.calls` 逐行记录入口地址和调用方返回地址。虚方法另记菜单编号和控件编号，只有原始参数中的控件指针与菜单已绑定的字段相同才通过。点击位置按 640 × 480 测量。

[Options 短流程](../reports/tes4-1.0.228-cb6aa2fb/options-streamed.json)在 55 帧内打开并关闭菜单。[Gameplay 完整流程](../reports/tes4-1.0.228-cb6aa2fb/gameplay-streamed.json)使用 352,622 个基本块的构建，执行下列动作。

| 操作 | 目标像素 | 菜单及控件 | 原版处理入口 |
|---|---|---|---|
| 悬停并点击 Options | 303, 378 | 1044 / 5 | 005AF330、005A8050，随后调用 005AEE00 |
| 点击 Gameplay | 320, 208 | 1015 / 5 | 005AEFB0 |
| 切换常规字幕 | 390, 164 | 1020 / 3 | 00596170 |
| 返回 Options | 476, 349 | 1020 / 10 | 00596170 |
| 返回主菜单 | 320, 176 | 1015 / 2 | 005AEFB0 |

- 第 25 帧核对 Options 六个控件，第 45 帧核对 Gameplay 九个控件。第 60 帧检查内存地址 00AE1488 从 0 变成 1，开关文字批次从三个字形变成两个，并逐字节检查英文用户配置仅改变 `bGeneralSubtitles=0` 的末位。第 115 帧确认 Gameplay 关闭且 Options 保留。第 155 帧确认两个子菜单都已关闭，主菜单恢复 19 次绘制，期间字幕设置保持开启。
- 155 帧累计 7,558 次索引绘制，47,616,000 对交换像素完全一致。限速回环传输 57,666,397 B，滚动 1 秒峰值 1,966,080 B。缓存载荷 67,080,239 B，热读抽查新增 0 B。计数范围与[分块验收](browser-assets.md)相同。
- `WritePrivateProfileStringA` 只修改会话内个人 INI 已有的 ASCII 键。只读镜像和默认模板保持原样。跨进程恢复见下节。尚未实现添加与删除键、其他编码或通用文件写入。
- 这些交互诊断会让已知菜单音效的 `mmioOpenA` 从特定调用位置返回打开失败。未生成播放句柄。尚未验证声音、字幕实际出现在对白中、真实用户手势、焦点切换、New Game 或 60 FPS。

## 重启恢复与新游戏确认

```sh
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --restart-profile
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --new-game
```

### 重启恢复

[两次 Chrome 启动记录](../reports/tes4-1.0.228-cb6aa2fb/profile-restart-streamed.json)来自同一回环地址和临时浏览器用户目录。首个进程退出后才启动第二个进程。两次分别核对实际 Range、清单、缓存、鼠标分派、界面字形和用户 INI。首次启动从默认模板创建个人副本，开启常规字幕，保存版本从 0 变为 2。重启读到版本 2，常规字幕已经开启，未请求默认模板。再次点击关闭字幕后保存版本为 3。两次均完成 155 帧，复读抽查各新增 0 B。

[IndexedDB 存储](../web/vfs/profile_store.mjs)由宿主显式启用。传入稳定的安装与玩家配置标识，将返回对象中的 `existingIni` 和 `saveIni` 交给运行时的 `profile`，退出时关闭连接。每次提交在同一读写事务内核对版本和写入副本。版本冲突会拒绝覆盖，配额不足时保留原配置。诊断工具会清理临时目录，后续独立执行命令会从空配置开始。此测试仅覆盖同源、同浏览器用户目录的正常重启，不含断电恢复、存档或多设备同步。

### 新游戏确认

[Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/new-game-streamed.json)与[操作脚本](../tools/new_game_input.mjs)以 640 × 480 的英文主菜单为基准。点击 (152, 378) 后，菜单 1044 的控件 3 通过 005A8050 打开 MessageMenu。编号 1001 的对话框保存回调 005A7940 和起始编号 1。点击 (320, 264) 选择控件 5，回调读取 2，取消后对话框消失，主菜单恢复 19 次绘制。再次点击 New 后点 (320, 240) 选择控件 4，回调读取 1。

验收在 0051E6E0 入口停止，核对返回地址 005A7A1C、参数 1 和两个启动标志。记录包含此前 102 个交换帧，共 3,364 次绘制，核对了 31,334,400 对像素。限速回环共传输 57,599,738 B，滚动 1 秒峰值 1,928,941 B，复读新增 0 B。此路径仍使用 ESP 和媒体诊断配置，未测远端 R2、场景帧率或浏览器实际焦点切换。当时的本地跟踪在 007B6BC3 调用 NiTriStrips 的 +0x84 方法 00731680 时遇到未映射入口。该入口已在下节的构建中补译。

## 确认新游戏后的加载画面

当前 `post` 含 352,793 个基本块。以下步骤依赖上节的原版确认回调。Node 与 Chrome 使用同一份 Wasm，两个诊断都先取消一次，再确认新游戏。在 0051E6E0 处核对参数后解除单步观察，继续执行客体代码。

```sh
node tests/host/geometry_submit.mjs build/post
node tests/host/loading_forms.mjs build/post
node tools/trace.mjs build/post generated/post/initializers/initializers.json \
  --trace-forms --unregistered-graph --trace-new-game
.venv/bin/python -m tools.accept_graphics --chrome "$chrome"
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --loading-strips
```

1. [几何提交](../tests/host/geometry_submit.mjs)用 108 组输入检查 NiTriShape 和 NiTriStrips 的两个虚表槽、渲染器条件和调用栈。加载时的首批三角形带使用 FVF 0x112，步长 32 B，位置、法线和 UV 的偏移分别为 0、12、24。两个三角形取 4 个 16 位索引。WebGPU 按索引宽度区分管线，遇到可能引用保留重启索引的范围仍停止。
2. 首批绘制有两盏方向光和 8 级纹理。环境光与直接光分别乘材质对应分量，自发光只加一次。采样从选定 LOD 开始，支持关闭 mip 过滤、选择最近一级和线性混合相邻两级。[合成像素检查](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)让屏幕每像素对应 1.6 个纹素，两级纹理分别用纯红与纯绿，核对带内两个三角形和带外背景。16 位和 32 位索引均覆盖。
3. 加载画面的对象筛选从 0059F529 调用 004EFB70。类型 0x30 到 0x35 经过无符号边界检查和两条寄存器保存指令，在 004EFBB3 跳转。[导出检查](../tools/export/refine.py)核对表中六项与四个入口，保留整张表为数据。[Wasm 检查](../tests/host/loading_forms.mjs)遍历所有 256 个类型值，另测一次 ID 不匹配。需要世界数据的分支只验证到实际辅助函数入口。

[Node 记录](../reports/tes4-1.0.228-cb6aa2fb/loading-local-trace.json)使用本地镜像、模拟显示和仅有文件头的 Check.esp。第 205 次 Present 后进入新游戏，第 209 次后在 00691B9F 调用 `mmioOpenA`，请求 `amb_torchmounted_lp_01.wav`。菜单音效诊断不接受环境音路径，跟踪在此停止。没有改动声音实现。

[Chrome 分块记录](../reports/tes4-1.0.228-cb6aa2fb/loading-strips-streamed.json)使用带记录的 Check.esp 和真实 WebGPU。第 200 次 Present 后进入 0051E6E0。随后四帧各有一次带绘制，各帧总绘制次数依次为 6、6、15、15。以至少一个 RGB 分量非零为准，四帧的非黑像素数分别为 306,916、306,916、307,196、307,196。包含前面的菜单共检查 107 帧、32,870,400 对交换像素。此项验证离屏目标和画布一致，未与原版 Windows 截图作视觉对照。

| 传输范围 | 实际到达 | 滚动 100 ms 峰值 | 滚动 1 s 峰值 |
| --- | ---: | ---: | ---: |
| 从冷启动到第四个加载帧 | 57,754,701 B | 304,179 B | 1,966,080 B |
| 其中从确认回调入口到第四帧及已发起的读取结束 | 152,064 B | 152,064 B | 观察不足 1 s |

- 分段按同一组传输事件在确认回调入口切分。第四帧提交时仍有一次网格请求待完成。验收等待已发起的读取结束，期间不再运行客体指令。新增一个网格页、一个纹理页和一个 20,992 B 的索引分片。两张数据页合计 131,072 B。对每个文件核对页集合、索引和请求区间，缓存占用 67,091,787 B，抽查复读新增 0 B。
- 本次诊断报告为 4,334 B，单独允许至多 8 KiB 的回环结果提交。资源单次 Range 上限仍为 128 KiB。限速回环流量包含引擎、资源和对应清单，统计边界见[分块验收](browser-assets.md)。四帧样本含逐帧回读和等待，无法推断持续帧率。尚未验证角色创建、牢房、远端 R2 或 60 FPS。

## 模型读取与蒙皮分区

下列检查使用 1.0.228 的本地镜像和诊断后端。保留原来的 `--trace-new-game` 作为遇到未识别音效即停止的基线。在确认新游戏之后，额外的 `--no-world-fx` 允许已核对的 WinMM 调用位置对 `Data/Sound/FX` 下的 WAV 打开请求返回失败，最多记录 128 次。原版程序继续执行目录查找，安装目录的 `fx` 查询与 Mod 的 `Data/Sound/fx` 目录独立。此选项不启用声音，不用于正常浏览器入口。

```sh
node tools/trace.mjs build/post generated/post/initializers/initializers.json \
  --trace-forms --unregistered-graph --trace-new-game --no-world-fx
for test in scene_lists effect_order archive_array equipment_types mesh_variants skin_stream facegen_stat geometry_submit
do
  node "tests/host/$test.mjs" build/post
done
```

| 依赖顺序 | 原版入口 | 已核对的行为 |
| --- | --- | --- |
| 1 | 0086709B → 0086A430 | 两个场景链表共用节点释放方法。验证引用计数、析构分派、空闲链表与锁状态。 |
| 2 | 006055C7 → 0068AC80 | 两个插入点共用效果排序回调。64 个输入核对第一个排序键的类别、覆盖值和两个浮点字段，检查至名称查询入口。 |
| 3 | 004DB85C → 004DACA0 | 五个候选条目的指针与浮点值初始化为 0 和 FLT_MAX。 |
| 4 | 0050F915 | 15 个类型值对应 6 个分支。核对类型转换参数、x87 默认结果和两种栈清理路径。 |
| 5 | 0054AE76 | 七项网格路径表有两个目标。第一条路径从 0054B0A5 汇合，保留 EBP。默认路径从 0054B0A1 重新读取 EBP。 |
| 6 | 0070F73C 附近的 NiStream 工厂调用 | 在十项模型类型表中定位第 7、8、9 项（从 0 开始），依次为 NiSkinInstance、NiSkinData、NiSkinPartition。验证注册、RTTI、分配大小、虚表和读取方法。 |
| 7 | 0073DB7F、00769C2B | 前者按 8 字节步长构造网格条目并保留填充字节。后者按 44 字节步长构造蒙皮分区。核对 1、3、64 个条目的写入范围和数组析构参数。 |

[蒙皮测试](../tests/host/skin_stream.mjs)在分配器边界提供带保护区的内存或空指针，并执行翻译后的工厂代码。释放测试核对到数组析构调用入口。尚未验证完整生命周期、骨骼变换与最终蒙皮像素。

### FaceGen 文件大小与几何复制

加载线程在 0054BA7D 通过 [GetFileAttributesExA](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-getfileattributesexa) 查询 `Meshes\Characters\Imperial\HeadHuman.egm`，并使用返回结构的文件大小低 32 位。实现复用文件枚举的属性、修改时间和大小编码。查询只访问挂载目录的元数据，缺失时由客体选择后续路径。没有调用宿主文件系统，也没有将安装目录别名指向 Data。

[文件大小测试](../tests/host/facegen_stat.mjs)使用两层合成挂载，基础文件标为 100 B，覆盖文件标为 54,321 B。两种字符串长度表示都经过原版查询函数。安装目录未找到时返回 0，指定 Data 路径时取得覆盖层大小。测试内任何正文读取都会失败。此项不验证 EGM 内容或外观变化。

[几何测试](../tests/host/geometry_submit.mjs)检查 006F13C6 分派的 NiTriShape 和 NiTriStrips 克隆方法。在分配器与基类构造器边界提供测试对象，核对 640 B 大小、具体虚表及传给 007718F0 的源对象、目标对象和上下文。

### 蒙皮分区构建的停止点

[本地跟踪记录](../reports/tes4-1.0.228-cb6aa2fb/skin-local-trace.json)对应包含 353,149 个基本块的构建。确认回调在第 193 次模拟呈现之后进入，之后又完成 5 次呈现。21 次 FX 请求收到打开失败。线程 2 随后在 006F11E7 调用对象虚表的 +0x18 槽，返回地址 006F11EA。虚表 00A3AE20 对应 NiMaterialProperty，目标 006FFFF0 尚未导出。下一步需核对属性克隆的分配、构造、复制及引用关系。

本次共访问 1,113 个不同的 64 KiB 逻辑页。该计数来自本地镜像读偏移，无法推断线上传输量。多线程调度会影响停点前的页数和帧数。前文四帧 Chrome 记录来自较早构建。这里使用模拟显示、仅含文件头的测试 ESP 和媒体不可用诊断，尚未到达可交互的角色创建。

## 角色模型的内存序列化与顶点编号

本轮沿用上文的 1.0.228 镜像、仅含文件头的 Check.esp 和 `--no-world-fx` 跟踪命令。下表按加载路径排列。入口来自镜像的虚表与调用位置。[导出校验](../tools/analyze/nif.py)核对构造时写入的表、已有读取方法与目标槽。追加代码由原版指令翻译生成。测试中的分配结果和对象只用于独立验证。

| 路径 | 原版入口 | 验证范围 |
| --- | --- | --- |
| 属性复制 | 006F11E7 → 虚表 +0x18 | [六种属性](../tests/host/property_clones.mjs)分别检查 384 B 分配请求、构造器、复制参数、返回指针与栈。为分配、构造和共用复制调用提供测试返回值。核对材质连续 56 B 及其边界，另查透明度、模板与其他标志位。纹理深复制未独立验证。 |
| 对象登记 | 0070DC0C → +0x24 | 补齐 20 个方法入口。[登记测试](../tests/host/stream_registration.mjs)覆盖列表、条带和粒子数据，执行原版遍历和对子对象的访问。让插入方法按序返回成功和重复，检查重复父对象不会再次访问子对象。 |
| 内存流 | 0070EB11 → 0070C580 → 00811090 | [读写测试](../tests/host/memory_io.mjs)用原版方法设置本机字节序，验证容量为零、版本头、非对齐长度、写满、短读、读到末尾以及前后保护区。流的缓冲区在客体内存中。这里没有写入存档。 |
| 类型编号 | 0070FE0D → 006E3B90 → 0070E140 | 原版临时表有 37 个桶。[碰撞测试](../tests/host/stream_indices.mjs)在初始化 CRT 后使用单桶，覆盖同名不同地址、更新、16 位编号、回收顺序和锁状态。 |
| 对象写入 | 0071000D → +0x28 | 66 种登记类型对应 64 个不同入口。逐一核对虚表。对有名称和无名称的材质另执行完整写入，检查名称长度、额外对象数、空控制器链接、四组三分量颜色及两个标量。其余类型未逐类执行往返测试。 |
| 角色资源查询 | 00961409 → GetFileAttributesA | 先后遇到暗精灵耳部的 TRI、法线贴图 DDS 及 FaceGen 耳部贴图查询。扩展[元数据测试](../tests/vfs/profile.mjs)覆盖 TRI、EGM、EGT 和含有或省略 Textures 前缀的角色贴图。安装目录探测不会命中 Data 下的同名覆盖文件。测试禁止读取正文，资源回退仍交给客体。 |
| 三角形索引 | 0085019F → +0x60 | [网格测试](../tests/host/geometry_submit.mjs)逐一核对 32 个列表三角形和 5 段条带中的 21 个三角形。条带按段内奇偶交换前两个顶点。验证三个输出只写低 16 位，并检查栈和保留寄存器。 |
| 数组析构 | 00960AC9 → 00546310 | [清理测试](../tests/host/face_arrays.mjs)从 00546350 进入，按 24、56、32、120 B 四种步长覆盖 115 条记录，其中 110 条经回调、5 条内联。以空指针执行完整清理，按字节核对保留字段与填充。非空分支另核对释放参数，未用测试指针调用分配器。 |
| 字节数组复制 | 009639EF → 0054C2C0 | 在线程 3 的跟踪中出现。0054C7AF 和 00958963 均传入三个 16 B 的记录。[复制测试](../tests/host/face_arrays.mjs)在分配器返回处提供独立内存，运行原版正序遍历与字节复制。检查空记录、非对齐长度和写入保护区，随后覆盖源数据以验证副本独立。 |

```sh
for test in property_clones stream_registration memory_io stream_indices geometry_submit face_arrays
do
  node "tests/host/$test.mjs" build/post
done
node --test tests/vfs/profile.mjs
```

### 模型复制构建的停止点

[本地跟踪记录](../reports/tes4-1.0.228-cb6aa2fb/clone-local-trace.json)对应 353,934 个基本块的构建。确认新游戏后模拟呈现从 210 增至 215，21 次 FX 打开请求返回失败。线程 3 在 006F2EB4 经 EAX 调用 006F2A60，返回地址 006F2EB6，第二个参数为 0x80000005。此处加载 00ACF760，值为空时安装默认函数。下一步应核对默认入口的范围检查和 006F2A9E 跳转表，以及全局槽已有函数时的分支。当前仍未验证角色创建界面或可操作的牢房。

从启动至停止共计 4,512 次逻辑页访问，涉及 1,250 个不同的 64 KiB 页，其中主文件 722 页、网格归档 133 页、纹理归档 225 页。按[本地读序回放](../tools/perf/page_reuse.mjs)，32、64、96 MiB 的 LRU 缓存分别需重新读取 9、1、0 页。在此样本中，64 MiB 增至 96 MiB 仅减少一次重读，未调整在线缓存大小。该模拟未计索引、压缩、去重、预取、Wasm 传输和网络时序，不能推算 R2 峰值带宽或帧率。

## B2 · 默认纹理、物品菜单和压缩动画

对应 1.0.228，构建包含 354,645 个基本块。先核对镜像的函数表、调用点和原版分支，再翻译这些入口。加载阶段依赖关系如下。

1. 模型复制会请求缺省纹理。006F2A60 在全局槽为空时安装回调。验证 10 个颜色选项、越界、缓存复用和已安装的回调。[测试](../tests/host/fallback_textures.mjs)同时检查第 0 和第 5 项。
2. 后续计算进入 CRT 的 [fmod 分类表](../tools/analyze/crt.py)。16 项指向 6 个入口。原先分步计算余数时，商乘以缩放后的除数会丢失低位。[项目内的 FPREM 翻译](../tools/export/extended.py)在两个有限非零输入的指数差至少为 64 时对同一缩放除数取余，保留 C2 让客体继续迭代。用 35 个有限值组合检查结果。特殊值只检查选中的异常入口。见[数值测试](../tests/host/fmod.mjs)。
3. 进入物品与魔法菜单需要先绑定控件，再执行列表比较。新增 18 张菜单表，含 17 个不同的开关分支。用 Wasm 对照[菜单快照](../tools/hud_snapshot.mjs)，23 种布局共核对 5,934 个绑定。物品栏覆盖 256 种类型与 9 个类别的组合，以及 9 次原版排序。同类项仅核对交给次级比较器的参数。另测魔法分类、名称前缀、消耗、同场景距离与有符号字段。
4. 动画流先请求压缩变换、控制点和基函数对象，随后另一条流请求压缩标量。已核对 70 种类型的读取和写入表。变换与标量分别经虚表槽 19 和 23 调用，公用 007874D0。[样条测试](../tests/host/spline_transform.mjs)以 4、5、6、7、8、12 个控制点构造数据，按 de Boor 算法独立计算三次样条。旋转分量按原版分段近似归一化。各组覆盖首尾和中间共 17 个时刻、重复时间缓存、非零标量偏移。缺失标量通道另查保留值。

```sh
for test in fallback_textures fmod menu_tiles inventory_sort list_comparators spline_transform
do
  node "tests/host/$test.mjs" build/post
done
```

### Chrome 分块验收

```sh
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --loading-assets
```

[16 帧记录](../reports/tes4-1.0.228-cb6aa2fb/loading-assets-streamed.json)使用本机 HTTP、Chrome Worker、WebGPU、带测试记录的 Check.esp 和 balanced 传输配置。原有 `--loading-strips` 仍停在第 4 帧。新的诊断只在确认新游戏后启用环境音效不可用的返回路径，共 21 次。声音实现未变。

从第 200 次呈现进入加载，至第 216 次停止。前两帧各 6 次绘制，随后十帧各 15 次，最后四帧分别为 91、91、236、238 次。每帧有一次条带绘制。连同主菜单共核对 120 帧，画布与离屏目标的 36,864,000 对像素全部相同。逐帧回读与输入观测会影响时序。该实验不测 60 FPS，也未验证与 Windows 原版画面一致。

| 统计范围 | 计量的到达字节 | 滚动 100 ms 峰值 | 滚动 1 s 峰值 | 滚动 5 s 峰值 |
| --- | ---: | ---: | ---: | ---: |
| 从冷启动到第 16 个加载帧 | 67,810,863 | 327,680 | 2,031,923 | 8,840,119 |
| 其中从确认入口到第 16 帧 | 10,096,991 | 327,680 | 2,029,056 | 7,675,806 |

冷启动合计包括引擎包 18,664,900 B、资源包 47,741,575 B 和清单与索引 1,404,388 B。统计不含页面脚本和协议开销。最大单次 Range 与峰值在途数据均为 131,072 B。校验器用客体读过的 64 KiB 页去查独立的索引记录，核对每个包的字节区间，拒绝重复传输和额外预取。缓存占用 67,075,242 B，接近 64 MiB 上限。指定的热读探针从缓存恢复 187 次，没有新传输。此次确认后的统计窗口约 8.01 秒，受本机节流与诊断开销影响。仍需在 R2 上复测延迟、抖动和缓存淘汰。

### 压缩动画构建的停止点

[本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/spline-local-trace.json)使用相同 Wasm、模拟显示和仅有文件头的 Check.esp，启动与确认后各自最多执行 45,000 个调度片。取消后再确认，从第 202 次呈现到第 270 次共增加 68 次。物品与魔法菜单均有已绑定控件。线程 3 在 14 个工厂的流中请求索引 3 的 bhkCapsuleShape，进入未映射的 0075E000，返回地址为 0070F740。下一步先核对胶囊、组合形状、刚体与碰撞对象的最终虚表和流读取入口，再检查运行时的碰撞数据。尚未到达可操作的牢房。

本地 6,336 次逻辑页访问涉及 1,506 个不同页，其中主文件 722 页、网格归档 314 页、纹理归档 298 页。按本地访问序列回放，32、64、96 MiB 的纯页 LRU 分别重读 12、4、0 页。浏览器缓存还容纳索引与编码数据，不能直接套用模拟结果。

## B2 · 刚体、组合碰撞体和几何查询

从上次的 0075E000 开始，按新游戏加载中实际遇到的入口推进。下面的地址是 1.0.228 的客体虚拟地址。测试使用自行构造的内存数据，原版函数由 C++ 编译为 Wasm 执行。

| 前置步骤 | 补齐的路径 | 验证 |
| --- | --- | --- |
| 从 14 个工厂的流中取索引 3 至 6 | bhkCapsuleShape、bhkListShape、bhkRigidBody、bhkCollisionObject | [导出器](../tools/analyze/nif.py)核对 74 种流类型的读写入口。四个新增工厂分别分配 20、20、28、20 B。构造过程中可能多次安装基类表，修改最终写入指令的负例必须被拒绝。 |
| 建立流对象 | 虚表槽 26、27、29 分别提供大小、读取和缓冲区 | [流测试](../tests/host/rigid_stream.mjs)检查胶囊、组合形状、刚体的 48、28、224 B 数据，遍历刚体分配的 16 种对齐位置与重复访问标志。输入版本值 6 和 11 走直接读取，旧版本转换尚未覆盖。另检查碰撞对象的 16 位标志、两次链接、重复绑定和释放。 |
| 子对象就绪 | 007335BB 通过虚表 00A4B0AC 遍历子形状 | [列表测试](../tests/host/list_children.mjs)覆盖 0、1、2、9、64 个元素及有无独立过滤数组。检查每对指针和过滤字、迭代终止值、子对象引用和析构。空列表不会主动访问第一个元素。 |
| 胶囊构造完成 | 007D9E80 设置端点及半径，007DA890 计算变换后包围盒 | [胶囊测试](../tests/host/capsule.mjs)核对 9 个包围盒、125 个方向的支撑点和 10 条射线。投影相同时选第二端点。射线测试对照本机 Unicorn 2.1.4 独立运行 007DA230 的结果。 |
| 建立刚体运动对象 | 00750EF0 选择 6 张虚表，00751092 进入惯量设置 | [运动测试](../tests/host/motion_methods.mjs)从选择器进入，运行原版对齐适配器，在底层分配处提供内存。76 组输入覆盖六种类型、等惯量与不等惯量的自动选择、不同质量、轴顺序、质心偏移和初始速度。类型 6 按原版跳过动态参数设置。 |
| 刚体查询形状边界 | 00751247 → 008092C0 → 007D6AF0 | [凸多面体测试](../tests/host/convex.mjs)独立变换八个角点并计入半径和容差，核对 8 组边界。另以两组四顶点数据测试 16 种掩码和 80 次方向查询，核对顶点编号及坐标。 |

**轴向射线的特殊情况。** 半径为 1，端点位于 y = −2、2。从 y = −6 到 6 的轴向射线，原版 x86 与 Wasm 都返回约 0.5833333 的命中比例，反向为 0.25。保留这一不对称行为。两者对起点在内部、超出长度上限和恰好达到上限的样本也一致。此项仅对照该函数的输入输出，仍需在场景中检查角色移动与接触。

```sh
for test in collision_shapes rigid_stream list_children capsule motion_methods convex
do
  node "tests/host/$test.mjs" build/post
done
```

### 亮度纹理与第二组碰撞对象

进入凸多面体计算后，线程 3 在 006C5851 返回点之前调用 D3DXGetImageInfoFromFileInMemory，输入长 87,509 B。按[本地纹理归档校验](../tests/test_dds_archive.py)，相同长度的 36 个 DDS 都是 256×256、9 级的 L8。加入 L8 后跟踪越过了这个调用。没有锁定具体文件名。

[解析器](../web/host/d3dx.mjs)新增四种非压缩格式。查询返回来源的格式和级数，创建纹理时转换到 BGRA8，L8 复制亮度到三个颜色通道并使用不透明 alpha。完整链保留所有原始级别，缺级时才按现有过滤路径补齐。两种 BC 设备配置都覆盖 L8。当前版本仍限制为二维、紧密排列的像素数据，创建时要求宽高为 2 的幂。

| 归档 DDS 格式 | 数量 |
| --- | ---: |
| DXT1、DXT3、DXT5 | 5,188、5,144、7,105 |
| L8 | 415 |
| A8R8G8B8 | 72 |
| A4R4G4B4 | 48 |
| R5G6B5 | 1 |

共 17,973 个 DDS。校验只读取头部和声明长度并精确比对所有 mip 的合计字节数。像素测试使用生成的数据，未对归档中的所有纹理逐像素比对。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m unittest tests.test_dds_archive
node --test tests/host/d3dx.test.mjs tests/host/d3d9.test.mjs
```

支持 L8 后，下一条包含 13 个工厂的流在索引 3 至 5 依次使用 bhkBoxShape、bhkRigidBodyT 和 bhkPrismaticConstraint。流类型总数增至 77。箱体数据为 32 B。带变换的刚体申请 80 B，向前取下一个 16 B 对齐地址，前一字节保存偏移。测试覆盖 16 种余数，析构执行到 00401DD0 入口时核对待释放的原始地址。滑动约束的对象表有 37 项，紧随其后的 6 项属于 20 B 数据块的独立虚表。客体保留指向数据块起点加 4 的指针。此处未验证约束求解或实际门体运动。

### 刚体构建的停止点

[本地跟踪记录](../reports/tes4-1.0.228-cb6aa2fb/physics-local-trace.json)对应 355,642 个基本块、323 个分派单元的构建。使用模拟显示、仅有文件头的 Check.esp，音视频仍走不可用路径。取消后再确认新游戏，模拟呈现从 202 增至 273，共 71 次。线程 3 在 0070F740 的返回点之前请求六项工厂表的索引 1，即未映射的 BSBound 工厂 00751D80。下一步核对该类的中心与半尺寸读取，再处理同一条流的索引 3，对应 NiBSBoneLODController，检查骨骼细节层级关联和切换。

从启动到停止累计访问 6,774 次逻辑页，涉及 1,754 个不同的 64 KiB 页，其中主文件 722 页、网格 369 页、纹理 491 页。32、64、96 MiB 的纯页 LRU 回放分别重读 13、5、0 页。该结果只描述本地读序。先前 Chrome 的 16 帧验收对应更早的构建，未覆盖这里的物理加载与亮度纹理。尚未验证角色创建、牢房控制、R2 真实带宽或 60 FPS。

### 骨骼、变形与场景碰撞

进入同一段加载流程后，先后遇到三组 NiStream 类型。每次先验证注册点、工厂、构造和虚表，再由 Wasm 执行原方法。测试只在分配入口提供带保护区的内存。

- 六项工厂表中的 BSBound 读写中心和半尺寸。NiBSBoneLODController 将骨骼引用关联到节点。测试用四级合成数据检查链接和层级掩码。
- 十二项表中的 NiGeomMorpherController 引用 NiMorphData。六组往返覆盖相对标志、目标名和顶点数组，驱动读写槽 7、10 与控制器查询槽 29、30。
- 十五项表中的 hkPackedNiTriStripsData、bhkPackedNiTriStripsShape、bhkMoppBvTreeShape 分别描述网格、形状和碰撞树。读写验证覆盖 20 B 三角形、12 B 顶点及 16 位计数后未对齐的 12 B 子形状记录。

碰撞树的流对象表从 00A451A0 开始，共 39 项。紧邻的 00A4523C 是原生 Havok 对象的独立虚表。00751247 调用其第 3 槽 00805CF0，经 00817CD0 转发到子形状表 00A45584 的第 3 槽 00795F00。测试用三个顶点计算旋转、缩放和平移后的包围盒，检查容差、半径、缩放数据恢复和临界区释放。另有三种约束与滑动约束共用 20 B 布局，均测试了构造、缓存复用及各自的六项载荷表。尚未验证物理求解。

场景遍历 006F5680 从栈上传递回调，0043F75A 将 004D30D0 写入 00ACF7A4。测试在两层树上检查空子节点、递归计数、节点标志和回调终止遍历。使用无刚体的合成碰撞对象，未覆盖全部实体分支。

### 模型与动画类型盘点

```sh
.venv/bin/python -m tools.analyze.mesh_types ../retro-gaming-site/game/oblivion.img
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m unittest tests.test_mesh_types
for name in bone_lod morph_stream packed_stream collision_shapes rigid_stream collision_visit; do
  node tests/host/$name.mjs build/post
done
```

离线检查按偏移顺序扫描 Meshes.bsa，每项输入和解压前缀均限制为 4 KiB。结果只说明类型声明能否匹配当前配置。原版 1.0.228 中的 120 种声明已有 87 种匹配。加入有限铰链、布娃娃和柔性约束后，所有声明均匹配的文件从 9,012 增至 9,287 个。剩余缺口按文件统计时，同一文件可以缺多个类型。

| 文件 | 全部声明已匹配 | 仍有缺项 | 跳过旧版 NetImmerse |
| --- | ---: | ---: | ---: |
| NIF | 7,446 | 580 | 6 |
| KF | 1,841 | 2 | 0 |

该扫描不在启动时运行，也没有向 R2 请求资源。

### 碰撞过滤器

主线程在 007C182C 通过游戏过滤器的第二个虚表指针发起碰撞对检查。构造函数 006F5450 在对象的 +8、+12、+16、+20 字节处安装四个接口。各表首项都调用 0074A2C0，写入单字节结果并返回该字节的地址。测试对两张掩码表分别写入可预测的位模式，覆盖每个 32 × 32 组合、同组和跨组、父级对象查找、子形状索引、相邻编号及特殊标志。该测试在独立的 Wasm 实例中运行。

```sh
node tests/host/game_filter.mjs build/post
```

### 碰撞对的新增与移除

007C182C 返回非零结果后，007C1849 按两个对象的类型选择监听器的第 2 槽。007C1889 的移除路径使用同样的索引调用第 3 槽。构造函数 007C8D40 安装 00A4B9D8 并将物理世界指针保存在偏移 8。测试遍历八行八列，每次只填一个监听器，分别检查过滤拒绝、空类型表项、命中和移除时没有现有记录。命中时执行到 007CFBF0 入口，核对正负偏移还原的两端对象、碰撞输入指针及单字节模式写入。测试未创建完整的接触记录。

```sh
node tests/host/pair_listener.mjs build/post
```

### 碰撞对构建的停止点

[本地碰撞对跟踪记录](../reports/tes4-1.0.228-cb6aa2fb/pairs-local-trace.json)对应 358,074 个基本块、326 个分派单元的构建。以本地 1.0.228 镜像、模拟显示、仅有文件头的 Check.esp 和音视频不可用路径运行。先取消再确认新游戏，模拟呈现由 201 增至 274。主线程通过碰撞过滤与监听器分派，在 006F250D 调用 NiStringExtraData 虚表 00A3DD68 的第 6 槽时停下。未映射目标为 0072A0E0，返回地址为 006F2510。下一步检查 16 B 副本的构造、字符串所有权和复制映射，随后重放同一路径。

从启动到该处共访问 7,287 次逻辑页，其中 2,045 个不同的 64 KiB 页包含主文件 722 页、网格 396 页、纹理 755 页及其他资源 172 页。纯页 LRU 回放在 32、64、96 MiB 缓存下分别重读 15、5、0 页。这些计数不含请求合并、预取和传输开销，也不能预测帧率。本轮未重跑浏览器 WebGPU 验收，尚未验证角色创建、牢房操作、R2 带宽或全程 60 FPS。

### 场景复制、材质与粒子更新

沿上一构建的停止点恢复了三组复制处理。

- 006F250D 先检查附加数据的第 20 槽，再通过第 6 槽复制。NiStringExtraData、NiBinaryExtraData、NiTextKeyExtraData 的测试覆盖空值、二进制内嵌零、关键帧数组和名称。复制后改写输入，确认目标拥有独立存储。基类通过 006F1210 更新指针映射。
- 下一份流的 18 个类型中，索引 6、7、8 依次为 NiAlphaController、NiMaterialColorController、NiPoint3Interpolator。另补入归档中使用的 NiSpecularProperty 和 NiBlendPoint3Interpolator。控制器的三张跳转表需等流类型入口加入后再解析。测试遍历选择字节的全部 256 种值，通过插值器和实际材质写入函数检查环境光、漫反射、高光、自发光四组三分量的独立性及范围限制。
- 006F252D 在复制控制器链时请求 007776C0。新增的 39 组场景方法覆盖第 6 槽复制和第 14 槽的后续处理。测试对全部 39 种检查首个分配请求。纹理变换控制器额外执行完整复制，包含递归复制浮点插值器、引用计数与单桶映射复用。其他类型的全部复制分支还需实际场景验证。

NiParticleSystem 是场景节点的子对象。00700909 通过第 24 槽调用 0072F810，依次涉及第 29 槽变换更新和第 30 槽包围球更新。Wasm 测试覆盖有无父节点、局部及世界空间、四种缩放比例共 16 种组合。这一步只检验场景更新。

复制几何数据时，00747ED1 调用 NiPSysData 第 20 槽获取活动粒子数。新增的 15 张表对应粒子数据、发射器和修改器。Wasm 测试对 16 位容量边界、待加入粒子和相邻时间戳进行检查。位置随速度及各自经过的时间变化。删除首项、中间项或末项时，验证 10 个数组使用一致的末项替换规则，检查边界外的保护区。未验证所有发射器的运行效果或粒子屏幕绘制。

随后，004755C9 通过控制器链第 21 槽进入 NiPSysEmitterCtlr。已核对发射器、粒子更新、重力强度、修改器启停、可见性和纹理变换六种控制器的时间更新调用。测试用带缓存的布尔及浮点插值器驱动链表，检查可见性、重力与启停值。发射器测试覆盖未绑定目标下的倒退时间重置。纹理变换测试覆盖没有插值器的分支。完整发射和纹理动画仍需实景验证。

### 模型类型覆盖增量

新增 10 种流类型后，原版 1.0.228 的 120 种已识别声明中有 97 种匹配配置。7,922 个 NIF 和全部 1,843 个 KF 的声明均已匹配。104 个 NIF 仍有缺项，另跳过 6 个旧版 NetImmerse 文件。该清单仅用于安排实现顺序，不代表所有文件都能完整载入。

- 球形载荷为 8 B，凸变换载荷为 80 B。测试覆盖 16 种原始地址余数、缓冲区边界、初始单位变换和两种版本的读取。
- 34 个模型同时声明 bhkBlendController、bhkBlendCollisionObject。混合碰撞对象的版本 7 记录比版本 8 和 11 多 8 B。测试检查读游标和两个排队引用。
- 75 个模型声明 BSFurnitureMarker。原版每项占 16 B。最后两个字节在读取时分别处理，写出时重复使用第一个。用不同的输入值验证该行为，并检查构造期间临时名称的释放。

```sh
for name in extra_clones material_stream scene_clones rigid_stream blend_collision furniture_stream particle_scene particle_data controller_ticks; do
  node tests/host/$name.mjs build/post
done
```

### 粒子更新构建的停止点

[本地粒子更新跟踪](../reports/tes4-1.0.228-cb6aa2fb/particle-local-trace.json)对应 362,216 个基本块、328 个分派单元。使用原版 1.0.228 镜像、模拟显示、仅含文件头的 Check.esp 和音视频不可用路径。取消一次再确认新游戏后，模拟呈现从 196 增至 272，增加 76 次。线程 3 在下一张十项工厂表的索引 4 请求 bhkTransformShape，入口 00733E50 未映射，返回点为 0070F740。下一步应核对其工厂、变换载荷、子形状链接和释放。此前验证的是 bhkConvexTransformShape，两个类型有各自的工厂和虚表。

启动至本次停止点共访问 7,493 次逻辑页，涉及 2,145 个不同的 64 KiB 页，其中主文件 722 页、模型归档 430 页、纹理归档 821 页。用同一读序回放 32、64、96 MiB 缓存分别重读 15、5、1 页。这次 96 MiB 缓存也发生了一次重读。以上是本地访问记录，未计入 R2 请求合并或网络传输。尚未在此版本验证浏览器 WebGPU 实景、角色创建、牢房操控或持续 60 FPS。

## B2 · 碰撞范围、约束和接触管理器

本轮新增 9 种 NiStream 类型。用原版 1.0.228 镜像重扫模型归档，每个文件最多解析 4 KiB 前缀。120 种已识别声明中有 106 种已注册。8,032 个 NIF 中，7,977 个声明齐全，49 个仍有缺项，6 个旧版 NetImmerse 文件跳过。1,843 个 KF 的声明全部匹配。缺项最多的是 NiAmbientLight，涉及 17 个模型。声明覆盖率只说明工厂名称匹配，不能推断整个对象图已能加载。

| 路径 | 原程序行为和回归检查 |
| --- | --- |
| bhkTransformShape | 读取子形状编号，等待对象表就绪再解析。检查有效和空引用、材质上限、80 B 载荷的单位矩阵及 16 种地址余数下的释放地址。 |
| 角色碰撞范围 | 00753540 取世界容差的一半，007B6260 按父子顺序合成矩阵，再调用子形状的包围盒方法。父变换绕 Z 轴转 90° 并平移至 (8,10,12)，子偏移 (2,3,4) 后中心应为 (5,12,16)，X 和 Y 半长互换。 |
| 约束和形状 | 铰链与硬弹簧的载荷各占 20 B，前 4 B 存放各自的虚表地址。三角带载荷 48 B，按 16 B 对齐，多球体载荷 16 B。用版本 6、11 验证读取长度和两端保护值。 |
| 接触管理器 | 007CFC92 根据两种碰撞类型选择工厂。007C50E0 用相对偏移还原双方对象，申请 156 B 并调用 007C4FF0。测试只代供分配器返回的存储，检查正负偏移、对象顺序、碰撞优先级和写入边界。 |
| 粒子发射器 | 速度、初始半径、寿命、偏角共用浮点采样路径。分别更新偏移 24、64、72、32 的值，逐字检查其余载荷保持不变。 |

```sh
.venv/bin/python -m tools.analyze.mesh_types ../retro-gaming-site/game/oblivion.img
for name in rigid_stream collision_shapes pair_listener scene_clones controller_ticks; do
  node tests/host/$name.mjs build/post
done
```

### 接触管理器构建的停止点

[本地接触管理跟踪](../reports/tes4-1.0.228-cb6aa2fb/contacts-local-trace.json)对应 363,007 个基本块和 328 个分派单元。使用原版 1.0.228、模拟显示和仅含文件头的 Check.esp，沿用音视频不可用路径。取消后再次确认新游戏，模拟呈现从 192 增至 269。线程 1 通过接触管理器构造后，在 007CEEA1 用索引 1、步长 52 B 调用分派器偏移 0x1694 的函数表。目标 0081D2A0 未映射，返回点 007CEEA8。下一步应验证 0081D320 注册的回调、两个形状的类型查询和两张 32 × 32 选择表。

启动到停止点累计访问 7,503 次逻辑页，涉及 2,150 个不同的 64 KiB 页，其中主文件 722 页、模型归档 432 页、纹理归档 824 页。按此次顺序回放 32、64、96 MiB 缓存分别重读 13、4、0 页。此前 96 MiB 缓存曾出现重读。实际带宽还取决于 R2 请求合并、预取和淘汰策略。这是本地模拟显示跟踪，尚未验证角色创建、牢房操控、实景 WebGPU 帧率或 R2 带宽曲线。

## B2 · 碰撞分派和原生约束

[分派验证](../tools/analyze/havok.py)从两个原始注册入口恢复回调。导出时验证构造指令、调用点、表的边界和内容。运行时仍由原程序根据两个形状的类型选择方法。

1. 外层注册把 48 B 的回调记录扩展为 52 B，放在分派器偏移 0x1694 处。两张 32 × 32 的表都为类型 0 保留空处理。其余格子初始使用通用回调。
2. 通用回调 0081D2A0 调用双方形状的第 2 号虚表项，用第一个类型乘 32 加上第二个类型作为索引。输入偏移 12 的字节选择 0x190 或 0x590 处的表。取出的编号选中 0x990 起始、步长 20 B 的记录。
3. [碰撞分派测试](../tests/host/agent_bridge.mjs)在独立的分派器状态下逐个执行 24 个注册函数，检查 47 次注册的方向、通配符和模式标记。变换形状与盒体相遇后，以内部 MOPP 形状再次查表。原程序先申请 16 B，再申请 64 B。释放时顺序相反。测试提供分配器返回的存储并核对两次释放的参数。
4. [大小类别测试](../tests/host/agent_heap.mjs)覆盖第 12 类、用途编号 28 的分配与释放。分别给线程本地表和全局表填入不同大小，检查本地优先、空指针回退和全部 16 种地址余数。
5. [原生约束测试](../tests/host/constraint_data.mjs)执行五种构造函数，再从虚表读取类型和两份布局。下表按原版程序的输出顺序记录各字段，单位为字节，计数列除外。

| 约束 | 第 8 号方法的四个输出 | 第 4 号方法启用时的大小和计数 | 关闭时的大小和计数 |
| --- | --- | --- | --- |
| 限角铰链 | 0, 272, 68, 7 | 60, 7 | 60, 7 |
| 硬弹簧 | 0, 48, 28, 1 | 8, 1 | 0, 0 |
| 布娃娃 | 0, 336, 108, 9 | 72, 9 | 72, 9 |
| 滑动 | 0, 288, 84, 7 | 60, 7 | 60, 7 |
| 铰链 | 0, 208, 44, 5 | 40, 5 | 0, 0 |

环境光、线框、抖动、布尔和整数附加数据加入后，原版 1.0.228 的声明覆盖为 111/120。8,032 个 NIF 中 8,009 个声明齐全，17 个缺项，6 个旧格式跳过。全部 1,843 个 KF 的声明齐全。布尔附加数据只占一个字节，读取后归一化为 0 或 1，整数保留完整 32 位。工厂和读写检查未覆盖这些属性的最终画面效果。

用已构建的 `build/post` 和对应的 `generated/post` 执行回归。各用例使用独立的 Node 进程，按顺序运行，失败时在对应文件停止。

```sh
node tests/post_window.mjs
```

### 原生约束构建的停止点

[本地约束跟踪](../reports/tes4-1.0.228-cb6aa2fb/constraints-local-trace.json)对应 368,412 个基本块和 334 个分派单元。原版 1.0.228 在模拟显示下完成取消和确认新游戏，模拟呈现从 203 增至 279。线程 1 通过 00810C57 的原生约束查询后，在 00810C65 调用 00A4B884 的第 3 号虚表项。目标 007C6020 负责累加返回的布局，返回点为 00810C68。该次加载访问 2,149 个不同的 64 KiB 页，32、64、96 MiB 缓存回放分别重读 12、4、0 页。

### 仿真岛构建的停止点

[仿真岛和首次访问跟踪](../reports/tes4-1.0.228-cb6aa2fb/island-local-trace.json)对应 368,508 个基本块和 334 个分派单元。把五种原生约束的实际布局交给仿真岛，按不同于加入顺序的次序移除。各项合计回到零，峰值保留为 336。再输入首项 512、第二项 80 的测试布局，验证峰值采用两项中较大者。

原版 1.0.228、模拟显示、仅含文件头的 Check.esp 和音视频不可用路径下，取消后确认新游戏，模拟呈现从 203 增至 282。线程 1 已通过 00810C65，下一次未映射发生在 0075163B 调用 00A4B41C 第 7 号虚表项。目标 007BD6E0，返回点 0075163E。表后紧接 TtNarrowPhase，下一步应核对构造函数和 007C0860、007BCB10 两个子调用的参数及副作用。

#### 加载时资源访问集中度

[统计代码](../tools/perf/page_reuse.mjs)从确认新游戏开始，以相邻两次模拟呈现为区间，单独保留停止时尚未结束的区间。只在逻辑页首次出现时计数。重复访问和淘汰后重读不会抬高首次访问计数。

- 确认前已访问 1,109 页。之后 79 个完整区间新增 1,042 页，未结束区间新增 3 页，合计 2,154 页。累计访问 7,510 次，回放 32、64、96 MiB 缓存分别重读 13、4、0 页。
- 第 74 至 76 个区间分别新增 142、128、219 页。峰值区间的 219 页中，纹理归档 203 页，模型归档 16 页。按每页 64 KiB 折算，峰值涉及约 13.69 MiB 逻辑页容量。另有 29 个完整区间没有新增页。
- 后续应在多次冷启动中对齐加载事件，找出稳定复现且可以提前获知的纹理页，再按 R2 预取预算安排请求。这里的区间没有固定时长，不能直接当成 60 FPS 帧或带宽采样。压缩、去重、缓存和网络传输量仍要单独测量。尚未验证实景 WebGPU、持续 60 FPS、角色创建和牢房操控。

### 碰撞分派与加载峰值复测

- 0075163B 的虚调用进入窄相碰撞检测。用原版 Wasm 验证碰撞对的顺序、反向去重和回调。五个分区遍历入口按无符号范围判断 0 至 6 的标签。四处专用注册共取出 24 个不同的回调地址，测试覆盖正反记录和盒形支撑顶点的 8 个方向组合。
- 按 [Direct3D 9 纹理混合规则](https://learn.microsoft.com/en-us/windows/win32/direct3d9/texture-blending)，固定功能管线在 COLORARG1 为 TEXTURE 且未绑定纹理时停止当前和后续纹理层，沿用入射颜色。已锁定资源或已绑定的 A8 仍单独检查。
- [两次相同构建的冷启动记录](../reports/tes4-1.0.228-cb6aa2fb/support-local-trace.json)使用 3b55d17 的 Wasm 和 358d62d 的统计代码。两次均在确认后完成 95 次模拟呈现，分别记录到 4 和 5 次空纹理层绘制，随后线程 3 在 00751247 调用球体边界方法 007D3D00，返回点为 0075124A。报告中的 support 是临时构建名，复测时可替换为对应版本的 post。
- 两次峰值分别出现在第 74 和 73 个区间。按文件比较全部页号，集合相同。报告中 ranges 每项是从零开始的逻辑页号和连续页数。模型 16 页分布在 9 段，纹理 203 页分布在 18 段，最长一段从 16635 页开始，长 85 页。单次读取这段涉及约 5.31 MiB 原始页容量。
- 这些页只用于定位候选热点。预取时还要按 Mod 提供者、内容版本、压缩后物理位置及缓存命中筛选。平衡模式的预取上限为 2 MiB，单次突发上限为 256 KiB。不能把逻辑连续页直接拼成一次 R2 请求，也不能用呈现序号触发预取。

### 球形碰撞构建的停止点

构建含 371,672 个基本块、336 个分派单元。球形构造函数在偏移 12 处写入半径。测试将实例挂到带旋转和位移的角色碰撞体上，按三个半径和世界容差组合检查边界及相邻内存。以下两条路径使用相同的 Wasm，原版 1.0.228 和测试插件 Check.esp，音视频均走不可用路径。

- [本地 Chrome 分块验收](../reports/tes4-1.0.228-cb6aa2fb/sphere-streamed.json)使用 WebGPU 和 BC 纹理。取消后再次确认新游戏，检查连续 16 次加载呈现。仅加载阶段在 8,108 ms 内收到 10,293,599 B，峰值在途 152,064 B。100 ms 和 1 s 窗口峰值分别为 327,680 和 2,029,056 B。窗口统计包含按需读取，与调度器的单次令牌额度含义不同。此次测试使用本地 HTTP 服务，无法据此推断公网 R2 表现或实景帧率。
- [本地模拟显示跟踪](../reports/tes4-1.0.228-cb6aa2fb/sphere-local-trace.json)从 186 次呈现走到 281 次。确认后累计 95 次加载呈现。访问 2,390 个不同的逻辑页，32、64、96 MiB 缓存回放分别重读 15、6、0 页。第 74 个区间的 219 页和前两次记录完全一致。该跟踪仍有 5 项图形接口和 21 项世界特效不可用。
- 线程 1 经 006FDC07 调用虚表 00A3C5D0 的第 6 项，目标 007104E0 尚未映射，返回点 006FDC0A。009CA895 的类型名和 007103A0 返回的类型对象指向 bhkBlendCollisionObjectAddRotation。下一步核对分配 76 B、基类构造 00710700、复制助手 00710630 和偏移 40 处的 9 个旋转分量。这个运行时派生类与模型文件中声明的 bhkBlendCollisionObject 需要分开处理。
- 复查原版模型归档后，8,026 个 Gamebryo NIF 和 1,843 个 KF 的 120 种声明均已匹配配置。这里只验证了类型声明和工厂入口。另有 6 个旧版 NetImmerse NIF，5 个标记模型使用内嵌名称，1 个有独立类型目录，其中 BSKeyframeController 和 NiKeyframeData 未直接匹配当前名称表。

复测命令

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tests/post_window.mjs
node tools/trace.mjs build/post generated/post/initializers/initializers.json \
  --trace-forms --unregistered-graph --trace-new-game --no-world-fx
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --loading-assets
```

### 派生碰撞对象与释放顺序

- [复制测试](../tests/host/blend_rotation.mjs)直接运行 00710370，确认运行时派生类型的 76 B 布局。再从虚表第 6 项复制，检查基类字段、9 个旋转分量、克隆表去重和对象边界。
- 十二个包装函数从全局变量装入回调并作为第三参数传给 006F5680。只登记能核对调用点的回调。使用带空子节点的原生遍历验证 006F5890 的引用释放，关闭递归时保留子节点上的碰撞对象。
- [刚体测试](../tests/host/rigid_release.mjs)从 0072AD20 进入。引用计数归零后执行刚体析构和基类清理。运动类型 6 与 7 各释放一次旧运动状态。实体偏移 100 是 hkSpatialRigidBodyDeactivator。共享时只减引用，独占时先以分配类别 40 释放，再以类别 42 释放刚体。测试仅在堆释放边界接管。
- [刚体构建跟踪](../reports/tes4-1.0.228-cb6aa2fb/release-local-trace.json)从 200 次呈现到 296 次，第一次触发休眠对象析构，停在 007D0A40。[同一 Wasm 的 Chrome 验收](../reports/tes4-1.0.228-cb6aa2fb/release-streamed.json)检查 16 次加载呈现。独立的[浏览器重启测试](engine-stream.md)记录引擎块的冷启动和复用情况。
- [休眠对象构建跟踪](../reports/tes4-1.0.228-cb6aa2fb/spatial-local-trace.json)通过上述析构，随后在 0074547E 按字节表跳转到 00745498。原模块已有分派指令，缺少 12 个目标。补入前验证无符号上界、32 项选择表、目标表和保持 EDX 的两个参数装载。[Wasm 用例](../tests/host/component_widths.mjs)验证 32 个输入分别追加 1 至 4 个宽度值，0、33 和无符号最大值不修改输出。

两次加载的峰值不同。刚体构建在第 6 和 74 个区间都新增 177 页，报告按最早区间归因。休眠对象构建第 73 个区间新增 229 页，其中 213 个纹理页。之前三次相同的 219 页峰值只能说明那些跟踪之间存在重合。不能把某个呈现序号或完整峰值集合直接固化到客户端。

### 附加几何数据

[组件宽度构建的模拟记录](../reports/tes4-1.0.228-cb6aa2fb/widths-local-trace.json)从 202 次呈现走到 299 次。线程 1 在 0070F73C 使用工厂列表的第 2 项，表内依次是 NiTriStripsData、NiAdditionalGeometryData。后者从 0078B86F 注册，分配 44 B。此处的工厂调用在 [Chrome 的 16 次加载呈现验收](../reports/tes4-1.0.228-cb6aa2fb/widths-streamed.json)范围之外。

模型归档前缀只能反映文件顶层类型目录。此前 120 种声明全匹配不能证明运行时使用的所有类型已经覆盖。NiAdditionalGeometryData 是根据实际工厂列表和注册位置补入的第 121 个配置项。当前跟踪还没有把这次调用归因到具体文件。

[附加几何测试](../tests/host/additional_geometry.mjs)经过原版工厂和第 7 号读取槽。分别读取零条和两条附加流描述符，每条从 25 B 文件记录展开为 28 B 内存对象，核对 6 个字段、类型字节、游标和分配边界。再从第 10 号槽写回独立缓冲区，逐字节核对输入与输出。两例的数据块计数均为零，尚未单独覆盖完整顶点载荷。

### 附加几何数据构建的停止点

构建含 371,923 个基本块和 337 个分派单元。两个报告中的 Wasm SHA-256 一致。使用原版 1.0.228、测试插件 Check.esp 和音视频不可用路径。

- [本地 HTTP 和 Chrome WebGPU](../reports/tes4-1.0.228-cb6aa2fb/streams-streamed.json)验证点击新游戏、取消、再次确认和随后 16 次非空加载呈现。加载阶段 8,084 ms 内收到 8,896,351 B，1 秒窗口接收峰值为 1,942,528 B，峰值在途 152,064 B。不同运行的 16 次呈现并不总覆盖相同的资源请求，不可把字节差异解释成缓存节省量。
- [模拟显示跟踪](../reports/tes4-1.0.228-cb6aa2fb/streams-local-trace.json)从 209 次呈现到 304 次。访问 2,390 个不同逻辑页，32、64、96 MiB 缓存分别重读 15、6、0 页。第 73 个区间出现 219 页的峰值。仍有 5 项图形接口和 21 项世界特效不可用。
- 线程 1 进入数组构造助手 00401080，回调 006FF310 未映射，返回点 004010A4。006FF483 处传入回调，元素跨度为 104 B。外层构造函数 006FF3C0 写入虚表 00A3AC88，结合 006FF4B0 和 009CB46B 的类型信息可定位 NiBlendAccumTransformInterpolator。另一个传入相同回调的地址是 00728334，需要单独验证可达性。下一步检查构造、默认变换和数组释放。

### 动画数组与嵌套约束

[混合变换测试](../tests/host/blend_accum.mjs)覆盖 0、1、2、7、255 个元素的初始化和逆序释放。[数组测试](../tests/host/array_elements.mjs)覆盖另四个构造回调。[约束工厂](../tests/host/constraint_factory.mjs)验证 14 个选择值、两个空分支、越界输入与 12 个具体包装类型。之后，[模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/wrappers-local-trace.json)停在 00802220，调用点为 00810C57，虚表为 00A4495C。

原版方法将布局查询交给内层约束，每层额外增加 64 B 求解描述和两个结果。运行时缓冲查询直接转发。[约束测试](../tests/host/constraint_data.mjs)覆盖五种内层类型、双层包装、启用和停用可选缓冲、释放时的引用计数。加载阶段跟踪预算从 45,000 轮增至 75,000 轮，启动与菜单阶段仍为 45,000 轮，总呈现上限仍为 360。诊断预算不影响浏览器游戏运行。

### 嵌套约束构建的停止点

构建含 372,640 个基本块和 338 个分派单元。以下两份记录使用相同 Wasm。

- [本机 Chrome WebGPU](../reports/tes4-1.0.228-cb6aa2fb/malleable-streamed.json)验证确认新游戏后的 16 次非空加载呈现。加载阶段 8,580 ms 接收 8,765,279 B，1 秒窗口峰值 1,942,528 B，峰值在途 196,608 B。
- [模拟显示](../reports/tes4-1.0.228-cb6aa2fb/malleable-local-trace.json)从第 198 次到第 295 次呈现，访问 2,420 个不同逻辑页。32、64、96 MiB 的逻辑页缓存分别重读 17、6、0 页。线程 1 在 0071A648 通过 00A4BDD8 的槽 2 调用 00753570，返回点为 0071A64B。此前只恢复该表槽 5 的包围盒查询。

### 形状替换与重叠对象

[独立测试](../tests/host/simple_phantom.mjs)经原版表 00A4BDD8 执行形状替换。未挂入世界时，检查旧形状引用、重复赋值、借用形状和空监听器清理。世界锁定时，检查类型 5 的延迟操作持有两个对象，当前形状不变。单测未执行后续解锁。槽 7 查询重叠列表时只写一个结果字节。

构建含 372,871 个基本块和 338 个分派单元。[Chrome WebGPU](../reports/tes4-1.0.228-cb6aa2fb/phantom-streamed.json)的 16 次加载呈现耗时 8,115 ms，收到 10,293,599 B，1 秒峰值 2,073,600 B。相同 Wasm 的[模拟显示跟踪](../reports/tes4-1.0.228-cb6aa2fb/phantom-local-trace.json)从第 207 次到第 304 次呈现。过滤器通过后，007C1849 调用世界对象偏移 0x6C 处的监听器。虚表 00A40288 的槽 2 指向尚未映射的 007C2930。

### 碰撞监听器、避障盒与 MOPP 字节码

[重叠事件测试](../tests/host/pair_listener.mjs)验证过滤器拒绝、单侧和双侧监听器、添加与移除。该构建通过 [Chrome WebGPU 加载测试](../reports/tes4-1.0.228-cb6aa2fb/overlap-streamed.json)，[模拟加载](../reports/tes4-1.0.228-cb6aa2fb/overlap-local-trace.json)继续到虚表 00A3B380 的槽 5。随后恢复 AABB 基类的 12 个槽与避障盒派生类的 16 个槽。两类的包围盒复制都通过了带符号零、无穷大、NaN 位模式及输出两端边界测试。

[避障盒构建](../reports/tes4-1.0.228-cb6aa2fb/avoid-local-trace.json)在操作码 40 处跳到 008331DC。该跳转没有压入返回地址。第一处 MOPP 查询恢复后，[模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/mopp-local-trace.json)在相同操作码处到达另一解释器的 008371EC。[同版 Chrome 测试](../reports/tes4-1.0.228-cb6aa2fb/mopp-streamed.json)在新游戏加载前 16 次呈现期间接收 10,948,959 B。

四个解释器从 00832A12、008367D4、00836F30、00837990 读取操作码。每处都有独立的 32 项目标表，随后是内容相同的 108 B 映射。[分析器](../tools/analyze/havok.py)验证比较、缺省跳转、表摘要、代码与数据边界及可能绕过检查的入口。[Wasm 测试](../tests/host/mopp_query.mjs)遍历四处的所有字节值，核对分支入口，另外执行第一处解释器的结束和三个轴向操作码。其余分支仍需结合真实数据验证语义。

### 四处 MOPP 分派完成后的构建

373,393 个基本块、338 个分派单元，验证 6,146,380 个地址。[Chrome WebGPU](../reports/tes4-1.0.228-cb6aa2fb/queries-streamed.json)核对新游戏确认后的 16 次加载呈现，7,428 ms 内接收 11,321,183 B，1 秒峰值 2,118,144 B，峰值在途 152,064 B。[同版 Wasm 的模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/queries-local-trace.json)完成 97 次加载呈现后，首次停在 D3DXLoadSurfaceFromSurface，返回点为 00478E5B。现场代码对源纹理和目标纹理逐层获取表面，矩形及调色板均为空，过滤参数为 0xFFFFFFFF，色键为零。调用返回后立刻锁定目标表面。

### D3DX 整层复制

[调用现场](../reports/tes4-1.0.228-cb6aa2fb/surface-local-trace.json)请求把格式 21 的 BGRA 像素转为格式 0x35545844 的 DXT5。此前只支持解码方向。[实现](../web/host/d3dx.mjs)现在可以在等尺寸、具有 CPU 后备存储的表面间复制同格式数据，将 BC1、BC2、BC3 解码成 BGRA8，以及把 BGRA8 编码成 BC3。仅处理空矩形、空调色板、默认过滤及无色键的调用。锁定中的表面会拒绝复制。渲染目标回读、缩放和其他转换仍保留明确停止原因。

[BC3 编码器](../web/host/bc3.mjs)按块选择两个颜色端点，量化到 RGB565 后选取最接近的插值色。透明度独立使用 3 位索引。编码属于有损压缩，尚未与原版 D3DX 做逐场景画质比较。[单测](../tests/host/d3dx.test.mjs)覆盖单层写入、块边界、透明度索引、末级裁剪、失效引用、锁定冲突和受管纹理上传。

[BC3 构建的 Chrome WebGPU 验收](../reports/tes4-1.0.228-cb6aa2fb/bc3-streamed.json)仍仅覆盖 16 次非空加载呈现。同一份 Wasm 的模拟运行有两种结果，不能只依据其中一次判断是否修复。

- [一次完成复制](../reports/tes4-1.0.228-cb6aa2fb/bc3-local-trace.json)后，图像读取器释放过程调用 007B71B0。
- [另一次未执行复制](../reports/tes4-1.0.228-cb6aa2fb/surface-null-local-trace.json)。00541C1A 调用 00478C90，目标格式 DXT5，尺寸 32×32。00478E20 取源纹理的第 0 层，指针为零，返回点 00478E30。旧报告没有保留的纹理和渲染对象。后续[内存预留实测](host.md#d3d9-图形数据与-1-gib-地址空间)定位了源纹理分配失败。

### 图像读取器释放构建的停止点

此构建 373,414 个基本块、338 个分派单元。[读取器释放测试](../tests/host/reader_release.mjs)对 NIF、TGA、SGI、DDS、BMP 分别调用原版构造及销毁方法，核对临界区回收、内部释放顺序和是否释放对象。未覆盖每种格式的所有解码方法。

[读取器模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/readers-local-trace.json)使用 1.0.228、Check.esp、模拟显示，以及音频、视频和部分世界特效不可用路径。记录到 3 次 D3DX 表面复制。呈现次数从 211 增至 308，期间记录 98 次条带绘制，绘制次数不代表完成的帧数。读到 2,479 个不同逻辑页，按 32、64、96 MiB 缓存容量重放时分别重读 20、7、0 页。

线程 3 在 007B5EA1 经表 00A4F1B0 偏移 0x0C 调用 00809680，返回点 007B5EA4。该版本的 97 次加载呈现来自模拟跟踪。

### 凸形状、碰撞接触与角色代理

[凸形状测试](../tests/host/collision_shapes.mjs)用 00809620 构造 hkConvexTransformShape，验证子对象引用和四个向量的复制。00809680 合成父子变换，将容差和输出地址传入子形状的包围盒查询。修复源纹理内存预留后，两次模拟均运行至碰撞接触对象的释放入口 007C5070。

[接触管理测试](../tests/host/pair_listener.mjs)通过原版对象检查释放时的 156 B 大小、分配类别 31 和实际指针。接触数据重排用到两次 MOVNTPS。Wasm 按原始位写入 16 B，保留比较标志，不模拟非临时写入对 CPU 缓存策略的影响。[模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/contact-release-local-trace.json)完成 7 次表面复制后进入 00754B30。

[角色物理代理测试](../tests/host/character_proxy.mjs)经 00A41CC8 的第 2 号槽更新空接触集合。偏移 8 处的刚体监听器移除时保留空位，偏移 12 处的碰撞监听器移除时压紧列表。重复操作须保留其他监听器并恢复临时分配游标。该用例不覆盖完整角色移动。

### 角色代理构建的停止点

角色代理构建含 373,910 个基本块、338 个分派单元。[模拟加载](../reports/tes4-1.0.228-cb6aa2fb/character-proxy-local-trace.json)从 213 次呈现推进到 319 次，7 次表面复制均有源和目标，无分配失败记录。线程 1 在 00754E7C 调用监听器表 00A3D0FC 偏移 8 的 00719F50，返回点 00754E7F。

[同一 Wasm 的 Chrome WebGPU 测试](../reports/tes4-1.0.228-cb6aa2fb/character-proxy-streamed.json)以本地 HTTP 分块读取资源，检查了前 16 个加载帧。单次 Range 最大 128 KiB，加载阶段到达 10,883,423 B，100 ms 窗口峰值 348,672 B，1 s 窗口峰值 2,094,592 B。这是本地加载测试，不能据此推断公网 R2 表现或游玩帧率。

### 角色接触、状态切换和最近接触点

[监听器测试](../tests/host/character_proxy.mjs)通过 00A3D0FC 的槽 2、3 检查接触进入和离开。只比较过滤字段的低 6 位，层号 0x14 会增加计数，移除时零值不会下溢。[模拟加载](../reports/tes4-1.0.228-cb6aa2fb/proxy-contacts-local-trace.json)随后到达控制器 0072083C 的状态分派。[同版本 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/proxy-contacts-streamed.json)保留了 16 帧及网络到达量。

[控制器测试](../tests/host/controller_state.mjs)覆盖状态 0、1、2、4、5、6 的编号。状态 0 在控制器偏移 0x1F4 的 0x100 位清零时切换到状态 2，将待处理状态重设为 11。测试给状态 2 安装计数回调，检查它收到控制器对象且只调用一次。完整状态 2 的运动仍待验证。

[状态 0 模拟加载](../reports/tes4-1.0.228-cb6aa2fb/controller-entry-local-trace.json)在 007EB879 调用表 00A4DC70 偏移 4 的 008329B0。[接触点测试](../tests/host/closest_point.mjs)检查第一个结果、距离减小、相等、增大、负值和 NaN。接受记录时两个 16 B 向量一起复制，阈值与距离同步更新。

### 最近接触点构建的停止点

最近接触点构建的 374,415 个基本块分布在 338 个分派单元。[模拟加载](../reports/tes4-1.0.228-cb6aa2fb/closest-point-local-trace.json)使用原版 1.0.228 和 Check.esp，禁用部分世界特效。呈现计数从 212 增至 316，7 次表面复制都有有效源和目标，未记录纹理分配失败。线程 1 到达 00828C57，经表 00A483C4 偏移 4 调用 007A2BA0，返回点 00828C5A。

[同一 Wasm 的 Chrome WebGPU 测试](../reports/tes4-1.0.228-cb6aa2fb/closest-point-streamed.json)验证了前 16 个加载帧。使用本地 HTTP，单次 Range 最大 128 KiB。加载阶段 7,363 ms 内到达 11,145,567 B，100 ms 窗口峰值 320 KiB，1 s 窗口峰值 2,118,144 B。模拟呈现计数与浏览器加载样本不能用于计算实际游玩帧率，也不能替代公网 R2 测试。

### 刚体接触、定时偏移和矩阵设置

[刚体接触测试](../tests/host/body_contacts.mjs)核对 007A28D0 的构造和 007A2950 的销毁。接触记录保留根形状指针和叶节点编号，同一刚体只增加一次引用。槽 2 清空三个并行数组并释放引用，重复清空安全。球形碰撞体分别验证了类型 1 和低 6 位层号 0x14 的记录路径。

[刚体收集器构建](../reports/tes4-1.0.228-cb6aa2fb/body-contacts-local-trace.json)在 0053F051 停止。根据映射表和分派测试确定跳转位置为 0053F04A，报告的 jumpSite 来自静态分析。原版在读出字节映射后先保存 EDI，再按 EAX 跳转。此前的通用规则要求两条指令相邻。[定时偏移测试](../tests/host/timed_offsets.mjs)固定线程局部随机种子，逐个验证 -1 到 12 的映射、非法索引及计时器未到期的路径。

[修复跳转后的模拟加载](../reports/tes4-1.0.228-cb6aa2fb/timed-offsets-local-trace.json)经 00974C68 请求 D3DXMatrixRotationYawPitchRoll。[只实现旋转的同一 Wasm](../reports/tes4-1.0.228-cb6aa2fb/rotation-only-local-trace.json)继续经 00974C44 请求 D3DXMatrixTranspose。按 [D3DX 的旋转约定](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxmatrixrotationyawpitchroll)，行向量依次绕 Z、X、Y 轴旋转。宿主以双精度计算后写回单精度，未验证与微软库逐位相同。[原版函数测试](../tests/host/d3dx_rotation.mjs)经 00895820 调用两项导入，在同一地址转置，将矩阵复制到指定槽，越界索引不调用导入。

### 世界计时器

[矩阵构建](../reports/tes4-1.0.228-cb6aa2fb/matrix-pair-local-trace.json)在 007BFD11 经 00A4B8C4 槽 3 请求 007C71E0。[世界计时器测试](../tests/host/world_timer.mjs)使用原版模拟对象，检查时间达到 63 时起点移回 33，事件和时间步一起平移，步长和倒数保持一致。用例没有活动模拟岛。

[计时器构建](../reports/tes4-1.0.228-cb6aa2fb/world-timer-local-trace.json)已越过该调用，进入粒子发射器更新。0076586B 通过 NiBoolInterpolator 表 00A43D00 偏移 0xB0 调用 00787FF0，返回点 00765871。两次构建各有配套的 [Chrome 加载间隔和接收量](performance.md#逐帧加载和分块接收)。

### 粒子发射器和渲染目标参数

[发射器布尔通道测试](../tests/host/controller_ticks.mjs)经普通和时间线插值器方法表，确认未设置的值 2 与固定的值 0、1 分开处理。存在关键帧数据时，即使缓存了布尔值也不能当作常量。[模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/bool-pose-local-trace.json)记录了 25 次世界特效不可用，线程 1 进入 0086BC35。按原版 0086BAE8 的跳转表和 EAX 的值 4 确定其来源。

[渲染目标测试](../tests/host/target_parameters.mjs)逐项检查 25 个索引跳向 23 个分支入口。完整执行了越界、固定 256×256 和索引 4 的尺寸查询，后者使用合成对象绑定三个原版读取方法。尚未逐项执行其他分支的完整参数计算。

### 渲染目标参数构建的停止点

[渲染目标参数构建](../reports/tes4-1.0.228-cb6aa2fb/target-parameters-local-trace.json)含 374,866 个基本块，339 个分派单元。原版 1.0.228、Check.esp、模拟显示、部分世界特效和媒体不可用路径。呈现计数从 211 增至 316，仍有 25 次世界特效不可用记录。7 次表面复制均成功，渲染目标从 3 个增至 4 个，目标存储从 3,686,400 B 增至 4,915,200 B。

线程 1 在 006C9477 经 00A37610 偏移 0x10 调用 006D2480，返回点 006C947A。原版该方法返回 00AE7088。009C8010 使用名称 00A377E8（NiDX9TextureBufferData）和父类型 00AE6FBC 初始化它。006C9480 正在沿父类型检查 00AE6FBC。

[同版本本地 Chrome WebGPU](../reports/tes4-1.0.228-cb6aa2fb/target-parameters-streamed.json)检查前 16 个加载帧，7,278 ms 内到达 11,080,031 B。单次 Range 最大 128 KiB，100 ms 峰值 320 KiB，1 s 峰值 2,139,136 B。最后两段提交间隔合计 5,012.7 ms，其中运行时执行 1,947.7 ms、异步等待 3,063.9 ms。[计时口径](performance.md#逐帧加载和分块接收)不能区分所有等待来源，也不能用于证明 60 FPS。

### 离屏清屏和场景遍历

[纹理缓冲区测试](../tests/host/texture_buffer.mjs)使用原版静态初始化函数写入父子类型，保留和断开父类型指针分别验证匹配和跳过。相同颜色表面会走原版绑定缓存，空表面和越界索引会失败。

[本地模拟跟踪](../reports/tes4-1.0.228-cb6aa2fb/rtbuffer-local-trace.json)在返回点 006C99FD 捕获一次离屏清屏。矩形覆盖 640×480 表面的第 0 级，格式 21，颜色 0x00121B1B，深度 1，模板值 0。此前的模拟显示只接受黑色清屏。现在仅新游戏跟踪允许有效的离屏目标，并核对分辨率、层级、透明度和资源生存期。

[独立 Chrome 回读](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)复现这次清屏，检查格式 21、22、32、33 的两个对角像素和后备缓冲区中心像素。XRGB 和 XBGR 的透明度读回 255。该测试没有在浏览器内运行至完整场景。

随后 00708A65 经表 00A585E0 偏移 0x4C 调用 008580F0，00708A7A 调用同一对象的偏移 0x50。[场景遍历测试](../tests/host/shader_accumulator.mjs)检查 BSShaderAccumulator 的类型、未开始或相机为空时的退出路径，以及多次开始时保留首次设置的相机。

### 阴影场景和可见网格

[场景收集器构建](../reports/tes4-1.0.228-cb6aa2fb/accumulator-local-trace.json)在 00708969 通过 ShadowSceneNode 的第 31 号槽调用 00866700。返回点 0070896C。这个位置在六个裁剪平面的检查之后。

[可见节点测试](../tests/host/visible_nodes.mjs)设置一个带五个子项的 NiNode。启用一个裁剪平面时，跳过空项、隐藏项和界外项，按顺序收集 NiTriShape 和 NiTriStrips。禁用该平面后收集三项。另一路经实际分派进入阴影节点，检查全局相机、引用计数和场景标志，停止在创建渲染对象之前。该测试未验证阴影绘制结果。

### 场景时间回调和距离计算

[可见网格构建](../reports/tes4-1.0.228-cb6aa2fb/visible-nodes-local-trace.json)在 0086B761 通过全局指针 00B4F1A4 调用 00404A90。指针由 0040E4C2 写入。[时间回调测试](../tests/host/scene_delta.mjs)检查了两种模式、空回调、调用方清栈和 x87 返回值。

[时间回调构建](../reports/tes4-1.0.228-cb6aa2fb/scene-delta-local-trace.json)在 00499136 停止。004990FD 按节点偏移 0x290 的字节减二查表。比较和无符号跳转之间的 FSTP 保留整数标志。两个分支进入 00499161 执行反向除法，另一个经 00499165 跳过除法。[距离计算测试](../tests/host/distance_scale.mjs)检查了全部 256 个字节值及对象匹配的特殊路径。

### 首次离屏索引绘制

[距离计算构建](../reports/tes4-1.0.228-cb6aa2fb/distance-scale-local-trace.json)到达 DrawIndexedPrimitive，返回点 006CBF2A。此前绘制路径拒绝已绑定的纹理表面。现在使用第 0 个颜色目标所绑定的 mip 级别，检查深度尺寸和读写冲突，管线按实际颜色格式缓存。XRGB 和 XBGR 保留清屏写入的不透明 alpha。[独立 WebGPU 测试](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)对四种格式的第 1 级分别读回绘制区、裁剪外区域和原后备缓冲区。

[本地新游戏跟踪](../reports/tes4-1.0.228-cb6aa2fb/offscreen-draw-local-trace.json)使用原版 1.0.228、Check.esp 和模拟显示，记录了 25 次世界特效不可用、7 次成功表面复制和一次离屏绘制。该绘制使用 640×480 的第 0 级，16 位索引和包含 38 个三角形的条带。线程 1 随后在 00872621 跳到 0087302E。栈上的第一个值不是返回地址。0087260B 从栈偏移 0x14 读到 96，经 00873FB0 的字节映射得到 71，再从 00873C74 的第 71 项（从零计）取得目标地址。

[改动前](../reports/tes4-1.0.228-cb6aa2fb/distance-scale-streamed.json)和[改动后](../reports/tes4-1.0.228-cb6aa2fb/offscreen-draw-streamed.json)分别用本机 HTTP 分块服务验证同一 Wasm 的前 16 个加载帧。后一次 7,341 ms 内收到 10,686,815 B，最大单次 Range 为 128 KiB，100 ms 和 1 s 的峰值分别为 320 KiB 和 2,052,608 B。异步等待共 3,579.4 ms，开始等待时只有纹理、只有网格、有多类读取、没有待处理读取分别占 964.6、962.0、1,647.8 和 5.0 ms。这些分组不证明等待由对应资源引起。最后两个提交间隔共 5,017.9 ms，执行本身占 2,272.4 ms。浏览器尚未运行到这次场景绘制，仍需单独验证真实 R2 和游玩帧率。

### 场景分派和向量变换

[分派测试](../tests/host/scene_dispatch.mjs)覆盖 415 个有效输入、紧邻上界的值和两种高位为 1 的值。207 个目标中，最后一个与越界路径共享 00873C5D。输入 96 的分支把四个参数和 ECX 传给 008ED080。导出器在场景代码可达后检查上下界、完整表摘要和指令边界，确认没有新的直接跳转绕过比较。

[分派修复后](../reports/tes4-1.0.228-cb6aa2fb/scene-dispatch-local-trace.json)第一次停在 00871A96 调用的 D3DXVec3TransformNormal。[方向变换修复后](../reports/tes4-1.0.228-cb6aa2fb/scene-directions-local-trace.json)走完两次方向变换和归一化，进入 00871400 调用的 D3DXVec3TransformCoord。[Wasm 测试](../tests/host/d3dx_rotation.mjs)分别验证了原版方向循环和坐标调用点，包括返回指针、栈平衡、平移和透视除法。[宿主测试](../tests/host/d3dx_math.test.mjs)另测输入输出重叠、零长度和缓冲区边界。

[同版 Wasm 的 Chrome 采样](../reports/tes4-1.0.228-cb6aa2fb/scene-directions-streamed.json)在补坐标变换之前记录。385,161 个基本块，343 个编译单元。前 16 个加载帧 7,376 ms 到达 10,555,743 B，最大 Range 128 KiB，100 ms 峰值 348,672 B，1 s 峰值 2,116,967 B。最后两个提交间隔共 5,211.8 ms，执行 2,536.8 ms，异步等待 2,670.8 ms。样本使用本地 HTTP 和 640×480，未覆盖后续世界场景。

### 顶点声明调用点

[坐标变换修复后](../reports/tes4-1.0.228-cb6aa2fb/scene-coordinates-local-trace.json)线程 1 在 006D6066 通过设备表偏移 0x158 调用第 86 号槽 CreateVertexDeclaration，返回点 006D606C。该构建将它记录为 reserved86。原版在 006D6015 开始按 8 字节步长写入结束元素，流号 0xFF、类型 0x11，元素数组来自对象偏移 0x2C，输出位于偏移 0x30。[宿主实现](../web/host/d3d_declaration.mjs)参考了同工作区 `retro-gaming-site/glbridge/d3d9proxy/d3d9_proxy.c` 中的 `device_create_vertex_declaration` 和 `decl_get_declaration`。

[设备测试](../tests/host/d3d9.test.mjs)验证了最多 64 项和额外的结束标记、调用栈保护、复制和公开引用计数。设备绑定保留内容，最后一个公开引用释放后再查询会创建新的来宾指针。GetDeclaration 的数量是含结束项的输出参数。只有逐字节匹配固定管线 0x102、0x112、0x152 的声明才能直接用于现有绘制，其余布局仍需按着色器语义处理。

### 顶点通道和转换函数注册

[声明修复后](../reports/tes4-1.0.228-cb6aa2fb/vertex-declaration-local-trace.json)在 006D4C6E 跳到 006D4C75。这里按 15 种属性和更新掩码选择跳过、延后变换或调用 006D4240。后者按属性加一分派，再按蒙皮影响数选择权重和骨骼索引来源。[通道测试](../tests/host/vertex_channels.mjs)核对了各分支写入的源地址、宽度、步长和格式。四个影响时，权重读取 12 B，源步长为 16 B。

[通道修复后](../reports/tes4-1.0.228-cb6aa2fb/vertex-channels-local-trace.json)在 006D4531 经 ECX 调用 006D3300。006D6090 从全局表 00AE70A0 取目标格式所在的行，经 0070D8E0 按源格式写入地址。006D60EA 注册等宽浮点复制。[转换测试](../tests/host/vertex_converters.mjs)实际运行 8 行各 34 次注册，包含源格式 0 和超出上界的 33。共 29 个不同转换入口，另有 00818730 空操作。对 006D3300 的 1 至 4 分量分别测试跨步复制、16 位索引重排和空数据清零。其余转换函数的输出仍需逐项验证。

### 可编程着色器绑定与矩阵常量

[转换函数修复后](../reports/tes4-1.0.228-cb6aa2fb/vertex-converters-local-trace.json)在设备槽 107 SetPixelShader 停止，返回点 006C44BD。[当时的 Chrome 构建](../reports/tes4-1.0.228-cb6aa2fb/vertex-converters-streamed.json)运行前 16 个加载帧，7,652 ms 收到 11,604,319 B，单次 Range 最大 128 KiB，100 ms 峰值 375,014 B，1 s 峰值 2,160,128 B。

[着色器宿主](../web/host/d3d_shader.mjs)独立保存顶点和像素程序、浮点向量、整数向量及布尔常量。浮点寄存器按本地代理分配 256 和 224 个槽，整数和布尔各 16 个槽。相同字节码的公开对象可以独立释放。释放后仍绑定的程序会保留编译结果，读回时重新提供公开指针。设备重置会清空两个阶段的绑定和常量。可编程绘制尚不能回落到固定管线，否则会把着色器的输出误当作固定光照结果。

[绑定后](../reports/tes4-1.0.228-cb6aa2fb/shader-bindings-local-trace.json)参数值 23 通过 008B2BF2 的第 5 项跳到 008B2E7E。这里复制偏移 0x940、0x980 和 0x9C0 的三张矩阵，按行向量顺序相乘后转置。[参数测试](../tests/host/shader_parameters.mjs)检查 88 个有效值、三个越界值和 26 个目标。参数 11、12、23、24 分别验证原乘积、求逆、转置和逆转置，在下一次虚调用前检查栈和浮点结果。[宿主测试](../tests/host/d3dx_math.test.mjs)另测输入重叠、行交换、可选行列式及奇异矩阵。

### 首次可编程绘制的输入

[首次可编程绘制](../reports/tes4-1.0.228-cb6aa2fb/shader-parameters-local-trace.json)通过 006CBF07 所在基本块调用 DrawIndexedPrimitive，返回点 006CBF2A。流 0 步长 72 B，按位置、法线、颜色、UV、切线、副切线排列。顶点程序实际使用位置、切线、副切线、法线、UV，对应字节偏移 0、48、60、12、40。像素阶段使用 0、1、4 号二维采样器。顶点和像素常量缓冲区分别为 352 B、112 B。该构建在提交前停止。后续接入的可编程条带路径见下文。

[同版 Chrome 采样](../reports/tes4-1.0.228-cb6aa2fb/shader-parameters-streamed.json)为 385,895 个基本块、344 个编译单元的构建。前 16 个加载帧 7,462 ms 接收 10,752,351 B，最大 Range 128 KiB，100 ms 峰值 320 KiB，1 s 峰值 2,094,592 B。最后两个提交间隔合计 5,015.8 ms，执行 2,004.9 ms，异步等待 3,008.1 ms。本机回环测试没有到达可编程场景，仍需单独实测 R2 和交互帧率。

### 首次隔离回放

[新的分支](../web/host/d3d_draw.mjs)接受单流浮点布局、SM2 顶点和像素程序、二维纹理以及通过状态检查的索引条带。[WebGPU 后端](../web/gpu/programmable.mjs)在首次创建管线时让出执行，复用相同着色器、布局和渲染状态的管线，缓存上限 256 项。其他绘制状态仍可能在提交前停止。

[模拟显示](../reports/tes4-1.0.228-cb6aa2fb/program-strip-local-trace.json)在 006CBF2A 返回前主动停下供回放。该条带含 109 个三角形，步长 72 B，16 位索引。采样器 0 是 64×64 DXT1，采样器 1 和 4 分别为 16×16 和 128×128 XRGB。两次[独立回放](shaders.md#从新游戏跟踪回放实际输入)均在 640×480 目标中观察到 7 个像素变化。这只说明该条带有输出。保留前序颜色和深度的实际调用验证见下文。

[接入后本机 Chrome](../reports/tes4-1.0.228-cb6aa2fb/program-strip-streamed.json)前 16 个加载帧耗时 7,312 ms，接收 11,276,639 B。单次 Range 最大 128 KiB，100 ms 峰值 320 KiB，1 s 峰值 2,118,144 B。该窗口只计加载阶段，未计入此前下载的 Wasm 和菜单资源。

### Alpha 比较函数的两条分支

[本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/scene-strip-local-trace.json)的 `--trace-scene` 选项只在核对两个程序摘要、顶点布局、绘制状态和常量后模拟提交，计数单列在 `frames.simulated`。这次模拟完成一条 109 个三角形的绘制，随后在 008737EF 通过选择值 4 跳到 00873814。

008737EF 和 008738AA 都从属性字偏移 0x100 的第 10 至 12 位提取选择值。两张表分别从 00874150、0087416C 开始，七个入口共用代码，值 7 走默认分支。原版向状态 25 写入的比较函数依次为 8、2、3、4、5、6、7、1。[导出检查](../tools/analyze/renderer.py)校验掩码、范围、条件跳转和每个表项。[Wasm 测试](../tests/host/alpha_compare.mjs)在调用状态设置函数前核对两条路径的 32 组栈参数。构建增加到 385,903 个基本块，仍为 344 个编译单元。

### 从分块冷启动连续绘制到首个三角形列表

```sh
.venv/bin/python -m tools.accept_winmain --packed --scene-list --image ../retro-gaming-site/game/oblivion.img --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
```

[Chrome 测量](../reports/tes4-1.0.228-cb6aa2fb/scene-list-streamed.json)使用原版 1.0.228 和 Check.esp，继续沿用媒体和 25 项世界特效不可用的诊断配置。先经原版菜单取消再确认新游戏，验证 106 次加载呈现。进入离屏阶段后，[只读观察器](../tests/host/scene_strip.mjs)在每次提交前后复制 640×480 BGRA 目标。所有绘制使用同一颜色目标、mip 和深度视图，保留此前的清屏和 38 个三角形的固定管线条带。首条绘制之前已有 4,599 个像素不同于清屏色。

| 顺序 | 图元 | 三角形数 | Alpha 测试 | 等待编译次数 | 颜色变化像素 |
| ---: | --- | ---: | --- | ---: | ---: |
| 1 | 条带 | 109 | 关 | 1 | 7 |
| 2 | 条带 | 24 | 大于 100 | 1 | 0 |
| 3 | 条带 | 670 | 大于 100 | 0 | 2 |
| 4 | 条带 | 106 | 关 | 0 | 0 |
| 5 | 列表 | 1,720 | 关 | 1 | 71 |

五次调用均以 HRESULT 0 返回 006CBF2A。写掩码限制为 RGB，Alpha 通道无变化。变化数为各次提交前后的差异，不能相加得到总覆盖面积。零变化无法单独确定原因。较短的 `--scene-strip` 在第一次返回后结束。两种模式都在场景完整 Present 之前结束，仍需整帧和 Windows 对照。资源与时间统计见[性能记录](performance.md#首个三角形列表前的开销)。

### 下一组渲染分支

[同一构建的本地模拟](../reports/tes4-1.0.228-cb6aa2fb/scene-list-local-trace.json)完成 43 次绘制，共 22,513 个三角形。选择值 98 位于 ESP+20，008A3A29 减去 76，再按无符号值检查是否大于 220。字节表 008A4374 把 22 映射到 8，地址表 008A4280 的第 8 项为 008A3B0A，下一次调用进入 0091BEF0。

[导出器](../tools/export/refine.py)检查条件跳转、索引范围、两张表的摘要、所有目标和默认分支。[Wasm 测试](../tests/host/scene_pass.mjs)执行 76 至 296 的全部选择值、区间外输入和 98 对应调用的栈参数。加入这组入口后得到 388,615 个基本块和 346 个编译单元。

### 43 次连续 WebGPU 绘制

将上文的 `--scene-list` 换成 `--scene-pass` 即可复测。[实测报告](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-streamed.json)先逐次验证前五条，再在同一离屏目标上执行 38 条，每条检查原版返回值和返回地址。后 38 条只在首尾复制颜色，合计 19,884 个三角形，新增一次编译等待，162,238 个像素的 RGB 发生变化，Alpha 均未改变。全段共有 41 条条带、2 条列表，5 次启用 Alpha 测试。尚未呈现完整场景。

本次冷启动打包层共接收 155,455,116 B，其中引擎 20,619,094 B。新游戏加载窗口内 107 次 Present，耗时 69,577 ms，接收 95,845,818 B。最大 Range 128 KiB，100 ms 峰值 320 KiB，1 s 峰值 2,118,144 B。回读启动资源从 OPFS 恢复 6,578,599 B，未再次下载。

### 第二组分支定位

[本地模拟继续运行](../reports/tes4-1.0.228-cb6aa2fb/second-pass-local-trace.json)时，第一组程序提交 43 次，第二组 20 次，共 30,051 个三角形。后 20 次的浏览器复测见下文。008A6B60 读取 008A70A0 的字节，008A6B67 根据该值从 008A706C 取地址。索引 4 到达尚未导出的 008A6BA6，后面调用 00927690。该停点已在后续构建解决。

### 63 次连续绘制

008A6B3F 读取 ESP+24 的选择值。148 走单独分支。两张稀疏表分别处理 78 至 141 和 154 至 398，未命中时共用 008A6FDF。选择值 100 通过索引 4 调用 00927690。[分支回归](../tests/host/secondary_pass.mjs)检查了 403 组输入、24 个不同表目标和调用参数。新构建含 389,528 个基本块、346 个编译单元。

用 `--packed --scene-draws 63` 复测[原版调用流](../reports/tes4-1.0.228-cb6aa2fb/scene-63-streamed.json)。后 20 条的两个程序摘要均与[第二组程序](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-pair.json)匹配。共 7,538 个三角形，等待编译一次，首尾 RGB 改变 156,884 个像素，Alpha 不变。此阶段继续使用最初的离屏目标，不能将相邻两组像素变化数相加估计覆盖率。

107 次加载呈现的窗口耗时 69,874 ms，接收 96,107,962 B，1 s 到达峰值 2,118,144 B。此窗口包括第 63 次提交后的检查。冷启动打包层共接收 155,733,049 B。启动资源热读没有额外请求。

### 第一条蒙皮绘制

[66 次连续绘制](../reports/tes4-1.0.228-cb6aa2fb/scene-66-streamed.json)继续使用同一组 WebGPU 附件。在第 64、65 条，程序组合改为新的像素程序，两条共 4,596 个三角形。第 66 条切换到 [88 B 布局](shaders.md#88-b-蒙皮顶点与-d3dcolor)，提交 1,410 个三角形后返回 006CC1F8。第 44 至 66 条整体改变了 157,266 个像素。这次没有单独测量最后一条的覆盖率。

### 第 117 和 118 次提交

[118 条实测](../reports/tes4-1.0.228-cb6aa2fb/scene-118-streamed.json)在第 43 条之后记录 75 条，共 69,961 个三角形，使用 9 组顶点和像素程序。前 7 组新增组合与 [本地模拟](../reports/tes4-1.0.228-cb6aa2fb/depth-equal-local-trace.json)中的每组摘要、三角形数和首次序号均一致。第 117 和 118 条使用同一组程序，均为加法混合，第二次改为 EQUAL。第 44 至 118 条整体改变了 232,897 个像素。

### 离屏目标切换后的几何类型

[本地模拟](../reports/tes4-1.0.228-cb6aa2fb/scene-type-local-trace.json)完成 [527 条场景绘制](performance.md#527-条场景绘制的-webgpu-提交开销)，切换到 256×256 目标并清除颜色后，006E2906 经虚表 00A3A490 查询 NiScreenElementsData。CRT 初始化函数 009CA290 建立父类 NiTriShapeData。静态导出仅加入已校验的类型访问器 006F87A0。Wasm 测试同时覆盖匹配父类与空父指针分支。

### 场景合成与后台缓冲区

在 1.0.228 诊断配置下，`--packed --scene-draws 530` 先执行 527 条可编程绘制，再执行两条固定管线条带和三次 256×256 处理。第 528 至 530 条绘制均为两个三角形的列表，使用 20 字节顶点。原版解绑深度表面并关闭 Z 测试。WebGPU 同时省略管线的深度状态和渲染通道的深度附件，切回深度测试时重新使用原管线。仍会拒绝启用深度测试却没有附件的请求。

[三次读回](../reports/tes4-1.0.228-cb6aa2fb/scene-530-streamed.json)分别有 65,536、32,781 和 29,093 个像素发生变化，Alpha 均不变。首条采样 640×480，随后两条分别读取 256×256 纹理，复用同一对着色器。[第 531 条](../reports/tes4-1.0.228-cb6aa2fb/scene-531-streamed.json)将处理结果与 640×480 原场景合成到后台缓冲区，307,200 个像素的 RGB 都发生了变化。此处的分辨率是测试配置。

[本地调用跟踪](../reports/tes4-1.0.228-cb6aa2fb/scene-repeat-local-trace.json)连续执行 29 轮合成，共 15,399 条可编程绘制。第 33 次请求创建媒体图时，诊断夹具达到 32 次上限，返回地址 006932E7。这条跟踪只模拟图形提交，不能用于判断帧率或画面是否正确。

### 首次场景呈现

在仓库根目录使用已生成的 `build/post` 和本地原版镜像复测。

```sh
.venv/bin/python -m tools.accept_winmain \
  --image ../retro-gaming-site/game/oblivion.img \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --packed --scene-present --report
```

[Chrome 实测](../reports/tes4-1.0.228-cb6aa2fb/scene-present-streamed.json)经过原版菜单、新游戏确认、107 次加载呈现和场景合成。本次场景帧记录了 531 条可编程绘制及 57 条固定管线绘制。原版设备的 Present 成功返回 006D22F1。提交时同时复制后台缓冲区和画布，逐像素比对 640×480 的 BGRA。全部一致，量化后占 162 个 RGB 色格。加载帧计数不含本次场景呈现。

此检查使用原版 1.0.228、测试插件 Check.esp、媒体图不可用的诊断处理和 25 个世界特效不可用的配置。它验证从原版调用到画布的传递，尚未对照原生 Windows 参考帧，也未验证连续交互。下一步分别检查连续呈现时的帧间隔、场景内容、鼠标和键盘响应。

### 角色创建菜单和变换插值

[本地长跟踪](../reports/tes4-1.0.228-cb6aa2fb/scene-transform-range.json)的第 1 至第 50 帧采样中发现两个由 TileMenu 和菜单互相指向的对象。用 PE 的 MSVC RTTI、虚表第 13 槽与原版控件注册代码交叉核对，00A29AB4 对应 RaceSexMenu（1036），00A2A174 对应 StatsMenu（1003）。前者由 005B3ED0 绑定 1、2、10、20、21、90，名字控件为 10，完成按钮为 90。Wasm 测试从 0057D29D 走原版父节点查找和控件绑定，涵盖 25 张表、6,450 个组合。

第 50 次场景交换之后，007283FC 查询 NiTransformInterpolator 第 32 槽，按平移、旋转和缩放键求起止时间。补译 00776190 后，[后续跟踪](../reports/tes4-1.0.228-cb6aa2fb/scene-120-local.json)累计 63,720 次可编程绘制，在第 120 次场景 Present 请求处按预设停止。跟踪时未开启图形设备。媒体图缺失仍按原来的未注册状态返回，仅在场景持续推进时更新重试额度。新增的菜单控件布局在该次跟踪之后加入，所以旧记录仍将这两类菜单列在 candidates 中。

### 角色姓名输入

在 1.0.228 的诊断构建运行 `--packed --race-name --report`。[Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/race-name-streamed.json)和[本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/race-name-local.json)使用同一份 390,284 个基本块的 Wasm。完整命令见本地跟踪的 command 字段。两次都通过原版 New Game 确认对话框，再由宿主向输入队列发送相对鼠标移动、左键按下和释放、KeyR 按下和释放。测试未改写玩家姓名或直接调用菜单函数。

在 640×480 下，左侧面板的姓名栏位于 (175, 74) 附近。检查 1036 号菜单的第 10 号控件是否与回调参数中的控件指针相同。005B4060、005B4780 和 005BD760 依次处理按下、按住和点击。场景第 15 次呈现时编辑器已获得焦点。00576980 经虚表偏移 0x30 把字符 114 交给 005B4990。第 19 次呈现时编辑缓冲区包含单个小写 r。另在 005B4986 观察到原版字符串赋值后玩家姓名也为 r。Wasm 单测另覆盖插入、方向键、行首行尾、退格、删除和失焦。

Chrome 本机回环冷启动至 24 次场景呈现共收到 155,932,166 B，包括引擎、资源和清单。单个 Range 最大 128 KiB，1 秒流量窗口 P95 为 2,008,064 B，峰值 2,183,680 B。第 1 至 24 次场景呈现之间新增 64 KiB。复读已缓存样本新增 0 B。该路线在鼠标和键盘事件期间启用单步跟踪，不用于测量帧率。27 次世界音效请求按不可用处理。尚未验证真实浏览器手势、完成角色创建或存档。

### 确认角色创建

在相同的 1.0.228 诊断配置下运行 `--packed --race-done --report`。[Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/race-done-streamed.json)验证了姓名输入、点击第 90 号控件 Done、点击 MessageMenu 第 5 号按钮，以及原版 005B4730 收到回复 2。第 51 次场景呈现时，确认框 1001 仍在菜单表和堆快照内。第 52 次时确认框消失，第 53 次时 005B419D 已将 00AE349C 写为 1，菜单 1036 仍在表中。浏览器验收在观察到关闭标志后的第一次呈现处停止，上限 70 帧。

本次 53 帧累计 27,737 次可编程绘制，52 对相邻读回画面都出现像素变化。通过本机 HTTP 服务按 balanced 配置分块读取，冷启动共收到 155,884,648 B，1 秒流量窗口 P95 为 2,031,616 B，峰值为 2,162,688 B。第 1 至 53 次呈现之间新增 65,536 B，单个 Range 最大 128 KiB，复读缓存样本新增 0 B。输入跟踪和读回会影响耗时。这些数据不代表 R2 公网体验或正常游玩帧率。

### 角色确认后的立方体贴图

运行本地跟踪时给 `--trace-done` 增加 `--trace-cubes`，可在设备能力和格式枚举中声明支持立方体贴图。两条路线使用同一份 Wasm、同一组输入。以下两份记录由 Node 运行，模拟显示设备，不测量 GPU 性能。

- [默认能力](../reports/tes4-1.0.228-cb6aa2fb/render-warning-local.json)中，原版引擎在 006DDF43 请求格式 0 的渲染纹理，得到 8876086C。随后它释放 NiDX9RenderedCubeMapData 和 Ni2DBuffer，进入 00404960 报告创建失败。
- [启用立方体贴图](../reports/tes4-1.0.228-cb6aa2fb/cube-faces-local.json)后，原版引擎先创建 128×128 的托管纹理，随后创建 256×256 的可渲染纹理。两者都是单级 A8R8G8B8。006C99FD 以标志 7 清除整面颜色、深度和模板后，进入 BSCubeMapCamera 的面选择。补译 008BDD7B 和 008BDF96 后，Wasm 单测逐一检查六个面、五个特殊朝向和两个越界分支。

[独立 Chrome 读回](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)验证按 +X、−X、+Y、−Y、+Z、−Z 访问六个面，每面测试两个 mip。另在 640×480 的显示设备上清除 256×256 的第 0 和第 5 面，核对角点颜色和主深度视图。WebGPU 要求同一渲染通道的附件尺寸一致。此处复用一块独立的深度模板附件，只允许在原版程序对当前面做完整深度和模板清除后使用。换面后需要重新清除。此实现不传播小附件与主深度缓冲之间的像素，尚不支持需要跨尺寸保留深度的场景。

### 立方体渲染中的朝向和材质

[第一个未覆盖的朝向](../reports/tes4-1.0.228-cb6aa2fb/billboard-local.json)来自 NiBillboardNode 的第 31 槽。00740B2F 判断低三位是否小于等于 5。之后的九个浮点数复制不改变比较标志。Wasm 测试检查 0 到 7 的全部输入以及复制出的矩阵。

[下一次跟踪](../reports/tes4-1.0.228-cb6aa2fb/cube-draw-local.json)到达 006CBF2A 的 771 个图元的条带。像素着色器的 1 号二维采样器没有绑定纹理。这里沿用空立方体采样的近似处理，绑定一张可复用的 1×1 不透明黑色纹理。锁定、维度不匹配、A8 或正在写入的纹理仍会单独报错。空采样的视觉效果尚未与原版对照。

[Wasm 过滤跟踪](../reports/tes4-1.0.228-cb6aa2fb/cube-material-local.json)与[逐块跟踪](../reports/tes4-1.0.228-cb6aa2fb/cube-material-stepped-local.json)使用同一份 390,900 个基本块的构建。两次均遇到两次空二维采样，随后到达 008A09B6。此时两份堆快照中的角色菜单和确认框都已消失。着色器表 00A5C8C8 的第 11 槽按偏移 +A4 选择模式 2。后续构建已覆盖模式 0 到 4 和默认分支。

可用 `--step-menu` 对照原来的逐块输入跟踪。默认跟踪在 Wasm 中按 PC 低 12 位筛选，在 JS 中再核对完整地址。它保留执行预算和宿主调用边界。游戏按经过的时间推进菜单过渡，两个测试的场景呈现次数不同。本地新游戏跟踪允许主菜单等待至多 240 帧。

### 角色菜单退出

[本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/race-closed-local.json)与上面的 Chrome 角色确认测试使用相同的 390,953 块 Wasm。本地启用立方体纹理，模拟显示设备。第 53 次场景呈现时，角色菜单仍在，关闭标志已经写入。第 54 次呈现时，原版 0057CF10 查询的菜单注册表和堆扫描结果均不再包含 1036 和 1001，HUD 1004 仍在。这里没有验证浏览器实际绘制的牢房画面或玩家移动。

随后原版程序读取状态字节 33，减去 19 得索引 14，再经 005E7080 的映射取第 6 号分支 005E6666。391,537 块构建补齐 24 个映射项，分为 11 个特殊分支和默认分支。分支中的三条边直接进入 005E6D32，跳过 005E6D2D 的标志赋值。Wasm 测试遍历全部 256 个字节值，另核对两条入口的标志结果。

[后续本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/after-transition-local.json)在 391,537 块构建中通过上述状态分支，随后停在 006F66E6。006F6685 取低六位，以 20 为下界，用 10 个字节将范围内的输入映射到五条路径。观测到值 26 选择第 2 项，递增 00B480A8 和 00B480B0。补译后的 Wasm 测试逐一核对全部 64 个低位组合的计数器写入。

[391,541 块构建的复测](../reports/tes4-1.0.228-cb6aa2fb/after-counters-local.json)再次在第 54 次场景呈现时验证菜单注销。随后 008064D4 通过表 00A45504 偏移 0x14 调用 008071C0。当前构建在该入口停止，尚未返回 008064D7。

### 浏览器验证角色菜单退出

在 1.0.228 诊断构建中运行 `--packed --race-closed --report`。[Chrome 读回记录](../reports/tes4-1.0.228-cb6aa2fb/race-closed-streamed.json)和[本地模拟显示记录](../reports/tes4-1.0.228-cb6aa2fb/geometry-release-local.json)使用同一份 391,574 块 Wasm。设备开启立方体纹理。原版代码在创建工作线程后申请 128×128 的托管立方体，随后在加载特效时申请两张 64×64 立方体。检查每个面的索引、锁定宽度、解锁、像素和 COM 引用释放。18 次逐面读回合计 589,824 B。至云层网格检查点，累计创建 32 张纹理并上传 134 次。Node 可用 `tests/host/input.mjs --cubes --bc --clouds` 单独检查这段初始化。

浏览器按原版菜单状态选择结束时间。先验证确认框回复和关闭标志，再等待注册表与堆快照同时移除 1036 和 1001，并保留 HUD 1004。此次第 53 帧触发关闭，第 54 帧满足退出条件。累计执行 27,867 次可编程绘制，最后一次呈现与上次有 135,095 个 RGB 像素不同。测试在菜单退出时结束，尚未检查移动、牢房内事件或画面与 Windows 原版的一致性。

本地 HTTP 冷启动接收 155,977,335 B，单个 Range 上限 128 KiB。1 秒窗口 P95 为 1,987,072 B，峰值为 2,139,136 B。第 1 至 54 次呈现之间新增 64 KiB，缓存样本复读新增 0 B。该路线包含读回和回调跟踪，不用于评估帧率。

本次另验证了 [Havok 单面三角形射线](../reports/tes4-1.0.228-cb6aa2fb/triangle-ray-local.json)和附加几何数据释放。启用立方体贴图后，碰撞求解器在 0082F617 对两组顶点计数进行组合分派。后续构建补齐了十种组合，Wasm 测试验证选择结果和点对点分离向量。

### 从角色动画到碰撞包围盒

角色创建关闭后，在[单目标控制器](../reports/tes4-1.0.228-cb6aa2fb/simplex-pairs-local.json)的槽 36 生成当前姿势。变换来自节点本地矩阵、位移和缩放。多目标版本按目标索引取节点。可见性、纹理变换、翻页、重力与发射器控制器从各自当前属性初始化。随后[多目标控制器](../reports/tes4-1.0.228-cb6aa2fb/sequence-poses-local.json)的槽 29 返回通道数。用 `node tests/host/sequence_poses.mjs` 检查目标选择、旋转与通道步幅。

[第 55 次呈现后](../reports/tes4-1.0.228-cb6aa2fb/pose-counts-local.json)，00670F55 按索引选择六种物理查询起点。比较和无符号跳转之间的七条 MOV 保留标志。两个起点只修改高度，另外四个将高度与两个方向向量组合。循环每次前进 48 字节。测试检查全部六个结果，以及 6 和 0xffffffff 的默认路径。

[后续调用](../reports/tes4-1.0.228-cb6aa2fb/probe-origins-local.json)从 00753564 经 00A4850C 的槽 3 进入 007A6400。角色包围盒中心为父变换的平移加形状局部偏移。各轴半长加世界容差的一半，分别从中心减去和加上，父变换的旋转不参与此计算。`node tests/host/collision_shapes.mjs` 从 phantom 调用入口验证四种容差、非均匀半长和输入输出边界。

[391,766 块复测](../reports/tes4-1.0.228-cb6aa2fb/controller-bounds-local.json)已越过包围盒计算。第 55 次场景呈现后，三角形对象的表 00A45504 通过槽 9 进入 00806B00，栈顶返回地址为 0082FF37。这个入口尚未翻译。此处使用 Node 模拟显示设备，实际 WebGPU 验证仍止于第 54 帧关闭菜单。

### 角色确认后的射线与接触方向

三角形槽 9 的支撑点选择已用 125 组方向验证。先比较顶点 C 与 B，再和 A 比较。投影相等时 B 优先，其次 C，最后 A。返回值第四个分量的低位是顶点字节偏移。用槽 10 逐一回读，确认坐标和标识一致。

[下次射线调用](../reports/tes4-1.0.228-cb6aa2fb/triangle-support-local.json)使用相同的 008064D4 分派器，接收者换成 00A45F80 的 BoxShape。0079F590 用凸形半径扩大各轴半长。分别从正负三个轴测试法线、最近交点、内部起点和没有穿过盒体的线段。可运行 `node tests/host/triangle_ray.mjs` 与 `node tests/host/box_ray.mjs`。

[角色方向分支](../reports/tes4-1.0.228-cb6aa2fb/box-ray-local.json)在 0071E4D1 按输入值减 12 的结果查表。12 和 16 复制向量，14 还需检查标志最低位。20 将竖直分量归零再归一化。[下一次本地跟踪](../reports/tes4-1.0.228-cb6aa2fb/contact-directions-local.json)推进到第 60 次场景呈现。堆快照含 HUD 1004，菜单 1001 和 1036 均已移除。累计有 28,641 次可编程绘制。此时 0046F98A 按类型字节选择一对参数。四种有效值分别对应 (2,14)、(3,14)、(2,16)、(3,16)。缺少记录时保留默认的 (1,17)。测试覆盖所有 256 个字节值、缺少记录和空数据指针。

[角色参数选择后的记录](../reports/tes4-1.0.228-cb6aa2fb/actor-pair-selector-local.json)在 00845392 取到单纯形大小 4。原版代码用顶点间的叉积构造平面法线，将第四点相对平面的投影平方与容差乘法线长度平方比较。投影超过阈值时返回，等于或低于阈值时把计数减为 3。391,870 块构建恢复了从零到四的五个入口。`node tests/host/simplex_size.mjs` 分别检查两个不同尺度、正负偏移和恰好等于阈值的情形。

### HUD 持续显示

用 `--packed --race-hud --report` 在本地 Chrome 运行与 `--race-closed` 相同的角色创建路线，继续检查菜单注销后的四帧。起点取注册表和菜单堆同时确认的关闭事件。每帧都要求 HUD 1004 保留、确认框 1001 和角色菜单 1036 消失，核对原版 Present 返回以及 WebGPU 前后台像素。另检查四个间隔中存在画面变化。

[浏览器记录](../reports/tes4-1.0.228-cb6aa2fb/race-hud-streamed.json)在第 54 帧确认注销，随后四帧依次有 76,413、200,654、172,670 和 159,666 个 RGB 像素变化。最后一次呈现累计 28,387 次可编程绘制。冷启动至第 58 帧共接收 156,088,691 B，1 秒峰值 2,118,144 B，缓存样本复读未新增传输。场景首尾之间新增 64 KiB。

[同构建 Node 记录](../reports/tes4-1.0.228-cb6aa2fb/simplex-size-local.json)使用模拟显示设备，第 65 和 80 次采样仍保留 HUD。第 84 次呈现后停在 GetFileAttributesA。浏览器没有执行到这次文件查询，当前也没有验证玩家行走或物品栏交互。

### 任务提示与牢房操作

410,747 块构建增加了[任务提示回调](aot-gaps.md#410747-块构建)。HUD 1004 出现后还可能有 GenericMenu 1011 拦截输入。只等待或重复发送移动事件会停在提示上。最初的 360 次模拟场景交换中，DirectInput 读到 5 次相对位移和 55 次 W 键按住状态，角色仍停在原地。

诊断读取 00AD51D4，并核对玩家表单号 14h、四个 PlayerCharacter 虚表地址及其偏移。00653B80 的返回值由两条启动路径保存，槽 120 的实现通过 0061BB90 读取偏移 28h 的旋转分量。位置取 2Ch 起的三个浮点数。测试从原版内存只读采样，不直接写入任务、位置或控制标志。

1. 识别任务菜单，核对 TileMenu 与 GenericMenu 双向所有权、回调 00651DB0 和非空任务参数。在 640×480 下从绘制包获取当前光标位置，通过鼠标事件点击第一个按钮 (320,312)。
2. 新游戏以原版菜单注销作为起点。检查 00AE29DC 的按钮号为 1，00AE29D8 的任务指针和菜单的参数一致，随后核对玩家偏移 5F4h 处的当前任务。Continue 若没有再弹出初始通知，等到第 120 次交换且只在 HUD 存在、确认框、角色和主菜单均已注销时开始操作。两轮转向前的位置须相差小于 2 个游戏单位。
3. 在第 20、30 次交换分别发送 (64,16) 和相反的鼠标位移。要求俯仰和水平角先增加，再回到初始方向的 0.005 弧度范围内。第 40 次按下 W，第 55 次松开。要求 DirectInput 读到 15 次按住状态，沿原朝向前进超过 2 个单位，松开后第 62 至 72 次交换间水平漂移不超过 2 个单位。此时 HUD 应仍在，任务提示应已关闭。
4. 按场景交换次数设置 480 次上限。WebGPU 测试等待每次 Present 正常返回，仅回读首尾两对画面。停止点根据任务提示实际关闭时间或读档后进入 HUD 的时间决定，避免把固定帧数当成交互完成。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json \
  --trace-forms --unregistered-graph --trace-new-game --no-world-fx \
  --trace-scene --link-scene --follow-scene --trace-done --trace-cubes --trace-player
.venv/bin/python -m tools.accept_winmain --packed --player --report \
  --image "$REOBLIVION_IMAGE" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

第一条路线使用模拟显示，成功时输出 `build.playerResult`。如需比较两次独立启动的本地表现，运行 `.venv/bin/python -m tools.trace_restart --player`。已有同版静态预检数据时可以加 `--scan-vtables` 同步记录候选表。第二条使用隔离的本机 Chrome、分块传输和一次性 IndexedDB，分别运行新游戏和继续读档。仍使用测试插件及不可用的视频、声音服务。输入由测试驱动注入宿主队列。位移只说明此处能向前走，尚未验证碰撞边界、物品栏、对话或完整任务流程。

[本机 Chrome WebGPU 分块实测](../reports/tes4-1.0.228-cb6aa2fb/player-streamed.json)中，新游戏和 Continue 分别完成 225、192 次呈现，起点相距 0.047 个游戏单位，向前移动 48.04、47.60 个单位，松键后采样的水平漂移均为 0。新游戏选中的任务为 0x1E723。自动存档早于这次选择，继续读档时当前任务为空，仍需用选择任务后创建的存档验证任务恢复。

冷启动收到 156,118,701 字节，最忙的 1 秒收到 2,118,144 字节。保留缓存再次启动收到 369,667 字节，其中资源为 3 次范围请求共 327,680 字节，其余为索引。这是本机回环网络下的短场景，尚未测量远端 R2 延迟和持续帧率。

### 选择任务后的 F5 存档与恢复

在 1.0.228 诊断模式中，先按上节路线选择任务并前进，在恢复控制后第 74 次呈现时采样位置并按下 F5，第 76 次松开。新游戏运行到第 105 次，Continue 仍在恢复控制后第 72 次结束。使用临时数据库，只在两次启动间保留。两种测试都从原始菜单进入 Continue，不指定文件，也不改客体的存档时间或排序。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
.venv/bin/python -m tools.trace_restart --quicksave
.venv/bin/python -m tools.accept_winmain --packed --quicksave --report \
  --image "$REOBLIVION_IMAGE" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

验收检查两份存档均已提交，快速存档在移动后产生，写入 TES4 文件头。Continue 必须通过快速存档句柄读取覆盖整个文件的字节区间、关闭句柄、无新写入，恢复同一活动任务，起始位置与按下 F5 时相差小于 2 个游戏单位。另检查两轮 Chrome 的快速存档摘要一致。只区分快速存档和其他存档，不报告文件名。

[410,988 块版本的 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/quicksave-streamed.json)中，两轮完成 246、192 次呈现。首次前进 58.34 个单位，重启后完整读取 640,795 字节，活动任务均为 0x1E723，位置相差 0.2031。另一次 Node 模拟显示复测读取 641,471 字节，位置相差约 0.0001。两套运行各自创建存档。

Chrome 本机回环冷启动至场景结束共接收 156,786,050 字节，1 秒窗口峰值 1,891,046 字节。热启动没有重新请求引擎，只取 1 个 131,072 字节资源块和 41,987 字节索引。诊断运行阶段分别耗时 496.47 和 82.42 秒，含加载和输入测试，冷启动较前一轮慢，原因尚未定位。该记录不能证明 60 FPS、远端 R2 性能、完整世界状态、覆盖已有快速存档或玩家角色切换。

### 判断物品栏是否处于活动状态

角色创建后 InventoryMenu 可以一直保留在注册表，注册本身不足以说明物品栏已打开。原版 0059E410 传入菜单号 1002 调用 0056F700。诊断读取 00AE14F0 的 InterfaceManager，核对 +1Ch、+68h 和界面层的 0FAEh 属性。00570860 取 +E0h 开始、最多 10 项的非零菜单栈顶。栈顶为 1 时还需沿 0056C460 和 0057C6B0 检查菜单根的 0FA1h 属性。活动时另要求 TileMenu 和 InventoryMenu 互相引用，控件 9 到 13 均能追溯到同一根。

运行 `node tests/host/inventory_state.mjs`，对照原版 Wasm 检查 16 种栈顶、可见性和活动层组合，并检查缺失控件时能否拒绝通过。

### 菜单背景的 PS 1.3

Tab 后的本地跟踪在 006CBF2A 遇到 MENUBG000.pso。shaderpackage002.sdp 的 525、526 号记录为对应的 VS 1.1 和 PS 1.3。后者读取两组纹理坐标及两个二维采样器。v86 D9WG 以 r0 作为 PS 1.x 的唯一颜色输出，反射中的显式颜色寄存器列表为空。布局检查现在接受此种 PS 1.3 输出，仍需能直接匹配插值语义，不写深度。PS 2.x 仍要求显式写入且只写入 oC0。

用本机 Chrome 的独立 Worker 编译两个原版模块，以 20 字节步长、位置偏移 0、UV 偏移 12、无深度附件和 BGRA8 目标创建 WebGPU 管线成功。该单项检查没有提交游戏绘制或读回画面。运行 `node --test tests/host/programmable.test.mjs` 可检查版本、输出、非法采样器和缺失插值的拒绝路径。

### 固定管线采样

菜单背景之后的固定管线绘制需要更完整的采样状态。像素级 U、V 支持分别使用重复、镜像重复和边缘钳制。缩小和放大可分别使用点过滤或线性过滤。按这四项及 mip 插值方式缓存采样器。绑定组仍核对基础 LOD 和是否限制单级，防止切回相同纹理时误用上一次状态。

`tools.accept_graphics` 现在以四种不同颜色填入 2×2 纹理，在同一条带上固定 UV 为 (1.375, 1.875)，依次变更寻址、放大过滤并切回原始设置。[Chrome 像素记录](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)的 filterPixels 依次为红、绿、蓝、白、蓝白之间的插值和红。此前的 mip 选择、深度和立方体贴图读回同时通过。下文的 COUNT2 测试在最后一个红色样本前增加了两个经过坐标变换的样本。

### 从牢房打开物品栏并返回

1.0.228 诊断配置沿用前面的角色创建、任务选择、转向和行走测试。Node 使用模拟显示，Chrome 走分块读取和 WebGPU，并在重启后用 Continue 读取自动存档。物品栏和 F5 是两条独立路线。项目根目录下的复现命令如下。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene --follow-scene --trace-done --trace-cubes --trace-player --trace-inventory
.venv/bin/python -m tools.accept_winmain --packed --inventory --report --image "$REOBLIVION_IMAGE" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

以恢复操作的场景帧 controlsAt 为起点。第 75 帧按 Tab 打开角色菜单，第 95 帧按 F2 切换物品栏，第 135 帧再按 Tab 返回。每次按下后隔两帧释放。两次启动中，DirectInput 都在相对帧 75、76、135、136 读到 Tab，在 95、96 读到 F2。第 96 帧物品栏激活，菜单栈顶为 1，物品栏根节点的可见值为 2，控件 9 到 13 均属于菜单 1002。第 162 帧已回到 HUD，栈顶为 0。

[Chrome 验收记录](../reports/tes4-1.0.228-cb6aa2fb/inventory-streamed.json)逐帧核对 Present 返回，仅读回场景首帧、物品栏激活后的相对帧 126 和末帧。三处各比对后台缓冲与画布的全部 640×480 像素，并排除空白画面。两次物品栏读回分别位于场景第 248 和 246 帧，绘制次数为 94 和 105。输入由测试发送，未核对原版截图、物品操作或真实键盘手势。

| 本机路线 | 场景帧 | 引擎、清单及资源合计字节 | 引擎和资源 Range 总次数 | 单段最大字节 | 到达量最高的 1 秒窗口（字节） |
| --- | ---: | ---: | ---: | ---: | ---: |
| 新游戏 | 284 | 156,214,642 | 2,194 | 131,072 | 2,233,520 |
| 保留缓存并重启读档 | 282 | 107,523 | 1 | 65,536 | 65,536 |

流量覆盖整个启动和场景测试。第二次命中引擎缓存，只取了 41,987 字节清单和 65,536 字节资源。上述数据来自本机服务，不能推算实际 R2 延迟或 60 FPS 下的带宽峰值。

### 牢房内切换视角

1.0.228 默认键位由 00403630 初始化。0065D677 查询动作 14，对应扫描码 0x13，即 R。0065D6C6 在松开时比较按住时长和阈值，短按翻转玩家偏移 0x588 的标志。长按可进入自由观察，单看画面后退不能证明视角切换。运行 `node tests/host/perspective_state.mjs` 可用已编译的原版代码验证键位、按键边沿、0.5 秒边界、模型选择、剔除位和相机位置读取。

继承任务提示、转向、行走、松键停稳的路线。以 controlsAt 为起点，第 75 和 115 帧各按 R 一帧，第 150 和 190 帧分别输入滚轮增量 −120 和 +1200。只统计 DirectInput 成功轮询的结果。以下命令分别运行 Node 模拟显示和 Chrome 分块读取。后者还会在独立进程里从自动存档继续。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene --follow-scene --trace-done --trace-cubes --trace-player --trace-perspective
.venv/bin/python -m tools.accept_winmain --packed --perspective --report --image "$REOBLIVION_IMAGE" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

在相对帧 75、110、150、185、210 依次检查第一、第三、第一、第三、第一人称。检查玩家 0x5D0 与 0x3C 指向的两套模型，要求各自偏移 0x100 的最低位互补，且 00AE475D 自由观察标志为零。读取 00AD52DC 指向场景图的 0x280 字段，确认 NiCamera 虚表，并将相机世界坐标减去玩家坐标后投影到玩家后方。连续两次往返都要求后移超过 10 个游戏单位，回到第一人称时相对位置距切换前不超过 10 个单位。这个容差用于排除静止相机和角色整体位移造成的误判。

Node 在第 331 次场景呈现完成本次测试。五次后向投影约为 3.72、150.00、3.77、150.00 和 3.72 个单位。

[Chrome 验收记录](../reports/tes4-1.0.228-cb6aa2fb/perspective-streamed.json)使用 411,226 块构建。新游戏和继续读档分别完成 348 和 330 次场景呈现。两条路线各检查五次视角帧和一次场景首帧，每次对比后台缓冲与画布的 307,200 个像素。四次视角变化相对前一检查点均改变超过 302,900 个 RGB 像素。两次第三人称的后向投影都约为 150，三次第一人称在 3.71 至 3.78 之间。未对照原版截图或检验每根骨骼的姿势。

本机冷启动和保留缓存重启分别接收 156,345,714 和 762,883 字节。两条路线最大 Range 均为 128 KiB，最高 1 秒窗口到达量分别为 2,139,136 和 131,072 字节。测试会暂停读取 GPU 缓冲，未测量持续帧率。

### 牢房内持续行走与接触

运行以下命令检查新游戏进入牢房后的一处障碍。沿用模拟显示，仅向宿主队列发送按键，不写入玩家位置和碰撞状态。对应的 AOT 入口见[反向碰撞收集器](aot-gaps.md#411232-块构建)。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene --follow-scene --trace-done --trace-cubes --trace-player --trace-contact
```

从玩家的 0x58 字段取得当前进程对象，再经 0x118 找到角色控制器。检查控制器、监听器、代理的虚表及代理回指，避免误读附近 NPC。00754C6A 遍历代理的 48 字节接触记录。每帧核对数组边界、方向向量、距离及碰撞层。只选层 1 且法线与角色水平朝向点积小于 −0.8 的表面作为前方障碍。其他表面仍可作为地面支撑。

相对帧 75 至 194 连续读取 W，210 至 229 读取 S。要求最后 20 个按住 W 的采样点均有反向接触，沿第一个采样点水平法线的投影跨度小于 12 个游戏单位。沿表面滑动允许发生。开始与结束均应站在地面上并脱离前方表面，接近距离大于 20，后退距离大于 10。输入帧数来自 DirectInput 成功轮询，位移阈值针对本测试路径。

[本机验收记录](../reports/tes4-1.0.228-cb6aa2fb/walk-contact-local.json)使用 411,232 块构建，在第 358 次场景呈现结束。首次反向接触出现在相对帧 117，接近距离 190.21，持续推向障碍时法线方向跨度 0.21，后退距离 75.13。末帧仍有地面支撑，已无上述反向接触。仅覆盖此处的行走与退离，不覆盖浏览器实绘、其他角度、角色之间的碰撞或整个牢房。

### 浏览器中的牢房碰撞

```sh
.venv/bin/python -m tools.accept_winmain --packed --contact --report --image "$PWD/../retro-gaming-site/game/oblivion.img" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

[Chrome 新游戏与重启读档](../reports/tes4-1.0.228-cb6aa2fb/contact-streamed.json)使用同一个 411,232 块构建。各自读取 120 次前进和 20 次后退的按键状态，持续验证玩家接触集合。除场景首帧外，在相对帧 72、175、194、210、245 同时核对物理状态、着色器绘制和后台缓冲与画布的全部像素。顶住障碍时允许画面静止，接近与退离后要求画面变化。

| 路线 | 场景帧数 | 首次反向接触相对帧 | 接近距离 | 保持接触时法线投影跨度 | 退离距离 | 本机接收字节 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 新游戏 | 383 | 151 | 207.32 | 0.304 | 62.50 | 156,018,865 |
| Continue | 365 | 153 | 205.04 | 0.224 | 45.06 | 435,203 |

距离以游戏单位计。两次运行都在后退后解除前方接触并保持地面支撑。测试只覆盖这个方向的一处障碍。按键持续帧数相同，物理步长及位移并不完全相同。

### 准星瞄准与拾取

在 1.0.228 的 ImperialDungeon01 中测试 LowerCupTan01。沿着 004C4040 使用的玩家所在单元引用链查找 0001FC19，再核对基础物品 0001F1DC。按当前 NiCamera 世界坐标和杯子位置计算鼠标转角。用宿主鼠标事件逐次修正，未改写相机或物品。0065D7C9 查询 0056C8E0 的激活目标，测试同步检查界面管理器的指针、图层状态和选中引用，避免对准其他物体时发出操作。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene --follow-scene --trace-done --trace-cubes --trace-player --trace-pickup
node tests/host/inventory_state.mjs
node tests/host/player_items.mjs
```

在相对帧 72、106、136 记录物品状态。第 106 帧确认准星选中杯子后按下空格，第 108 帧松开。要求 DirectInput 读到两次空格，最终该引用不再显示模型、准星不再选中它，背包里同一基础物品的数量恰好增加 1。玩家的物品数取自角色基础容器与 ExtraContainerChanges 的第一条匹配记录。读取时不调用可能分配变更表的函数。独立测试对照 004819A0 的 24 种计数组合，并对照 0056C8E0 的 6 种界面状态。

[Node 模拟显示记录](../reports/tes4-1.0.228-cb6aa2fb/pickup-local.json)在第 250 次场景呈现结束，杯子数量从 0 变成 1。此测试没有在拾取之后存档。

### 浏览器拾取与读档复测

```sh
.venv/bin/python -m tools.accept_winmain --packed --pickup --report --image "$PWD/../retro-gaming-site/game/oblivion.img" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

[Chrome 拾取记录](../reports/tes4-1.0.228-cb6aa2fb/pickup-streamed.json)包含两次启动。第一次从新建角色开始，第二次在同一来源的隔离缓存中通过 Continue 读取拾取前的自动存档。两次都从地面杯子和背包数量 0 开始，空格操作后杯子模型消失，背包数量为 1。测试没有要求拾取后的物品状态跨启动保留。

相对帧 72、106、136 分别在转向前、按下空格前和拾取完成后读回画面。每帧比较后台缓冲和画布的 307,200 个像素。新游戏跑到第 274 个场景帧，拾取前后有 266,097 个 RGB 像素变化。读档跑到第 256 帧，相应变化为 262,755 个像素。画面变化包含其他场景内容，物品归属由背包和场景状态共同验证。启动至测试完成在本机分别接收 156,018,865 和 500,739 字节。

### 牢门前的护卫队

从项目根目录运行以下命令。省略 `--trace-progress` 可关闭每 25 帧写到标准错误的观察记录。最终 JSON 仍写到标准输出。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json \
  --trace-forms --trace-new-game --trace-scene --link-scene --follow-scene \
  --trace-done --trace-cubes --trace-player --trace-escort --trace-progress
```

[护卫到达记录](../reports/tes4-1.0.228-cb6aa2fb/escort-local.json)来自 1.0.228，Node 模拟呈现 1,365 帧。以玩家取得控制为第 0 帧，按 W 向门靠近，核对 125 次键盘轮询和一段非静音的囚犯对白。MQ01 保持 10，CharacterGen 依次经过 6、9、10、12、13。读取 Renault、Glenroy、Baurus 和皇帝四个引用的坐标，分别检查移动距离，并检查除 Baurus 外三人都到达门口。脚本阶段和位置共同决定结果，阶段触发的具体帧号会变化。

这条路线启用音乐、对白和音效。Node 统计音频事件和流量，未输出至扬声器。记录中的 `dialogueCandidates` 按时长和非循环播放筛选，不能确定说话人。浏览器播放与解码检查见[音频说明](devices.md#牢门对白与音效)。

### 退到牢房内并让护卫进入

把上一条命令的 `--trace-escort` 换成 `--trace-retreat`。这会保留前段的任务、对白与护卫检查，在 CharacterGen 到达 13 时定位触发区引用 0x00097A3B。路线仅发送鼠标转向和 S 键事件，不改任务阶段、门状态和人物坐标。

[首次直退](../reports/tes4-1.0.228-cb6aa2fb/gate-table-contact-local.json)收到 126 次 S 键轮询，玩家停在桌前 X≈582，任务仍在 13。[绕桌复测](../reports/tes4-1.0.228-cb6aa2fb/gate-back-local.json)用 411,560 块的 Wasm，每 6 帧根据当前朝向修正一次鼠标，绕开桌子后在阶段 14 松开 S。原程序收到 41 次 S 键轮询，玩家从 X≈366 退到 X≈796。下表帧号从取得控制开始计数。

| 相对帧 | 观测 |
| ---: | --- |
| 1,020 | 阶段 13，开始调整方向 |
| 1,070 | 阶段 14，松开 S |
| 1,075 | 首次在间隔 25 帧的采样中读到门已打开 |
| 1,100 | Glenroy 的 X≈477，已穿过 X≈352 的门口 |
| 1,113 / 1,153 / 1,181 | 依次进入阶段 15、16、17 |
| 1,200 | Renault、Glenroy、皇帝的 X 分别为 762、678、693，Baurus 仍在门外 |
| 1,900 | MQ01 仍为 10，CharacterGen 仍为 17，采集结束 |

门状态取自门引用的 ExtraData 0x13 掩码 0x04，`node tests/host/player_items.mjs` 对照原版查询方法。这个持久标志无法判断开门动画播放到了哪一帧。长路线共 2,021 次模拟呈现，记录 299 次 DirectSound Play 和 96 个音乐包。尚未验证后续对话选项和浏览器实绘。

### 皇帝首次对话

沿用[护卫队测试](#牢门前的护卫队)的命令，把 `--trace-escort` 换成 `--trace-dialogue`。该路线从新游戏开始，用鼠标完成四轮对话。当前只验证 1.0.228 英文版的第一条回答分支。

- 0x0057DEE5 注册 DialogMenu 为菜单 1009。0x00590540 将 14 个控件绑定到 0x00A27E34 对应的菜单实例。读到的说话人引用必须是 0x00032A18。用 `node tests/host/menu_tiles.mjs` 验证菜单编号和绑定，用 `node tests/host/dialogue_tiles.mjs` 对照原版 X/Y 查询。
- 当选项面板可见且有子项时，按 `listindex` 选显示顺序的第一项。链表头可能指向最后一项。累加有定位作用的父控件偏移，按 640×480 视口换算中心点，移动鼠标并确认界面管理器和控件都指示悬停，再按下和松开左键。每轮确认进入回答状态，并检查下一轮前的非静音单声道 MP3 解码缓冲。最后一次回答结束时空面板会短暂显示，等待菜单注销。
- [本机模拟呈现记录](../reports/tes4-1.0.228-cb6aa2fb/dialogue-local.json)在第 121 次场景呈现取得控制。之后第 1,251、1,400、1,530、1,660 帧选择回答。四轮分别有 1、2、1、2 个选项，回答期间分别检测到 3、2、3、1 个语音候选。第 1,760 帧菜单注销，1,761 帧进入阶段 18，1,819 帧进入阶段 19。第 1,850 帧观察到 Baurus 已进入且门已关，3 帧后完成采集。
- 共 1,974 次场景呈现、385 次 DirectSound Play、116 个音乐数据包。Node 不渲染扬声器输出。事件记录只含数值和状态，未保存对白文本、音频或存档。此测试未遍历其他选项。

### Chrome 皇帝对话复测

```sh
.venv/bin/python -m tools.accept_winmain --packed --dialogue --report \
  --image "$PWD/../retro-gaming-site/game/oblivion.img" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

测试在同一个临时来源内启动两次 Chrome。第一次走新游戏，第二次走 Continue，读取第一次在牢房生成的对话前自动存档。核对两次的 ESS 摘要、按需读取覆盖范围和网络计数。测试保留原版剧情等待时间。想要试听可追加 `--listen` 并在每次启动时点击页面上的音频按钮。

前三个画面检查点沿用牢门对白路线。每轮选择后在下一次呈现比较画布和后台缓冲，最后复核对话菜单消失与 HUD。在任意时刻最多保留两个待映射画面。进入场景后的步数限制按相邻 Present 计，最多 500 万步。另设 8,000 个取得控制后的帧作为超时上限。只有同时观察到对话结束、任务进入 19 或更高、门关闭且 Baurus 在牢房内时才开始结束采集，最终验收还要求依次观察到 18 和 19。

测试服务器只通过本机回环记录启动序号、场景帧号、任务阶段和已点击次数，不计入游戏资源传输量。帧号与 Node 测试的相对帧不同，须扣除 `player.quest.controlsAt` 才能对齐。

[1.0.228 双启动记录](../reports/tes4-1.0.228-cb6aa2fb/dialogue-streamed.json)使用 412,117 块的构建。两个进程各自经过四次选择，各自进入阶段 19。读档通过 Continue 恢复了 640,996 字节的自动存档，未写入存档，玩家位置偏差约为 0.068 个游戏单位。

| 路线 | 场景帧 | 取得控制 | 4 个选择的画面采样帧 | 进入阶段 19 | DirectSound Play |
| --- | ---: | ---: | --- | ---: | ---: |
| 新游戏 | 3,479 | 151 | 2,155 / 2,546 / 2,879 / 3,172 | 3,431 | 390 |
| Continue | 3,823 | 120 | 2,244 / 2,673 / 3,119 / 3,499 | 3,783 | 329 |

每个选择画面核对 307,200 个像素。两次的四轮回答均观察到 3、2、3、1 段语音候选，逐段 PCM 帧数一致。每个 Play 事件按原程序的起播位置、频率和音量送入离线 Web Audio 渲染，均核对双声道输出长度。新游戏第 2 个回答中的第一段从样本帧 13,992 开始，读档从 0 开始。离线渲染不覆盖实时听感。

早先一次新游戏在场景帧 3,601、第四次点击之后停在 0x006CBF07 的 DrawIndexedPrimitive，报固定功能纹理坐标或采样器不支持。加入具体状态打印后，上述两次测试均未复现。后续 Node 跟踪捕获到同一调用点的具体状态，见下节。

### 第四次选择后的二维纹理坐标变换

[本地音频复测](../reports/tes4-1.0.228-cb6aa2fb/dialogue-audio-position-local.json)在第 2,482 次场景交换后捕获 0x006CBF07 的绘制参数。布局为 FVF 0x102，两个三角形，混合为 SRCALPHA / ONE。纹理级 0 使用第一组 UV，TEXTURETRANSFORMFLAGS 为 2，采样器本身可用。

按 [D3D9 纹理坐标变换](https://learn.microsoft.com/en-us/windows/win32/direct3d9/texture-coordinate-transformations)的 COUNT2 规则，提交时快照 D3DTS_TEXTURE0，顶点阶段将 (u,v,1) 乘以矩阵前三行的前两列，再执行寻址与过滤。禁用时恢复单位变换。投影和自动生成坐标仍留作明确停点。

`node --test tests/host/d3d9.test.mjs` 验证更换矩阵不会改写已提交的数据包。用 `tools.accept_graphics` 在 Chrome 对 2×2 的测试纹理读回，[filterPixels](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json) 末三项依次为平移后的绿、交换坐标并平移后的白、禁用后恢复的红。此测试独立于游戏资源。

### 伏击场景的环境光和自发光

[第 23 阶段停点](../reports/tes4-1.0.228-cb6aa2fb/passage-ambient-stop-local.json)位于 0x006CB2BD。36 字节的顶点带有法线、BGRA 颜色和 UV。LIGHTING 开启，没有光源处于启用状态。现在保留光照路径，把直接光设为零，使用顶点色乘以全局环境光再加材质自发光，保留顶点透明度。禁用光照时仍直接使用顶点色。非方向光、超过两个方向光和其他不支持的材质来源继续报告具体停点。

[Chrome 像素读回](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)的 ambientPixels 使用 0x80C08040。无环境光和自发光时得到 0x80000000，按 RGB 分别乘以 0.5、0.25、0.25 并让绿色增加 16/255 时得到 0x80603010，关闭光照后恢复 0x80C08040。

### 带顶点色的声明使用材质光照

[读档第 23 阶段](../reports/tes4-1.0.228-cb6aa2fb/passage-material-stop-local.json) 在 0x006CB2BD 提交 36 字节顶点，含法线、BGRA 和 UV。没有启用光源，开启了光照和顶点色，但漫反射、环境光、自发光的来源均为材质。此时应保留 36 字节步长和偏移 28 的 UV，使用法线着色入口，忽略偏移 24 的颜色字段。环境光和直接光各乘对应的材质系数，另加自发光，透明度取自材质漫反射。关闭 COLORVERTEX 时同样使用材质。不同颜色来源分别缓存渲染管线。

[Chrome 读回](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json) 的第三个 ambientPixels 样本用一组带 0x80C08040 顶点色的测试数据，材质路径得到 0x40805020，随后关闭光照恢复 0x80C08040。验证使用合成图元。部分通道选顶点色、其余选材质的混用情况仍由诊断器报告。

### Natural Caverns 使用的 24 字节顶点

从西侧楼梯读档，经 0x381B8 到达 Natural Caverns 后，0x006E0245 调用 SetFVF，返回地址 0x006C4633，参数 0x142。该固定功能布局由 XYZ、D3DCOLOR 和一组 UV 组成。步幅为 24 字节，三个属性分别从 0、12、16 开始。颜色按 BGRA 解码，光照开启时没有法线提供方向光项，环境光、发射色和材质选择仍生效。切换到 0x152 时步幅恢复为 36 字节，法线、颜色和 UV 分别位于 12、24、28。

`node --test tests/host/d3d9.test.mjs` 核对设备读回的声明、步幅、状态和提交参数。[Chrome Worker 像素回读](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)在相同颜色的两种合成布局上分别检查四组环境光和透明度，另以 2×2 纹理检查 24 字节布局的采样与坐标变换。偏移前后得到 0x80C00000 和 0x80008000。此处仅验证合成绘制，未对洞穴现场做浏览器截图对照。

### 营地固定管线的 Alpha 测试

第七次快存回放接近哥布林萨满时，[原始停点](../reports/tes4-1.0.228-cb6aa2fb/camp-alpha-stop-local.json)位于 0x006CB2BD 返回点。36 字节顶点含法线、BGRA 漫反射色和纹理坐标。两个可编程着色器均未绑定，原版开启了大于 0 的 Alpha 测试、源 Alpha 混合与 RGB 写入，并关闭深度写入。

现在将固定管线最后一级的 Alpha 钳位后量化到 8 位，比较 D3DRS_ALPHAREF 的低 8 位。比较函数减一的三个低位分别选择小于、等于、大于。比较掩码和参考值放入原有均匀缓冲区尾部的两个空闲字，变更阈值无需创建新管线。关闭测试或 ALWAYS 仍用无丢弃指令的入口。

[Chrome WebGPU 回读](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)中的 alphaPixels 依次覆盖无纹理和纹理调制，8 种函数各测试 3 个相邻阈值。每对结果的第一项是红色前景或蓝色背景，第二项是在更远处画绿色矩形后的结果。通过测试后红色遮挡绿色，被丢弃则应先蓝后绿。此项使用合成图元，独立于 Node 模拟显示回放。

### 下水道水面纹理与模板测试

从圣所过井盖进入 0x272F2 后，模拟显示最初在 0x881F6E 间接调用空指针。CreateTexture 返回值表明水面数据和渲染目标的格式未受支持。补齐后遇到 0x6CBF07 的可编程绘制，D3DRS_STENCILENABLE 打开，比较方式为 EQUAL，参考值为 0。两处均保留原始控制流。

| D3D9 格式 | 来宾每像素 | WebGPU | 支持范围 |
|---|---:|---|---|
| 81 L16 | 2 B | rgba32float | 只在上传时按小端归一化到 RGB，A 为 1，跳过行末填充 |
| 114 R32F | 4 B | r32float | 2D 采样和渲染目标 |
| 116 A32B32G32R32F | 16 B | rgba32float | 2D 采样和渲染目标，来宾内存顺序为 RGBA |

可编程管线为两面使用同一套 D3D9 模板操作，在管线键中加入比较、三种操作和读写掩码。参考值按次提交。无深度模板附件、双面独立模板模式仍会停下。设备提供 `float32-filterable` 时启用，本机支持。未验证不支持该特性的设备对这些浮点纹理的过滤采样，也未验证浮点混合。

```sh
.venv/bin/python -m tools.accept_graphics --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --report
```

[Chrome Worker 读回](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)对三种上传和两种清屏分别校验 24、6、24、6、24 个浮点值。模板测试在四个蓝色像素上仅改写中间两个像素的模板低四位，保留高四位，按 0xA5 比较后读到蓝、红、红、蓝。使用合成数据，游戏回放在 Node 中验证绘制提交，仍需在浏览器里对照实际水面。

### 从下水道切入 Tamriel 的离屏深度

出口脚本把玩家切换到 0x5E3D 后，仍可能用旧雾色清深度和模板。随后在 256×256 的 A8R8G8B8 二维目标上执行覆盖整个视口的 Clear(7)。主深度面为 640×480，不能直接作为同一 WebGPU 渲染通道的附件。

设备只在主深度绑定、二维目标不超过主表面、零级纹理且颜色、深度和模板均完整清除后允许这一用法。重新绑定需重新初始化。显式深度面仍须匹配尺寸。WebGPU 只保留一个临时深度附件，切换尺寸时先提交旧通道再回收纹理。原来的立方体规则不变。

`node --test tests/host/d3d9.test.mjs` 检查重绑、部分标志、超尺寸和独立深度面。[Chrome WebGPU 回读](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)依次绘制 256×256 立方体、320×240 和 256×256 二维目标，对每张图检查末像素及主深度面的独立性。用例覆盖附件管理，尚未验证完整室外画面。

### 室外加载使用的 L8 灰度纹理

从闸门快存继续，加载线程 1 请求 64×64、格式 50、usage 0、pool 1 的纹理。原先 CreateTexture 返回 0x8876086C，随后 0x004C2858 块在 0x004C2865 经空对象调用 +0x14，PC 变为 0。现允许普通 L8 二维纹理，仍拒绝把它当作渲染目标。

每个纹素在游戏内存中占一个字节，每级 mip 的行距按四字节对齐。只在上传时把锁定区域扩展为 rgba8unorm 的 (L, L, L, 255)。[Chrome WebGPU 读回](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)从宽 7 的纹理检查 5×2 子矩形，新增 40 字节逐值比较，含 BC 的总数为 151 字节。

[闸门复测](../reports/tes4-1.0.228-cb6aa2fb/passage-exterior-boundary-local.json)越过空对象调用，加载菜单仍在。下一处[未映射入口](../reports/tes4-1.0.228-cb6aa2fb/passage-008618a0-cd36b33a2d2c-continue-stop-local.json)是表 0x00A58BC8 的第 3 槽 0x008618A0，调用返回地址为 0x00860FC7。

### 室外 HUD 恢复后的四维变换

0x006C7653 经 0x00974C14 调用 D3DXVec4Transform。宿主按行向量乘 4×4 矩阵，使用来宾给定的 W，保留四个结果，不做透视除法。复用矩阵乘法的暂存区，先完成全部读取再写 16 字节，允许输出与输入重叠。[Wasm 测试](../tests/host/d3dx_rotation.mjs)从实际导入跳板进入，检查返回地址、栈、方向向量和紧接着的原地归一化。[宿主测试](../tests/host/d3dx_math.test.mjs)另检查非单位 W、未对齐、越界、参数帧和矩阵别名。

### 室外着色器的 MIPMAPLODBIAS

恢复室外 HUD 后首个 W 轮询期间，0x006CE47C 提交的可编程绘制在采样器 0 上使用 0xBE800000（-0.25）。按浮点位模式解码每个像素采样器，非零时启用 v86 D9WG 的 `samplerLodBiasUniform`。偏移向量使用反射给出的长度和位置，跟在原常量和可选透明度测试参数之后。按寄存器号写入，每次清零空槽。偏移启用状态参与管线缓存键，具体值动态上传。非有限值和 WebGPU 支持范围外的偏移仍会停下。

[Chrome 原版着色器对验证](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)使用合成的两级纹理。开启透明度相等测试，偏移 +3 选中透明层，读回蓝底。只把偏移改成 -0.25 后复用同一管线，选中不透明底层并读回红色。单元测试另查非连续采样器 0、4 和复用时清零。此验证未捕获实际室外帧。

### 出口的遮挡查询能力探测

0x00859611 调用 `IDirect3DDevice9::CreateQuery(9, &query)`。0x00859617 直接判断输出指针，空指针分支在 0x008596BE 清空原版查询状态。当前显示适配器没有提供 D3D9 可见样本数读回，查询类型 9 的空指针能力探测与实际创建都返回 D3DERR_NOTAVAILABLE，创建时将合法的输出指针清零。无效地址或覆盖调用帧返回 D3DERR_INVALIDCALL。其他未接入的查询类型继续报告停点。

这样可执行游戏自己的无查询路径。没有生成虚假的可见性结果。尚需对照带查询的原版画面，检查相关效果和遮挡剔除成本。

### 离屏固定管线解绑深度面

室外场景解绑深度面，向 256×256 颜色纹理绘制 32 字节步长的带法线三角带。固定管线在这个绑定状态下不申请临时深度纹理，管线描述和绘制通道均省去深度模板，关闭深度写入。重新绑定主深度面后，原来的小尺寸附件初始化检查继续生效。

[Chrome 图形测试](../tests/host/display.mjs)在相同目标上以 NEVER 比较绘制三个批次，依次绑定、解绑、重新绑定深度面，逐次读回蓝、红、蓝。另有 [D3D9 接口测试](../tests/host/d3d9.test.mjs)检查重绑后缺少全清屏时仍会拒绝绘制。
