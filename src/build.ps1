# SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
# Required Notice: Copyright (c) 2026 Aciseus
$ErrorActionPreference = 'Stop'
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual Studio with the "Desktop development with C++" workload was not found.' }
$obj = Join-Path ([IO.Path]::GetTempPath()) "DriveableTrains-$PID"
New-Item -ItemType Directory -Force $obj | Out-Null
try {
    $loader = 'scriptRegister', 'scriptUnregister', 'scriptWait', 'unloadHandlerRegister', 'keyboardHandlerRegister', 'keyboardHandlerUnregister', 'getPadState', 'drawText', 'hudNotice', 'logLine', 'getGameVersion', 'getGameBase', 'memRead', 'memWrite', 'worldGetAll', 'nativeExists', 'nativeInit', 'nativePush64', 'nativeCall'
    Set-Content "$obj\loader.def" (@('LIBRARY ViceHook.dll', 'EXPORTS') + $loader)
    cmd /c "`"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul 2>nul && cd /d `"$PSScriptRoot`" && lib /nologo /machine:x64 /def:`"$obj\loader.def`" /out:`"$obj\loader.lib`" >nul && cl /nologo /std:c++20 /EHsc /O2 /MT /W4 /wd4100 /utf-8 /LD /Fo`"$obj\\`" DriveableTrains.cpp /link /OUT:`"..\DriveableTrains.asi`" /IMPLIB:`"$obj\x.lib`" `"$obj\loader.lib`" user32.lib"
    if ($LASTEXITCODE) { throw 'It did not build.' }
} finally { Remove-Item $obj -Recurse -Force }
