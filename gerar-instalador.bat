@echo off
cd /d "%~dp0"
cmake -B build -G "Visual Studio 17 2022" -A x64 || goto erro
cmake --build build --config Release || goto erro
set "ISCC=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe"
if not exist "%ISCC%" set "ISCC=%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe"
"%ISCC%" installer\PedalboardPro.iss || goto erro
echo Instalador criado na pasta dist
pause
exit /b 0
:erro
echo Falhou. Copie a mensagem de erro acima.
pause
exit /b 1
