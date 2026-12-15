# GTA 6 · QQ 音乐电台

在游戏里打开电台轮盘，选中 **Custom**，就能收听 QQ 音乐电脑版的当前歌单。音乐保留游戏里的车载音效，歌名、歌手和同步歌词直接显示在游戏画面中。

**适配版 3.4**　·　Windows 64 位　·　Custom Radio 1.7.3　·　VISE 0.5.0

[构建与安装](qqmusic/README.md) · [适配源码](qqmusic/) · [上游仓库](https://github.com/kunaiss/GTA-6-Custom-Radio-Station)

## 游戏中

歌词跟随歌曲进度逐字高亮。有译文时，译文显示在原文下方。人物对话期间歌词上移，给底部字幕留出空间。打开暂停菜单时，歌词会隐藏。

![游戏中驾驶车辆时，画面上方显示日文歌词和中文翻译，左侧显示歌名和歌手](qqmusic/images/gameplay.png)

## 电台选择

轮盘中选中 **Custom** 后，中央会显示 **QQ MUSIC**、歌名、歌手和播放进度。打开轮盘可查看按键提示，切换上一首或下一首。

![电台轮盘选中 Custom，中央显示 QQ 音乐的当前歌曲和播放进度](qqmusic/images/radio.png)

## 开始使用

1. 按照[构建与安装说明](qqmusic/README.md)生成并安装插件。上游原版安装器不包含 QQ 音乐适配。
2. 打开 QQ 音乐电脑版，播放一首歌后暂停，保持客户端运行。
3. 进入游戏，在车内选择 **Custom**。如果没有歌词，先在 QQ 音乐里打开这首歌的歌词，确保本地有缓存。

耳机播放目前属于实验功能。步行时，插件通过角色附近 1.5 米内的电台判断是否正在使用耳机，靠近其他正在播放 Custom 的设备也可能触发。

## 来源与致谢

| 项目 | 在本项目中的用途 |
| --- | --- |
| [kunaiss / GTA-6-Custom-Radio-Station](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/tree/84c47b9c5257a1446848b98671af5dcddb5d9f10) | 原版电台、Windows 媒体控制和进程音频采集。本分支将原有的 Spotify 桌面音源适配为 QQ 音乐。 |
| [GotKiCry / QQMusicMonitor](https://github.com/GotKiCry/QQMusicMonitor) | 本地 QRC 歌词读取和解码参考。[MIT 许可](qqmusic/hud/qrc/LICENSE) |
| [letilav0 / VISE](https://github.com/letilav0/VISE/releases/tag/v0.5.0) | 插件开发接口和游戏内 DX12 画布。[MIT 许可](qqmusic/hud/LICENSE-VISE.txt) |
| [Mark Adler / puff](https://github.com/madler/zlib/tree/v1.3.1/contrib/puff) | 歌词数据解压。[许可声明](qqmusic/hud/qrc/puff.h) |

这是非官方适配，歌曲由电脑上的 QQ 音乐客户端播放。仓库不附带歌曲、歌词缓存或游戏本体。
