# Chrome 合成包验证

运行 `node tools/pack/browser_assets.mjs`，需要 Python 3.14、现代 Node 和本机 Chrome（可用 CHROME 指定程序路径）。脚本用 Python N0 打包器创建并核验临时样例，在 127.0.0.1 随机端口仅提供测试模块和样例。独立浏览器配置和临时包在结束时清理。

`await browserDecoder(loadWasm)` 返回可传给 openAssets 的 decodeZstd。优先尝试 DecompressionStream('zstd')，按声明长度分配最多 65536 字节，发现超长分块立即取消。此限制针对收集的输出，浏览器内部缓冲由浏览器管理。无原生支持时调用 loadWasm 返回专用 Emscripten 模块。Wasm 解压直接限定目标容量，每个实例复用 128 KiB 输入输出区。

本机 HeadlessChrome 159 不接受原生 zstd。验证脚本沿用 Battlefield2_Recompile 的方案，按锁定 SHA-256 从同级 retro-gaming-site/remaple/client 读取 zstd.mjs 与 zstd.wasm。未随本仓库分发。部署时需要提供该模块并保留其 BSD 许可 ZSTD-LICENSE，或注入兼容实现。

本次回环实测跨页读 2 字节，冷读目录 375 B、索引 246 B、单次 206 的 bytes=0-39 共 40 B，合计请求和收到均 661 B。重复读新增 0 B。8 字节解压上限拦截成功，异常 200 被拒绝且没有重试。解码器另计 JS 6110 B 和 Wasm 54790 B。脚本打印每个测试资源的响应体大小，未统计 HTTP 头。此结果仅覆盖合成包与内存缓存。

## Chrome Worker 实测启动到 WinMain

候选版本先按[补译步骤](bulk.md)构建。Node 的宿主验证不需要 npm 包。带压缩的浏览器验证需要 npm 锁定的 @noble/hashes 做流式 SHA-256 校验，并沿用上文的本机解压器。安装依赖时禁用脚本。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
npm ci --prefix tools/pack/worker --ignore-scripts --no-audit --no-fund
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" \
  --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --packed
```

验收从临时目录提供引擎包和单文件模板包。压缩模式关闭原始 Wasm 与原始模板路由，整包请求或超过 128 KiB 的 Range 返回 416。Worker 按块核对编码及解码摘要，用增量哈希核对完整 Wasm，流式编译完成后再实例化。引擎与模板使用同一档位的限速器。模板内容在客体首次 CopyFileA 时读取，完整性与恢复点由 Node 和 Chrome 共用的测试检查。

[实测报告](../reports/tes4-1.0.228-cb6aa2fb/winmain-streamed.json)记录此次 balanced 冷启动的响应体。307 个引擎块，每个原始块最多 256 KiB。引擎压缩后 15,770,584 B，模板压缩后 5,256 B，目录和索引 44,915 B。总计 15,820,755 B，324 个 206 请求。最大单次 131,072 B，滚动 100 ms 峰值 304,006 B，滚动 1 s 峰值 1,798,879 B，内存缓存复读模板新增 0 B。

这些数字只计入限速器传输的引擎、资源目录、索引与模板，不包括 HTTP 头、JS、解码器及测试配置。实际测试在本机回环，单次冷启动约 9.89 秒完成引擎及目录加载，再用约 1 秒进入首个窗口查询。包含测试调度开销。没有模拟跨区延迟、R2 缓存、整套资源或正式网络。还需单独验证高 RTT 下的并发和请求合并，内存命中不等于浏览器重启后的持久命中。

## Chrome Worker 实测启动到 BSA 目录分配

先生成[1 GiB 的 post 候选](host.md)并按上节安装测试依赖。以下命令在本机临时打包和校验 INI、Oblivion.esm 与 Meshes.bsa。打包器会扫描这三个本地文件，浏览器仅按需请求目录、索引和数据。测试完成后清理临时包与 Chrome 配置。

```sh
.venv/bin/python -m tools.accept_winmain --image ../retro-gaming-site/game/oblivion.img \
  --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --packed --archive
```

[本机回环结果](../reports/tes4-1.0.228-cb6aa2fb/archive-streamed.json)采用 balanced 档，测试启用了仅含主文件的 Plugins.txt。流量统计范围沿用上节。

| 项目 | 响应体字节 |
|---|---:|
| 压缩 Wasm | 15,805,358 |
| 压缩资源页，4 个 Range | 173,129 |
| 目录和索引，含 42,066 字节资产页索引 | 91,222 |
| 合计 | 16,069,709 |

解压后的资源缓存共 340,446 字节，包括 12,766 字节模板、1 页主文件、4 页归档。加上索引后共 382,512 字节。三项热读均不产生新的请求。测试检查三个文件各自只取首个索引分片，并逐项核对所需六页的压缩长度。缓存只在当前实例内有效。

引擎和资源共 329 个 Range，最大单次 128 KiB。滚动 100 ms 峰值 301,342 字节，滚动 1 s 峰值 1,836,580 字节。引擎与目录加载耗时 9.878 秒，之后 0.975 秒到达目录分配。单次回环数据未覆盖 R2、持续移动或场景切换，不能据此推算游戏帧率。

## 六个归档与首次设备调用

使用上节的命令，把 `--archive` 换成 `--load-icon` 可检查[窗口注册前的状态](../reports/tes4-1.0.228-cb6aa2fb/load-icon-streamed.json)。换成 `--window` 可执行到 [DirectInput8Create](../reports/tes4-1.0.228-cb6aa2fb/window-streamed.json)。两个报告采用不同阶段的引擎快照。打包阶段会在本机扫描、校验并临时打包六份完整 BSA、一份 ESM 和 INI，需预留数 GiB 临时磁盘空间。浏览器使用回环 HTTP 按页读取，临时包在测量后删除。未向 R2 上传任何内容。

| 归档 | 游戏顺序读取的前缀 | 64 KiB 页数 |
|---|---:|---:|
| Meshes | 786,432 B | 12 |
| Textures - Compressed | 786,432 B | 12 |
| Sounds | 262,144 B | 4 |
| Voices1 | 1,806,336 B | 28 |
| Voices2 | 2,412,544 B | 37 |
| Misc | 262,144 B | 4 |

目录所需的 97 页之外，浏览器还取了一页主文件和一份模板。实测资源解压后共 6,435,294 B，八份索引占 135,136 B。每个文件只用到第一个索引分片。测试按文件检查偏移和读取上限，按索引重新计算压缩和解压总量，并复读所有访问过的范围。热读新增 0 B。

到达设备入口时，压缩引擎 15,813,422 B、压缩资源 2,257,098 B、目录与索引 198,707 B，合计 18,269,227 B。共 376 个 Range，其中资源占 51 个。单次最大 128 KiB，滚动 100 ms 和 1 s 到达峰值分别为 302,349 B 和 1,831,489 B。balanced 档本机冷启动用了 9.933 秒加载引擎和目录，再用 2.458 秒到达设备入口。统计范围和上节相同。场景移动、切换和远端 R2 的带宽曲线还需另测。

## 设备与显卡初始化

将上述参数换成 `--devices` 或 `--graphics`，详见[设备检查命令](devices.md)。两个报告的引擎分别对应不同的 C++ 快照。两次读取了相同的 97 页 BSA 目录前缀、一页 ESM 和一份 INI。显卡枚举没有触发预取剩余归档。

| 检查点 | 压缩引擎 | 压缩资源 | 清单和索引 | 合计 | 滚动 100 ms 峰值 | 滚动 1 s 峰值 |
|---|---:|---:|---:|---:|---:|---:|
| [CoInitialize](../reports/tes4-1.0.228-cb6aa2fb/devices-streamed.json) | 15,811,817 | 2,257,098 | 198,707 | 18,267,622 | 311,203 | 1,917,048 |
| [CreateDevice](../reports/tes4-1.0.228-cb6aa2fb/graphics-streamed.json) | 15,805,164 | 2,257,098 | 198,707 | 18,260,969 | 311,456 | 1,984,952 |

表中单位为字节。两次都发出 375 个 Range，其中资源 51 个，单次最多 128 KiB。热读相同前缀新增 0 B。显卡检查先运行独立 WebGPU 探测再计时，引擎与目录 9.883 秒，之后 2.561 秒到达创建请求。耗时包含本机调度。未计 JS、解码器、HTTP 头和测试配置。实际 R2 往返时间、缓存命中率、进城或快速旅行时的流量仍待测量。

[创建 WebGPU 设备并取得颜色表面](../reports/tes4-1.0.228-cb6aa2fb/display-streamed.json)使用 `--display`。此处和 `--graphics` 使用同一 Wasm，均传输 18,260,969 B，资源 Range 仍为 51 个。滚动 100 ms 和 1 s 峰值分别为 303,214 B 和 1,933,162 B。引擎与目录用时 9.825 秒，之后 2.578 秒到达首次 GetDesc。实测未预取游戏场景，并未覆盖玩家移动时的持续带宽。

## 纹理、渲染配置与第一次归档跳读

使用 [渲染初始化验收](renderer.md)中的参数。下表为本机 Chrome Worker 的 `balanced` 冷启动字节数，包含引擎、资源、清单和索引，不计 JS、解码器、HTTP 头与测试配置。各行引擎随补译进度变化，比较跳读开销时使用同一个 Wasm 的第二、三行。

| 检查点 | 压缩引擎 | 压缩资源 | 清单和索引 | 合计 | 滚动 100 ms 峰值 | 滚动 1 s 峰值 |
|---|---:|---:|---:|---:|---:|---:|
| [首次上传](../reports/tes4-1.0.228-cb6aa2fb/texture-streamed.json) | 15,998,742 | 2,257,098 | 199,283 | 18,455,123 | 309,371 | 1,932,551 |
| [RendererInfo](../reports/tes4-1.0.228-cb6aa2fb/renderer-streamed.json) | 16,067,155 | 2,257,098 | 199,426 | 18,523,679 | 306,460 | 1,904,932 |
| [FaceGen](../reports/tes4-1.0.228-cb6aa2fb/facegen-streamed.json) | 16,067,155 | 2,566,640 | 199,426 | 18,833,221 | 308,599 | 2,008,846 |
| [首次线程请求](../reports/tes4-1.0.228-cb6aa2fb/thread-streamed.json) | 16,120,382 | 2,566,640 | 199,714 | 18,886,736 | 305,685 | 1,953,349 |

`Oblivion - Misc.bsa` 的 0 至 3 页在读目录时已缓存。客体先尝试松散文件，再定位归档中的 `FaceGen\si.ctl`。验收工具独立解析 BSA 103 目录，确定它从偏移 6,708,535 开始，未压缩，长 338,421 B。原版运行库发起 335,872 和 4,096 B 两次 ReadFile，尾部多读 1,547 B。验收在每次返回时复制客体缓冲区并核对合并摘要，避免缓冲区被重用后才采样。

- 64 KiB 分页新增第 102 至 107 页，共 393,216 B。第 4 至 101 页共 6.125 MiB 没有请求。下载这六页用了 4 个 Range，新增 309,542 B。资源索引仍为八个分片，合计 135,136 B。
- 服务端记录每个资源对象的路径、起点、长度。用包索引重算请求集合，只合并首尾紧邻区间，拒绝重叠、多取或少取。仅比较总字节数无法发现等长错读。
- 热读复查目录、主文件、INI 和相同的远端偏移，传输新增 0 B。单请求最多 128 KiB。这里覆盖本机回环与进程内缓存，尚未测量跨会话、真实 R2 回源或长距离移动。

## 工作线程与环境贴图

先按[线程验收](threads.md)准备环境。以下命令使用同一镜像，从入口运行到 D3DX 返回创建成功。Node 验证两种纹理布局，Chrome 使用本机实际 GPU 能力。

```sh
node tests/host/input.mjs --mock-environment --vanilla
node tests/host/input.mjs --mock-environment --bc
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --environment
```

各行代表不同时间的补译快照，传输计量口径与上表相同。不要用合计之差估算单个资源传输。

| 检查点 | 压缩引擎 | 压缩资源 | 清单和索引 | 合计 | 滚动 100 ms 峰值 | 滚动 1 s 峰值 |
|---|---:|---:|---:|---:|---:|---:|
| [FaceGen 线程](../reports/tes4-1.0.228-cb6aa2fb/facegen-worker-streamed.json) | 16,120,227 | 2,566,640 | 199,714 | 18,886,581 | 305,264 | 1,897,956 |
| [着色器包](../reports/tes4-1.0.228-cb6aa2fb/shader-package-streamed.json) | 16,134,902 | 2,645,809 | 205,501 | 18,986,212 | 308,941 | 1,862,408 |
| [环境贴图](../reports/tes4-1.0.228-cb6aa2fb/environment-streamed.json) | 16,135,426 | 2,711,345 | 226,494 | 19,073,265 | 309,612 | 2,035,445 |
| [特效贴图](../reports/tes4-1.0.228-cb6aa2fb/effects-streamed.json) | 16,184,309 | 2,973,489 | 226,638 | 19,384,436 | 309,233 | 2,054,111 |
| [来宾着色器](../reports/tes4-1.0.228-cb6aa2fb/programs-streamed.json) | 17,418,366 | 2,973,489 | 232,909 | 20,624,764 | 320,694 | 2,051,594 |
| [离屏纹理](../reports/tes4-1.0.228-cb6aa2fb/targets-streamed.json) | 17,419,324 | 2,973,489 | 232,908 | 20,625,721 | 314,036 | 2,084,034 |
| [片头缺失诊断](../reports/tes4-1.0.228-cb6aa2fb/intro-unavailable-streamed.json) | 17,425,764 | 2,973,489 | 233,924 | 20,633,177 | 310,201 | 2,093,649 |
| [加载界面资源](../reports/tes4-1.0.228-cb6aa2fb/loading-menu-streamed.json) | 17,459,090 | 4,033,366 | 276,052 | 21,768,508 | 320,008 | 2,048,271 |
| [深度清屏与光照](../reports/tes4-1.0.228-cb6aa2fb/lighting-streamed.json) | 17,492,362 | 4,033,366 | 276,052 | 21,801,780 | 309,206 | 2,045,811 |
| [前两次索引绘制](../reports/tes4-1.0.228-cb6aa2fb/draws-streamed.json) | 17,509,712 | 4,033,366 | 276,052 | 21,819,130 | 305,521 | 1,986,980 |
| [前五次绘制](../reports/tes4-1.0.228-cb6aa2fb/layers-streamed.json) | 17,511,767 | 4,033,366 | 276,052 | 21,821,185 | 318,310 | 2,060,807 |
| [首次 Present](../reports/tes4-1.0.228-cb6aa2fb/first-frame-streamed.json) | 17,511,767 | 4,033,366 | 276,052 | 21,821,185 | 303,553 | 2,060,807 |
| [第二次 Present 与天空模型](../reports/tes4-1.0.228-cb6aa2fb/atmosphere-streamed.json) | 17,526,975 | 4,097,782 | 297,188 | 21,921,945 | 310,713 | 2,040,986 |
| [云层模型与两张 DDS](../reports/tes4-1.0.228-cb6aa2fb/clouds-streamed.json) | 17,562,387 | 6,586,968 | 318,179 | 24,467,534 | 327,680 | 2,097,154 |

最后十行的 [D9WG 转译器](shaders.md)由测试服务器单独提供，脚本 161,942 B 不计入分块流量。离屏纹理检查点的 93,918,240 B Wasm 压缩后为 359 个逻辑块，跨 2 个对象。冷启动仍需完整传输全部引擎块。该次单个 Range 最大 128 KiB，合计在途峰值为 131,072 B。

- [天空模型](renderer.md#第二帧与天空模型)的两次读取都位于 Meshes.bsa 第 10,459 页（从 0 开始），起点为页内 37,613 B。资源请求从 111 个增到 112 个，压缩载荷增加 64,416 B，新增资源索引 20,992 B。首个模型实际只读 8,192 B，其余字节留在页缓存。累计热读新增 0 B。
- [云层检查](renderer.md#云层模型与纹理)复用了首个模型的最后 1,425 B 预读。两个压缩成员共 26,751 B，都位于同一页。客体连续读取 28,672 B，最后一次读取有 749 B 跨入下一页，全部属于预读。不能截断 ReadFile 或伪造尾部数据。后续可对比按页与小块补读的请求数、等待时间和跨页复用率。
- 加载云层后，资源 Range 累计从 112 增至 133，压缩资源增加 2,489,186 B，资源索引增加 20,992 B。该次在途峰值 131,072 B，热读新增 0 B。表中峰值来自本地限速回放，尚无远程 R2 或连续漫游的测量。
- [加载界面首帧](renderer.md#加载界面首帧)累计 487 个 Range，其中 111 个请求游戏资源。第 5 批到首次 Present 没有额外资源流量，热读新增 0 B。最大请求和在途峰值均为 128 KiB。冷启动仍需传输全部 360 个引擎块。回环验收的引擎阶段为 9,657 ms，后续启动检查为 6,721 ms，含着色器编译和测试读回，尚未测量实际 R2。
- [前两次索引绘制](renderer.md#首次索引绘制)的几何数据由客体写入。184 B 为 GPU 上传量，没有新增资源请求。资源仍为 111 个 Range，冷读共 487 个 Range，热读新增 0 B。这里测的是本机回环分块服务。
- [深度清屏与光照](renderer.md#首次深度清屏与光照)比加载界面检查点增加 33,272 B 压缩引擎代码。资源仍为 111 个 Range，热读新增 0 B。回环测得 486 个 Range，单次和在途峰值均为 128 KiB。
- [加载界面](renderer.md#加载界面资源)多读取 5 套字体的 10 个文件、2 份菜单 XML 和 6 张 DDS。按两个 BSA 的成员偏移和 512 B 读取粒度计算区间，按页去重，将新增 45 个资源 Range 与浏览器日志核对。新增资源压缩载荷 1,059,877 B。全部资源解压后为 13,201,746 B，索引 199,014 B，合计缓存 13,400,760 B。冷读总计 488 个 Range，单个最大 128 KiB，在途峰值 128 KiB。回环 1 秒滚动峰值约 1.95 MiB/s，热读没有新增传输。还需在真实网络和连续场景移动中测量。
- [片头诊断](threads.md#片头线程与媒体缺失诊断)将四个视频的路径和文件大小纳入目录。浏览器无需读取视频索引就能返回元数据。66 个资源 Range 与离屏纹理检查点读取的内容一致。开始解码后需要重新测量视频的预读、首帧等待和跳过时取消请求的成本。
- 加载着色器时，目录同时提供 19 份 SDP，浏览器只请求编号 002 的一个索引分片及 11 个数据页。增加 6 个资源 Range，压缩载荷增加 79,169 B。没有请求其他 18 份的索引和数据。
- 客体查找 `textures/effects/windowenvironmentmap01.dds`，在 Textures - Compressed 归档定位到偏移 666,147,335。CRT 读取 16,384 + 4,096 B，全部位于从零计数的第 10,164 页。只新增 1 个 Range，传输 65,536 B。所需的第 39 号索引分片占 20,992 B。验收将页号除以 256，按商选分片、余数选记录，逐个核对返回的对象和压缩区间。
- 第一张环境贴图检查点总计 392 个 Range，资源占 62 个。最大请求 128 KiB，解压后资源缓存 7,565,650 B，资源索引另占 157,030 B。所有读过的区间热读新增 0 B。测量到的 1 秒峰值约 1.94 MiB/s，只适用于当前冷启动和本机带宽调度。

### 从压缩归档到 WebGPU

1. 该成员的 BSA 存储长度为 19,702 B，含 4 B 原始长度。原版分配和释放回调由两处独立初始化验证。解压状态机复用原版静态翻译结果，补上 29 个状态与 4 个块类型的跳转表。0070BC68 的错误路径先改写返回值，成功路径从 0070BC6D 进入共用尾声。构建器核对两者后拆分旧基本块。
2. 验收工具另从原镜像读取这一成员，用 Python zlib 独立解压并限制输出长度。对比 43,832 B 的客体缓冲区摘要。原版调用 [D3DXGetImageInfoFromFileInMemory](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxgetimageinfofromfileinmemory)，得到 256×256、深度 1、9 层、DXT1、二维纹理和 DDS 文件类型。
3. [D3DXCreateTextureFromFileInMemory](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxcreatetexturefromfileinmemory) 接受完整的二次幂 DXT1、DXT3、DXT5 二维链。第一张环境贴图为 DXT1。BC1 设备直接上传 43,704 B，最小两层各占 8 B。无 BC1 时在托管内存中展开为 349,524 B BGRA。DXT3 和 DXT5 使用 BC2 和 BC3，CPU 展开时分别处理显式和插值透明度。立方体纹理仍走原版失败清理分支。
4. Chrome 读回从启动开始的 7 张纹理，共 15 个上传层、54,976 B，逐行去除读回缓冲的对齐填充后比对。该检查包含 14 次实际线程切换。CPU 展开路径在 Node 中覆盖了两端颜色、插值、透明索引、资源驱逐和重建。实际适配器支持 BC1，尚未在无 BC1 的物理设备上验证。
5. 继续启动时，原版通过 NiDX9SourceTextureData 第 9 槽进入 006C52F0，逐级查询纹理描述。更远的检查点覆盖实际调用顺序、格式、层数、尺寸、引用和读回内容。

### 特效贴图的重复读取

```sh
node tests/host/input.mjs --mock-effects --vanilla
node tests/host/input.mjs --mock-effects --bc
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --effects
```

以下偏移均为 Textures - Compressed.bsa 内的字节偏移。成员位于 `textures/effects` 下。

| DDS 成员 | 偏移 | 成员字节 | 原版 ReadFile 请求 | 数据页 |
|---|---:|---:|---|---|
| windowenvironmentmap01 | 666147335 | 19702 | 16384 + 4096 | 10164 |
| windowenvironmentmap02 | 666167037 | 48 | 已在前一缓冲区 | 10164 |
| eyereflection | 666501905 | 248 | 6 × 512 | 10170 |
| reflection | 665764864 | 466 | 6 × 512 | 10158 |
| aniso | 666167085 | 35306 | 34816 + 512 | 10164、10165 |
| blooddecal | 665848401 | 27165 | 27136 + 512 | 10160 |

原版的两组反射读取各重复访问同一段 6 次。测试检查每次的偏移、返回长度与内容摘要。服务侧按原镜像目录计算应读取的页集合，再将实际 Range 按对象和区间逐个核对，重叠或额外读取均报错。新增的 4 页共 262,144 B，与首张贴图共享索引分片。全程资源共 66 个 Range，热读新增 0 B。最大在途字节数为 131,072，未测试公网 R2。

Chrome 检查 4 条完整 DDS 链的 30 个描述和全部 13 张纹理的 39 次上传，BC 路径共 295,480 B。Node 的 CPU 展开路径共 1,125,592 B。两组反射读取不计入 4 条 D3DX 上传链。检查点停在 128×128 表面的 Release，尚需验证实际资源绑定、采样与帧时间。
