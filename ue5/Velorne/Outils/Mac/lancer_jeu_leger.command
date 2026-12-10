#!/bin/bash
# Velorne (Mac) - lance le jeu avec les reglages legers du projet (comme sur le ThinkPad).
cd "$(dirname "$0")"; source ./_commun.sh "$1"
"$EDITEUR" "$PROJET" -game -windowed -ResX=1280 -ResY=720 -nosplash -log
