@echo off
chcp 65001 >nul
REM Velorne - essais de COMBAT automatiques (le heros se bat seul) : compile, puis lance le jeu 5 fois (environ 12 minutes au total).
REM Ne touche a rien pendant les essais : le jeu s'ouvre et se ferme tout seul. A la fin, dis a Claude : verifie
setlocal
set "UE=C:\Program Files\Epic Games\UE_5.0"
if exist "%USERPROFILE%\Epic Games\UE_5.0\Engine\Build\BatchFiles\Build.bat" set "UE=%USERPROFILE%\Epic Games\UE_5.0"
set "PROJET=%~dp0..\Velorne.uproject"
if not exist "%UE%\Engine\Build\BatchFiles\Build.bat" (
  echo Unreal Engine 5.0 introuvable dans "%UE%".
  pause & exit /b 1
)
echo [1/2] Compilation...
call "%UE%\Engine\Build\BatchFiles\Build.bat" VelorneEditor Win64 Development -Project="%PROJET%" -WaitMutex > "%~dp0compilation.log" 2>&1
if errorlevel 1 (
  echo ECHEC de la compilation : voir Outils\compilation.log
  pause & exit /b 1
)
echo [2/2] Essais du jeu (ne touche a rien)...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0essais_graphiques.ps1" "%UE%" combat
pause
