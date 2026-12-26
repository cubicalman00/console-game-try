
@echo off
setlocal
title WSL Game Launcher

echo [1/4] Checking WSL...

wsl --status >nul 2>&1
if errorlevel 1 (
    echo WSL is not installed. Installing...
    wsl --install
    pause
    exit /b
)

echo [2/4] Checking game file...

if not exist "%~dp0game" (
    echo ERROR: Cannot find game beside this BAT file.
    pause
    exit /b 1
)

echo [3/4] Converting directory...

powershell -NoProfile -Command "$p = (Resolve-Path -LiteralPath '%~dp0').Path; $p = $p -replace '\\','/'; $p = $p -replace '^([A-Za-z]):','/mnt/$1'; $p.ToLowerInvariant()" > "%TEMP%\game_wsl_path.txt"

set /p LINUXDIR=<"%TEMP%\game_wsl_path.txt"
del "%TEMP%\game_wsl_path.txt"

if not defined LINUXDIR (
    echo ERROR: Path conversion failed.
    pause
    exit /b 1
)

echo Linux directory: %LINUXDIR%

echo [4/4] Launching game...

wsl bash -c "cd '%LINUXDIR%' && chmod +x ./game && ./game"

echo.
echo Game process ended.
pause
endlocal

