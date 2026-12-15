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
Custom Radio Settings|QQ音樂電台
CUSTOM RADIO SETTINGS|QQ音樂電台
Default: |預設: 
Current: |目前: 
\nNew value: |\n新值: 
Type a new name or choose Paste name.\n\nEnter: Save\nEsc: Cancel\nBackspace: Delete a character\n\nNew name: |輸入或貼上名稱。\n\nEnter保存，Esc取消，退格刪除。\n\n新名稱: 
Save: |保存
Not set|未設
Type a number or use the controls below.\n\nRange: |輸入數字或使用下方按鈕。\n\n範圍:
\n\nStep: |間隔
Volume up: |增大: 
\nVolume down: |\n減小: 
\nStep: |\n間隔
\nWheel shortcut: |\n輪盤按鍵: 
\nSelect to enter an exact value.|\n選擇後可輸入數值。
Select for presets or an exact size.|選擇預設或輸入大小。
The closest allowed value is shown. Your original setting has not changed.|顯示最接近的有效值，原設定未更改。
Restart the game for this change to take effect.|重啟遊戲後生效。
Settings unavailable.|設定不可用。
Default restored.|已恢復預設
Defaults restored for this tab.|本頁已恢復預設。
YouTube links|影音連結
Local files|本機庫
Add copied link|貼上連結
Go back to the previous part of the list.|返回上一頁。
Show the next part of the list.|顯示下一頁。
List refreshed.|已更新
This song is no longer available. Refresh the list.|歌曲已失效，請更新清單。
Moved to removed-music.|已移出曲庫。
Release all buttons, then press and release the new button or combination.|放開所有按鍵，再按下並放開新按鍵或組合鍵。
Release all keys, then press the new key.|放開所有鍵後按新鍵。
Remove this shortcut?|清除快捷鍵？
Choose a button or press several buttons together.|按下一個鍵或組合鍵。
Choose a new key for this action.|請綁定新按鍵。
Turn on "Wheel volume controls" first.|請先開啟輪盤調節音量。
Turn on "Even out song volume" in Playback.|請先開啟均衡歌曲音量。
Turn on Spotify in Sources.|請先啟用QQ音樂。
Set Player to Automatic or Desktop app.|請選擇自動或用戶端。
Custom Radio already plays when the car radio is off.|關閉車載電台時已自動播放。
Game audio is starting. Reopen Settings in a moment.|音頻初始化中，稍後重開設定。
Only available when music plays through the game.|僅限遊戲內播放時使用。
Set the genre filter to Any taste first.|請先將曲風設為不限。
The game could not get audio from the Spotify app.|無法獲取QQ音樂音頻。
Custom station text is off. The wheel will keep its original text.|自訂台名已關閉，輪盤保留原文。
Playback|播放
Sources|音源
World|場景
Appearance|外觀
Advanced|高級
Advanced settings|高級設定
Controller - Radio wheel|操作·電台輪盤
Keyboard shortcuts|鍵盤快捷鍵
Controller - Anytime|手把·全域
Volume|音量
Built-in stations|原生電台
Built-in stations volume|原生電台音量
Shuffle|隨機
Radio Clock|計時器
Pause when unfocused|切出時暫停
Even out song volume|均衡歌曲音量
Station name|電台名稱
Audio|音頻
Music boost|增益
Loudness mode|響度模式
Target loudness|目標響度
Now Playing time (ms)|顯示時間(ms)
Cache size (MiB)|快取量(MiB)
Player|來源
Open Spotify if closed|自動打開QQ音樂
Spotify boost|音量增益
Genre filter|曲風篩選
Custom Radio chance|電台出現率
Show song details|顯示歌曲名
Show progress bar|顯示進度條
Now Playing|歌曲卡
Wheel volume controls|輪盤調節音量
Show radio controls|顯示按鍵提示
Controller icons|手把圖示
Next song|下一首
Previous song|上一首
Next track|下一首
Previous track|上一首
Seek step (seconds)|跳轉間隔(秒)
Volume up|音量加
Volume down|音量減
Volume step (%)|音量間隔(%)
Play / pause|播放暫停
Next source|換音源
Previous source|上一音源
Seek forward|快進
Rewind|快退
Toggle shuffle|切換隨機
Toggle Custom Radio|電台開關
Local Files|本機庫
YouTube Links|影音連結
Library|曲庫
Open music folder|打開曲庫
Refresh list|更新清單
No links yet|暫無連結
No music found|暫無歌曲
More songs|下一頁
More links|下一頁
Previous links|上一頁
Previous songs|上一頁
Return to list|返回清單
Retry link|重試
Remove link...|移除連結
Remove song...|移除歌曲
Confirm removal|確認移除
Move song|移出
Cancel|取消
Restore default|恢復預設
Change button|更換按鍵
Change key|改鍵
Remove shortcut|清除快捷鍵
Press your buttons|請按手把鍵
Press a key|請按鍵
Try again|重試
Enter a name|輸入名稱
Paste name|貼上
Enter a number|輸入數字
Fine adjustment|微調
Decrease|減小
Increase|增大
Insert character|插入字符
Automatic|自動
Desktop app|用戶端
Web player|網頁端
Per track|按歌曲
Per album|按專輯
On radio changes|切台時
Every song|每首歌
Unassigned|未設定
Any taste|不限
No changes.|無更改
Saved.|已存
\nDefault: |\n預設: 
\n\nEnter: Save\nEsc: Cancel|\n\nEnter保存 Esc取消
Enter a station name.|請輸入電台名

Works without opening the wheel.|無需打開輪盤。
Assign the button only, not the one that opens the wheel.|只需按目標鍵，無需按輪盤鍵。
Applies the next time a station is chosen.|下次選台時生效。
Open the music folder to add songs, then refresh the list.|將歌曲放入曲庫後更新清單。
Browse your songs, open the music folder or remove a song from your library.|瀏覽、添加或移除本機歌曲。
Add songs to this folder, then refresh the list.|添加音樂後更新清單。
Check for new or removed songs.|更新本機庫庫。
Check for new or removed links.|更新連結清單。
RT: Fast-forward\nLT: Rewind|扳機跳轉已關閉
R2: Fast-forward\nL2: Rewind|扳機跳轉已關閉
'@
foreach($line in $labels.Split([char]10)){
 if(!$line.Trim()){continue}
 $k,$v=($line.TrimEnd([char]13)).Split('|')
 $dict[$k.Replace('\n',"<NL>")]=$v
}
$help=@(
'調整電台音量。|原生電台100%約等於本台90%，因歌曲而異。',
'僅調整原生電台音量。|100%為原始音量，仍受媒體音量影響。',
'隨機播放本機、影音和媒體庫歌曲。|QQ音樂由用戶端控制。',
'切台後讓曲目繼續計時。|暫停時停止計時。QQ音樂及直播不受影響。',
'切換到其他程式時暫停音樂。',
'減小歌曲間的音量差。|下首生效。QQ音樂使用用戶端設定。',
'修改輪盤上的電台名。|重新打開輪盤後生效。',
'調節遊戲內電台增益。|自動限制峰值以減少失真。',
'設定均衡後的目標響度。|越接近零越響，下首生效。',
'選擇響度均衡模式。|可逐曲均衡，也可保留專輯內的音量差。缺少專輯資訊時按歌曲處理。',
'篩選可播放本台的場景。|不限時可調整機率，關閉時僅自己選台。',
'設定場景中本台出現的機率。|不影響固定電台和已開始播放的電台。',
'在台名下顯示歌名與歌手。|重開輪盤生效。',
'在車內開關電台。','暫停或恢復目前歌曲。','播放下一首。','播放上一首。',
'本台音量提高5%。|不影響原生電台。','本台音量降低5%。|不影響原生電台。',
'在車內開關電台。','暫停或恢復目前歌曲。','播放下一首。','播放上一首。',
'本台音量提高5%。|不影響原生電台。','本台音量降低5%。|不影響原生電台。',
'臨時切換隨機播放。|由播放器決定是否支援。',
'設定原版跳轉間隔。|本版已停用扳機跳轉，避免駕駛時誤觸。',
'按住快進。|需打開輪盤。直播和部分播放器不支援。',
'按住快退。|需打開輪盤。直播和部分播放器不支援。',
'臨時切換隨機播放。|由播放器決定是否支援。',
'顯示歌曲播放進度。|需已知歌曲時間。',
'設定曲目資訊的顯示時機。|可在切台、切換音源或切歌時顯示，也可每首都顯示。',
'設定曲目資訊停留時間。|需啟用曲目資訊。',
'在輪盤中調節音量。|本台和原生電台分別記憶音量。',
'顯示輪盤快捷鍵。|僅顯示已綁定按鍵。',
'選擇手把按鍵圖示。|僅更改顯示，不改變按鍵。',
'提高目前台音量。|打開輪盤後長按可連續調整。',
'降低目前台音量。|打開輪盤後長按可連續調整。',
'設定輪盤每次調節的音量。|其他音量快捷鍵每次調整5%。',
'設定影音音樂快取上限。|設為零停止新增快取，保留已有檔案。',
'在輪盤中播放下一首。','在輪盤中播放上一首。',
'在輪盤中切換到下一音源。|需兩個以上音源。',
'切換到下一音源。|至少兩個音源。','切換到上一音源。|至少兩個音源。',
'切換到下一音源。|至少兩個音源。','切換到上一音源。|至少兩個音源。',
'啟用QQ音樂。|關閉後切換到其他音源。',
'請使用QQ音樂電腦版。|桌面用戶端支援遊戲內空間音效。更改後重新選台。',
'選台時嘗試啟動用戶端。|建議提前打開。',
'調節QQ音樂增益。|僅對遊戲內播放生效。'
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
[IO.File]::WriteAllBytes("$PSScriptRoot\build\qqradio-tw36.dll",$a)




