@echo off
chcp 65001 >nul
cd /d "%~dp0.."
echo === Velorne : installation complete ===
echo [0/3] Decompression du monde (archives)...
for %%A in (Monde_Kits Monde_Regions_1 Monde_Regions_2) do if exist "Archives\%%A.zip" powershell -NoProfile -Command "Expand-Archive -Force -LiteralPath 'Archives\%%A.zip' -DestinationPath 'Ressources'"
if exist "Archives\Donnees_Regions.zip" powershell -NoProfile -Command "Expand-Archive -Force -LiteralPath 'Archives\Donnees_Regions.zip' -DestinationPath 'Content\Data\monde'"
echo [1/3] Compilation et tests...
call "%~dp0compiler_et_tester.bat" nopause
echo [2/3] Import du monde (objets, sols, decors) : peut prendre 15 a 40 minutes la premiere fois...
call "%~dp0importer_monde.bat" nopause
echo [3/3] Preparation des maillages et des shaders (evite les blocages et le plantage de la carte graphique en jeu)...
call "%~dp0preparer_jeu.bat" nopause
echo.
echo Termine. Ouvre Velorne.uproject puis clique sur Play.
pause
