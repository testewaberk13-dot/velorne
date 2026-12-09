@echo off
chcp 65001 >nul
REM Velorne - prepare a l'avance les maillages et les shaders du projet (cache DDC), une fois apres chaque import.
REM Sans cela, le jeu lance sans cuisson les prepare pendant la partie : images bloquees et plantage DXGI HUNG
REM sur la carte Intel HD 520. Les passages suivants sont rapides (seul ce qui a change est reconstruit).
setlocal
set "UE=%USERPROFILE%\Epic Games\UE_5.0"
if not exist "%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" set "UE=C:\Program Files\Epic Games\UE_5.0"
set "PROJET=%~dp0..\Velorne.uproject"
if not exist "%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" (
  echo Unreal Engine 5.0 introuvable dans "%UE%".
  if not "%~1"=="nopause" pause
  exit /b 1
)
echo Preparation du cache (la premiere fois : 10 a 40 minutes)...
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJET%" -run=DerivedDataCache -fill -projectonly -unattended -nopause -log="Velorne-preparation.log"
if errorlevel 1 (echo Preparation terminee avec des avertissements : voir Saved\Logs\Velorne-preparation.log) else (echo Preparation terminee.)
if not "%~1"=="nopause" pause
