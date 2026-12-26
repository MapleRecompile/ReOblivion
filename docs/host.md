# H0 · 第一段宿主调用

`node tests/host/entry.mjs build/bulk` 对全量候选执行到第三个调用前。脚本显式指定测试配置 XP SP3，5.1.2600，平台 2。这里的版本资料用来测试可控的 CRT 启动分支，未采集 Windows 原版对照。

| 导入 | 支持范围 | 返回与验证 |
|---|---|---|
| kernel32.dll!GetVersionExA | 一个指向 148 字节结构的指针，必须提供测试版本 | 逐字段写入，EAX 为 1，ESP 增加 8，续点 009641E2 |
| kernel32.dll!GetModuleHandleA | 唯一参数为 NULL | 从模块表取得 00400000，ESP 增加 8，续点 00964231 |
| kernel32.dll!HeapCreate | 此项测试在入口暂停，观察到 0、4096、0 三个实参 | 尚未消费栈帧，续点为 00967412 |

两个已实现入口都按 A1 锁定的 stdcall 一字签名检查。宿主只在返回码 2 时接管，用已校验的 `X86.r` 起点取得寄存器，偏移 32 字节为 EIP，必须等于导出的 PC。跨界或重叠的输出缓冲会报错，未支持的符号、非空模块名、其他结构版本会保持现场并返回待处理原因。尚未实现 GetLastError、命名模块、动态引用计数与调度。

## 首个进程堆

`guestHeaps` 由宿主创建一次，使用布局里的 [0x09000000,0x20000000) 区间。句柄与分配块使用不重叠的 16 字节对齐地址，统一计量已用量及峰值。首次 HeapCreate(0,4096,0) 返回 09000000，ESP 弹出 16 字节。接下来主程序在 00970020 请求命名模块 kernel32.dll，保留现场。

`node --test tests/host/heap.test.mjs` 覆盖分配、零填充、释放、重分配、查询、堆销毁、跨堆错误、空间不足和空闲区合并。HeapCreate、HeapAlloc、HeapFree、HeapSize、HeapReAlloc、HeapDestroy 分别消费 3、3、3、3、4、1 个栈字。先支持最大长度为零的可增长堆，初始大小用于容量检查。物理内存由固定的 Wasm arena 提供。尚不模拟操作系统页面提交、堆异常模式或并发锁语义。没有证据的参数会触发诊断。

## 已绑定模块与符号

开启 `boundModules` 后只解析已有 14 个 DLL 的精确名字和已核对的导入。模块名忽略 ASCII 大小写，符号名保持大小写，序号与文本分开。模块标识占用导入区末尾 64 KiB，和初始桩分开。GetModuleHandleA 不增加引用计数。GetProcAddress 消费两个栈字，复用静态绑定地址。尚不支持读取模拟系统 DLL 的 PE 资源或动态加载新库。

实测主程序取得 kernel32.dll 句柄，随后查询 InitializeCriticalSectionAndSpinCount。返回 00C00570，与静态槽一致。程序把地址写入 00B5482C 后间接调用。测试保留了参数为 00B544E8、4000 的现场。未知符号继续停机。
