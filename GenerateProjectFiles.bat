@echo off
setlocal

set "ENGINE=C:\Program Files\Epic Games\UE_5.6"
set "PROJECT=%~dp0RustAndRockets.uproject"

"%ENGINE%\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" ^
    -projectfiles ^
    -project="%PROJECT%" ^
    -game ^
    -rocket ^
    -progress ^
    -2022

pause