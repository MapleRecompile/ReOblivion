# A4 初始化数据与 A5 装载校验

在完成 S1、A1，激活项目 Python 环境及 emsdk 后运行隔离测试。

```sh
python -m unittest discover -s tests -p test_initializers.py -v
```

测试在系统临时目录生成两份源码，逐文件比对摘要，再用 `em++ -std=c++20 -O2 -mbulk-memory -c` 编译其中一份，使用同一工具链的 wasm-ld 链接无宿主导入的测试模块，最后在 Node 中实例化。退出后自动清理两份源码和测试产物。未暂存主程序且未设置 `REOBLIVION_IMAGE` 时跳过。

## 导出和链接

调用 `tools.export.initializers.emit(output: Path)`，传入本地快照根目录。函数要求下级 `initializers/` 不存在，返回与 `initializers.json` 相同的字典。它用 A1 的两个映射器重新核对输入与配置。快照只编译 `initializers.cpp`，同目录保留 `initializers.h`、`modules.inc` 和 `sections.inc`。清单应覆盖这四个文件和 JSON 元数据。

生成常量源自 S1 锁定的主程序，包含 PE 头、原始节字节与对齐填充，包括用于读取内联表等数据的 .text。初始化先清零整个映像，随后复制常量，未覆盖的节尾和间隙保持全零。运行时只允许执行独立静态翻译的代码。本地保留生成物及含常量的 Wasm，未经授权不得提交或发布。

三个 C 链接函数都接收 Wasm 线性内存中的客体零地址指针 `unsigned char* guest`，调用者预留布局所需的连续空间。写入的数据指针均为 32 位客体虚拟地址。

- `void reob_initialize(guest)` 恢复完整模块映像。
- `void reob_bind(guest)` 写入 A1 登记的 227 个 IAT 地址。宿主服务实现另行测试。
- `unsigned reob_tls(guest, unsigned slot)` 清空并重置指定线程槽，返回供 FS 使用的 TEB 客体地址。仅接受 0–31，非法槽返回 0。单模块静态 TLS 索引固定为 0。本版回调表为空，非空配置在导出时拒绝。进程初始化和线程创建应串行调用。

每线程占 64 KiB，TEB 位于槽首，FS:0 为异常链终止项，FS:4 和 FS:8 为栈顶和保留范围下界，FS:0x18 指向自身，FS:0x2c 指向槽内 +0x2000 的指针数组。数组首项指向 +0x8000 的模板副本。栈顶取对应栈槽的排他上界，栈顶减去 1 MiB 得到保留下界。实际页提交、保护和线程调度留给运行时。

## 独立复核

```sh
node tests/initializers.mjs path/to/client.wasm path/to/initializers/initializers.json
```

测试模块需导出 memory、guest()、initialize_sections()、bind_imports() 和 init_tls(slot)。guest() 返回客体内存基址；init_tls 可以无返回值，或返回上述 TEB 地址。验证器在新实例中预填非零值，逐阶段检查完整映像和各节摘要、导入地址、32 个线程的模板指针及槽摘要。原始索引已为零，因此测试特意改写该字段再验证初始化确实恢复零值。验证器不执行游戏入口。
