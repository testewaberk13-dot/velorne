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
echo [0/2] Fermeture de l'editeur et du jeu s'ils sont ouverts (sinon Unreal refuse de compiler)...
set "OUVERT="
for %%P in (UnrealEditor.exe UnrealEditor-Cmd.exe Velorne.exe Velorne-Win64-Shipping.exe LiveCodingConsole.exe) do (
  tasklist /FI "IMAGENAME eq %%P" 2>nul | find /I "%%P" >nul && set "OUVERT=1"
)
if defined OUVERT (
  echo   L'editeur ou le jeu est ouvert : il va etre ferme. Enregistre ton travail dans les 10 secondes.
  timeout /t 10 >nul
  for %%P in (UnrealEditor.exe Velorne.exe Velorne-Win64-Shipping.exe) do taskkill /IM %%P >nul 2>&1
  timeout /t 15 >nul
  for %%P in (UnrealEditor.exe UnrealEditor-Cmd.exe Velorne.exe Velorne-Win64-Shipping.exe LiveCodingConsole.exe) do taskkill /F /IM %%P >nul 2>&1
  timeout /t 2 >nul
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
if exist "%~dp0..\Saved\Logs\Velorne.log" findstr /C:"Test Completed" /C:"Result={Fail" /C:"Result={Success" "%~dp0..\Saved\Logs\Velorne.log"
echo.
echo Termine. Journaux : Outils\compilation.log et Outils\tests.log
if not "%1"=="nopause" pause
