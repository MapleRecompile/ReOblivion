# 批量扫描 AOT 缺口

当前适用 1.0.228 英文版。用已生成的 post 构建、对应的原版 PE 和本机 Wasm 做静态检查。无需启动游戏或下载资源。项目根目录下运行以下命令。

```sh
.venv/bin/python -m tools.analyze.aot_gaps --preflight
```

有运行记录时，传入一个或多个 `--trace`。也可以用 `--focus 0x006F56C6` 指定分派指令的客体 VA。旧记录可用于检查停点在新构建中是否已覆盖。输出中的地址按十六进制 VA 表示，导出配置使用 RVA，二者相差 0x400000。

```sh
.venv/bin/python -m tools.analyze.aot_gaps --preflight \
  --trace reports/tes4-1.0.228-cb6aa2fb/save-collision-local.json --report
```

- 完整清单位于 `analysis/tes4-1.0.228-cb6aa2fb/aot-gaps.json`，每次覆盖，默认不入库。加 `--report` 更新[摘要](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps.json)。扫描器不写配置、源代码或 Wasm。用 `--source generated/名称 --build build/名称` 检查同一轮候选产物。工具分别校验 PE、地址表、停点清单和 Wasm 的摘要，使用者要确保两个目录来自同一轮构建。
- 优先检查 `direct` 的缺边和 `observations` 里仍然缺失的运行入口。回调按分派路径是否包含已知返回点或关注块、是否出现从栈加载的间接调用来排序。只追踪同一函数内至多 64 个块，跳过嵌套调用。当前筛选同块中在直接调用或导入前压栈的 16 字节对齐代码地址，常量也可能命中。要核对具体参数、调用约定与递归转发。
- `switches` 检查无符号上界、可选字节映射和目标数组。预检逐表试走后继直接边。先复核 `review-batch`，`split-required` 需拆分现有块，`conflict` 要查看列出的后继冲突，`guard-bypass` 要检查绕过范围检查的入口。组内重叠、既有数据区及新增边仍须通过正式导出。只有经过复核的表才进入 `reviewed-switch-batch`，重建时重新核对指令、地址和摘要。
- `vtables` 按运行候选、MSVC RTTI、构造写入引用数排序。扫描寄存器相对的立即数表指针写入，遇到另一个已知表起点、非代码指针或 512 槽即停止。邻表、空槽、未运行的类、缺少 RTTI 都会影响结果。依据调用槽和构造函数确认后再加入配置。
- `imports.unbound` 从默认宿主实际绑定获得。带有 `sites` 的项在映射中有直接 IAT 引用。参数限制、动态加载、COM 保留槽、文件缺失和设备故障仍依赖实跑。`indirect` 是间接转移站点总表，不能把每一项都当成缺失函数。`stops` 还包括宿主能恢复的 CPU 查询。

## 本轮复核

用[较早的存档停点](../reports/tes4-1.0.228-cb6aa2fb/save-extra-data-local.json)给 392,472 块构建排序。[扫描结果](../reports/tes4-1.0.228-cb6aa2fb/aot-gaps-collision.json)列出 006F5680 的 6 个立即数回调。其中 004D0930 与[单独运行记录](../reports/tes4-1.0.228-cb6aa2fb/save-collision-local.json)吻合。此为回溯验证。复核后一次补译 6 个入口。随后从 60 张有缺口的表中补译 49 张，执行 2,481 次 Wasm 分派，逐项对照原始表数据，755 个不同目的地址均有映射。分派测试在执行目标块前停止，不能证明每条分支的完整行为。

398,382 块构建仍有 14 张有缺口的表，共 107 个不同目标，包含新发现的分派。预检找到 1 张可继续审核、9 张后继冲突、3 张需拆分、1 张存在其他入口。另有 1,292 个未映射虚表候选和 61 个带直接引用的未绑定导入。各类会重叠，也可能不可达，不能相加为剩余停点数。

[原版复跑](../reports/tes4-1.0.228-cb6aa2fb/aot-batch-autosave.json)到达预设的 120 次场景交换，成功关闭 640,972 字节的内存存档，包含一次 8 字节回写。该路线仍使用 Node 模拟显示、测试插件和全零预览。[完整读档与跨进程恢复](saves.md)尚未验证。

```sh
.venv/bin/python -m unittest tests.test_aot_gaps
node tests/host/aot_switches.mjs
node --test tests/host/modules.test.mjs
```
