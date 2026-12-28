# 从 CreateThread 到 IOManager 完成读取

接续[渲染初始化](renderer.md)。使用同一份 1.0.228 客体和 1 GiB 布局，沿用本机 `generated/post` 与 `build/post`。原有 `--thread` 测试仍在创建前截停，可对照后续行为。较小的 refined 快照没有启动子线程的导出。

## 分层验证

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tests/host/thread_context.mjs
node --test tests/host/{threads,scheduler,semaphore}.test.mjs
node tests/host/input.mjs --mock-facegen-worker --bc
node tests/host/input.mjs --mock-shader-package --vanilla
chrome="/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --shader-package
```

浏览器先安装[分块测试依赖](browser-assets.md)。用 `--facegen-worker` 只验收命名和首次等待。完整命令在主线程收到着色器文件读取完成通知后停止。加 `--report` 记录统计。Node 模拟显示设备，不验证 GPU。

## H0 线程上下文

1. 补译入口前检查 00475DDC 的 [CreateThread](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createthread) 导入、六个参数和句柄写入。00475D30 从栈取得参数对象，通过其第 1 槽调用实际方法，最后以 `ret 4` 返回。只有在证据文件中验证且出现在生成分派表中的线程入口可用。
2. `runtime/threads.inc` 随 post 导出合入 C++，构建时无需 EXE。主线程和子线程共用 CPU 初始模板。32 个槽各有 1 MiB 栈、独立 TEB、静态 TLS 副本、动态 TLS 值和 LastError。寄存器窗口地址固定，切换保存全部 X86 字段、前一 PC、停机原因及待处理的 CPU 查询。客体堆、映像、句柄表和设备共享。
3. `thread_context.mjs` 用真实 RDTSC 续点、受控参数和原版等待方法核对切换。逐字节验证状态后，测试主动把 PC 设置到已验证的 stdcall 尾声以覆盖回收。此处验证可回收性，真实 FaceGen 线程依然存活。
4. 用一个 JS Worker 协作调度。预算耗尽、阻塞或主动让出时选下一个可运行线程。普通导入默认每 32 次轮转，优先级调整这一上限。对原版的 -1 使用 30 次。回调栈跟随线程。相同线程重试的等待和 I/O 保留原 PC、栈和期限。CPU 轮转使用客体槽，不启动额外浏览器 Worker。
5. [挂起](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-suspendthread)和[恢复](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-resumethread)按计数工作。关闭句柄只释放句柄引用，退出的记录保留至最后一个句柄关闭。运行中 [GetExitCodeThread](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getexitcodethread) 返回 STILL_ACTIVE。线程信号检查复用 RecompCore 的 `web/wait.mjs`。
6. [WaitForSingleObject](https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject) 等待线程或信号量。锁竞争、Sleep、等待和文件读取只阻塞当前客体。无可运行线程时，宿主等待最近的有限期限或 I/O 完成。若两者都不存在，返回 deadlock 和各线程的栈、等待对象与所有者。测试覆盖失败的异步请求回到原线程，完整退出和锁竞争仍需长时间游戏验证。

## H1 首批原版任务

- [FaceGen](../reports/tes4-1.0.228-cb6aa2fb/facegen-worker-streamed.json) 从 0042E310 等待参数对象 +0x28 的信号量。主线程恢复，设置优先级并为线程命名。两次切换后验证等待栈仍指向 0042E33F。FaceGen 此时尚未执行人脸计算。
- 通过 NiCamera 相邻虚调用后，[IOManager](../reports/tes4-1.0.228-cb6aa2fb/shader-package-streamed.json) 复用入口，作为第 3 个线程进入等待。主线程提交任务，原版唤醒工作线程。工作线程通过队列中对象的第 1 槽进入 00880D10 并读取选中的着色器包。主线程在 00432559 等待另一信号量，任务关闭文件后发出通知。检查点累计切换 8 次，交接信号均由客体发起。
- 三次成功的 ReadFile 分别返回 4,096、663,552、3,956 B。宿主对第二次拆分读取，每次至多 128 KiB。对 671,604 B 还原数据核对输入锁摘要，另从源镜像独立解析 533 条记录。这里仅验证读取和交接，仍需逐步核对实际绑定、管线及场景帧率。

## 片头线程与媒体缺失诊断

依赖[离屏纹理检查点](renderer.md#离屏纹理)。[Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/intro-unavailable-streamed.json)对应 328,475 个入口的构建。默认运行在首次 Bink 导入处停下。以下诊断显式选择解码器不可用，沿用原版对失败的处理逻辑。未修改 INI、启动视频列表或客体控制流。

```sh
node --test tests/host/messages.test.mjs tests/host/bink.test.mjs
node tests/host/input.mjs --diagnose-intro --bc
node tests/host/input.mjs --diagnose-intro --vanilla
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --diagnose-intro
node tools/trace.mjs build/post generated/post/initializers/initializers.json --master --mock-renderer --d9wg --diagnose-intro
```

1. 原版分别在安装目录和 Data 下查找 `Meshes/TestSphere.NIF`。当前版本没有该松散文件，六份 BSA 的索引中也没有该成员。Mod 在 Data 下提供的模型不会改变安装目录的查询。
2. 0040FD25 传入 `_BinkOpenDirectSound@4` 的导入地址和 0。[诊断服务](../tools/bink_fixture.mjs)只处理声音后端选择和打开失败。它不调用回调，也不分配视频句柄。其余 Bink 入口仍会停下。
3. 00410930 向 CreateThread 传入入口 00410900、逗号分隔的四个文件名和挂起标志 4。主线程保存句柄到 00AD5448，随后恢复线程 4。线程从 [PeekMessageA](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-peekmessagea) 查询自己的消息队列。按 32 位客体调用栈上的 28 B 存储 [MSG](https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-msg) 字段。队列支持过滤、移除和窗口回调，键盘字符转换与定时器回调仍会停下。
4. 线程依次尝试 `bethesda softworks HD720p.bik`、`2k games.bik`、`game studios.bik`、`Oblivion Legal.bik`。0040FC3B 在打开前查询文件大小。缺少目录项会使本次传给 BinkOpen 的标志从 0x08002000 变为 0x08000000。打包测试保留四个真实目录项，拒绝额外视频索引或内容请求。每次返回空句柄后，原程序自行处理错误。线程最终将全局句柄清零，返回 0，主线程恢复执行。
5. 当前仅验证失败路径。V1 仍要从玩家本地资源或获授权的流式资源读取压缩数据，验证画面、声音、暂停、跳过、循环与关闭。成功播放时需要另测[网络流量](browser-assets.md)，本诊断的零视频流量不能作为播放预算。

## 当前限制

仅支持已静态验证的起始地址、默认安全属性、1 MiB 以内申请、普通或挂起创建和一个虚拟处理器。未模拟 Windows 抢占时序、多核亲和性、线程强制终止、完整的句柄复制或所有等待对象。优先级只影响协作轮转预算。宿主停点和调用统计按调度策略复现，不应把切换次数作为游戏逻辑必须满足的常数。

## 仅在有超时时采样时钟

调度器扫描时只在首次遇到未挂起且有有限截止时刻的任务时读一次单调时钟。挂起、异步 I/O、无限等待和临界区争用不需要时钟。每次仍检查句柄和锁，信号量释放及 I/O 完成仍可唤醒等待者。多个超时共享一次读数，全部阻塞时仍按最近截止时刻设置定时器。调度量、优先级和客体可见的计时导入保持原样。

`tests/host/scheduler.test.mjs` 覆盖 100 次无超时扫描、信号量唤醒和两个不同截止时刻的睡眠任务。实际 Wasm `be6dc3f5` 的 `tests/perf/scene_poll.mjs` 核对完整事件与简化事件的寄存器、停点及调度顺序。

用 `tools/perf/scalar_turns.mjs` 在同机对比基线 `3ebbe30` 与当前调度器。每项 10 个独立进程交替正反顺序，每组 48,000 次原版导入，另一个客体任务挂起。下表为各进程内配对 CPU 耗时比的中位数和更快次数。两个负载按室外记录的八个符号频率构造，只有调用混合比例来自回放。

| 事件 | 稳态混合 | 首间隔混合 |
|---|---:|---:|
| poll | 0.9609，10/10 | 0.9654，9/10 |
| step | 0.9745，8/10 | 0.9913，5/10 |

复测时复制同一份 `web`、`third_party/RecompCore/web` 到临时目录，仅用 `git show 3ebbe30:web/host/scheduler.mjs` 替换其中的调度器。使用 `node tools/perf/scalar_turns.mjs "$tmp" . build/fps-wide/candidate --walk-mix`，每隔一轮加 `--reverse`。完整事件加 `--step`。微测受 JIT 和并发负载影响，没有将这些百分比换算成整帧 FPS。
