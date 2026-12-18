@echo off
setlocal EnableExtensions
title ct5 - GemFX uninstaller
echo ==================================================
echo   ct5 - GemFX uninstaller
echo ==================================================
echo.
echo This removes GemFX from your Black Ops 1 game folder, and puts back the
echo d3d9.dll.old that the installer renamed, if it exists.
echo A copy of your GemFX presets is kept in GEMFX_Presets_saved. ct5.dll is not removed.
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

if exist "%GAME%\GEMFX\Presets\" robocopy "%GAME%\GEMFX\Presets" "%GAME%\GEMFX_Presets_saved" /E /NFL /NDL /NJH /NJS /NP >nul
if exist "%GAME%\d3d9.dll" del /F /Q "%GAME%\d3d9.dll"
if exist "%GAME%\d3d9.dll" goto :fail
if exist "%GAME%\GEMFX_Readme.txt" del /F /Q "%GAME%\GEMFX_Readme.txt"
if exist "%GAME%\GEMFX" rmdir /S /Q "%GAME%\GEMFX"
if exist "%GAME%\GEMFX" goto :fail

if exist "%GAME%\d3d9.dll.old" ren "%GAME%\d3d9.dll.old" d3d9.dll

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
