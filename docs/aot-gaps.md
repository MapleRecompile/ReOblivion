# 批量扫描 AOT 缺口

当前适用 1.0.228 英文版。用已生成的 post 构建、对应的原版 PE 和本机 Wasm 做静态检查。无需启动游戏或下载资源。项目根目录下运行以下命令。

```sh
.venv/bin/python -m tools.analyze.aot_gaps --closure --virtual
```

有运行记录时，传入一个或多个 `--trace`。也可以用 `--focus 0x006F56C6` 指定分派指令的客体 VA。旧记录可用于检查停点在新构建中是否已覆盖。常规清单中的地址按十六进制 VA 表示。`switchClosure.rounds[].guardsAndSites` 与导出配置使用 RVA，两种地址相差 0x400000。

```sh
.venv/bin/python -m tools.analyze.aot_gaps --closure --virtual \
  --trace reports/tes4-1.0.228-cb6aa2fb/save-callbacks-local.json \
  --trace reports/tes4-1.0.228-cb6aa2fb/save-scratch-local.json \
  --trace reports/tes4-1.0.228-cb6aa2fb/save-contact-local.json \
  --trace reports/tes4-1.0.228-cb6aa2fb/save-continue-local.json \
  --trace reports/tes4-1.0.228-cb6aa2fb/save-constraints-local.json --report
```

- 完整清单位于 `analysis/tes4-1.0.228-cb6aa2fb/aot-gaps.json`，每次覆盖，默认不入库。加 `--report` 更新[摘要](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps.json)。扫描器不写配置、源代码或 Wasm。用 `--source generated/名称 --build build/名称` 检查同一轮候选产物。工具分别校验 PE、地址表、停点清单和 Wasm 的摘要，使用者要确保两个目录来自同一轮构建。
- 优先检查 `direct` 的缺边和 `observations` 里仍然缺失的运行入口。回调按分派路径是否包含已知返回点或关注块、是否出现从栈加载的间接调用来排序。只追踪同一函数内至多 64 个块，跳过嵌套调用。当前筛选同块中在直接调用或导入前压栈的 16 字节对齐代码地址，常量也可能命中。要核对具体参数、调用约定与递归转发。
- `switches` 检查无符号上界、可选字节映射和目标数组。预检逐表试走后继直接边。先复核 `review-batch`，`split-required` 需拆分现有块，`conflict` 要查看列出的后继冲突，`guard-bypass` 要检查绕过范围检查的入口。组内重叠、既有数据区及新增边仍须通过正式导出。只有经过复核的表才进入 `reviewed-switch-batch`，重建时重新核对指令、地址和摘要。
- `globalCallbacks` 将全局槽的立即数写入与直接或经寄存器的调用配对。最多回看四个块和 64 字节，只沿相邻条件分支的顺序边回溯。索引寄存器、部分寄存器被改写或中间出现未知操作时放弃推断。仍需检查其他入边、参数布局、调用约定和实际执行条件。
- `vtables` 按运行候选、MSVC RTTI、构造写入引用数排序。扫描寄存器相对的立即数表指针写入，遇到另一个已知表起点、非代码指针或 512 槽即停止。邻表、空槽、未运行的类、缺少 RTTI 都会影响结果。依据调用槽和构造函数确认后再加入配置。
- `imports.unbound` 从默认宿主实际绑定获得。带有 `sites` 的项在映射中有直接 IAT 引用。参数限制、动态加载、COM 保留槽、文件缺失和设备故障仍依赖实跑。`indirect` 是间接转移站点总表，不能把每一项都当成缺失函数。`stops` 还包括宿主能恢复的 CPU 查询。

## 如何复核下一批

1. `--closure` 包含 `--preflight`。每张表各自预检通过后，工具将 `review-batch` 的表放入同一个临时控制流图，检查组合后的冲突，再从新块中寻找下一轮有界分派。反复执行，直到没有新表或发现冲突。查看 `switchClosure.rounds` 的输入数、增加块数、地址对和摘要。若出现 `blocked`，先检查该轮的站点和冲突地址。首轮逐表预检排除的站点仍保留在 `switches`，不计入 `blocked`。即使试走成功，仍需核对原版指令和表范围，按依赖顺序配置并重新导出。
2. `--virtual` 将多个表引用的同一目标合并，独立试走其直接后继。优先看摘要中的 `virtualReview`。在本地完整清单中按目标查找 `virtualPreflight`，从 `tables` 回查 `vtables` 的构造写入，核对类、实际槽位和调用约定。独立试走无法检查不同候选之间的重叠。
3. `review-rtti` 代表有 MSVC 类型信息和表指针写入、按 16 字节对齐且试走未触发陷阱或冲突的候选。`review-destructor` 额外要求单槽表的删除包装函数、条件释放和清理函数写回同一虚表。`review-table` 缺少上述两种表证据中的至少一种。`review-code` 需检查对齐或陷阱。`split-required` 位于现有块中的指令边界，`inside-instruction` 落在指令内部，`conflict` 在后继处冲突。不可直接将这些地址全部加入导出配置。例如 LevelUpMenu 表后紧邻的 0069252B 落在已有指令内部，不能据此推断第 16 个方法。
4. 验证新构建时，先跑分派和菜单用例，再用之前的运行轨迹复查。只有执行真实路径才能确认间接调用目标、文件状态和宿主行为。扫描无法保证发现所有运行时停点。

## 早期复核

用[较早的存档停点](../reports/tes4-1.0.228-cb6aa2fb/save-extra-data-local.json)给 392,472 块构建排序。[扫描结果](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps-collision.json)列出 006F5680 的 6 个立即数回调。其中 004D0930 与[单独运行记录](../reports/tes4-1.0.228-cb6aa2fb/save-collision-local.json)吻合。此为回溯验证。复核后一次补译 6 个入口。随后从 60 张有缺口的表中补译 49 张，执行 2,481 次 Wasm 分派，逐项对照原始表数据，755 个不同目的地址均有映射。分派测试在执行目标块前停止，不能证明每条分支的完整行为。

398,382 块构建仍有 14 张有缺口的表，共 107 个不同目标，包含新发现的分派。预检找到 1 张可继续审核、9 张后继冲突、3 张需拆分、1 张存在其他入口。另有 1,292 个未映射虚表候选和 61 个带直接引用的未绑定导入。各类会重叠，也可能不可达，不能相加为剩余停点数。

## 408,726 块构建

复核共享块边界、替代入口、嵌套分派及菜单后，累计 86 张表、3,030 次 Wasm 分派、989 个不同目标全部通过。最后一批在 408,686 块构建上预测新增 40 块，正式导出也增加了 40 块。当前扫描未发现直接边缺口或已识别有界表的未映射目标。10 个陷阱仍保留，其中包括无效字节码的原始 INT3。

本机使用上述带跟踪的命令耗时 4.30 秒。448 张表中共 1,142 个不同虚函数候选，24 个进入优先复核，1,105 个还需确认表证据，10 个落在指令内部，另有 1 个需要拆块、1 个需要检查代码、1 个存在后继冲突。仍有 61 个未绑定导入带直接引用。

[原版复跑](../reports/tes4-1.0.228-cb6aa2fb/aot-batch-autosave.json)到达预设的 120 次场景交换，成功关闭 641,056 字节的内存存档，包含一次 8 字节回写。该路线仍使用 Node 模拟显示、测试插件和全零预览，禁用部分世界特效。[完整读档与跨进程恢复](saves.md)尚未验证。

```sh
.venv/bin/python -m unittest tests.test_aot_gaps
node tests/host/aot_switches.mjs
node tests/host/save_menus.mjs
node --test tests/host/modules.test.mjs
```

## 409,113 块构建

从上一版的 24 个 `review-rtti` 候选出发，核对 MSVC 类型描述符、已映射的虚表指针写入、槽下标、表前缀和目标指令。第一批正式导出新增 153 块。新出现的 3 个列表基类析构函数与区域草对象的八路分派再增加 234 块。

- `node tests/host/aot_virtuals.mjs` 验证 27 个不同方法入口。空容器分别测试释放与保留接收者两种标志。草对象测试克隆、复用和空引用分支。指针列表释放测试停在共用内存池入口。
- `node tests/host/aot_switches.mjs` 累计验证 87 张表、3,038 次分派及 997 个不同目标。
- 本机[复扫](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps.json)耗时 4.21 秒。未发现直接缺边、可识别的有界表缺口或 `review-rtti` 候选。1,118 个虚函数候选中 1,105 个仍需表证据。绑定 CompareFileTime 后，还有 60 个未绑定导入有直接引用。

后续优先用实际运行时的表地址和返回地址定位未识别候选。不要将所有看起来像代码指针的数值都当作函数入口。

## 410,417 块构建

[原版 Continue](../reports/tes4-1.0.228-cb6aa2fb/save-continue-local.json) 的槽 8 指向 0081D3C0。沿已验证的物理约束调用点复核七张九槽表，补齐 25 个原本缺少 MSVC RTTI 证据的目标。随后复核通用约束求解器的 26 路分派。

[下一次读档](../reports/tes4-1.0.228-cb6aa2fb/save-constraints-local.json) 到达 0082EAD1。旧扫描模式漏掉 0082E8E7 的比较，因为 JA 前还有 PUSH ESI 和 PUSH EDI。现在允许在 CMP 与 JA 或 JAE 之间出现最多四条保持标志位和索引的 MOV、PUSH 或 POP 指令。扫描出 14 张新表，组合试走接着发现 1 张嵌套表。两处共享尾部只在已验证的指令边界拆分，保留原来的返回或调用边。

该构建扫描用时 4.49 秒。累计 103 张表，3,393 次分派，1,188 个不同目的地址。另测原版索引计算、17 个输入值和两个越界值。仍有 1,093 个虚表候选和 60 个有直接引用的未绑定导入。没有发现现有规则能识别的缺失分派表，仍可能存在新的编译器布局。

## 410,424 块构建

[继续读档](../reports/tes4-1.0.228-cb6aa2fb/save-contact-local.json)越过索引分派后，007BF3AF 通过 00A53D44 的槽 3 请求 128 KiB 临时空间。该表还有一个未映射的槽 6 负责释放。两者已补译，`node tests/host/agent_heap.mjs` 覆盖恰好足够与差一字节两种 TLS 空间边界，并核对溢出时传给分配器的字节数和释放指针。

该构建扫描用时 4.38 秒。上述三个读档停点均已映射，还剩 1,091 个虚表候选和 60 个带调用点的未绑定导入。

## 410,735 块构建

[临时空间分配之后](../reports/tes4-1.0.228-cb6aa2fb/save-scratch-local.json)遇到 004D9660。新增的全局槽配对同时找到 004056F0，按原版的两参数和三参数调用路径补译。后者的范围检查有一个特殊入口。EDI 为零时跳过比较，跨 GlobalMemoryStatus 与三个客体函数调用后进入分派，依赖原版调用约定保持 EDI。导出时校验该段字节和两条路径的入边，分派用例从比较或零值路径最后一条跳转开始。

[下一次读档](../reports/tes4-1.0.228-cb6aa2fb/save-callbacks-local.json)通过单槽表 00A5A3B8 调用 0087B7D0。未提供这次记录时，扩展后的静态规则也能识别该目标和另外三个形态相同的析构函数。对应 Wasm 用例检查成员所有权标志、释放次序和是否释放接收者。

[扫描摘要](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps.json)用时 4.84 秒，五个已记录停点均有映射。104 张经复核的跳转表共测试 3,407 次分派，覆盖 1,202 个不同目标。仍有 1,091 个虚表候选，60 个未绑定导入有直接引用。
