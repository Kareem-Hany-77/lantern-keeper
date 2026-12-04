@echo off
setlocal
set "ROOT=%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set VS=%%i
call "%VS%\VC\Auxiliary\Build\vcvars32.bat" >nul
cd /d "%ROOT%"
taskkill /F /IM lantern_keeper.exe >nul 2>&1
cl /nologo /EHsc /Zi /FS /I "%ROOT%include" *.cpp /Fe"lantern_keeper.exe" /link /LIBPATH:"%ROOT%lib"