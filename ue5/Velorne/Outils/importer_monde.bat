@echo off
chcp 65001 >nul
REM Vélorne — importe le monde (objets des régions, sols, décors) dans le projet, sans ouvrir l'éditeur.
setlocal
set "UE=C:\Program Files\Epic Games\UE_5.0"
if exist "%USERPROFILE%\Epic Games\UE_5.0\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" set "UE=%USERPROFILE%\Epic Games\UE_5.0"
if not "%~1"=="" if not "%~1"=="nopause" set "UE=%~1"
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%~dp0..\Velorne.uproject" -run=pythonscript -script="%~dp0importer_monde.py" -unattended -nosplash -log > "%~dp0import_monde.log" 2>&1
findstr /C:"[Velorne]" "%~dp0import_monde.log"
if not "%1"=="nopause" pause
