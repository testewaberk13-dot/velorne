#!/bin/bash
# Velorne (Mac) - variables communes. Ne pas lancer seul.
RACINE="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PROJET="$RACINE/Velorne.uproject"
UE=""
for c in "/Users/Shared/Epic Games/UE_5.0" "$HOME/Epic Games/UE_5.0" "/Applications/Epic Games/UE_5.0"; do
  [ -x "$c/Engine/Build/BatchFiles/Mac/Build.sh" ] && UE="$c" && break
done
[ -n "$1" ] && [ -d "$1" ] && UE="$1"
if [ -z "$UE" ]; then
  echo "Unreal Engine 5.0 introuvable."
  echo "Installe-le avec Epic Games Launcher (version 5.0.3), ou donne son dossier :"
  echo "  ./compiler.command \"/chemin/vers/UE_5.0\""
  read -n 1 -s -r -p "Appuie sur une touche pour fermer."; exit 1
fi
if ! xcode-select -p >/dev/null 2>&1; then
  echo "Xcode n'est pas installe (necessaire pour compiler). Installe-le depuis l'App Store, ouvre-le une fois, puis relance."
  read -n 1 -s -r -p "Appuie sur une touche pour fermer."; exit 1
fi
EDITEUR="$UE/Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
EDITEUR_CMD="$UE/Engine/Binaries/Mac/UnrealEditor-Cmd"
[ -x "$EDITEUR_CMD" ] || EDITEUR_CMD="$EDITEUR"
