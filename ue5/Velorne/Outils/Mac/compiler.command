#!/bin/bash
# Velorne (Mac) - compile le projet puis lance les tests automatiques.
# Journaux : Outils/compilation_mac.log et Outils/tests_mac.log (a renvoyer a Claude en cas de probleme).
cd "$(dirname "$0")"; source ./_commun.sh "$1"
LOGS="$RACINE/Outils"
echo "[1/2] Compilation (la premiere fois : longue)..."
"$UE/Engine/Build/BatchFiles/Mac/Build.sh" VelorneEditor Mac Development -Project="$PROJET" -WaitMutex > "$LOGS/compilation_mac.log" 2>&1
if [ $? -ne 0 ]; then echo "ECHEC de la compilation : voir Outils/compilation_mac.log"; read -n 1 -s -r -p "Touche pour fermer."; exit 1; fi
echo "Compilation reussie."
echo "[2/2] Tests automatiques..."
"$EDITEUR_CMD" "$PROJET" -ExecCmds="Automation RunTests Velorne; Quit" -unattended -nullrhi -nosplash -nopause -log > "$LOGS/tests_mac.log" 2>&1
grep -E "Test Completed|Result=\{Fail" "$LOGS/tests_mac.log"
echo; echo "Termine. Journaux : Outils/compilation_mac.log et Outils/tests_mac.log"
read -n 1 -s -r -p "Touche pour fermer."
