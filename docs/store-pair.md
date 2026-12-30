# 合并相邻的写监视与脏区检查

[七项组合](combined.md)的 Wasm 在一次普通写入后检查监视长度和脏区数量。两个 32 位字段相邻，地址分别为 1,080,994,628 和 1,080,994,632。原实现分别读出两个值，做按位或，再判断结果是否为零。任意一位非零都会进入原有的慢路径。

## 改写边界

[私有生成器](../tools/perf/store_pair.py)只接受七项完整引擎的精确摘要。该模块没有外部导入，使用单线程私有内存，两个字段均在预分配范围内。对连续指令中的上述表达式，改为从较低地址执行一次对齐提示为四字节的 i64.load，再执行 i64.eqz。读入的八个字节全零时才返回真。只使用这一布尔结果。没有复制、缓存或省略任何后续监视和脏区处理。多线程共享内存或改变字段布局时须重新验证。

- 先从 run 递归检查已命名热区及其助手的直接调用，只在指令边界匹配完整的两个读取、按位或及判零指令。遇到未知指令即停止生成。不处理单独的 OR、包含第三个标记的表达式或未纳入扫描的冷单元。
- 全部已命名函数体中能找到 12,568 处对应的判零后分支字节序列。实际按调用关系和指令边界选中 12,185 处判零表达式。保留原指令和控制分支用作对照，另生成 1,124 份函数副本，包括需要改写调用目标的上层函数。副本中的函数体合计减少 121,850 B。包含两套路径的试验模块会变大。
- run 外层统一计数并选择对照或试验入口，均保留一次直接调用。只修改副本内的目标编号，重定位宽度保持五字节。保留原有停止、预算、写入先后、异常和 CPU 状态。开关默认关闭。

## 对照结果

[完整记录](../reports/tes4-1.0.228-cb6aa2fb/store-pair-entries-2d187f4bd9eb-local.json)含 100,360 组通用检查、88 组路由检查，最终 1 GiB 客体内存一致。排除原先未证明有界的 49 个 REP 入口。另有 [2,968 组写入专项](../tools/perf/store_pair_check.mjs)，含 2,636 组成对监视陷阱。覆盖 0x87eacd 的 72 个绝对写入和四个间接调用点，含栈边界、非对齐、重叠、只开监视、仅启用脏区、同时开启两个标记及关闭后恢复。未发现差异。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/store-probe/seven-full
.venv/bin/python -B -m tools.perf.store_pair --base build/store-probe/seven-full --output build/store-probe/trial
node tools/perf/store_pair_check.mjs build/store-probe/seven-full build/store-probe/trial
.venv/bin/python -B -m unittest tests.test_store_pair tests.test_locked_pair tests.test_paired_clock
```
