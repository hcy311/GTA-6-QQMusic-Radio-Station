$ErrorActionPreference='Stop'
$bytes=[IO.File]::ReadAllBytes((Join-Path $PSScriptRoot 'build\radio-resume.asi'))
if([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($bytes)) -ne '7FC68F0768B6C0C31E6AB91CCD6CB8ADDC6152F508A1C114152E79877B3CD0F1'){throw 'Wrong resume build'}
# Custom Radio 1.7.3 plugin.cpp: active and g_custom_here both require
# selected && in_vehicle. Keep existing radio-on, pause and focus checks.
if([BitConverter]::ToString($bytes,0x66c81,19) -ne '40-84-FF-74-05-45-84-FF-75-09-40-84-F6-75-04-84-C9-74-1C' -or
   [BitConverter]::ToString($bytes,0x66cd6,15) -ne '40-84-FF-74-05-45-84-FF-75-1B-44-0A-F1-75-16'){throw 'Unexpected playback gates'}
$bytes[0x66c8b]=0xeb
$bytes[0x66c8c]=0x23
$bytes[0x66ce0]=0xeb
$bytes[0x66ce1]=0x15
$out=Join-Path $PSScriptRoot 'build\radio-car-only.asi'
[IO.File]::WriteAllBytes($out,$bytes)
Get-FileHash -LiteralPath $out|Select-Object -ExpandProperty Hash
