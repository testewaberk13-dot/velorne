@echo off
REM Velorne - a lancer sur l'ordinateur de test. La premiere fois, installe les composants Microsoft si besoin.
cd /d "%~dp0"
if exist "Engine\Extras\Redist\en-us\UEPrereqSetup_x64.exe" if not exist "prerequis_installes.txt" (
  echo Installation des composants necessaires (une seule fois)...
  "Engine\Extras\Redist\en-us\UEPrereqSetup_x64.exe" /quiet && echo ok> "prerequis_installes.txt"
)
start "" "Velorne.exe" -windowed -ResX=1600 -ResY=900 -log
echo Le jeu demarre. Apres le test, rapporte le dossier "Velorne\Saved\Logs" (et "Velorne\Saved\Crashes" s'il existe)
echo et pose-le dans VelorneUE\Retours sur ton portable : Claude lira les journaux.
pause
