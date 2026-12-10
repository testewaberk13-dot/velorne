#!/bin/bash
# Velorne (Mac) - prepare a l'avance maillages et shaders (cache), une fois apres chaque import. Premiere fois : 10 a 40 minutes.
cd "$(dirname "$0")"; source ./_commun.sh "$1"
"$EDITEUR_CMD" "$PROJET" -run=DerivedDataCache -fill -projectonly -unattended -nopause -log="Velorne-preparation-mac.log"
read -n 1 -s -r -p "Termine. Touche pour fermer."
