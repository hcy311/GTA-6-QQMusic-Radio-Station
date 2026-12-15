$ErrorActionPreference='Stop'
foreach($name in 'cn','tw','en'){
 $a=[IO.File]::ReadAllBytes("$PSScriptRoot\build\qqradio-$($name)36.dll")
 if([BitConverter]::ToInt32($a,0x3f192)+0x3f196 -ne 0x167a5c -or [BitConverter]::ToUInt32($a,0x16705c) -ne 49){throw 'Unexpected catalog default'}
 # Use an independent zero literal for song_lines. The original "1" is shared.
 $a[0x16705e]=48
 [BitConverter]::GetBytes([int](0x167a5e-0x3f196)).CopyTo($a,0x3f192)
 if([Text.Encoding]::ASCII.GetString($a,0x16ceeb,12) -ne 'song_lines=1'){throw 'Missing default ini setting'}
 $a[0x16cef6]=48
 # Request the selected media source on a rising active edge, including a restored car station.
 # Otherwise continue the stock same_car check. Preserve input checks, pause and focus policy.
 if([BitConverter]::ToString($a,0x66d11,6) -ne '80-7D-80-00-74-CF'){throw 'Unknown request logic'}
 ([byte[]](0xeb,0xd3,0x90,0x90,0x90,0x90)).CopyTo($a,0x66d11)
 ([byte[]](0x3a,0x1d)+[BitConverter]::GetBytes([int](0x1d5c2c-0x66cec))+[byte[]](0x77,0x65,0x80,0x7d,0x80,0,0x74,0x63,0xeb,0x21)).CopyTo($a,0x66ce6)
 [IO.File]::WriteAllBytes("$PSScriptRoot\build\qqradio-$($name)37.dll",$a)
}
