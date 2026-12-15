$ErrorActionPreference='Stop'
$src=Join-Path $PSScriptRoot 'build\radio-headphones34.asi'
if((Get-FileHash $src).Hash -ne '1A49359C167E41FBE47B38D6F08E66B11F413C39A4FB3CE8D354E320FAC0F97E'){throw 'Expected QQ 3.4'}
$a=[IO.File]::ReadAllBytes($src)
# On !same_car use the unused space after the v3.4 here predicate.
# Only an on-foot inactive -> active transition requests the media source.
# Rejoin before input, source-type and selection checks.
$a[0x66d16]=0xcf
([byte[]](0x45,0x84,0xff,0x75,0x6c,0x3a,0x1d)+[BitConverter]::GetBytes([int](0x1d5c2c-0x66cf1))+[byte[]](0x77,0x60,0xeb,0x62)).CopyTo($a,0x66ce6)
$u=[Text.Encoding]::UTF8
$raw=[Text.Encoding]::Latin1.GetString($a)
$dict=[Collections.Generic.Dictionary[string,string]]::new([StringComparer]::Ordinal)
$labels=@'
Custom Radio Settings|QQ音乐电台
CUSTOM RADIO SETTINGS|QQ音乐电台
Default: |默认: 
Current: |当前: 
\nNew value: |\n新值: 
Type a new name or choose Paste name.\n\nEnter: Save\nEsc: Cancel\nBackspace: Delete a character\n\nNew name: |输入或粘贴名称。\n\n回车保存，Esc取消，退格删除。\n\n新名称: 
Save: |保存
Not set|未设
Type a number or use the controls below.\n\nRange: |输入数字或使用下方控件。\n\n范围:
\n\nStep: |步长
Volume up: |增大: 
\nVolume down: |\n减小: 
\nStep: |\n步长
\nWheel shortcut: |\n轮盘按键: 
\nSelect to enter an exact value.|\n选择后可输入数值。
Select for presets or an exact size.|选择预设或输入大小。
The closest allowed value is shown. Your original setting has not changed.|显示最接近的有效值，原设置未更改。
Restart the game for this change to take effect.|重启游戏后生效。
Settings unavailable.|设置不可用。
Default restored.|已恢复默认
Defaults restored for this tab.|本页已恢复默认。
YouTube links|视频链接
Local files|本地库
Add copied link|粘贴链接
Go back to the previous part of the list.|返回上一页。
Show the next part of the list.|显示下一页。
List refreshed.|已刷新
This song is no longer available. Refresh the list.|歌曲已失效，请刷新列表。
Moved to removed-music.|已移出曲库。
Release all buttons, then press and release the new button or combination.|松开所有按键，再按下并松开新按键或组合键。
Release all keys, then press the new key.|松开所有键后按新键。
Remove this shortcut?|清除快捷键？
Choose a button or press several buttons together.|按下一个键或组合键。
Choose a new key for this action.|请绑定新按键。
Turn on "Wheel volume controls" first.|请先开启轮盘调节音量。
Turn on "Even out song volume" in Playback.|请先开启均衡歌曲音量。
Turn on Spotify in Sources.|请先启用QQ音乐。
Set Player to Automatic or Desktop app.|请选择自动或客户端。
Custom Radio already plays when the car radio is off.|关闭车载电台时已自动播放。
Game audio is starting. Reopen Settings in a moment.|音频初始化中，稍后重开设置。
Only available when music plays through the game.|仅限游戏内播放时使用。
Set the genre filter to Any taste first.|请先将曲风设为不限。
The game could not get audio from the Spotify app.|无法获取QQ音乐音频。
Custom station text is off. The wheel will keep its original text.|自定义台名已关闭，轮盘保留原文。
Playback|播放
Sources|音源
World|场景
Appearance|外观
Advanced|高级
Advanced settings|高级设置
Controller - Radio wheel|操作·电台轮盘
Keyboard shortcuts|键盘快捷键
Controller - Anytime|手柄·全局
Volume|音量
Built-in stations|原生电台
Built-in stations volume|原生电台音量
Shuffle|随机
Radio Clock|计时器
Pause when unfocused|切出时暂停
Even out song volume|均衡歌曲音量
Station name|电台名称
Audio|音频
Music boost|增益
Loudness mode|响度模式
Target loudness|目标响度
Now Playing time (ms)|显示时长(ms)
Cache size (MiB)|缓存量(MiB)
Player|来源
Open Spotify if closed|自动打开QQ音乐
Spotify boost|音量增益
Genre filter|曲风筛选
Custom Radio chance|电台出现率
Show song details|显示歌曲名
Show progress bar|显示进度条
Now Playing|歌曲卡
Wheel volume controls|轮盘调节音量
Show radio controls|显示按键提示
Controller icons|手柄图标
Next song|下一首
Previous song|上一首
Next track|下一首
Previous track|上一首
Seek step (seconds)|跳转步长(秒)
Volume up|音量加
Volume down|音量减
Volume step (%)|音量步长(%)
Play / pause|播放暂停
Next source|换音源
Previous source|上一音源
Seek forward|快进
Rewind|快退
Toggle shuffle|切换随机
Toggle Custom Radio|电台开关
Local Files|本地库
YouTube Links|视频链接
Library|曲库
Open music folder|打开曲库
Refresh list|刷新列表
No links yet|暂无链接
No music found|暂无歌曲
More songs|下一页
More links|下一页
Previous links|上一页
Previous songs|上一页
Return to list|返回列表
Retry link|重试
Remove link...|移除链接
Remove song...|移除歌曲
Confirm removal|确认移除
Move song|移出
Cancel|取消
Restore default|恢复默认
Change button|更换按键
Change key|改键
Remove shortcut|清除快捷键
Press your buttons|请按手柄键
Press a key|请按键
Try again|重试
Enter a name|输入名称
Paste name|粘贴
Enter a number|输入数字
Fine adjustment|微调
Decrease|减小
Increase|增大
Insert character|插入字符
Automatic|自动
Desktop app|客户端
Web player|网页端
Per track|按歌曲
Per album|按专辑
On radio changes|切台时
Every song|每首歌
Unassigned|未设置
Any taste|不限
No changes.|无更改
Saved.|已存
\nDefault: |\n默认: 
\n\nEnter: Save\nEsc: Cancel|\n\n回车保存 Esc取消
Enter a station name.|请输入电台名

Works without opening the wheel.|无需打开轮盘。
Assign the button only, not the one that opens the wheel.|只需按目标键，无需按轮盘键。
Applies the next time a station is chosen.|下次选台时生效。
Open the music folder to add songs, then refresh the list.|将歌曲放入曲库后刷新列表。
Browse your songs, open the music folder or remove a song from your library.|浏览、添加或移除本地歌曲。
Add songs to this folder, then refresh the list.|添加音乐后刷新列表。
Check for new or removed songs.|更新本地库库。
Check for new or removed links.|更新链接列表。
RT: Fast-forward\nLT: Rewind|扳机跳转已关闭
R2: Fast-forward\nL2: Rewind|扳机跳转已关闭
'@
foreach($line in $labels.Split([char]10)){
 if(!$line.Trim()){continue}
 $k,$v=($line.TrimEnd([char]13)).Split('|')
 $dict[$k.Replace('\n',"<NL>")]=$v
}
$help=@(
'调整电台音量。|原生电台100%约等于本台90%，因歌曲而异。',
'仅调整原生电台音量。|100%为原始音量，仍受媒体音量影响。',
'随机播放本地、视频和媒体库歌曲。|QQ音乐由客户端控制。',
'切台后让曲目继续计时。|暂停时停止计时。QQ音乐及直播不受影响。',
'切换到其他应用时暂停音乐。',
'减小歌曲间的音量差。|下首生效。QQ音乐使用客户端设置。',
'修改轮盘上的电台名。|重新打开轮盘后生效。',
'调节游戏内电台增益。|自动限制峰值以减少失真。',
'设置均衡后的目标响度。|越接近零越响，下首生效。',
'选择响度均衡模式。|可逐曲均衡，也可保留专辑内的音量差。缺少专辑信息时按歌曲处理。',
'筛选可播放本台的场景。|不限时可调整概率，关闭时仅自己选台。',
'设置场景中本台出现的概率。|不影响固定电台和已开始播放的电台。',
'在台名下显示歌名与歌手。|重开轮盘生效。',
'在车内开关电台。','暂停或恢复当前歌曲。','播放下一首。','播放上一首。',
'本台音量提高5%。|不影响原生电台。','本台音量降低5%。|不影响原生电台。',
'在车内开关电台。','暂停或恢复当前歌曲。','播放下一首。','播放上一首。',
'本台音量提高5%。|不影响原生电台。','本台音量降低5%。|不影响原生电台。',
'临时切换随机播放。|由播放器决定是否支持。',
'设置原版跳转步长。|本版已停用扳机跳转，避免驾驶时误触。',
'按住快进。|需打开轮盘。直播和部分播放器不支持。',
'按住快退。|需打开轮盘。直播和部分播放器不支持。',
'临时切换随机播放。|由播放器决定是否支持。',
'显示歌曲播放进度。|需已知歌曲时长。',
'设置曲目信息的显示时机。|可在切台、切换音源或切歌时显示，也可每首都显示。',
'设置曲目信息停留时间。|需启用曲目信息。',
'在轮盘中调节音量。|本台和原生电台分别记忆音量。',
'显示轮盘快捷键。|仅显示已绑定按键。',
'选择手柄按键图标。|仅更改显示，不改变键位。',
'提高当前台音量。|打开轮盘后长按可连续调整。',
'降低当前台音量。|打开轮盘后长按可连续调整。',
'设置轮盘每次调节的音量。|其他音量快捷键每次调整5%。',
'设置视频音乐缓存上限。|设为零停止新增缓存，保留已有文件。',
'在轮盘中播放下一首。','在轮盘中播放上一首。',
'在轮盘中切换到下一音源。|需两个以上音源。',
'切换到下一音源。|至少两个音源。','切换到上一音源。|至少两个音源。',
'切换到下一音源。|至少两个音源。','切换到上一音源。|至少两个音源。',
'启用QQ音乐。|关闭后切换到其他音源。',
'请使用QQ音乐电脑版。|桌面客户端支持游戏内空间音效。更改后重新选台。',
'选台时尝试启动客户端。|建议提前打开。',
'调节QQ音乐增益。|仅对游戏内播放生效。'
)
$i=0
foreach($row in Get-Content "$PSScriptRoot\..\src\menu_catalog.inc"){
 if($row -notmatch 'Tier::(regular|advanced),(.+)\},?$'){continue}
 [array]$strings=ConvertFrom-Json ('['+$Matches[2]+']')
 $parts=$help[$i++].Split('|')
 for($j=0;$j -lt $strings.Count;$j++){if($parts[$j]){$dict[$strings[$j]]=$parts[$j]}}
}
if($i -ne 51){throw "Catalog $i"}
$hits=0
foreach($key in $dict.Keys){
 $en=$key.Replace('<NL>',"<LF>").Replace('<LF>',[string][char]10)
 $cn=$u.GetBytes($dict[$key].Replace("\n",[string][char]10))
 $pos=[regex]::Matches($raw,'(?<=\x00)'+[regex]::Escape($en)+'\x00')
 if(!$pos.Count){Write-Output "missing $en";continue}
 foreach($m in $pos){
  $p=$m.Index
  if($p -lt 0x164a00 -or $p -ge 0x1c0000){throw $en}
  $len=$en.Length
  if($p -in 0x16638c,0x166f38){$len=6}
  if($cn.Length -gt $len){Write-Output "long $en $($dict[$key])";continue}
  if($a[$p+$len] -ne 0){throw $en}
  [Array]::Fill[byte]($a,32,$p,$len)
  $cn.CopyTo($a,$p)
  if($p -in 0x1717c8,0x191a70,0x191d38){$a[$p+$cn.Length]=0}
  $hits++
 }
}
# VISE UTF-8 view length. Controls is also a lookup key, reuse the first two characters of the wheel heading for the display tab only.
$a[0x7b3f9]=14
$heading=$raw.IndexOf("Controller - Radio wheel",[StringComparison]::Ordinal)
if($u.GetString($a,$heading,6) -ne '操作'){throw 'Heading'}
[BitConverter]::GetBytes([long](0x180001600L+$heading)).CopyTo($a,0x166ef0)
$a[0x166ef8]=6
$a[0x166ea8]=6
Write-Output "Translated $hits"
[IO.File]::WriteAllBytes("$PSScriptRoot\build\qqradio-cn36.dll",$a)




