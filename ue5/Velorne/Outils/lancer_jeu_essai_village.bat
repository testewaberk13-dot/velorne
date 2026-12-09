@echo off
chcp 65001 >nul
REM Velorne - essai : ciel detaille retire, mais village de Brumeval affiche. Si ca plante, le village est en cause ;
REM sinon, c'etait le ciel (atmosphere, brouillard, lumiere du ciel).
setlocal
set "UE=%USERPROFILE%\Epic Games\UE_5.0"
if not exist "%UE%\Engine\Binaries\Win64\UnrealEditor.exe" set "UE=C:\Program Files\Epic Games\UE_5.0"
if not "%~1"=="" set "UE=%~1"
set "PROJET=%~dp0..\Velorne.uproject"
if not exist "%UE%\Engine\Binaries\Win64\UnrealEditor.exe" (
  echo Unreal Engine 5.0 introuvable dans "%UE%".
  pause & exit /b 1
)
echo Lancement du jeu en ESSAI (ciel simple, village affiche)... Si ca plante, le journal est dans Saved\Logs\Velorne.log
"%UE%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJET%" -game -windowed -ResX=1280 -ResY=720 -dx11 -nosplash -log -VelorneSecours=1
