#requires -Version 7.2
param([Parameter(Mandatory)][string]$Zip,[string]$Zig='zig')
$ErrorActionPreference='Stop'
$zipPath=(Resolve-Path -LiteralPath $Zip).Path
$cc=(Get-Command $Zig -CommandType Application -ErrorAction Stop | Select-Object -First 1).Source
if((Get-FileHash -LiteralPath $zipPath).Hash -ne '52F8D8308CC4C2B4A554692F2063738C4C738D166A15767FBC38CC62F25D4F53'){
    throw 'Expected the original GTA6-Custom-Radio.zip v1.7.3. Do not use the source archive.'
}
Push-Location $PSScriptRoot
try {
    if(Test-Path dist){ throw 'Move the previous dist folder aside before building.' }
    if(Test-Path package){ throw 'Move the previous package folder aside before building.' }
    [IO.Compression.ZipFile]::ExtractToDirectory($zipPath,"$PSScriptRoot\package")
    foreach($step in 'Build','Build-Resume','Build-CarOnly','Build-CardMenu','Build-Audio33','Build-Headphones','Build-Zh35','Build-TW36','Build-EN36','Build-37'){
        & "$PSScriptRoot\$step.ps1"
    }
    $radio='build\radio-headphones34.asi'
    if((Get-FileHash $radio).Hash -ne '1A49359C167E41FBE47B38D6F08E66B11F413C39A4FB3CE8D354E320FAC0F97E'){throw 'Radio verification failed'}
    & $cc cc -target x86_64-windows-gnu -O2 hud/qrc/des.c hud/qrc/QQMusicCommon.c hud/qrc/puff.c -lgdi32 -luser32 -lapi-ms-win-core-winrt-l1-1-0 -lapi-ms-win-core-winrt-string-l1-1-0 -shared hud/radio3.c -o build/lyrics37.dll
    if($LASTEXITCODE){throw 'HUD compilation failed'}
    $pkg="$PSScriptRoot\package\GTA6-Custom-Radio"
    $stage="$PSScriptRoot\dist"
    New-Item -ItemType Directory "$stage\plugins" | Out-Null
    Copy-Item -LiteralPath "$pkg\plugins\gta6-custom-radio" -Destination "$stage\plugins" -Recurse
    & $cc cc -target x86_64-windows-gnu -O2 -shared menu.c -o build/menu37.asi
    if($LASTEXITCODE){throw "Menu compilation failed"}
    Copy-Item build\menu37.asi "$stage\plugins\gta6-custom-radio.asi"
    Copy-Item build\qqradio-*37.dll "$stage\plugins"
    Copy-Item build\lyrics37.dll "$stage\plugins\qqradio-titles.asi"
$data="$stage\plugins\gta6-custom-radio"
[IO.File]::WriteAllLines("$data\lyrics.ini",[string[]]@('[lyrics]','; Positive delay shows lyrics later. Range -2000 to 4000 ms.','delay_ms=800'))
$ini=[IO.File]::ReadAllText("$data\radio.ini")
foreach($kv in @{station_name='QQ Music';song_lines='0';bar_y='0.3050';spotify_player='app';spotify_launch='0';world_genre='none';world_share='0';volume='80';music_boost='0';button_names='xbox'}.GetEnumerator()){
    $pattern='(?m)^'+$kv.Key+'=[^\r\n]*'
    if([regex]::Matches($ini,$pattern).Count -ne 1){throw $kv.Key}
    $ini=[regex]::Replace($ini,$pattern,($kv.Key+'='+$kv.Value))
}
[IO.File]::WriteAllText("$data\radio.ini",$ini,[Text.UTF8Encoding]::new($false))
[IO.File]::WriteAllLines("$data\state.ini",[string[]]@('custom_source_id=spotify','last_custom=0','custom_station=0','custom_source=QQMusic'))
[IO.File]::WriteAllText("$data\.installed-version",'1.7.3')

    Copy-Item "$pkg\LICENSE*.txt","$pkg\SOURCE.txt",hud\LICENSE-VISE.txt $stage
    Copy-Item hud\qrc\LICENSE "$stage\LICENSE-QQMusicMonitor.txt"
    Copy-Item hud\qrc\puff.h "$stage\puff-notice.txt"
    Get-FileHash "$stage\plugins\*.asi"
} finally { Pop-Location }

