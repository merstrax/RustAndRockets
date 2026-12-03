@echo off
tasklist /FI "IMAGENAME eq devenv.exe" /NH 2>nul | find /I "devenv.exe" >nul
if not errorlevel 1 (
    echo Reset cancelled. Close Visual Studio before running this script.
    pause
    exit /b 1
)

rmdir /s /q "Binaries" & rmdir /s /q "Intermediate" & rmdir /s /q "Saved" & del /q "RustAndRockets.sln"