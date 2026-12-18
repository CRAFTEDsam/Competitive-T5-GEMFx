@echo off
setlocal EnableExtensions
title ct5 - GemFX installer
echo ==================================================
echo   ct5 - GemFX installer
echo ==================================================
echo.
echo This installs the ct5 plugin (if it is included) and GemFX (graphics effects).
echo It does not change any game files. Your GemFX presets are kept.
echo.

if not exist "%~dp0GemFX\d3d9.dll" goto :nopayload
if not exist "%~dp0GemFX\GEMFX\" goto :nopayload

rem ---------------------------------------------------------------- ct5.dll
set "PLUG=%LocalAppData%\Plutonium-oldstable\plugins"
if not exist "%~dp0ct5.dll" goto :noct5
echo STEP 1 - ct5 plugin
echo   ct5.dll will be copied to:
echo   %PLUG%
set "OK="
set /p "OK=Install ct5.dll there? Type Y or N: "
if /i not "%OK%"=="Y" goto :skipct5
if not exist "%PLUG%" mkdir "%PLUG%"
if exist "%PLUG%\ct5.dll" if not exist "%PLUG%\ct5.dll.old" copy /Y "%PLUG%\ct5.dll" "%PLUG%\ct5.dll.old" >nul
copy /Y "%~dp0ct5.dll" "%PLUG%\ct5.dll" >nul
if errorlevel 1 goto :fail
echo   ct5.dll installed.
goto :afterct5
:noct5
echo STEP 1 - ct5 plugin
echo   ct5.dll is not included in this download, so only GemFX will be installed.
echo   Put ct5.dll in %PLUG% yourself.
goto :afterct5
:skipct5
echo   Skipped ct5.dll.
:afterct5
echo.

rem ---------------------------------------------------------------- game folder
echo STEP 2 - GemFX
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

rem An existing GEMFX folder means d3d9.dll is already GemFX's own, so it is simply updated.
rem Without one, a d3d9.dll belongs to something else (ReShade, for example): keep it as d3d9.dll.old.
if exist "%GAME%\GEMFX\" goto :update
if not exist "%GAME%\d3d9.dll" goto :copy
if exist "%GAME%\d3d9.dll.old" goto :copy
echo Found a different d3d9.dll. Renaming it to d3d9.dll.old.
ren "%GAME%\d3d9.dll" d3d9.dll.old
if errorlevel 1 goto :fail
goto :copy

:update
echo GemFX is already installed here, so it will be updated.
if not exist "%GAME%\GEMFX\Presets\" goto :copy
echo Saving a copy of your presets to GEMFX_Presets_saved ...
robocopy "%GAME%\GEMFX\Presets" "%GAME%\GEMFX_Presets_saved" /E /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 goto :fail

:copy
echo Copying GemFX, this can take a minute...
rem Everything except the presets: new and changed files replace old ones.
robocopy "%~dp0GemFX" "%GAME%" /E /XD Presets /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 goto :fail
rem Presets: only files that are not there yet are added. Existing presets and your
rem current settings are never overwritten.
robocopy "%~dp0GemFX\GEMFX\Presets" "%GAME%\GEMFX\Presets" /E /XC /XN /XO /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 goto :fail

if not exist "%GAME%\d3d9.dll" goto :fail
if not exist "%GAME%\GEMFX\Presets\current\GEMFX_settings.cfg" goto :fail

echo.
echo ==================================================
echo   Done.
echo   Start Black Ops 1 Zombies through Plutonium, press F9 and open Graphics.
echo.
echo   Your existing GemFX presets and current settings were kept. If GemFX's own
echo   toggle key is still F9, the Graphics tab will offer a button to move it to
echo   F24 so it does not clash with the ct5 menu.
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

:fail
echo.
echo Something went wrong while copying files. Close Black Ops 1 and try again.
pause
exit /b 1
