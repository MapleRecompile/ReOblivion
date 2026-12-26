# C++ 独立构建验收

## 已发现代码的完整候选

默认源码目录为 `generated/client`，默认 Wasm 在 `build/web/oblivion.wasm`。已有源码时使用以下命令，不调用翻译器或读取游戏镜像。

```sh
source ../emsdk/emsdk_env.sh
JOBS=2 ./build.sh wasm
node tests/initializers.mjs build/web/oblivion.wasm generated/client/initializers/initializers.json
node tests/source_boot.mjs build/web
node tests/host/entry.mjs build/web
```

- 以 A2 已发现代码加上一个独立叶函数为边界。193 个代码分片、初始数据和驱动共 195 个对象，277,171 个定义与静态分派、地址和源码行号相符。重复导出的清单完全一致。重新生成方法见[批量导出](bulk.md)。
- 逐个验证快照文件和依赖，仅复制源码、声明与许可证、构建脚本和两项 Node 测试进入临时目录。独立编译两次，清空维护工具覆盖变量。两组对象摘要、模块摘要和入口事件逐项一致。构建调用固定 emsdk 的编译器、链接器、libc 与 llvm-nm，使用本机已经准备好的 sysroot。未在断网虚拟机中测试。
- Wasm 共 **80,169,350 字节**，SHA-256 为 `1500a933eb778efabbf942aa9e7d72d61ea77ae9f6d39028a43060932d3062d9`。无外部导入。见[对象清单](../reports/tes4-1.0.228-cb6aa2fb/bulk-objects.json)及[接口和事件](../reports/tes4-1.0.228-cb6aa2fb/bulk-wasm-abi.json)。
- Node 逐阶段验证映像、导入槽和线程初始数据，并运行下述代码探针。Chrome 经本机回环地址使用 WebAssembly.instantiateStreaming 异步载入，同样在 GetVersionExA 请求停机。最初的同步内联页面未能返回大模块的预期标记，已改用流式测试。
- Node 的[实验宿主](host.md)另行注入 XP 版本数据、客体堆、已绑定模块和临界区。程序进入 CRT 并查询 FlsAlloc 后停机。该路径未在原生 Windows 交叉验证。当前快照仍受静态覆盖和宿主支持范围限制。完整游戏、Mod、发布带宽与实际帧率尚未验收。
- 维护者可以运行 `python3 -m tools.accept_probe --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"` 复验两次隔离构建。

## 早期入口探针存档

早期探针只验证了 **15 个基本块**。本地 `generated/probe/` 含完整初始映像的常量与选定路径的 C++。程序只能从静态分派表进入选定块，不会执行常量中的 x86 指令，也没有解释器。还不能从首个系统调用继续进入菜单。

## 直接构建

已有快照时在仓库根目录运行。只需源码目录、`tools/build_client.py`、shell、Python 标准库、固定 emsdk 7.0.5 及对应 sysroot。运行验证需要 Node。

```sh
source ../emsdk/emsdk_env.sh
JOBS=2 ./build.sh wasm --source generated/probe --output build/probe
node tests/initializers.mjs build/probe/oblivion.wasm generated/probe/initializers/initializers.json
node tests/source_boot.mjs build/probe
```

`build/probe/oblivion.wasm` 为 7,180,507 字节，SHA-256 为 `f32cdd8e0ff6592a190e0f00f1c99b9e5b0575aef96fb65acd743162460d0879`。没有外部导入。两次在独立临时目录全量编译，8 个对象摘要及 Wasm 字节相同。构建时只复制快照、构建脚本和两项 Node 验证脚本，移除 Core 和 Kit 的环境覆盖。编译链接不读取镜像、PE 文件、分析目录或同级项目。仍使用本机 emsdk 和系统工具。未在单独的断网虚拟机复验。

## 重新导出

在具备 S0、S1、A1、A2 的维护环境中执行。导出前已复核本机游戏镜像、已有 UK 补丁和暂存主程序，未取得新的整套 1.2.0416 输入。保留 1.0.228 的锁。安装目录和补丁均未写入。

```sh
python3 -m tools.export.probe
python3 -m tools.accept_probe --source generated/client-next --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
```

导出器在两个空目录各构建一份快照，逐个比较源码、许可、初始化数据、源码映射和清单的摘要。重复导出不同内容时拒绝覆盖。首份通过的快照已在本机保存为 `generated/probe`，仓库不包含游戏内容。新克隆从 S0 开始，如需重建相同快照可将导出目标指定为 `--output generated/probe`。只复验本机早期探针用 `python3 -m tools.accept_probe --source generated/probe`，省略 Chrome 仅测试 Node。清单记录每个文件的 SHA-256。用于校验选定可信版本，不能认证第三方输入来源。

## 已观察到的执行边界

- `guest()` 为客体零地址对应的 Wasm 偏移。访问 guest VA 时只在宿主边界加上此值。默认 512 MiB 客体空间，单个测试线程，32 个可初始化线程槽。主模块表是基址、映像长度和入口 VA 三个小端 u32。`regs()` 返回八个通用寄存器数组的 Wasm 偏移。
- `enter(va)` 初始化 0 号线程、浮点状态和测试栈。`run(budget)` 每次派发消耗一个基本块预算。返回 0 表示耗尽预算，1 表示已返回，2 表示需要宿主服务，3 表示模块内未收录的地址，4 表示其余无效地址。真实 CALL 压入的返回地址保留在客体栈。循环回边也消耗预算。
- Node 验证整数、非对齐复制、x87、跨函数调用、栈探测循环、未知地址与入口。执行 VA 依次为 `9641BC → 966478 → 9641C8 → 9620E0 → 9620E7 → 9641D4`。SEH 链指向有效记录。首个宿主桩为 `00C00670`，对应 `KERNEL32.GetVersionExA`，参数所指结构大小为 148，栈上续点为 `009641E2`。Chrome 无头实例也在同一地址报告 needs-host。**该续点在此次探针范围之外。**
- 校验拒绝漏掉的分派槽、缺少的初始化数据、修改但未重新登记的分片、路径逃逸、额外文件、符号链接和未知导入。隔离测试在副本中改写并重新登记测试钩子，重新编译后版本返回值从 1 变成 2，入口执行轨迹相同。
- [对象记录](../reports/tes4-1.0.228-cb6aa2fb/objects.json)与 [Wasm 接口和入口事件](../reports/tes4-1.0.228-cb6aa2fb/wasm-abi.json)供回归使用。剩余间接转移、系统调用、线程调度、图形、存档及游戏场景性能仍待验证。
