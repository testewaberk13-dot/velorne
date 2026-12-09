@echo off
chcp 65001 >nul
REM Velorne - fabrique une version jouable autonome (Velorne.exe) a copier sur un autre ordinateur pour tester.
REM L'autre ordinateur n'a besoin ni d'Unreal ni de Visual Studio. Rien n'est affiche pendant la fabrication
REM (pas de rendu) : sans risque pour la carte graphique de ce portable. Duree : 20 a 60 minutes la premiere fois.
setlocal
set "UE=%USERPROFILE%\Epic Games\UE_5.0"
if not exist "%UE%\Engine\Build\BatchFiles\RunUAT.bat" set "UE=C:\Program Files\Epic Games\UE_5.0"
set "PROJET=%~dp0..\Velorne.uproject"
set "SORTIE=%~dp0..\Jeu_a_copier"
if not exist "%UE%\Engine\Build\BatchFiles\RunUAT.bat" (
  echo Unreal Engine 5.0 introuvable dans "%UE%".
  pause & exit /b 1
)
echo Fabrication de la version autonome dans "%SORTIE%"...
call "%UE%\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="%PROJET%" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -prereqs -archive -archivedirectory="%SORTIE%" -utf8output > "%~dp0empaquetage.log" 2>&1
if errorlevel 1 (
  echo ECHEC : voir Outils\empaquetage.log
) else (
  echo Termine. Copie le dossier "Jeu_a_copier\Windows" sur l'autre ordinateur, puis lance "Lancer Velorne.bat" dedans.
  copy /Y "%~dp0modele_lancer_autre_pc.bat" "%SORTIE%\Windows\Lancer Velorne.bat" >nul
)
pause
