#!/bin/bash
# Velorne (Mac) - decompresse le monde (archives) puis l'importe dans le projet. Premiere fois : 15 a 40 minutes.
cd "$(dirname "$0")"; source ./_commun.sh "$1"
cd "$RACINE"
for a in Monde_Kits Monde_Regions_1 Monde_Regions_2; do [ -f "Archives/$a.zip" ] && unzip -oq "Archives/$a.zip" -d Ressources; done
[ -f "Archives/Donnees_Regions.zip" ] && unzip -oq "Archives/Donnees_Regions.zip" -d Content/Data/monde
echo "Import du monde..."
"$EDITEUR_CMD" "$PROJET" -run=pythonscript -script="$RACINE/Outils/importer_monde.py" -unattended -nosplash -log > "$RACINE/Outils/import_monde_mac.log" 2>&1
grep "\[Velorne\]" "$RACINE/Outils/import_monde_mac.log"
read -n 1 -s -r -p "Termine. Touche pour fermer."
