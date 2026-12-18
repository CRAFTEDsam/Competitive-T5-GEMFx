@echo off
setlocal EnableExtensions
title ct5 - GemFX uninstaller
echo ==================================================
echo   ct5 - GemFX uninstaller
echo ==================================================
echo.
echo This removes GemFX from your Black Ops 1 game folder, and puts back the
echo d3d9.dll.old and GEMFX_old that the installer renamed, if they exist.
echo Your GemFX presets and settings in the GEMFX folder will be deleted.
echo.
echo Drag your Black Ops 1 game folder into this window, then press Enter.
set "GAME="
set /p "GAME=> "
set "GAME=%GAME:"=%"
if not defined GAME goto :nogame
if not exist "%GAME%\" goto :nogame
if not exist "%GAME%\GEMFX" if not exist "%GAME%\d3d9.dll" goto :nothing

set "OK="
set /p "OK=Remove GemFX from %GAME% ? Type Y to continue: "
if /i not "%OK%"=="Y" exit /b 0

if exist "%GAME%\d3d9.dll" del /F /Q "%GAME%\d3d9.dll"
if exist "%GAME%\d3d9.dll" goto :fail
if exist "%GAME%\GEMFX_Readme.txt" del /F /Q "%GAME%\GEMFX_Readme.txt"
if exist "%GAME%\GEMFX" rmdir /S /Q "%GAME%\GEMFX"
if exist "%GAME%\GEMFX" goto :fail

if exist "%GAME%\d3d9.dll.old" ren "%GAME%\d3d9.dll.old" d3d9.dll
if exist "%GAME%\GEMFX_old" ren "%GAME%\GEMFX_old" GEMFX

echo.
echo Done. GemFX has been removed.
pause
exit /b 0

:nothing
echo.
echo GemFX was not found in that folder.
pause
exit /b 0

:nogame
echo.
echo That is not a valid folder. Run this again.
pause
exit /b 1

:fail
echo.
echo Could not remove everything. Close Black Ops 1 and try again.
pause
exit /b 1
