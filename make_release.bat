@echo off
setlocal
cd /d "%~dp0"

echo Building the game...
call build_game.bat
if errorlevel 1 (
  echo.
  echo BUILD FAILED - nothing was packaged. Scroll up to see the error.
  pause
  exit /b 1
)

echo Packaging...
if exist release rmdir /s /q release
mkdir release\LanternKeeper
copy /y lantern_keeper.exe release\LanternKeeper\ >nul
copy /y glut32.dll release\LanternKeeper\ >nul
xcopy /e /i /y assets release\LanternKeeper\assets >nul
powershell -NoProfile -Command "Compress-Archive -Path 'release\LanternKeeper' -DestinationPath 'release\LanternKeeper.zip' -Force"

echo.
echo ==========================================================
echo  DONE. Send this file to your team:
echo  %cd%\release\LanternKeeper.zip
echo ==========================================================
pause
