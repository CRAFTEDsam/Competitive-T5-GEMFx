@echo off
setlocal EnableExtensions
title ct5 - GemFX installer
echo ==================================================
echo   ct5 - GemFX installer
echo ==================================================
echo.
echo This puts GemFX (graphics effects) into your Black Ops 1 game folder so
echo the Graphics tab in the ct5 menu (F9) can edit it.
echo It does not change any game files. Anything it replaces is renamed, not deleted.
echo.

if not exist "%~dp0GemFX\d3d9.dll" goto :nopayload
if not exist "%~dp0GemFX\GEMFX\" goto :nopayload

set "GAME="
call :tryfolder "%ProgramFiles(x86)%\Steam\steamapps\common\Call of Duty Black Ops"
call :tryfolder "%ProgramFiles%\Steam\steamapps\common\Call of Duty Black Ops"
call :tryfolder "C:\SteamLibrary\steamapps\common\Call of Duty Black Ops"
call :tryfolder "D:\SteamLibrary\steamapps\common\Call of Duty Black Ops"
call :tryfolder "E:\SteamLibrary\steamapps\common\Call of Duty Black Ops"

if not defined GAME goto :askfolder
echo Found a Black Ops 1 folder:
echo   %GAME%
set "OK="
set /p "OK=Install GemFX here? Type Y to continue, or N to choose another folder: "
if /i "%OK%"=="Y" goto :havegame
set "GAME="

:askfolder
echo Drag your Black Ops 1 game folder into this window, then press Enter.
echo This is the folder you picked as the game path inside Plutonium. It contains
echo a folder called "zone".
set /p "GAME=> "
set "GAME=%GAME:"=%"
if not defined GAME goto :nogame
if not exist "%GAME%\" goto :nogame
if not exist "%GAME%\zone" (
  echo.
  echo That folder has no "zone" folder, so it may not be your Black Ops 1 folder.
  set "GO="
  set /p "GO=Install here anyway? Type Y or N: "
  if /i not "%GO%"=="Y" goto :nogame
)

:havegame
echo.
echo Installing into: %GAME%
echo Close Black Ops 1 first if it is running.
echo.

if exist "%GAME%\GEMFX" (
  if exist "%GAME%\GEMFX_old" goto :oldexists
  echo Found an existing GEMFX folder. Renaming it to GEMFX_old.
  ren "%GAME%\GEMFX" GEMFX_old
  if errorlevel 1 goto :fail
)

if exist "%GAME%\d3d9.dll" (
  if exist "%GAME%\d3d9.dll.old" (
    echo A d3d9.dll.old already exists, so the current d3d9.dll will be replaced without a backup.
  ) else (
    echo Found an existing d3d9.dll. Renaming it to d3d9.dll.old.
    ren "%GAME%\d3d9.dll" d3d9.dll.old
    if errorlevel 1 goto :fail
  )
)

echo Copying GemFX, this can take a minute...
robocopy "%~dp0GemFX" "%GAME%" /E /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 goto :fail

if not exist "%GAME%\d3d9.dll" goto :fail
if not exist "%GAME%\GEMFX\Presets\current\GEMFX_settings.cfg" goto :fail

echo.
echo ==================================================
echo   Done.
echo   1. Make sure ct5.dll is in your Plutonium plugins folder.
echo   2. Start Black Ops 1 Zombies through Plutonium.
echo   3. Press F9 and open the Graphics tab.
echo.
echo   GemFX's own toggle key is set to F24 so it does not clash with F9.
echo   Use the "GemFX effects on" box in the Graphics tab instead.
echo ==================================================
pause
exit /b 0

:tryfolder
if defined GAME exit /b 0
if exist "%~1\zone" set "GAME=%~1"
exit /b 0

:nopayload
echo ERROR: the GemFX folder is missing from next to this file.
echo Extract the whole zip first, then run this again.
pause
exit /b 1

:nogame
echo.
echo That is not a valid folder. Run the installer again.
pause
exit /b 1

:oldexists
echo.
echo A folder named GEMFX_old already exists in your game folder.
echo Move or delete it, then run this installer again.
pause
exit /b 1

:fail
echo.
echo Something went wrong while copying files. Close Black Ops 1 and try again.
pause
exit /b 1
