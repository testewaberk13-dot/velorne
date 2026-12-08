@echo off
chcp 65001 >nul
REM Vélorne — compile le projet Unreal et lance les tests automatiques.
REM Résultats : Outils\compilation.log et Outils\tests.log (à renvoyer à Claude en cas de problème).
setlocal
set "UE=C:\Program Files\Epic Games\UE_5.0"
if exist "%USERPROFILE%\Epic Games\UE_5.0\Engine\Build\BatchFiles\Build.bat" set "UE=%USERPROFILE%\Epic Games\UE_5.0"
if not "%~1"=="" if not "%~1"=="nopause" set "UE=%~1"
set "PROJET=%~dp0..\Velorne.uproject"
if not exist "%UE%\Engine\Build\BatchFiles\Build.bat" (
  echo Unreal Engine 5.0 introuvable dans "%UE%".
  echo Lance ce fichier en donnant le dossier d'Unreal, par exemple :
  echo   compiler_et_tester.bat "D:\Epic Games\UE_5.0"
  pause & exit /b 1
)
echo [1/2] Compilation (peut prendre longtemps sur un portable)...
call "%UE%\Engine\Build\BatchFiles\Build.bat" VelorneEditor Win64 Development -Project="%PROJET%" -WaitMutex > "%~dp0compilation.log" 2>&1
if errorlevel 1 (
  echo ECHEC de la compilation : voir Outils\compilation.log
  pause & exit /b 1
)
echo Compilation reussie.
echo [2/2] Tests automatiques...
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJET%" -ExecCmds="Automation RunTests Velorne; Quit" -unattended -nullrhi -nosplash -nopause -log -ReportExportPath="%~dp0rapport_tests" > "%~dp0tests.log" 2>&1
findstr /C:"Test Completed" /C:"Result={Fail" /C:"Result={Success" "%~dp0tests.log"
echo.
echo Termine. Journaux : Outils\compilation.log et Outils\tests.log
if not "%1"=="nopause" pause
