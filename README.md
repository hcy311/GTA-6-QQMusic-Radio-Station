# GTA 6 · QQ 音乐电台

在游戏里打开电台轮盘，选中 **Custom**，就能收听 QQ 音乐电脑版的当前歌单。音乐保留游戏里的车载音效，歌名、歌手和同步歌词直接显示在游戏画面中。

**适配版 3.7**　·　Windows 64 位　·　Custom Radio 1.7.3　·　VISE 0.5.0

[开始使用](#开始使用) · [默认键位](#默认键位) · [常用设置](#常用设置) · [其他音源](#其他音源) · [常见问题](#常见问题) · [构建与安装](qqmusic/README.md) · [适配源码](qqmusic/) · [上游仓库](https://github.com/kunaiss/GTA-6-Custom-Radio-Station)

## 下载与安装

前往 [GitHub 发布页](https://github.com/hcy311/GTA-6-QQMusic-Radio-Station/releases) 的附件区，按现有环境选 **一个** ZIP。GitHub 自动生成的源码压缩包不能直接安装。

| 你的环境 | 下载文件 | 内容 |
| --- | --- | --- |
| 没装 VISE 的干净目录 | `QQMusic-Vodka-3.7-Full.zip` | 电台插件、VISE 0.5.0 和游戏 1.0.2.1 配置 |
| 已装 VISE 0.5.0 | `QQMusic-Vodka-3.7-Plugins.zip` | 仅电台插件，保留现有加载器 |

1. 退出游戏并备份 `plugins`。如果已有 `xinput1_4.dll`、Kerosene 或 ViceHook，请先确认加载器兼容性，避免直接覆盖。
2. 解压到 `vodka.exe` 所在目录，确保 `plugins/gta6-custom-radio.asi` 和 `plugins/qqradio-titles.asi` 旁边还有三个语言 DLL。已安装 VISE 的用户请确认 `vise.ini` 中已启用 `enable_overlay = true`。
3. 从 3.6 升级可只复制两个 ASI 和三个新 DLL，保留个人配置。旧版若出现两行重叠的歌名，在外观中关闭「显示歌曲名」，或设置 `song_lines=0`。新版默认关闭原版歌名，QQ 音乐的曲名、歌手和歌词照常显示。

## 游戏中

歌词跟随歌曲进度逐字高亮。有译文时，译文显示在原文下方。歌词固定在画面上方，给底部字幕留出空间。打开暂停菜单时，歌词会隐藏。

![游戏中驾驶车辆时，画面上方显示日文歌词和中文翻译，左侧显示歌名和歌手](qqmusic/images/gameplay.png)

## 电台选择

轮盘中选中 **Custom** 后，中央会显示 **QQ MUSIC**、歌名、歌手和播放进度。打开轮盘可查看按键提示，切换上一首或下一首。

![电台轮盘选中 Custom，中央显示 QQ 音乐的当前歌曲和播放进度](qqmusic/images/radio.png)

## 开始使用

1. 打开 QQ 音乐电脑版，播放一首歌后暂停，保持客户端运行。
2. 进入游戏，在车内选择 **Custom**。如果没有歌词，先在 QQ 音乐里打开这首歌的歌词，确保本地有缓存。

上车后，插件会等约 1.2 秒，若车载电台仍关闭就尝试打开一次。它保留游戏选中的频道，手动关闭后本次乘车不会再次开启。首次使用请选中 **Custom**。此功能仍待实机验证。

耳机播放目前属于实验功能。步行时，插件通过角色附近 1.5 米内的电台判断是否正在使用耳机，靠近其他正在播放 Custom 的设备也可能触发。

## 默认键位

选中 **Custom** 后，打开电台轮盘使用下表中的手柄按键。键盘切歌和切换音源可以在轮盘关闭时使用，快退和快进需要打开轮盘。表中的「—」表示默认未绑定。

| 操作 | 键盘 | Xbox 手柄 | PlayStation 手柄 |
| --- | --- | --- | --- |
| 下一首 | `End` | 方向键 ↑（Pad Up） | 方向键 ↑（Pad Up） |
| 上一首 | `Home` | 方向键 ↓（Pad Down） | 方向键 ↓（Pad Down） |
| 播放 / 暂停 | `Pause` | — | — |
| 降低 / 提高音量 | `-` / `=` | B / Y | ○ / △ |
| 下一个音源 | `Page Down` | X | □ |
| 上一个音源 | `Page Up` | — | — |
| 快退 / 快进 | `U` / `O` | 已停用 | 已停用 |

**扳机提示与实际功能有差异。** 上图沿用了原版的 LT / RT 提示，本版已关闭 LT / RT 和 L2 / R2 的快退、快进功能，避免踩油门或刹车时误触。键盘默认每次跳转 5 秒，能否生效取决于 QQ 音乐客户端是否支持系统进度控制。

手柄音量键每次默认调节 5 个百分点，原生电台和 Custom 分别记忆音量。键盘音量键只调节 Custom。若修改过键位，请以自己的配置为准。

## 常用设置

存档加载后，打开**暂停菜单 → QQ音乐电台**。插件读取启动器的 `gameLanguage`，`zh-CN` 显示简体，`zh-TW` 显示繁体，其他语言或读取失败显示英文（QQ Music Radio）。

| 想要调整的内容 | 操作方法 |
| --- | --- |
| 关闭轮盘后也能用手柄切歌 | 进入高级设置，找到常驻手柄快捷键（Controller - Anytime），自行绑定。默认未分配。 |
| 手柄图标显示不对 | 在外观设置里切换 Xbox 或 PlayStation 图标。这里只改变提示，不会重新映射按键。 |
| 切出游戏时暂停 | 在播放设置里开启「失去焦点时暂停」。默认切换窗口会继续播放。 |
| 更换台标 | 将正方形 `logo.png` 放到 `radio.ini` 同一目录，建议使用 256 × 256 像素，重启游戏生效。 |
| 歌词过早或过晚 | 修改 `lyrics.ini` 的 `delay_ms`，默认 800 毫秒。歌词出现太早就调大，太晚就调小，有效范围为 -2000 到 4000。 |

## 其他音源

原版还支持本地音乐、YouTube、YouTube Music 和 Plex。用「下一个音源」切换播放来源，用「下一首」切换当前来源里的歌曲。插件会记住上次选择的音源。

- **本地音乐**可放进电台目录的 `music` 文件夹。插件会扫描子文件夹，支持 MP3、FLAC、WAV、OGG、MP4、M4A、AAC 和 WMA。播放本地歌曲超过 3 秒后，按一次「上一首」会从头播放，再按一次才会回到前一首。
- **在线视频和媒体库**需要另行配置，详见上游的 [YouTube 设置](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/tree/84c47b9c5257a1446848b98671af5dcddb5d9f10#youtube-and-youtube-music)和 [Plex 设置](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/tree/84c47b9c5257a1446848b98671af5dcddb5d9f10#plex)。
- **QQ 音乐**使用原版的 Spotify 桌面音源位置，播放顺序由 QQ 音乐客户端管理。请保留配置中的 `spotify` 和 `custom_source_id=spotify`，不要手动改名。

## 常见问题

以下路径以独立运行器为例，电台目录为 `plugins/gta6-custom-radio/`。

| 遇到的问题 | 优先检查 |
| --- | --- |
| 轮盘里没有 Custom | 下车再上车，查看电台目录下 `radio.log` 中以 `wheel:` 标记的记录。若没有日志，检查 `vise.log` 和两个插件的安装位置。 |
| 选了 Custom 却没听到 QQ 音乐 | 确认电脑版能正常播放，再打开轮盘切换音源，直到中央显示 QQ MUSIC。保留 `game_sound=1` 以使用车载音效。 |
| 歌名可见，但提示暂无歌词 | 本版只读取本机 QRC 缓存。先在 QQ 音乐中打开该曲歌词，纯音乐或没有匹配缓存的歌曲可能没有歌词。 |
| 更新后 QQ 音乐功能消失 | 更新上游原版会覆盖适配插件。先备份 `radio.ini`、`state.ini`、`lyrics.ini` 和个人音乐，再按[安装说明](qqmusic/README.md)恢复适配版。 |

## 来源与致谢

| 项目 | 在本项目中的用途 |
| --- | --- |
| [mastersword64 / GTA6-FM](https://github.com/mastersword64/GTA6-FM) | 原版电台所基于的 PS5 项目。 |
| [kunaiss / GTA-6-Custom-Radio-Station](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/tree/84c47b9c5257a1446848b98671af5dcddb5d9f10) | 原版电台、Windows 媒体控制和进程音频采集。本分支将原有的 Spotify 桌面音源适配为 QQ 音乐。 |
| [GotKiCry / QQMusicMonitor](https://github.com/GotKiCry/QQMusicMonitor) | 本地 QRC 歌词读取和解码参考。[MIT 许可](qqmusic/hud/qrc/LICENSE) |
| [letilav0 / VISE](https://github.com/letilav0/VISE/releases/tag/v0.5.0) | 插件开发接口和游戏内 DX12 画布。[MIT 许可](qqmusic/hud/LICENSE-VISE.txt) |
| [Mark Adler / puff](https://github.com/madler/zlib/tree/v1.3.1/contrib/puff) | 歌词数据解压。[许可声明](qqmusic/hud/qrc/puff.h) |

这是非官方适配，歌曲由电脑上的 QQ 音乐客户端播放。仓库不附带歌曲、歌词缓存或游戏本体。
