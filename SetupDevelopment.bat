@echo off
setlocal
cd /d "%~dp0"

if not exist "0 - ResetToCore4.bat" (
    echo Creating ResetToCore4...
    copy ".\Templates\ResetToCore4.template.bat" "0 - ResetToCore4.bat"
    echo:
)

if not exist "1 - GenerateProjectFiles.bat" (
    echo Creating GenerateProjectFiles...
    copy ".\Templates\GenerateProjectFiles.template.bat" "1 - GenerateProjectFiles.bat"
    echo:
)

if not exist "2 - BuildSolution.bat" (
    echo Creating BuildSolution...
    copy ".\Templates\BuildSolution.template.bat" "2 - BuildSolution.bat"
    echo:
)

if not exist "3 - LaunchVS2022Enterprise.bat" (
    echo Creating LaunchVS2022Enterprise...
    copy ".\Templates\LaunchVS2022Enterprise.template.bat" "3 - LaunchVS2022Enterprise.bat"
    echo:
)

echo Development scripts initialized.
pause