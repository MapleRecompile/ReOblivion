# 同步导入的 CPU 短测

保留当前 `startupHost`。在 [walk8 频率估算](host-boundary.md) 中，加减引用计数、进出临界区、查线程号共约 43,732 次/帧。寄存器视图试验的混合调用线程 CPU 时间中位比值降低 0.77%。即使按每次 43 ns 乘这个幅度，折算也只有约 0.014 ms/帧。六次进程中有两次变慢，无法据此断言实机能提帧。

## 复现

在已有构建的仓库根目录使用支持 `process.threadCpuUsage()` 的 Node。首条命令跑三对正反顺序的 poll 计时。第二条检查 step 完整事件。第三条用于比较任意两套宿主源码。

```sh
python3 -m tools.perf.scalar_trials build/post
python3 -m tools.perf.scalar_trials build/post --step --pairs 1
node tools/perf/scalar_turns.mjs . . build/post
```

[试验脚本](../tools/perf/scalar_trials.py) 将 web 和 RecompCore 的 web 依赖拷贝至临时目录，在那里创建三个独立候选，退出时清理。若替换点变化会报错。每轮仅调整一处逻辑族，复用同一份 Wasm。

- `copy` 是无改动副本，独立载入模块，用来衡量环境和 JIT 波动。
- `checks` 利用 ESP 来自 getUint32 的性质，去掉额外整数检查，保留上下界和返回地址检查。标量返回值只有非数字才查询 waitFor。
- `registers` 改用 9 个 Uint32 的视图读写 EAX、ESP、EIP。试验机器为小端且 CPU 区对齐。单独调用宿主时 DataView 仍有支持非对齐寄存器窗口的优点。

[计时器](../tools/perf/scalar_turns.mjs) 使用两个实例、同一编译模块、预先写入的调用帧，以及一条额外挂起的线程。每组按 ABBA 交错，每个字母跑 48,000 次真实导入桩、调度和返回检查。每种负载先预热两组，再取七组中位数。每次检查 EAX、ESP、EIP 和完成状态，每批核对各符号完成数、临界区、引用计数、LastError 与线程状态。step 模式另查完整事件的线程、符号、调用地址、原栈和返回值。计时包括设置 ESP/EIP 和返回检查，排除统计核对、初始化和编译。

## 结果

Node v25.6.0，Wasm `a559c930`，startup.mjs `6dae9f02`，并发负载。每行均为六个独立进程的中位变化百分比，正值表示用时增加。每个进程先对每组两次候选合计耗时除以两次基线合计耗时，再取七组中位数。反向进程交换实例初始化和计时顺序。前五列为当前线程的用户加内核 CPU 时间，最后一列为混合调用的墙钟时间。

| 候选 | 混合 | 加减 | 临界区和线程号 | TLS 三连 | 普通导入 | 混合墙钟 |
|---|---:|---:|---:|---:|---:|---:|
| copy | +0.23 | −0.04 | +0.94 | −0.29 | −0.76 | −2.25 |
| checks | +0.37 | +0.32 | +0.04 | −0.64 | −1.53 | +2.08 |
| registers | −0.77 | −1.51 | −1.76 | −1.44 | −2.37 | −3.02 |

混合循环含 10 次 Interlocked 加减，另有 2 组 EnterCriticalSection、GetCurrentThreadId、LeaveCriticalSection，接近稳定段这五个符号的比例。TLS 三连按 GetLastError、TlsGetValue、SetLastError 调用，使用已分配的槽和非零错误码。普通导入用双参数 InterlockedExchange 检查未走标量路径的影响。

寄存器候选的六次混合 CPU 变化依次为 +5.88%、−0.15%、+0.28%、−3.21%、−1.40%、−2.98%。无改动副本也出现了 +14.57% 至 −2.72% 的波动。step 正反各一次仅用于验证事件。两个候选在各自副本上都通过 modules、locals、critical、com_frames、scheduler 和 scene_poll 共 27 项测试。这里没有运行浏览器、真实线程争用或完整步行回放。
