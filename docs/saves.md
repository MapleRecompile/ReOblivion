# B3 · 自动存档的文件路径与写入

当前证据来自用户提供的 1.0.228 镜像。浏览器实绘已检查[角色菜单注销后的四帧](renderer.md#hud-持续显示)，后续文件调用通过 Node 模拟显示设备跟踪。运行原版程序时只使用虚拟的 Player 配置。默认的纯内存模式在进程退出时清空，持久化需要宿主显式启用。 此阶段不应拿唯一一份真实存档测试。

## 调用顺序

1. [首次查询](../reports/tes4-1.0.228-cb6aa2fb/autosave-probe-local.json)在第 90 次场景呈现后由 CRT 调用 GetFileAttributesA，路径为玩家目录下的 `My Games\Oblivion\Saves\autosave.ess`。另一轮在第 84 帧遇到同一 API。按调用和路径匹配，帧序号只作参考。
2. [存档文件选择](../reports/tes4-1.0.228-cb6aa2fb/save-attributes-local.json)在 0045C1AA 按第三个参数分派。模式 0 进入备份路径，模式 1 构造流后复位，模式 2 复用现有流并复位，模式 3 返回传入的流。构造时申请 0x154 字节对象并指定 128 KiB 缓冲。新构造的流保留 EAX 并从 0045C319 进入公共返回路径，复用时从 0045C317 复制 EBX。跳过这两字节的区别会改变返回值。
3. [首次打开](../reports/tes4-1.0.228-cb6aa2fb/save-file-mode-local.json)在 0097215E 前调用 CreateFileA，读写权限为 0xC0000000，共享标志 3，创建方式 3，普通文件属性 128。新配置中没有旧文件，返回找不到文件，后续行为交给原版代码。
4. [首次签名回调](../reports/tes4-1.0.228-cb6aa2fb/save-open-local.json)在 0045FC10 通过流对象偏移 8 的回调进入 0042EB70，参数包含地址 009F4BDC 和长度 12。回调将数据和长度传给槽 15。原版 BSFile 使用实际接受的字节数更新计数。Wasm 夹具核对原始签名、后续非对齐数据、禁用写入时的零返回值和缓冲区边界。进入回调本身不能证明文件已经保存。

5. [打开顺序记录](../reports/tes4-1.0.228-cb6aa2fb/save-header-local.json)显示原版先按读写模式打开现有文件，失败后按只写模式新建并关闭空文件，再以读写方式打开。旧实现将空文件当作失败，导致第三次打开返回无效句柄。此记录保留修复前的实际结果。虚拟目录现已单独保留空文件状态，允许重新打开，同时保护上一份非空数据。原版在 0045FC8B 前通过 GetSystemTime 取得 UTC 时间。宿主与 FILETIME 转换共用同一个日历编码函数。

6. [修复后的复测](../reports/tes4-1.0.228-cb6aa2fb/save-reopen-local.json)在同一份 Wasm 上得到两个不同的有效句柄。原版读取系统时间后继续到 GetLocalTime，返回地址 0045FDC8。该虚拟 XP 系统使用 UTC 时区，两次调用分别取各自的当前时间。此时仍有一个活动写者，暂存字节为零，尚无已关闭的存档。

7. [通过两次时间查询后的记录](../reports/tes4-1.0.228-cb6aa2fb/save-calendar-local.json)已到达 00772C60。接收对象的虚表为 00A3B050，偏移 0x54，原版返回地址 00702D33。此时有一个成功重开的写句柄，宿主尚未收到暂存字节。槽 21 在后续构建中确认为深度缓冲区创建方法。

## 存档预览的深度缓冲区

[原版调用记录](../reports/tes4-1.0.228-cb6aa2fb/save-depth-local.json)中，NiDepthStencilBuffer 的槽 21 进入渲染器槽 71。类型匹配后，设备在 006D2BBF 前收到 CreateDepthStencilSurface。参数为 256×256、格式 75（D24S8）、无多重采样、允许丢弃内容。该请求需要独立表面，不能沿用主画面的 640×480 缓冲区。

[绑定记录](../reports/tes4-1.0.228-cb6aa2fb/save-surface-local.json)与创建记录的 Wasm 完全相同。新增宿主实现后，原版通过 00A37758 的槽 4 查询 NiDX9AdditionalDepthStencilBufferData。该类继承的绑定路径检查类型描述符的父链，再将表面交给设备。391,973 块构建补齐了类型查询、重置和释放入口。测试覆盖原版创建失败后的清理、内存计数、尺寸不符、引用计数和重新绑定。

[深度绑定后的跟踪](../reports/tes4-1.0.228-cb6aa2fb/save-additional-depth-local.json)在 004117C3 前请求创建 256×256 的 X8R8G8B8 系统内存表面。紧随其后的调用依次为 GetRenderTargetData 和带 `D3DLOCK_NOSYSLOCK`（0x800）标志的 LockRect。此时仍有一个活动写者，宿主暂存字节数为零。

[Chrome 独立读回](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)先清除主缓冲区至深度 0.5，再分配 256×256 表面并清除至 1。对每个表面使用两个正样本和两个负对照，验证深度及模板比较。恢复主缓冲区后仍可匹配 0.5。这项验证使用合成画面，尚未验证真实预览像素是否写入 ESS。

```sh
node tests/host/save_depth.mjs
node --test tests/host/d3d9.test.mjs
.venv/bin/python -m tools.accept_graphics --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

## 预览图读回

- 设备槽 36 创建系统内存表面，槽 32 仅接受尺寸和格式相同的 X8R8G8B8 渲染纹理视图及系统内存目标。先提交积压的绘制，再异步映射临时 GPU 缓冲区。只有原线程重试相同调用时才复制到客体。没有为每帧 Present 加入读回。
- [Chrome 测试](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)逐像素核对 256×256 和 73×3 的合成色块及不同颜色的右下角。前者为 262,144 字节，后者从第一级 mip 读回并去除行尾填充，得到 876 字节。
- [Node 调用跟踪](../reports/tes4-1.0.228-cb6aa2fb/save-readback-local.json)用全零像素测试控制流。原版在 00411895 每次取 BGRX 的第 2、1、0 字节，转成连续 RGB。随后解锁、释放表面，在 004118E5 释放预览对象。宿主仍没有收到文件内容。该跟踪不能证明真实游戏画面或 ESS 正确。

[预览对象释放跟踪](../reports/tes4-1.0.228-cb6aa2fb/save-owner-local.json)已进入六个颜色槽和一个深度槽的清理过程，并从 00772C0E 调用 NiDX9TextureBufferData 的析构入口。独立 Wasm 测试用坐标生成彩色输入，逐字节对比 256×256 共 196,608 字节的 RGB、3×2 和零宽输入，检查目标偏移与首尾哨兵。对象释放测试核对共享引用和深度内存计数。

[392,022 块构建的跟踪](../reports/tes4-1.0.228-cb6aa2fb/save-texture-buffer-local.json)越过 NiDX9TextureBufferData，随后在 006DE4F7 调用 00A36210 的槽 0，目标为 006C63D0。该入口先按对象偏移 0x60 的大小更新内存计数。下一步须核对该对象的资源释放、页对齐和计数恢复，再继续追踪存档流。此时仍为 1 个写者、0 暂存字节、0 已关闭文件。

## 额外数据的写入与读回

00421CA0 预估记录长度，00422270 实际写入，004245C0 从流中读回。长度和写入两个选择器都按类型减 0x11 后做无符号范围检查。它们使用不同的 76 字节映射和各自的 30、43 个表项。原版在 CMP 与 JA 之间插入不改变标志的 MOV，故单独校验两条路径的范围、地址和表内容。

- 额外脚本记录 0x12 在掩码 0x20 或 0x04000000 下写入。用空局部变量表、固定表单编号和短整数记录，比较长度预估和写入游标，并覆盖未知类型。
- 单独把 0x2A 记录写入、读回到新列表、重新写出，再改值覆盖已有节点。管理器偏移 0x80 的字节为 31 至 89 时带有 BLOK 前缀。检查边界 30、31、89、90，带前缀长度为 11，其余为 5。这里验证的是一条记录的内存往返，尚未重启并读回完整 ESS。

## 首次确认文件写入

[原版调用记录](../reports/tes4-1.0.228-cb6aa2fb/save-extra-data-local.json)在 Node 模拟画面下关闭了空文件句柄，随后在新句柄偏移 0 和 131,072 处各写入 131,072 字节。首块签名匹配 `TES4SAVEGAME`，两次请求的字节数与返回计数一致。跟踪在 006F56C6 间接调用 004D0850 时停止。该回调遍历碰撞对象，统计刚体并排除名称恰为 Arrow 的非根节点。此时写者仍在，**没有已关闭的 ESS**。只验证了文件传输和部分记录，未验证完整性。

```sh
node tests/host/collision_visit.mjs
node --test tests/host/save_trace.test.mjs
```

## 首个已关闭的自动存档

[392,702 块构建的跟踪](../reports/tes4-1.0.228-cb6aa2fb/autosave-closed-local.json)在 Node 模拟显示下执行完 120 次场景交换。原版先顺序写入 4 × 131,072 + 114,688 + 2,598 = 641,574 字节，再从文件尾定位到 0x2407C，写回 8 字节并关闭同一写句柄。累计接受 641,582 字节。关闭后留下一个 641,574 字节的内存候选文件，活动写者为零。保存或导出时要保留回写后的文件尾，不能把最终游标 0x24084 当作文件长度。

早期跟踪使用模拟显示、全零预览、测试插件和禁用部分世界特效的诊断配置。仅提交操作记录。原版关闭句柄后继续运行，当时尚未测试重载。每次运行的长度、场景序号和回写位置可能不同。

## 菜单与自动存档复测

在 408,726 块构建中，导出器校验 47 个菜单类的 15 个公共虚函数槽，再按依赖顺序检查 37 处对话框参数绑定，共 25 个不同回调。存读档菜单用例用合成列表执行原版选择逻辑，涵盖忙碌状态、无效行、新建行不可删除和四种取消路径。测试先在对话框构造前读取回调，再模拟按钮值执行回调，确认菜单能解除忙碌状态。这些菜单用例没有执行实际读档、覆盖和删除。后文单独跟踪主菜单 Continue 读档。

[复跑记录](../reports/tes4-1.0.228-cb6aa2fb/aot-batch-autosave.json)使用上面的诊断配置。第 90 次交换开始访问 ESS，7 次写入共接受 641,064 字节，其中包含 8 字节回写。到第 120 次交换，关闭后的内存文件为 641,056 字节，活动写者为零。

## 宿主约束

- 每次创建运行时默认新建一个内存存档区。只处理当前虚拟玩家 Saves 目录的直接子文件，后缀为 .ess 或 .bak。搜索仅枚举 .ess，不经过 Mod、BSA、网络或系统目录。
- 同一文件最多一个写者。临时缓冲按需增长，默认总额度 64 MiB。空间不足时返回错误 112 并阻止发布。未完成的写入、空文件或中止不会替换旧的已发布内容。空文件可以按名称重新打开，尚未发布时不出现在存档列表中。已打开的读者保留原有版本，重新打开才能读到新内容。
- 默认模式只在当前运行时发布候选文件。启用持久化时，非空且有改动的写句柄在 CloseHandle 处等待事务完成。只有原线程和原栈帧能重试挂起的关闭操作。失败保留已发布版本，错误 112、32、5 分别表示配额不足、写入冲突和其他提交失败。

## 存档代次和重启

[浏览器存储](../web/vfs/save_store.mjs)由宿主调用 `await openSaveStore(key, context)` 打开。`key` 是稳定的安装和玩家标识，`context` 由宿主提供，需绑定可执行版本和有序插件清单。将返回对象的 `saves` 传给 `createRuntime` 的 `profile.saves`，退出时调用返回对象的 `close()`。存档与引擎和资源缓存隔离，浏览器若清除整站数据仍会删除存档。

每个文件保留最新和上一个提交代次。原始 ESS 字节单独保存，旁边记录安装上下文、名称、代次、长度、修改时间、文件 SHA-256 和元数据校验。IndexedDB 同一读写事务比较旧代次与校验值，竞争写者无法覆盖更新。启动时验证签名和校验，当前代损坏时允许读取完整的上一代，`recovered` 会列出这些文件，修复前拒绝覆盖。两代均损坏或上下文不匹配时拒绝打开。校验能检测存储损坏，不能证明原版序列化内容语义完整。

[Chrome 复测](../tools/accept_save_store.py)使用合成数据和独立临时浏览器配置，经过实际 Win32 文件服务挂起与重入、关闭 Chrome、重开同源数据库、读回、替换、拒绝旧写者。Node 测试另覆盖中断、配额、拒绝写入、截断、元数据错误和上下文不匹配。

### 原版 Continue 路线

[第一次运行](../reports/tes4-1.0.228-cb6aa2fb/save-generation-local.json)使用 409,113 块构建，原版关闭并提交 640,331 字节的第一代自动存档。[第二次运行](../reports/tes4-1.0.228-cb6aa2fb/save-continue-local.json)启动新的 Node 进程和 Wasm 实例，通过相同的校验层从测试专用 SQLite 数据库恢复。旧档使主菜单启用 Continue。测试用鼠标选择按钮 2 并确认，核对回调 005A7FC0 取到回复 1，原版把当前存档列表头指向的条目传给 0045EA00。读区间覆盖完整文件，未写入，随后在物理约束查询 0081D3C0 遇到未映射入口。

推荐用下方的 `tools.trace_restart` 自动启动两次独立进程，检查读取区间覆盖文件全长，退出时清理临时数据库。脚本核对构建摘要、存档代次、读区间、句柄关闭、120 次交换及最终 HUD 菜单。需要继续定位加载停点时，手工运行两份报告中的命令。两次运行共用一个初始为空的目录，在两个报告的命令中都设置环境变量 `REOBLIVION_SAVE_PROBE` 指向该目录。第二次加 `--trace-continue`。目录仅供本机隔离诊断，内含原始 ESS，请勿提交。测试使用模拟显示、空预览、测试插件和部分特效禁用配置。尚未验收角色与世界状态一致、读回后再次存盘、手动存档、备份改名、跨 Windows 互操作。

### 从存档回到 HUD

[同一版 Wasm 的双进程验证](../reports/tes4-1.0.228-cb6aa2fb/save-restart-local.json)从空测试数据库开始。第一个进程通过新游戏流程生成 640,196 字节的 ESS，关闭所有写句柄后退出。第二个进程通过 Continue 读取覆盖全部 640,196 字节，成功关闭读句柄，保持第一代不变。两个进程分别完成 120 次模拟场景交换。第二次到达上限时 HUD 菜单仍在。下列 640,331 字节的存档来自较早跑次，测试不要求每次生成相同长度。

410,735 块构建已经通过[前五个读档停点](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps.json)。[关闭读句柄后的跟踪](../reports/tes4-1.0.228-cb6aa2fb/save-release-local.json)停在固定功能管线的 DrawIndexedPrimitive。修复后，[同一存档的复跑](../reports/tes4-1.0.228-cb6aa2fb/save-resumed-local.json)到达 120 次模拟场景交换上限，末帧有菜单 1004 和 150 次绘制。整个过程保持第一代，写入次数为零。这个结果不能证明浏览器真实呈现速度，也没有逐项核对任务状态或装备。

读档路线有一次固定管线绘制使用 SRCALPHA / ONE。D3D9 状态 19 和 20 现参与 WebGPU 固定管线缓存键。固定管线与可编程管线共用十种源和目标因子，限 ADD 操作，仍拒绝独立 Alpha 混合。[Chrome 合成像素回读](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)在同一几何和目标上切换混合因子，验证透明度、颜色乘积、再次使用已有管线和半透明红色叠加到蓝色。

## Chrome 同源重启与真实 WebGPU 回读

[双启动记录](../reports/tes4-1.0.228-cb6aa2fb/save-restart-streamed.json)使用 410,735 块构建、本机回环服务、平衡档和一次性 Chrome 配置。首次从空 IndexedDB 进入 New Game，走完创建角色流程，读回一张有颜色变化的 256×256 渲染目标，原版程序生成了 640,857 B 的自动存档。浏览器进程退出，再从同一源启动，确认 Continue 点击和 0045EA00 入口。同一存档的读取区间覆盖全部字节，句柄正常关闭，写入次数为零。两次取出的内容摘要相同，代数均为 1。

两次均验证 120 次客体 Present 调用正常返回，首尾帧各比对 307,200 个像素，要求画布与后备缓冲一致。最后 HUD 1004 仍注册，确认框和角色菜单均已撤销注册。这里的 120 是呈现次数，未测量稳态 FPS。测试仍使用 Check.esp、不可用的视频和声音服务，尚未核对玩家位置、任务和物品。临时配置随测试清理，报告不含存档文件和像素。

| 调度器统计 | 新游戏 | 重启继续 |
|---|---:|---:|
| 引擎包 B | 20,938,143 | 0 |
| 资源包 B | 133,232,866 | 0 |
| 目录和索引 B | 2,016,055 | 41,987 |
| Range 次数 | 2,195 | 0 |
| 最大 Range B | 131,072 | 0 |

统计仅覆盖打包客户端的传输正文。重启复用 OPFS 中的引擎、2,512 个资源页和 107 个索引分片。没有模拟公网 R2、缓存驱逐或新区域探索。

## 复测

```sh
node --test tests/vfs/{saves,profile,read_files,search}.mjs
node --test tests/vfs/save_store.mjs
.venv/bin/python -m tools.accept_save_store
.venv/bin/python -m tools.accept_winmain --packed --restart-save --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --report
REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img" .venv/bin/python -m tools.trace_restart
node tests/host/save_menus.mjs
node tests/host/save_file_mode.mjs
node tests/host/save_header.mjs
node tests/host/save_extra_data.mjs
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene --follow-scene --trace-done --trace-cubes
```

跟踪输出中的 `build.saveOpens` 仅记录扩展名、调用方式、返回句柄和场景序号。检查 `build.saveStats` 中的已关闭文件数、活动写者数和缓冲占用。[首次非零占用](../reports/tes4-1.0.228-cb6aa2fb/save-rendered-local.json)发生在清理预览图后，停在 00421E12。0x20000 是暂存分配容量，不能从中推断文件长度。新跟踪通过 `build.saveIO` 记录前 64 个读写、定位、关闭事件和成功写入的累计字节数。重复写入相同位置也会累计。首个完整签名只记录匹配结果。原始停点的 `stop.path` 可能包含虚拟玩家路径，提交诊断记录前应确认没有真实玩家信息。

### 剧情自动存档的备份轮换

在牢房对话结束后按 F5，重启后走到暗门后的楼梯下方。最初的读档测试在第 842 次 Present 后，遇到了 `0x0045C17A → 0x009631E0 → kernel32.dll!MoveFileA`。客体将 `autosave.ess` 改名为 `autosave.bak`。0x0045C167 会在目标已存在时先调用 DeleteFileA。

实现限定在虚拟 Saves 目录下的同名 ESS 和 BAK。打开的读写句柄阻止改名，已有目标不会被覆盖。资产卷、其他目录、删除 ESS 和多重后缀轮换仍然隔离。文件夹里只有 ESS 参与 Continue 列表，BAK 可用准确路径查询。诊断日志的 DeleteFileA 仍由日志卷处理。

改名在当前实例中立即可见。新存档的空文件关闭与重新打开不会发布空记录。下一次非空文件成功关闭时，把备份名和新记录一起写入同一代，复用前一代的内容与校验信息，不额外建立一个能独立提交的备份槽。保存中断后重启仍返回上一次完整记录。缓冲区超限或提交失败时撤销当前实例中的未完成改名。该协议针对游戏的连续改名和重新写入，单独改名或删除备份不会单独持久化。

`node --test tests/vfs/save_store.mjs` 涵盖两次轮换、空句柄重开、目标冲突、路径边界、文件占用、配额不足、上次有效记录恢复和中断后重新挂载。

### 用对话后的快速存档复测暗门通道

设置 `REOBLIVION_IMAGE` 后运行 `.venv/bin/python -m tools.trace_passage --report`。测试创建临时 SQLite 存档库，按新游戏和 Continue 顺序运行两个独立 Wasm 进程。结束后丢弃私有库。使用模拟显示和 Check.esp，保留音频和世界效果，视频仍走不可用诊断。

- 新游戏加 `--trace-player --trace-passage`，沿用四轮皇帝对话。确认 Baurus 入内且门关闭后第 4 帧按 F5，第 6 帧抬起。玩家留在牢房，等待队伍下楼进入阶段 20。
- 同一测试库重启，加 `--trace-continue --walk-passage`。当前 HUD 的第一帧记录位置和任务，跳过通常的开场转身和行走。四名 NPC 都进入隧道后，才用相对鼠标和 W 沿暗门、弯道和楼梯行走。路线只适用于英文 1.0.228 的 0x1FBB9 室内场景。没有设置任务变量、直接改动坐标或跳过碰撞。
- 核对两次位置偏差小于 2、任务分别为 19 和 10、牢门关闭、快速存档全部读取、下楼后旧自动档与 BAK 内容一致、新自动档独立且快速档未变。单独检查后续阶段和音频。报告仅写摘要。出现后续停点时，从本地原始输出提取调用现场后清理临时文件。

正式通过需要两个进程使用同一 Wasm 并正常收集到结束，首轮从按 F5 到末次采样跨度为 1,096 帧，读档后为 1,100 帧。还要求经过全部 10 个路点、在最后一点抬起 W、任务按 19 → 20 → 22 → 23 → 24 推进。跨构建复跑只用于定位，摘要同时记录两个 Wasm 的 SHA-256。

音频单独计数。两段运行都需要音乐数据包和仍有非零样本的播放事件。进入 23 后至少应有一次非循环播放，排除静音、只有循环环境音、全部有效样本都已跳过等情况。这里测的是 DirectSound 提交的数据，浏览器实际扬声器的连续性还要另外验证。

[首次轮换记录](../reports/tes4-1.0.228-cb6aa2fb/passage-ray-stop-local.json)中，两个进程使用同一 Wasm。首次进程使用较早的全堆跟踪，后续从完成 F5 后的私有库副本读档，重新挂载核对两代摘要。快速档 641,912 B，玩家位置偏差 0.095，自动存档从 640,482 B 更新为 662,757 B。进入阶段 22 后停在射线查询。

[阶段 28 的定位记录](../reports/tes4-1.0.228-cb6aa2fb/passage-seh-stop-local.json)使用较早构建写入的快速档，后续 412,331 块构建走完十个路点。自动档从 641,111 B 更新到 663,399 B，快速档 642,481 B，位置偏差 0.07289。伏击后记录到 379 次非静音非循环播放。最后在 0x0086B3B0 停止。该地址已在 412,420 块构建补译。

412,420 块构建同版本复测时，新游戏正常完成，Continue 在第 913 次场景呈现因未映射入口终止。该次日志没有保留 PC，不能依据时间推断具体入口。后续运行如遇 `unmapped`，在释放临时库前打印停点、任务和四项栈摘要。加 `--report` 时另存为 `passage-<八位地址>-<Wasm 摘要前十二位>-<new 或 continue>-stop-local.json`。同一构建、入口和阶段首次命中后保留首份文件，供 `--history-only` 和 `--history` 扫描，失败不写入正常验收报告。

### 进程退出后重开存档库

`tools.trace_passage` 通过路线检查后，再由 `tools/passage_reopen.mjs` 打开测试库。第三个 Node 进程重新从镜像和 Check.esp 构造插件顺序，以 SQLite 只读模式进入原有恢复路径。它不执行游戏逻辑。要求没有意外恢复，代次为 1、2，不新增写入者，三个文件占用总量和内容摘要各自匹配，枚举时只出现自动档和快速档。可用 `node --test tests/host/save_probe.test.mjs` 复测只读模式禁止建库或提交。

在 413,125 和 413,327 块构建的 Continue 进程退出后，对两个独立的临时库分别执行上述校验。三份文件分别合计 1,945,115 B 和 1,945,111 B，均与运行时记录一致。这两次跑图本身遇到过未映射入口，库重开结果只验证持久化。

### 通过贴花、灯光和避障释放后的复跑

[414,059 块的同构建复测](../reports/tes4-1.0.228-cb6aa2fb/passage-007050d0-7f225b1d11b3-continue-stop-local.json)和[跨构建复测](../reports/tes4-1.0.228-cb6aa2fb/passage-007050d0-stop-local.json)均在 0x007050D0 停止。两份记录使用不同的输入存档，保留各自的调用现场。

[414,555 块的跨构建复测](../reports/tes4-1.0.228-cb6aa2fb/passage-cross-build-local.json)从 413,327 块构建的快速档恢复。完成全部 1,100 帧和 10 个路点，阶段推进到 28。退出后在独立只读进程重开，自动档、快速档、备份共 1,944,955 B，摘要一致。第 23 阶段起有 465 个非静音非循环播放事件。该次开启表采样，使用 Node 模拟显示。场景末尾两个队员的坐标已不能从当前场景读取，无法据此确定他们进入了哪个房间。
