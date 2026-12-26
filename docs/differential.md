# A3 首批受限差分

在仓库根目录使用 S0 的环境和 S1 已锁定的本地 EXE。Unicorn JIT 需要宿主允许映射可执行内存。生成的 C++ 与 Wasm 仅位于临时目录。

```sh
.venv/bin/python -m tools.diff.run
.venv/bin/python -m tools.diff.run --sample caller --index 7
.venv/bin/python -m tools.diff.run --check reports/tes4-1.0.228-cb6aa2fb/differential.json
```

前两条严格比较，有差异时返回 1。第三条只核对报告可复现性，已记录的差异仍然是失败。每次都以 C++20 和独立 Wasm 模式分别调用 `em++ -O0`、`em++ -O2`，再用 Node 实例化。Unicorn 只映射选定代码和测试页，检查执行地址顺序及指令数。翻译器验证连续指令边界，脚本校验片段 SHA-256。参考值在差异数组左侧。

| 样本 | RVA | 范围与出口 |
|---|---|---|
| entry | 5641BC | 两次 PUSH 和 CALL，压入续点后在 966478 停止，不执行外部函数 |
| integer | 1101E0 | 右移与掩码，末条 AND 的 AF 未定义 |
| copy | F00B0 | 非对齐双字复制 |
| x87 | 21C110 | 栈参数与对象内 float 相加，回写后 RET 4 |
| caller | 1D30D0 | 从测试全局页传参，调用 callee，核对 5D30DB 续点并返回 |
| callee | 13BD30 | 两个 float 相乘，通过 ST0 返回 |

地址为十六进制。除入口外，返回哨兵为 20000。测试页 18000 和 ADD000 各 4 KiB，初始字节为 A5。ESP 为 18800，ECX 为 18400。参数 x、y 在栈上，另设对象字段 18648 为 y，全局 ADD588 和 ADD338 分别为 x 和 y。复制样本改用指针 18401 和 1840B，源值为 x。其余初值由 `fixture` 确定，种子 228，10 组边界加 24 组随机值。报告锁定所有测试输入的摘要。

逐项比对 8 个 GPR、EIP、已定义 EFLAGS、x87 TOP、控制字、有效 ST0 返回值、写入范围及两页全部最终字节。控制字 037F，最近偶数舍入，ST0 按 binary64 位比较。x87 的 80 位中间结果、异常状态和写入先后顺序仍需单独检查。

[当前报告](../reports/tes4-1.0.228-cb6aa2fb/differential.json) 每档 195/204 一致。x87、caller、callee 在索引 2、3、7 的 quiet NaN 均有位差异。Unicorn 保留符号和载荷，当前 Kit 的 `x86.h` 中 `fx87` 对 NaN 返回负 indefinite。未放宽容差。正负零、无穷大和舍入边界的现有样本未出现差异。此结论仅覆盖表内样本，完整 A3 尚未验收。
