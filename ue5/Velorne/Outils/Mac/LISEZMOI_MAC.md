# Vélorne sur Mac (non testé : première version)

Le ThinkPad reste la machine de développement. Le Mac sert à compiler et jouer.

## Une seule fois
1. Installe **Xcode** (App Store), ouvre-le une fois et accepte la licence.
2. Installe **Unreal Engine 5.0.3** avec Epic Games Launcher (version Mac).
3. Copie le dossier du projet (`VelorneUE`) sur le Mac **sans** les dossiers `Intermediate`, `Saved`, `Binaries`, `DerivedDataCache` (clé USB, iCloud ou GitHub, branche `pve/patterns-v1.2`).
4. Dans Terminal : `cd chemin/vers/VelorneUE/Outils/Mac && chmod +x *.command _commun.sh`. Au premier double-clic, macOS peut bloquer le fichier : clic droit → Ouvrir.
5. Double-clique dans l'ordre : `compiler.command` → `importer_monde.command` → `preparer.command`.

## Pour jouer
- `lancer_jeu.command` : qualité maximale (Metal, 1600×900, 60 images/s, ombres et effets rallumés).
- `lancer_jeu_leger.command` : réglages légers du projet, si le max rame.

## Après chaque mise à jour envoyée par Claude
Recopie les fichiers modifiés (ou `git pull`), puis relance `compiler.command`. En cas de souci, renvoie à Claude `Outils/compilation_mac.log`, `Outils/tests_mac.log` ou `Saved/Logs/Velorne.log`.

## Limites connues
- Jamais compilé sur Mac : des erreurs sont possibles au premier essai.
- Unreal 5.0 sur Mac gère mal certaines fonctions avancées (Lumen, Nanite) : le « max » est celui que permet Metal avec ce projet, pas celui d'un gros PC.
- Le jeu garde les réglages de rendu du projet pour l'ombre, l'éclairage global et les réflexions (désactivés pour le ThinkPad) : ils se changent dans `Config/DefaultEngine.ini`.
