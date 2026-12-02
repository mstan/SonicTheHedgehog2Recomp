@echo off
REM Thin title inputs; MinGW build policy belongs to the engine.
python "%~dp0segagenesisrecomp\tools\build_title.py" --title "%~dp0." --rom "%~dp0game\sonic2.bin" --prefix sonic2 --target SonicTheHedgehog2Recomp --build-dir "%~dp0build-release" --profile release
exit /b %errorlevel%
