# 本机 Mod 启动验收

在有本机试玩构建和目录校验依赖的环境中运行以下命令。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_mod_play \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --report
```

[Chrome 159 结果](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-local.json)来自隔离的临时站点。用浏览器的 File 和 DataTransfer 构造 Trial/Data/Sample.esp，模拟选择目录完成后触发的 change 事件。确认包默认停用且不能直接启动。勾选后预览，确认此时尚无引擎请求。点击启动，使用试玩页的 Worker、WebGPU 和本机镜像。核对画布可见、首次呈现、插件顺序 Oblivion.esm → Sample.esp、完整指纹与唯一的独立 IndexedDB 库名。

测试使用 202 字节的合成 ESP，覆盖文件交接和游戏启动。系统文件选择窗口、第三方包兼容性、记录实际生效和存读档往返需分别验证。[另有原版 ESP 记录覆盖实验](mod-preview.md#esp-记录覆盖)。本机默认试玩仍使用原来的 Check.esp 和存档库。切换端口会改变浏览器存储来源，重新打开旧档时要用原端口。

`/?mods=1` 的实现和限制见[管理器说明](mod-preview.md)。不需要将 Mod 文件发送给服务器。

本次复测还拦截了页面的导出操作，在临时站点内读回配置 Blob，并通过同一个文件选择控件导入。目录中的 Sample.esp 修改时间加一秒后，指纹发生变化且启动按钮禁用。再次导入原配置、重选原目录后，指纹匹配，Worker 打开的数据库沿用首次预检的名字。本测试不写入用户的下载目录。
