$ErrorActionPreference='Stop'
$src=Join-Path $PSScriptRoot 'build\radio-audio33.asi'
if((Get-FileHash $src).Hash -ne '00556540CCE1CC8E12B3D46A5ABF7CB93574ED8B1058E24638BFE106D47A4C06'){throw 'Unexpected 3.3 build'}
$a=[IO.File]::ReadAllBytes($src)
# Point only the Custom speaker check at the existing 1.5f literal.
if([BitConverter]::ToSingle($a,0x171530) -ne 1.5){throw 'Range'}
[BitConverter]::GetBytes([int](0x171530 + 0xa00 - 0x64aac)).CopyTo($a,0x64aa8)
# Ignore background audio heartbeat. CL now requires a close active Custom radio on foot.
$a[0x66c3c]=0x30
# Car or CL, retain pause/menu checks. Use same predicate for controls.
([byte[]](0xeb,3,0x90,0x90,0x90)).CopyTo($a,0x66c8b)
for($i=0x66ce0;$i -lt 0x66cf7;$i++){$a[$i]=0x90}
([byte[]](0x84,0xc9,0x75,0x17,0xeb,0x11)).CopyTo($a,0x66ce0)
[IO.File]::WriteAllBytes((Join-Path $PSScriptRoot 'build\radio-headphones34.asi'),$a)
