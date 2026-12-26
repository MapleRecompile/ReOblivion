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

地址为十六进制。除入口外，返回哨兵为 20000。测试页 18000 和 ADD000 各 4 KiB，初始字节为 A5。ESP 为 18800，ECX 为 18400。参数 x、y 在栈上，另设对象字段 18648 为 y，全局 ADD588 和 ADD338 分别为 x 和 y。复制样本改用指针 18401 和 1840B，源值为 x。其余初值由 `fixture` 确定，种子 228，前 10 组边界加 24 组随机值，末尾追加 8 组浮点特例，原索引不变。报告锁定所有测试输入的摘要。

逐项比对 8 个 GPR、EIP、已定义 EFLAGS、x87 TOP、控制字、有效 ST0 返回值、写入范围及两页全部最终字节。控制字 037F，最近偶数舍入，ST0 按 binary64 位比较。x87 的 80 位中间结果、异常状态和写入先后顺序仍需单独检查。

## 首个差异与局部修复

首次实测每档 195/204 一致。x87、caller、callee 在索引 2、3、7 的 quiet NaN 均有位差异。Unicorn 保留符号和载荷，Kit 的 `fx87` 对 NaN 返回负 indefinite。[修复后报告](../reports/tes4-1.0.228-cb6aa2fb/differential.json) 两档均为 252/252，比较掩码和容差未变。

后续导出可复用 [tools/export/fp.py](../tools/export/fp.py)。用 Kit 根目录构造 `X87Adapter` 核验翻译器和运行时头文件 SHA-256，在每个 C++20 编译单元的运行时头之后写一次 `PRELUDE`。对每个函数生成的行列表调用 `adapter.adapt(lines)`，记录 `adapter.counts`。本次匹配加法、乘法及紧随的单精度存储各一处。只匹配连续 FLD m32 与 FADD/FMUL m32，存在中间标签或其他指令时不变换。

用整数保留两个输入的原始位。单个 qNaN 传播其符号和载荷，两个 qNaN 选有效数较大的，载荷相等时选正号。索引 36–41 覆盖两种顺序。没有输入 qNaN 或存在信号 NaN 时沿用原算术路径。索引 34–35 覆盖无穷大乘零与异号无穷大相加，结果仍为负 indefinite。合成测试另验这两种运算仍调用原运行时。Unicorn 2.1.4 在这两个样本未置 IE，未据此验证原生异常状态。信号 NaN、其他算术形式和完整 80 位精度仍待单测。
