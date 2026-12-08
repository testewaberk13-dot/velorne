@echo off
chcp 65001 >nul
cd /d "%~dp0.."
echo === Velorne : installation complete ===
echo [1/2] Compilation et tests...
call "%~dp0compiler_et_tester.bat" nopause
echo [2/2] Import du monde (objets, sols, decors) : peut prendre 15 a 40 minutes la premiere fois...
call "%~dp0importer_monde.bat" nopause
echo.
echo Termine. Ouvre Velorne.uproject puis clique sur Play.
pause
