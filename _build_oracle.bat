@echo off
REM Compatibility entry point: the reference is a separate named LLE build.
python "%~dp0segagenesisrecomp\tools\build_title.py" --title "%~dp0." --rom "%~dp0game\sonic2.bin" --prefix sonic2 --target SonicTheHedgehog2Recomp --build-dir "%~dp0build-lle" --profile quick --execution lle
exit /b %errorlevel%
