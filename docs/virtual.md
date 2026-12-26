# H0 客体虚拟分配区

`virtualMemory(guest, layout)` 接收从客体地址零开始的 Uint8Array 和 A1 布局。所有线程共用一份实例。当前配置只管理 `[0x01000000, 0x05000000)`，页大小 4 KiB，预留粒度 64 KiB。构造时检查地址范围、对齐和区域重叠。

- `words(name)` 返回 stdcall 参数字数，未知名称返回 undefined。
- `call(name, args, thread)` 使用 DWORD 参数，线程 ID 不参与分配。成功只返回 eax，失败返回零和 Win32 error，调用层负责写入当前线程的 LastError。返回 pending 时保持调用现场。越界、无效输出等错误码为首轮映射，仍需 R0 原生对照。
- `stats()` 返回 capacity、reserved、committed、free、peakReserved、peakCommitted（单位为字节）和 allocations（当前预留次数）。reserved 包含 committed，free 为尚未预留的地址空间。统计量不表示物理内存消耗。

## 支持范围

[VirtualAlloc](https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualalloc) 支持 MEM_RESERVE、MEM_COMMIT 和二者组合。空地址按 64 KiB 对齐从低地址找空区，单独提交空地址时同时预留。指定地址预留下取整至 64 KiB，已预留区提交下取整至页，末地址向上取整至页。新提交的页清零，重复提交保留原内容。

[VirtualFree](https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualfree) 支持局部撤销提交，以及对预留基址传零大小撤销整个区间的提交。MEM_RELEASE 只接受预留基址和零大小。释放后的页不可作为本模块的输出缓冲区，重新提交时清零。

[VirtualQuery](https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualquery) 写入 28 字节 x86 MEMORY_BASIC_INFORMATION，从查询页开始向后聚合同一次预留、相同状态和保护属性的连续页。无定义字段填零。客体内其他区域的查询保持 pending。

[VirtualProtect](https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualprotect) 要求整个范围属于同一预留且均已提交，向有效输出位置写回首页旧权限。仅支持 PAGE_NOACCESS、PAGE_READONLY 和 PAGE_READWRITE，执行权限、保护页修饰和未建模标志一律保持 pending。输出缓冲区须在可写的已提交页、栈保留范围、TEB/TLS 区或堆区内。后两者仅做区域级检查，宿主调用层仍需检查所有权和调用帧重叠。

上述保护属性仅约束本模块的写入。Wasm 的直接访存及其他服务还需接入统一的访问检查，当前没有强制整个线性内存的页权限或模拟访问异常。本模块不映射或执行原生代码。

运行 `node --test tests/host/virtual.test.mjs` 复验。负测逐字节核对失败和待处理调用前后的内存，并检查统计量保持不变。
