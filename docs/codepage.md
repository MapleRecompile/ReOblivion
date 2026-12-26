# H0 英文 XP 代码页

[代码页服务](../web/host/codepage.mjs) 绑定以客体地址零为起点的字节视图。按当前导入实现六项 Kernel32 服务。假设英文 XP 的 ANSI 页为 1252、OEM 页为 437，线程未切换区域设置。此配置尚未在同版 XP 上逐项对照。

| 函数 | 栈参数字数 | 支持范围 |
|---|---:|---|
| GetACP、GetOEMCP | 0 | 返回 1252、437 |
| IsValidCodePage | 1 | 确认 1252、437、20127、65001，别名不算已安装的数值代码页 |
| GetCPInfo | 2 | 20 字节 CPINFO，默认字符为问号，非 DBCS，UTF-8 最大宽度 4 |
| MultiByteToWideChar | 6 | 显式字节数或 -1，输出计数单位为 UTF-16 码元 |
| WideCharToMultiByte | 8 | 显式 UTF-16 码元数或 -1，输出计数单位为字节 |

`words(name)` 返回 `undefined` 表示未实现。分派器按 `call(name,args,thread)` 的 `eax` 返回，存在 `error` 时写调用线程 LastError。遇到 `pending` 保留调用现场。转换和 CPINFO 接受 0、1、3 分别代表系统 ANSI、OEM、线程 ANSI。输入长度 -1 包含首个零，显式长度保留内嵌零。输出容量零只查询长度。先检查整个范围和所需容量，再写客体，越界、重叠和短缓冲区不会产生部分输出。

- 1252 与 437 各有独立映射。437 低半区按普通控制码处理，未启用 DOS 字形。ASCII 页用 20127。无法直接编码时，只有 `WC_NO_BEST_FIT_CHARS` 明确指定替换规则才写默认字符及 BOOL 标志。未核实的最佳匹配、组合、字形模式及其他可能存在的代码页均暂停。
- UTF-8 保留 BOM，允许 XP 风格的单独代理码元。严格解码遇非法输入返回 1113，非严格模式跳过非法字节并报告 1113。对畸形序列的逐字节恢复和 ASCII 高位字节的处理仍需目标系统对照。未启用 Vista 才引入的严格宽字符标志。
- 当前未实现线程区域切换、DBCS、完整 NLS 表和本地化排序。

运行 `node --test tests/host/codepage.test.mjs`。测试覆盖两张单字节表的全部字节往返、独立已知字符、非对齐访存、计数、错误码和失败后内存不变。接口依据 Microsoft 的 [MultiByteToWideChar](https://learn.microsoft.com/en-us/windows/win32/api/stringapiset/nf-stringapiset-multibytetowidechar)、[WideCharToMultiByte](https://learn.microsoft.com/en-us/windows/win32/api/stringapiset/nf-stringapiset-widechartomultibyte)、[GetCPInfo](https://learn.microsoft.com/en-us/windows/win32/api/winnls/nf-winnls-getcpinfo) 与 [IsValidCodePage](https://learn.microsoft.com/en-us/windows/win32/api/winnls/nf-winnls-isvalidcodepage)。
