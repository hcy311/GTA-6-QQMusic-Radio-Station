$ErrorActionPreference='Stop'
$inputFile=Join-Path $PSScriptRoot 'build\radio-car-only.asi'
$out=Join-Path $PSScriptRoot 'build\radio-menu-card.asi'
$a=[IO.File]::ReadAllBytes($inputFile)
if([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($a)) -ne '9E54149A1C8AB51BA525891F2A1823AE13FE4413CECA4B2D9DFC6DC4D6944B7D'){throw 'Unexpected input'}
# Custom Radio 1.7.3. Keep the previous mixer gain during the pause menu.
# Preserve spotcap_set(false,v), player pause, car-only rules and source release.
# At 0x86370 the float getter uses only RCX. Leave its argument and call intact.
if([BitConverter]::ToString($a,0x86370,7) -ne '8B-01-66-0F-6E-C0-C3' -or
   [BitConverter]::ToString($a,0x910b1,12) -ne '90-90-90-90-90-90-90-BA-05-00-00-00'){throw 'Mixer mismatch'}
$pause=0x66c72+[BitConverter]::ToInt32($a,0x66c6e)
if($pause -ne 0x1d5c1e){throw 'Pause flag mismatch'}
([byte[]](0x80,0x3d)+[BitConverter]::GetBytes([int]($pause-0x910b8))+[byte[]](0,0x75,0x1d,0x90,0x90,0x90)).CopyTo($a,0x910b1)
# Limit capture reopen delay to 200 ms, including retries after failure.
if([BitConverter]::ToString($a,0xb370f,10) -ne '48-05-D0-07-00-00-48-89-45-88'){throw 'Retry mismatch'}
[BitConverter]::GetBytes([int]200).CopyTo($a,0xb3711)
# Japanese-compatible face for the shared condensed labels (title and artist).
$font=[Text.Encoding]::Unicode
if($font.GetString($a,0x173ee0,54) -ne 'gta_art_deco_condensed_bold'){throw 'Heading font mismatch'}
$font.GetBytes(('Meiryo UI').PadRight(28,[char]0)).CopyTo($a,0x173ee0)
if([BitConverter]::ToString($a,0x6215d,6) -ne '48-83-FA-30-74-0D'){throw 'Card cap mismatch'}
$a[0x62160]=120
[IO.File]::WriteAllBytes($out,$a)
Get-FileHash $out|Select-Object -ExpandProperty Hash
