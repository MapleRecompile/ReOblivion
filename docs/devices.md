# 从虚拟窗口到 D3D9 设备请求

使用经典版 1.0.228 的本地镜像。沿用 [H1 的 1 GiB 地址空间和构建流程](host.md#h1-首次设备调用)。首次通过设备创建的构建在 277,625 个入口的候选上补译 834 个入口，共 278,459 个。1 GiB 是客体地址空间大小。下载量、解压后缓存和浏览器内存须分别测量。

## 复现

先按 [维护环境](development.md#s0--维护环境) 安装锁定的 RecompCore。宿主直接导入 `third_party/RecompCore/web/com.mjs`，此文件必须在本机存在。下列 Node 命令使用已生成的 `build/post/oblivion.wasm` 和对应的 `generated/post/initializers/initializers.json`。改动入口证据后两者一起重建。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tests/host/device_filter.mjs
node tests/host/input_devices.mjs
node tests/host/input.mjs
node tests/host/input.mjs --devices
node tests/host/input.mjs --graphics
node tests/host/input.mjs --graphics --bc
node tests/host/input.mjs --graphics --vanilla
node tests/host/input.mjs --mock-display --vanilla
```

末两条命令省略 Plugins.txt。`--mock-display` 使用 Node 测试替身检查异步分配、返回栈和表面描述，无法验证 GPU。默认只列出 Oblivion.esm。两种配置均能到达创建请求，尚未验证加载 Mod 后的实际画面或存档。

浏览器需要[打包和解码依赖](browser-assets.md)。前两条 Python 命令使用合成数据，后两条读取本地游戏。报告仅保存计数、参数与摘要。加 `--report` 会替换对应报告。

```sh
chrome="/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
.venv/bin/python -m tools.accept_input --chrome "$chrome"
.venv/bin/python -m tools.accept_graphics --chrome "$chrome"
.venv/bin/python -m tools.accept_winmain --chrome "$chrome" --image "$REOBLIVION_IMAGE" --packed --graphics
.venv/bin/python -m tools.accept_winmain --chrome "$chrome" --image "$REOBLIVION_IMAGE" --packed --display
```

## 执行顺序及验收边界

1. 窗口回调完成后，原版程序通过 DirectInput8Create 获得 COM 接口。接口有独立的客体虚表，同一对象的视图共享 IUnknown 身份及引用计数。私有方法不经 GetProcAddress 公开。补译的枚举回调 00403AD0 收到鼠标和键盘两条描述，分别返回继续枚举。键盘配置为 256 字节、32 条缓冲事件，鼠标为 20 字节。测试校验九次方法调用、窗口句柄、格式和对象指针。
2. 默认检查在 dsound.dll 序号 11 前暂停。加 `--devices` 后核对 [DirectSoundCreate8](https://learn.microsoft.com/en-us/previous-versions/windows/desktop/ee416762(v=vs.85))、协作级别、主缓冲与 3D 监听器，再停在 CoInitialize。原版第二次 GetCaps 的长度为零，测试要求失败并保留原始返回值。序号对应关系见 [Wine 导出表](https://github.com/wine-mirror/wine/blob/master/dlls/dsound/dsound.spec)。目前还没有次级缓冲、混音和播放。
3. `--graphics` 继续完成线程 COM 初始化，动态加载 D3D9。第一次 [Direct3DCreate9](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-direct3dcreate9) 枚举后释放，第二次持有设备创建所需的接口。虚拟桌面为 1024×768，提供 640×480、800×600 和 1024×768 三种模式。缺少首个模式时，原版配置验证失败，程序会跳过图形初始化。保留原版验证分支与配置文件。
4. [入口证据](../profiles/tes4-1.0.228-cb6aa2fb/post-window.json)核对 WinMain 的工厂注册、空指针保护和间接调用，再核对旧配置释放时两个虚表的第一个槽。对应的负例测试会改动表地址、调用位置、成员偏移等，确认导出器拒绝不一致的目标。
5. 在 006CF167 的 CreateDevice 保留栈帧，返回地址为 006CF1A0。校验适配器 0、HAL、窗口、标志 0x54、空输出值和 14 个显示参数。请求为全屏 640×480、X8R8G8B8、一个后缓冲、无多重采样、自动 D24S8 深度模板、刷新率默认、呈现间隔 1。此前执行了 6 次模式枚举、35 次格式检查、193 次多重采样检查。核对数据见[浏览器报告](../reports/tes4-1.0.228-cb6aa2fb/graphics-streamed.json)。

## 单独验证的输入与 GPU 行为

输入测试覆盖[获取设备](https://learn.microsoft.com/en-us/previous-versions/windows/desktop/ee417818(v=vs.85))、失焦、按键扫描码、相对位移、滚轮、查看缓冲与溢出。浏览器测试通过 `attachInput` 验证画布焦点和事件转发。原版启动到此仍未获取设备，尚需将输入、窗口消息和游戏主循环一起验证。

[WebGPU 读回测试](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)组合两种颜色格式和两种深度格式，执行 20 次合成绘制，核对 256 个像素，覆盖遮挡、字形覆盖率混合、BC1 采样和二次采样渲染目标。本机 Chrome 支持 BC，Node 的 `--bc` 只模拟这个能力开关。独立画布测试在 640×480 和 800×600 两种尺寸分别清屏、只清深度、只清模板、呈现，再回读右下像素。实际值为 ff123456 和 fffedcba。两种尺寸都验证了 BGRA 顺序与不透明输出。

## G1.1 设备与首个颜色表面

`--display` 在上述创建请求处连接同一块通过探测的 GPUDevice。回环 Worker 创建 OffscreenCanvas，不改变用户的实际桌面、屏幕模式和系统音量。仅接受这里观测过的全屏参数组合和已枚举尺寸。首个窗口的初始客户区是 320×240，后缓冲尺寸来自原版的 [D3DPRESENT_PARAMETERS](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dpresent-parameters)。

1. 读取参数并检查输出地址。分配 BGRA8 颜色纹理和 depth24plus-stencil8 深度模板纹理，在 GPU 返回分配结果前保留客体的 PC、栈和输出值。再次调度相同调用，成功后写回设备指针，原版调用者继续执行。
2. 客体查询设备能力、增加设备引用、通过 [GetRenderTarget](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-getrendertarget) 获取槽 0，在 006D2CC0 调用 GetDesc。颜色表面为 X8R8G8B8、默认资源池、640×480、无 MSAA。[Chrome 结果](../reports/tes4-1.0.228-cb6aa2fb/display-streamed.json)停在该次调用返回之后。此时尚无原版绘制或 Present。
3. 同一后缓冲经设备或隐式交换链取得时共用对象。外部持有交换链或任一表面时禁止重置。单元测试用 `node --test tests/host/d3d9.test.mjs` 检查引用计数、错误参数、丢失状态、[同线程 Reset](https://learn.microsoft.com/en-us/windows/win32/api/d3d9/nf-d3d9-idirect3ddevice9-reset)、场景顺序和输出保护。调用未支持的设备槽会保留现场，不会返回成功。
4. 当前只覆盖全目标清屏与无裁剪呈现。颜色目标跨事件循环保留，Present 时才取得 [当前画布纹理](https://developer.mozilla.org/en-US/docs/Web/API/GPUCanvasContext/getCurrentTexture)并提交拷贝。仍须验证真实游戏的状态切换、绘制、交换链同步和丢失后的资源恢复。

该版本在 Node 测试替身下曾停在 006C7090。观察到 006D2D1B 从全局对象 00AE8000 取到虚表 00A36BF0 的偏移 0x9C，返回地址 006D2D21。后续补译已检查构造函数写表、虚调用和返回指令，并继续到[三张纹理读回与首次线程请求](renderer.md)。

## 牢门对白与音效

1.0.228 英文版的 `--gate` 路线从原版菜单开始，先新建角色，再用独立启动的 Chrome 从同一个本地存档 Continue。两次都在 HUD 恢复后转向牢门，持续按 W 125 次键盘轮询。脚本观察 CharacterGen、MQ01、牢门、囚犯和标记点，不直接改任务阶段或播放文件。

### 浏览器试听

在已经构建 `build/post`、准备好浏览器测试依赖和本机镜像后，从仓库根目录运行以下命令。

```sh
.venv/bin/python -m tools.accept_winmain --packed --gate --listen \
  --image "$PWD/../retro-gaming-site/game/oblivion.img" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

每次 Chrome 打开后点击 **Enable audio and start the prison route**。点击后才创建并恢复 AudioContext，然后启动 Worker。页面只显示试听状态，图像在离屏画布中验证。每次运行可能需要几分钟。两次启动用独立于日常浏览器的临时配置。去掉 `--listen` 并加 `--report` 可无声运行并更新[浏览器报告](../reports/tes4-1.0.228-cb6aa2fb/gate-streamed.json)。

### 读取、解码和播放

- WAV 路径使用 0x00691950 注册的原版 IOProc。WinMM 用 stdcall 回调打开资源并按 RIFF 块读取，跳过未知块及奇数字节填充。数据窗口为 16 KiB，回调内的 BSA 读取仍能等待异步资源页。短读、截断和超出父块范围的长度不会当成有效音频。
- MP3 路径由原版解码器执行。它在 0x006921FB 返回后锁定 1,317,888 字节的 DirectSound 缓冲区。此路线的牢门对白解出 658,944 帧 44.1 kHz 单声道 PCM16，其中 612,315 个样本非零，绝对峰值 31,279。完整缓冲约 14.94 秒。游戏可能使用非零起始偏移，检查输出长度时应扣除该偏移。
- 成功播放时复制一次已解码的缓冲区，转交主线程。Web Audio 使用整段 AudioBufferSourceNode，位置、音量和频率更新不重建音源。调整音量和声像时使用短渐变。移动播放位置才重新创建源并复用已有 AudioBuffer。宿主根据单调时钟、采样率和循环状态回答播放位置。普通缓冲区和 3D 接口分别计数，最后一个引用释放后归还内存。
- Web Audio 当前支持声像、距离衰减和增益。尚未模拟多普勒效应、声锥、环境混响或边播放边重写的长流。浏览器牢门路线和 Node 护卫路线已启用 DirectShow 音乐接口，Bink 影片仍使用不可用诊断。其他历史图形验收路线可继续使用原有的音效不可用配置。

### 复测与范围

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
node tools/trace.mjs build/post generated/post/initializers/initializers.json \
  --trace-forms --unregistered-graph --trace-new-game --trace-scene --link-scene \
  --follow-scene --trace-done --trace-cubes --trace-player --trace-gate
node --test tests/host/{dsound,wave,audio}.test.mjs
```

[Node 记录](../reports/tes4-1.0.228-cb6aa2fb/gate-audio-local.json)在 422 次场景呈现后结束。76 次 Lock 与 Unlock 配对，包括对白和 WAV。Node 只记录信号和动作，使用模拟显示。浏览器额外核对三次 WebGPU 读回以及每个 Play 起点的离线双声道渲染。静音启动的循环音效可以在后续更新中淡入。自动验收不测实体扬声器、整场混音、后台标签页、音画同步和持续帧率。报告只含汇总数据，不保存 PCM 或原始音频。

### 本机分块验收记录

411,554 个块的构建使用本地 HTTP Range 源。以下数字只覆盖本次脚本运行。资源字节包括图形、场景和音频，既有的图形测试和此路线时长不同，不宜用两者差值推算音频带宽。

| 路线 | 场景帧 | Play 快照 | 起始增益下非静音 | 引擎字节 | 资源字节 | 清单字节 | 最大 Range 字节 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 新游戏 | 456 | 76 | 57 | 20,990,908 | 142,032,937 | 2,177,887 | 131,072 |
| Continue | 430 | 40 | 33 | 0 | 2,238,426 | 58,925 | 131,072 |

两次运行中，首句对白在恢复控制后的第 99 和 98 帧开始。原程序都从偏移 0 播放。离线双声道输出均为 658,944 帧。表中起始静音的音源在 Play 时均为游戏指定的 −100 dB。

### 背景音乐

`--gate` 在浏览器中同时启用音乐、WAV 特效和对白。`--listen` 需要支持 WebCodecs MP3 解码的 Chrome。原程序通过 IGraphBuilder 选择本地 Data/Music 文件，控制播放、音量、暂停和停止，并轮询完成事件。当前仅处理已核对的原版 28 条 MPEG-1 Layer III 双声道音轨，采样率 44.1 kHz、码率 192 kb/s。当前只支持从头定位，其他配置的 Mod 音轨尚未验证。

浏览器 Worker 首次读取 64 KiB，播放后通过定时器和游戏事件轮询补读。剩余音频不足 6 秒时，每读完一页就检查一次余量，达到阈值即停止。192 kb/s 下每页约 2.73 秒，正常预读上限约 8.73 秒。无定时器的 Node 回放沿用 3 秒阈值。每条流最多一个在途读取，VFS 仍经原有的分块与缓存层。页尾残帧拼到下一页再交给主线程。音频解码器跨页复用，每 12 个 MP3 帧合并为一个播放缓冲，在 Web Audio 时钟上连续调度。暂停时取消已安排的音源，恢复时跳过已播放的样本。切换曲目时释放旧句柄和解码器。

[联合检查记录](../reports/tes4-1.0.228-cb6aa2fb/gate-streamed.json)中新游戏和读档分别解码了 41、27 个数据包。上表中的 Play 快照只统计 DirectSound。无声验收中的音乐统计只衡量解码，不能据此推断实时播放是否欠载。暖启动仍需下载选中曲目的未缓存页，故曲目和停留时间会影响传输总量。

[离线接缝检查](../reports/tes4-1.0.228-cb6aa2fb/music-offline.json)从镜像取 196,608 字节，分别以整段和三页输入同一个播放器实现。两次均渲染双声道输出并逐样本比较，覆盖 360,576 个音频帧。仅保存总量和峰值。复测命令如下。

```sh
.venv/bin/python -m tools.accept_music --report \
  --image "$PWD/../retro-gaming-site/game/oblivion.img" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

### 对白起播位置

[本机跟踪](../reports/tes4-1.0.228-cb6aa2fb/dialogue-audio-position-local.json)在第四次选择后的绘制停点前记录 320 个 Play。41 段循环声由 0x0069D883 随机选取开头。另有 8 段 44.1 kHz 单声道、16 位、帧数为 1,152 整数倍的非循环声音，第一次 Play 就从 7,040 至 17,204 帧处开始。8 段被跳过的开头都有非零样本。

1.0.228 的 0x0069622B 用预定时间减当前时间。差小于 −125 ms 时，0x006962AB 调用 SetCurrentPosition，返回地址为 0x006962AE。按本次格式，迟到每毫秒向前移动 44 帧。原先的 Chrome 新游戏记录里 13,992 帧的偏移也符合该规律，但当时没有采集调用地址。

跟踪区分主动定位与 Stop 后继续。统计跳过样本时按交错声道计数，offset 和 frames 均为每声道帧数。对话检查要求实际起播点之后仍有非零样本。此项不能验证扬声器输出或同步。

### 迟到对白的开头补偿

在 1.0.228 的 `gateRoute`（含护卫和皇帝对话）中指定 `soundProfile.lateVoiceReturnVA` 为 0x006962AE。通用 DirectSound 默认不启用补偿。此选项仅在以下条件同时成立时把首次 Play 的位置移回零。

- 非循环、该缓冲从未播放、最后一次定位来自上述 SetCurrentPosition 调用。
- 44.1 kHz、单声道、16 位、帧数为 1,152 的整数倍。
- 请求位置是 44 帧的整数倍，对应迟到至少 126 毫秒。

游标与送入 Web Audio 的 offset 同步归零。跟踪中的 restoredFrames 记录恢复的帧数。循环环境音的随机起点、已开始的播放、Stop 后继续和其他定位均沿用原逻辑。该规则通过调用位置与格式识别语音候选，没有读取字幕或文件名。它保留语速，可能令语音比原计划更晚结束。它也无法消除线程调度延迟或防止后续 Stop 提前截断尾音。

[同一 Wasm 的 Node 复跑](../reports/tes4-1.0.228-cb6aa2fb/dialogue-audio-position-local.json)完成 2,624 次场景呈现和 363 次 Play，进入阶段 19。11 段语音候选从零起播，补回 5,940 至 17,864 帧，其中 4 段在皇帝回答期间。四轮回答合计 9 段语音候选的 offset 均为零。51 次循环定位和 2 次 Stop 续播保留原偏移。两次运行的场景长度和调度不同，不能用触发次数推断性能变化。复跑后补加的 44 帧整除条件已逐条核对，11 段均符合。此前 Chrome 双启动记录采集于补偿启用之前。

### Baurus 在坑底的警告

英文 1.0.228 的 INFO 0x00015136 要求 CharacterGen 为 28 且说话者是 Baurus。核对其种族对应的 Voices2 归档成员，口型文件为 3,534 B，MP3 为 21,316 B。测试只读核对客体实际请求是否完整覆盖两个成员。重复读或末尾扇区填充不能补齐中间空洞。

[读档复跑](../reports/tes4-1.0.228-cb6aa2fb/passage-pit-cross-build-local.json)中两项读取均在第 936 帧完成。第 939 帧唯一符合时间与格式的非循环播放为 44.1 kHz 单声道 PCM16，起点 0，114,818 个非零样本。第 964 帧释放且原版游标已播完，随后任务为 29。压缩文件有 102 个 MPEG 帧，DirectSound 缓冲区则容纳 113 × 1,152 帧。不能直接用压缩文件帧数要求输出缓冲长度相等。此证据覆盖读入、非静音提交及客体播放进度，尚未确认实际设备或口型同步。

### 同一音频处理周期内的停止

搜刮路线的一次回放中，游戏在第 565 帧先播放一段音量为 −3318 的音效，约 0.71 ms 后停止并释放。两个事件可以在同一个 Web Audio 处理周期到达。此前在起点取消增益自动化会移除初始音量，使淡出从默认增益 1 开始。现在如果音频时钟还停在启动时刻，直接撤销该音源。已经输出的声音仍按 2 ms 时间常数淡出，12 ms 后结束。保留游戏发出的 Stop。

用 `.venv/bin/python -m tools.accept_audio_stop --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"` 在独立的无头 Chrome 中复测。使用恒定 PCM 测试信号，静音并立即 Stop、低音量并立即 Release 的左声道峰值均从 0.70158 降为 0。延迟 512 个采样帧再停止的对照组峰值保持 0.01538，淡出区间峰值 0.00360，尾部为 0。测试覆盖浏览器离线混音，未测扬声器输出。

### 保留缓冲区的自然结束

游戏可以在音效播放结束后继续持有 DirectSound 缓冲区。可选的 `soundProfile.onNaturalEnd(id)` 在原有的播放游标推进逻辑首次观察到单次音效到达末尾时通知调用者。通知时间取决于下一次游标检查，不保证精确到设备采样。循环播放、提前 Stop、重定位到片段中间均不产生自然结束通知。此观察不发送新的 Web Audio 命令，不改动音量或采样。用 `node --test tests/host/dsound.test.mjs` 验证重复查询、提前停止、循环和再次播放。

### 室外加载期间的音乐补页

第一次 Chrome 闸门回放读到第 400 个场景帧时，音乐解码已提交 30 包，调度器记录 2 次缓冲耗尽。原来的媒体图只在游戏调用 `GetEvent` 时检查播放进度。加载较忙或长时间没有游戏轮询时，即使工作线程能够处理其他事件，音乐仍可能断流。

浏览器工作线程按媒体时钟安排一次性定时器。最初在当前曲目剩余约 3 秒已读数据时再读一页。下水道再入测试中仍出现两次缓冲耗尽，因此现在按上文的 6 秒阈值提前补读，补到阈值前无需重新等待定时器。每页最多 64 KiB，同一曲目最多一个在途请求，尾部不完整的 MPEG 帧继续留给下一页。原有轮询路径保留，两条路径共享同一读取状态。暂停、停止和释放都会撤销定时器，恢复时按剩余播放时间重新计算。超过缓冲长度的线程阻塞和网络等待仍可能造成断音。

`node --test tests/host/media_graph.test.mjs tests/host/music.test.mjs` 覆盖不调用 `GetEvent`、长暂停、释放、跨页解码、恢复及尾包。

补页修改后的一次独立复测运行了 102.78 秒的 44.1 kHz 实时音频时钟，共提交 33 包，解码 3,973,248 个采样帧，音乐缓冲耗尽 0 次。回放在场景帧间也与试玩页一样让出工作线程。这两轮运行时长和曲目切换并未锁定，不能仅凭一次对照保证所有场景无断音。该次回放还未通过室外图像及自动档校验。

### 长时间运行时的音乐读取

室外半小时测试曾记到 46 次调度欠载。只在每次让出 Worker 之前检查余量，仍在一次复测中观察到相邻两包相隔 6,287 ms，迟到 141 ms，收包至当前解码回调的音频时钟差值小于 1 ms。调度统计现在保留首次欠载发生时的包间隔、读取用时、Worker 估算的在途余量、解码回调延迟和未解码帧数。包间隔会受到曲目暂停影响，解码延迟从最近一包到达计，不是纯解码器 CPU 耗时。

试玩和验收 Worker 每次准备让出时都检查正在播放的曲目。只有补页在途时才使用优先级为 background 的 `scheduler.postTask`，给 fetch 相关任务执行机会，其他时候仍用 `scheduler.yield`。没有增加额外预读页，也没有让客体同步等待网络。正常事件轮询、定时器和逐帧检查共用同一个读取状态。单测覆盖完全没有定时器回调和 GetEvent 轮询的播放、暂停恢复、销毁和并发检查。

[调整后的 Chrome 长测](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-1800-local.json)在第二次启动中测得 44,100 Hz 音频时钟推进 1,937.82 秒，含进场与 1,800 秒室外观察。累计处理 708 包，解码 84,822,912 帧，最长一次读取 292 ms，最小提前量 2,665 ms，音乐调度欠载为 0。输出增益为静音，未验证扬声器听感、设备切换或真实公网延迟。

## 主菜单光标延迟

[试玩 Worker](../web/play-worker.mjs) 在每次 Present 成功后交还控制权。Chrome 上反复使用 `scheduler.yield()` 时，续任务能一直排在输入消息前面。菜单资源命中缓存后，可以连续提交几百帧仍收不到鼠标位移。改为 `scheduler.postTask` 的 `user-visible` 普通任务，让已经排队的鼠标、按键和焦点消息有机会执行。浏览器缺少该接口时使用计时器。保留音乐读取时的独立调度，也保留 DirectInput 累加相对位移和读后清零的行为。

在独立 Chrome 的 640×480 真实主菜单中，先聚焦画布，等待菜单绘制 120 帧，再由 [attachInput](../web/input.mjs) 发送交替 ±32 的模拟水平位移。按 [Options 测试](../tools/menu_input.mjs) 的方法从绘制命令识别光标，记录首次提交新位置的时间，25 毫秒后再移动。使用本机同一精简 Wasm 和独立存档，原始资源直接按页读取。前 6 秒沿用旧调度，再在同一 Worker 中切到普通任务。

- 旧调度前两次分别耗时 548 和 2,757 毫秒。第二次中有 2,702 毫秒耗在 Worker 收到输入之前。第三次跨过切换边界，未计入新版。
- 切换后连续 100 次位置均正确。发送到新位置提交的中位数约 2.6 毫秒，P95 约 5.8 毫秒，最长 11.4 毫秒。另一次独立运行的 P95 约 7.5 毫秒。该时间不含触摸板硬件、操作系统采样、GPU 完成和显示器扫描。
- [Chrome 回归检查](../tools/accept_input.py) 用约 2 毫秒的合成帧持续运行同一个调度函数。要求在循环结束前收到完整的画布输入序列。运行 `.venv/bin/python -B -m tools.accept_input --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'`。
