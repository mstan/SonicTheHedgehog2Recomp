@echo off
rem Regenerate through the existing MinGW build tree.
setlocal
set "BUILD_DIR=%~dp0build"
if not "%~1"=="" set "BUILD_DIR=%~f1"
if not exist "%BUILD_DIR%\CMakeCache.txt" (
  echo ERROR: configure a MinGW tree first with the engine tools/build_title.py command.
  exit /b 1
)
cmake --build "%BUILD_DIR%" --target genesisrecomp_generate_sonic2 --parallel 3
exit /b %errorlevel%
