# QQ 音乐电台 3.7 构建与安装

## 构建

准备 Windows x64、PowerShell 7.2 或更高版本和 [Zig 0.14.1](https://ziglang.org/download/)。将 zig.exe 加入 PATH，或向脚本传入 -Zig 参数。下载 [Custom Radio v1.7.3](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/releases/tag/v1.7.3) 中的 GTA6-Custom-Radio.zip，保持压缩包原样。在仓库根目录执行以下命令，把路径换成实际下载位置。

~~~powershell
pwsh -File .\qqmusic\Make.ps1 -Zip .\GTA6-Custom-Radio.zip
~~~

脚本先校验原版 ZIP 和插件，再逐步修改本地副本并编译歌词插件。输出在 [qqmusic](./) 下的 dist/plugins，脚本不会写入游戏目录。再次构建前，请移走 qqmusic/package 和 qqmusic/dist。其他版本会触发校验失败，请勿跳过校验。

## 安装与播放

1. 使用兼容的 Windows x64 运行器和 [VISE 0.5.0](https://github.com/letilav0/VISE/releases/tag/v0.5.0)。本地构建只生成插件，另有包含 VISE 的完整发布包。退出游戏，先备份原 plugins 目录，尤其是 radio.ini、state.ini 和自定义音乐。
2. 将 dist/plugins 合并到运行器的 plugins 目录，确认 gta6-custom-radio.asi 与 qqradio-titles.asi 在同一级目录。同一目录还需保留 qqradio-cn37.dll、qqradio-tw37.dll 和 qqradio-en37.dll。
3. 打开 QQ 音乐电脑版，播放一首歌后暂停，保留客户端运行。进入游戏，在车内切到 Custom，确认显示 QQ Music。配置里的 spotify 和 custom_source_id=spotify 是沿用的内部标识，请保留。
4. 歌词从本机 QQMusicLyricNew 缓存读取。若提示暂无歌词，先在客户端打开该曲歌词。没有匹配的本地 QRC 时不向外部接口查询。可在 gta6-custom-radio/lyrics.ini 调整 delay_ms，默认 800，正值让歌词晚出现。
5. 回退时退出游戏，移走两个适配插件，恢复备份。原版和 QQ 音乐版共用同一音源槽位。

**耳机支持仍在测试。** 步行时插件以角色周围 1.5 米内开启的 Custom 音源近似识别耳机。贴近其他音源也可能触发。手柄扳机快进和快退已关闭，以免驾驶时误触。

## 代码来源

- [原版电台](https://github.com/kunaiss/GTA-6-Custom-Radio-Station)提供音频与媒体控制。脚本只修改本地指定版本的发布文件，单独编译上游 C++ 项目会得到原版电台。
- 本地歌词读取参考 [GotKiCry 的 QQMusicMonitor](https://github.com/GotKiCry/QQMusicMonitor)，将 QRC 读取逻辑适配为 C，移除封装层的导出指令并修正头文件保护宏。保留 [MIT 许可](hud/qrc/LICENSE) 和 [Brad Conte 的 DES 实现署名](hud/qrc/des.c)。
- [VISE 0.5.0](https://github.com/letilav0/VISE/releases/tag/v0.5.0) 提供[插件接口](hud/vise.h)和[画布接口](hud/bridge.h)。参见 [MIT 许可](hud/LICENSE-VISE.txt)。
- 解压代码使用 Mark Adler 的 [puff](https://github.com/madler/zlib/tree/v1.3.1/contrib/puff)，保留[原始许可声明](hud/qrc/puff.h)。

