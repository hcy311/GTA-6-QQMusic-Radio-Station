$ErrorActionPreference='Stop'
$a=[IO.File]::ReadAllBytes((Join-Path $PSScriptRoot 'build\radio-menu-card.asi'))
if([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($a)) -ne '6802D2B2F8417FDBFC36722380AAFB56D2AE1780AE05B28057734962D8E12932'){throw 'Unexpected radio build'}
# 1.7.3 spotify_capture.cpp, process loopback only. Keep game_feed and the 48 kHz format unchanged.
if([BitConverter]::ToString($a,0xb33f6,15) -ne '41-B9-80-84-1E-00-41-B8-00-00-02-80-FF-50-18'){throw 'Capture duration mismatch'}
if([BitConverter]::ToString($a,0xb39cb,11) -ne 'B9-0A-00-00-00-FF-15-6A-23-0B-00'){throw 'Polling mismatch'}
[BitConverter]::GetBytes([int]4000000).CopyTo($a,0xb33f8)
$a[0xb39cc]=5
$out=Join-Path $PSScriptRoot 'build\radio-audio33.asi'
[IO.File]::WriteAllBytes($out,$a)
Get-FileHash $out|Select-Object -ExpandProperty Hash
