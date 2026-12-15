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
foreach($p in 0x1717c8,0x191a70,0x191d38){
 if($u.GetString($a,$p,21) -ine 'Custom Radio Settings'){throw "Title $p"}
 [Array]::Clear($a,$p,21)
 $u.GetBytes('QQ Music Radio').CopyTo($a,$p)
}
$a[0x7b3f9]=14
$matchesUI=[regex]::Matches($raw,'(?<=\x00)[A-Z][^\x00]{1,250}Spotify[^\x00]{0,240}\x00')
foreach($m in $matchesUI){
 if($m.Index -ge 0x165900 -and $m.Index -lt 0x16c000){
  $u.GetBytes($m.Value.Replace('Spotify','QQMusic')).CopyTo($a,$m.Index)
 }
}
[IO.File]::WriteAllBytes("$PSScriptRoot\build\qqradio-en36.dll",$a)

