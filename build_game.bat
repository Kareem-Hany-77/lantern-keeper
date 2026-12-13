@echo off
setlocal enabledelayedexpansion
set "ROOT=%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
call "%VS%\VC\Auxiliary\Build\vcvars32.bat" >nul
cd /d "%ROOT%"
taskkill /F /IM lantern_keeper.exe >nul 2>&1
if not exist build mkdir build

rem --- include folders: include\ (GLUT), src\, and every folder inside src\ ---
set INC=/I include /I src
for /d /r src %%d in (*) do set INC=!INC! /I "%%d"

rem --- sources: main.cpp + every .cpp anywhere inside src\ ---
set SRC=main.cpp
for /r src %%f in (*.cpp) do set SRC=!SRC! "%%f"

cl /nologo /EHsc /MT /Zi /FS /Fobuild\ /Fdbuild\vc140.pdb !INC! !SRC! /Fe"lantern_keeper.exe" /link /INCREMENTAL:NO /PDB:build\lantern_keeper.pdb /LIBPATH:lib
exit /b %ERRORLEVEL%
