# B3 · 自动存档的文件路径与写入

当前证据来自用户提供的 1.0.228 镜像。浏览器实绘已检查[角色菜单注销后的四帧](renderer.md#hud-持续显示)，后续文件调用通过 Node 模拟显示设备跟踪。运行原版程序时只使用虚拟的 Player 配置。**关闭进程会丢失内存存档。** 此阶段不应拿唯一一份真实存档测试。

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

本轮跟踪使用模拟显示、全零预览、测试插件和禁用部分世界特效的诊断配置。仅提交操作记录。原版关闭句柄后继续运行，尚未验证完整 ESS 可以重载，每次运行的长度、场景序号和回写位置也可能不同。

## 菜单与自动存档复测

在 408,726 块构建中，导出器校验 47 个菜单类的 15 个公共虚函数槽，再按依赖顺序检查 37 处对话框参数绑定，共 25 个不同回调。存读档菜单用例用合成列表执行原版选择逻辑，涵盖忙碌状态、无效行、新建行不可删除和四种取消路径。测试先在对话框构造前读取回调，再模拟按钮值执行回调，确认菜单能解除忙碌状态。实际读档、覆盖和删除成功路径尚待验证。

[复跑记录](../reports/tes4-1.0.228-cb6aa2fb/aot-batch-autosave.json)使用上面的诊断配置。第 90 次交换开始访问 ESS，7 次写入共接受 641,064 字节，其中包含 8 字节回写。到第 120 次交换，关闭后的内存文件为 641,056 字节，活动写者为零。

## 宿主约束

- 每次创建运行时默认新建一个内存存档区。只处理当前虚拟玩家 Saves 目录的直接子文件，后缀为 .ess 或 .bak。搜索仅枚举 .ess，不经过 Mod、BSA、网络或系统目录。
- 同一文件最多一个写者。临时缓冲按需增长，默认总额度 64 MiB。空间不足时返回错误 112 并阻止发布。未完成的写入、空文件或中止不会替换旧的已发布内容。空文件可以按名称重新打开，尚未发布时不出现在存档列表中。已打开的读者保留原有版本，重新打开才能读到新内容。
- 成功关闭后仅在运行时中发布候选文件。尚未验证完整的备份改名和刷盘协议，尚未实现跨重启恢复、侧车校验和真实读档。不能把候选文件当作已验证的有效存档。

## 复测

```sh
node --test tests/vfs/{saves,profile,read_files,search}.mjs
node tests/host/save_menus.mjs
node tests/host/save_file_mode.mjs
node tests/host/save_header.mjs
node tests/host/save_extra_data.mjs
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms --unregistered-graph --trace-new-game --no-world-fx --trace-scene --link-scene --follow-scene --trace-done --trace-cubes
```

跟踪输出中的 `build.saveOpens` 仅记录扩展名、调用方式、返回句柄和场景序号。检查 `build.saveStats` 中的已关闭文件数、活动写者数和缓冲占用。[首次非零占用](../reports/tes4-1.0.228-cb6aa2fb/save-rendered-local.json)发生在清理预览图后，停在 00421E12。0x20000 是暂存分配容量，不能从中推断文件长度。新跟踪通过 `build.saveIO` 记录前 64 个读写、定位、关闭事件和成功写入的累计字节数。重复写入相同位置也会累计。首个完整签名只记录匹配结果。原始停点的 `stop.path` 可能包含虚拟玩家路径，提交诊断记录前应确认没有真实玩家信息。
