# A4 · 按已发现的 CFG 导出

先按 [A2](control-flow.md) 复现 CFG，再执行以下命令。生成内容只留在本机。

```sh
python3 -m tools.export.audit
python3 -m tools.export.bulk
./build.sh wasm --source generated/bulk-next --output build/bulk
node tests/initializers.mjs build/bulk/oblivion.wasm generated/bulk-next/initializers/initializers.json
node tests/source_boot.mjs build/bulk
```

重复执行 `tools.export.bulk` 时重新在空目录生成，再对照指定输出的逐文件摘要。发现差异会保留原目录。两次独立导出的 208 个文件逐项一致，清单 SHA-256 为 `490b167c031d060c52fe65ac14543a87b760cd36c87a3918aed82309fb2b399a`。

- 277,170 个已发现的块加上在独立差分中验证的复制叶函数，共 277,171 个入口。全部直接边在静态表内。间接跳转运行时读目标后交回分派器。执行到未知地址立即停止，不猜测新入口。
- 以 64 KiB RVA 区间为边界，每片不超过 2,000 块和 1.5 MiB。共 193 个翻译单元，最大 1,541,994 字节。另有驱动与初始化单元。分派器二分查找所属单元，再按实际 VA 匹配。源码映射以模块 RVA 为键，记录 VA、单元、行号、符号、终止类型和直接边。
- 除[入口探针约定](source-acceptance.md)外，停止码 5 为 INT3，6 为 RDTSC，7 为 CPUID，8 为需要异常帧支持的指令，9 为整数除法异常，10 为意外返回的终止调用。前四类的静态地址在 `stops.json`。时间、CPU 信息和跨函数异常处理仍需宿主实现。停止点保留实际 PC，禁止把它们计为已经运行通过。
- 此批覆盖受当前发现器限制。通过导出只说明已为当前集合生成源码。未知间接目标、回调、线程、图形与文件服务仍需逐步闭合。

## 开发时复用编译对象

在本机反复补译时，可在 `./build.sh wasm` 后追加 `--cache build/obj-cache`。仅复用固定包含列表的分片。键由编译器版本、参数、快照头文件、单元路径与内容共同决定，命中时复核对象摘要。驱动、初始化、分派校验和链接每次重做。缓存只用于同一本地工具链和可信工作目录，变更 SDK 构建环境后换空目录。正式验收仍从空目录无缓存构建两次。基线全量对照中，缓存构建与干净构建的 195 个对象摘要和最终 Wasm 逐字节匹配。

## 以运行证据补充间接目标

先完成 A4 基线与 CFG，再执行以下命令。保留初始快照和基线验收结果，候选源码单独存放。

```sh
.venv/bin/python -m tools.export.refine
./build.sh wasm --source generated/refined --output build/refined --cache build/obj-cache
```

`observed.json` 逐条记录原始映像中的证据，地址字段除 slotVA 外均为 RVA。第一条核对在 00968270 写入 00B54654 的地址与 00968284 的间接调用，补入 00968012 的 TlsAlloc 适配器和 00968018 的返回。对每个证据点从已知基本块首解码，拒绝指令内部的地址。由入口沿直接边展开，遇到已知块停止，禁止覆盖旧指令及跳转表。新间接边仍要单独审查。第二条核实数据段初始指针、空指针分支、调用及清栈，补入浮点初始化 009610A4。触及的分片按 RVA 排序，以函数为单位重新切分，并更新行号和两级分派。分片大小与入口上限沿用基线。

清单记录基线、补译器、证据集与新快照的摘要。相同输出路径只接受完全一致的再生成。证据变化后请使用新的 `--output` 目录。构建候选只需封闭的候选 C++ 快照与工具链，不再读取游戏文件或 CFG。
