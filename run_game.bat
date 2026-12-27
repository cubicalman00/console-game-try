@echo off
setlocal
title WSL Game Launcher

echo ========================================
echo          WSL GAME LAUNCHER
echo ========================================
echo.

echo [1/5] Checking WSL...

wsl --status >nul 2>&1

if errorlevel 1 (
    echo WSL is not installed. Installing...
    wsl --install
    echo.
    echo Please restart your computer if required.
    pause
    exit /b 1
)

echo WSL is available.
echo.

echo [2/5] Checking game file...

if not exist "%~dp0game" (
    echo ERROR: Cannot find game beside this BAT file.
    pause
    exit /b 1
)

echo Game file found.
echo.

echo [3/5] Getting Linux directory using pwd...

set "TEMPFILE=%TEMP%\game_wsl_path.txt"

wsl bash -c "cd \"$(wslpath -u '%~dp0')\" && pwd" > "%TEMPFILE%" 2>nul

if errorlevel 1 (
    echo ERROR: Cannot get Linux directory.
    del "%TEMPFILE%" 2>nul
    pause
    exit /b 1
)

set /p "LINUXDIR="<"%TEMPFILE%"
del "%TEMPFILE%" 2>nul

if not defined LINUXDIR (
    echo ERROR: Linux directory is empty.
    pause
    exit /b 1
)

echo Linux directory: %LINUXDIR%
echo.

echo [4/5] Checking libncurses6...

wsl bash -c "dpkg -s libncurses6 >/dev/null 2>&1"

if errorlevel 1 (
    echo libncurses6 is missing. Installing...

    wsl bash -c "sudo apt update && sudo apt install -y libncurses6"

    if errorlevel 1 (
        echo ERROR: Installation failed.
        pause
        exit /b 1
    )

    echo Verifying installation...

    wsl bash -c "dpkg -s libncurses6 >/dev/null 2>&1"

    if errorlevel 1 (
        echo ERROR: libncurses6 installation could not be verified.
        pause
        exit /b 1
    )

    echo libncurses6 installed successfully.

) else (
    echo libncurses6 is already installed.
    echo Skipping installation.
)

echo.

echo [5/5] Launching game...
echo ========================================
echo.

wsl bash -c "cd '%LINUXDIR%' && chmod +x ./game && ./game"

echo.
echo ========================================
echo Game process ended.
echo ========================================

pause
endlocal
