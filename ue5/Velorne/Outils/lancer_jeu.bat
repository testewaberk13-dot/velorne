@echo off
chcp 65001 >nul
REM Velorne - lance le jeu seul (sans l'interface de l'editeur) : bien plus leger pour une carte graphique integree.
setlocal
set "UE=%USERPROFILE%\Epic Games\UE_5.0"
if not exist "%UE%\Engine\Binaries\Win64\UnrealEditor.exe" set "UE=C:\Program Files\Epic Games\UE_5.0"
if not "%~1"=="" set "UE=%~1"
set "PROJET=%~dp0..\Velorne.uproject"
if not exist "%UE%\Engine\Binaries\Win64\UnrealEditor.exe" (
  echo Unreal Engine 5.0 introuvable dans "%UE%".
  pause & exit /b 1
)
echo Lancement du jeu en Direct3D 12 (plein ecran 1366x768, Alt+Entree pour repasser en fenetre)... Si ca plante, le journal est dans Saved\Logs\Velorne.log
"%UE%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJET%" -game -fullscreen -ResX=1366 -ResY=768 -dx12 -nosplash -log
