@echo off
setlocal

set "ENGINE=C:\Program Files\Epic Games\UE_5.6"
set "PROJECT=%~dp0RustAndRockets.uproject"
set "TARGET=RustAndRocketsEditor"
set "PLATFORM=Win64"
set "CONFIG=Development"

echo Building %TARGET%...
echo Configuration: %CONFIG%
echo Platform: %PLATFORM%
echo.

call "%ENGINE%\Engine\Build\BatchFiles\Build.bat" ^
    %TARGET% ^
    %PLATFORM% ^
    %CONFIG% ^
    -Project="%PROJECT%" ^
    -WaitMutex

set "RESULT=%ERRORLEVEL%"

echo.
if "%RESULT%"=="0" (
    echo Build completed successfully.
) else (
    echo Build failed with error code %RESULT%.
)

pause
exit /b %RESULT%