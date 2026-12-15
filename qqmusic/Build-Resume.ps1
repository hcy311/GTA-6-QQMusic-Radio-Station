$ErrorActionPreference='Stop'
$inputPath=Join-Path $PSScriptRoot 'build\gta6-custom-radio.asi'
$outputPath=Join-Path $PSScriptRoot 'build\radio-resume.asi'
$bytes=[IO.File]::ReadAllBytes($inputPath)
if([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($bytes)) -ne '8A913052B2F85672103EFD1C7D0F2C4C8E6BD55360C2E73E620CAD7A7B20E028'){throw 'Incorrect Custom Radio driving build'}
# 1.7.3 radio_engine.cpp: keep the previous live buffer cursor while media
# capture sleeps. spotcap_set(false,v) and normal player pause still run.
# Non-media station changes and capture failure still reset live mode.
if([BitConverter]::ToString($bytes,0x910ac,12) -ne 'E8-0F-30-02-00-33-C9-E8-08-04-02-00'){throw 'Wrong capture transition'}
for($i=0x910b1;$i -lt 0x910b8;$i++){$bytes[$i]=0x90}
[IO.File]::WriteAllBytes($outputPath,$bytes)
Get-FileHash -LiteralPath $outputPath | Select-Object -ExpandProperty Hash
