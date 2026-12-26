# A3 单线程合成差分

在仓库根目录启用 S0 的依赖并允许 Unicorn 映射可执行内存。无需游戏安装。驱动从 Core minimal 的空壳 PE32 构造 23 个手写片段，按指令长度复核解码。PE、翻译后的 C++ 与 Wasm 均在临时目录生成和清理。

```sh
.venv/bin/python -m tools.diff.synthetic --check reports/tes4-1.0.228-cb6aa2fb/synthetic.json
.venv/bin/python -m tools.diff.synthetic --sample switch --index 1
.venv/bin/python -m unittest discover -s tests -p 'test_synthetic*.py'
```

[本次结果](../reports/tes4-1.0.228-cb6aa2fb/synthetic.json) 有 20 个独立入口，每个 26 组输入。其余 3 个片段由跳转表和虚表抵达。两档分别执行 520 例，全部匹配。种子 228，前 10 组覆盖零、移位边界和符号位等，另有 16 组随机输入。SSE 使用有限随机浮点向量。用例与合成 PE 的摘要随报告保存。

| 入口 | 实际检查 |
|---|---|
| adc、shl | MOVSX、带进位加法、CL 移位及计数掩码 |
| rep | REP MOVSB 正反向逐字节复制及零计数，禁用批量快路径 |
| sse | 非对齐 MOVUPS、四路 ADDPS 及回写 |
| xlat | AL 作为无符号索引，读取 EBX 所指字节表 |
| shiftq、shiftq_alias | 64 位移位，立即数、寄存器、别名、计数达到或超过 64 |
| sub、extract、maxsw | 双字和四字相减、字插入提取、字节符号掩码、有符号字最大值 |
| double、add_memory | 有符号双字转双精度、双精度加乘、内存源操作数 |
| tls | 用 GDT 设置 Unicorn FS 基址，沿 FS:[2C] 合成向量取槽 1，写回 FS:[30] |
| xadd | 对齐的 LOCK XADD，观察寄存器与内存的读改写结果 |
| stdcall、fastcall、indirect | 栈参数、ECX/EDX 参数、间接调用、返回续点和 RET 立即数清栈 |
| switch、virtual、recursive | 两个表项与默认分支、虚表 thiscall、0–7 层递归与展开 |

每例检查 8 个通用寄存器、出口 EIP、定义的 EFLAGS、XMM0/1、x87 TOP 和控制字、写入最小与最大边界、整个 4 KiB 测试页。SHL 有效计数非零时忽略 AF，大于 1 时另忽略 OF。默认分支的 XOR 和零层递归的 TEST 忽略 AF。陷阱和其余差异都会使检查失败。

这些结果不覆盖并发原子性、真实 Windows TLS 分配、SEH、导入跳板、回调重入、未知目标恢复、MXCSR 异常或大规模控制流。x87 真实 EXE 片段另见[受限差分](differential.md)。
