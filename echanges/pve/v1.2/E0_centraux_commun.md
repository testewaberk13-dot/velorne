# LOT E — LES CINQ BOSS CENTRAUX — CONCEPTION APPROFONDIE v1.2

**Base :**
- 006 Malvorak : fiche v0.2 et addendum v0.3 ;
- 014 Vaelor, 017 Séraphel, 018 Nyrathos, 021 Oracle enfoui : fiches v1.0 ;
- audit de cohérence v1.0.

Aucun pattern n'est retiré ni renommé. Ce lot est **séparé des boss régionaux**, conformément à la consigne.

**Note documentaire :** dans le dossier v1.1, l'addendum Malvorak v0.3 apparaît **trois fois à l'identique** (début du dossier 006, puis répété deux fois). Rien n'a été supprimé. Il suffit de garder une seule copie quand le créateur le décide.

## E0.1 Ce qui distingue un boss central

1. **Une règle de combat que le joueur doit comprendre, et pas seulement des attaques à éviter.** Chaque boss central a la sienne, qu'aucun boss régional n'utilise.
2. **Une courbe de maîtrise :** chaque boss central réutilise une compétence apprise chez un boss régional, puis la pousse plus loin.
3. **Une difficulté supérieure, jamais injuste :**
   - au plus deux familles de menace à la fois, trois seulement en tout dernier mouvement ;
   - une fenêtre de punition garantie après chaque séquence complète ;
   - une respiration après chaque grande séquence.
4. **Les mystères sont intouchables.**

| Boss | Règle propre | Compétence apprise chez | Ce qu'il pousse plus loin |
|---|---|---|---|
| Malvorak | **Adaptation aux habitudes** (mémoire longue, exclusive) | Grakhul (lire), Kragh (ne pas répéter) | Le joueur doit **varier** ses réponses |
| Vaelor | **Le duel de postures et l'ombre à retard fixe** | Zahrak (distance, feinte), Grakhul (garde) | Le joueur doit lire **deux temps** : l'original et l'écho |
| Séraphel | **La verticalité et le cadran** | Morne (niveaux), Skald (abris) | Le joueur doit planifier en **trois hauteurs** |
| Nyrathos | **L'écosystème de corruption** (foyers, pulsations) | Grisebrume (interrompre), Durgrim (réseau) | Le joueur doit **choisir quel foyer tuer** |
| Oracle enfoui | **Les trois voix** (Soleil, Croissant, Cercle) | Nérissa (grammaire), Lumenor (lecture de signaux) | Le joueur doit **décoder** quelle voix parle |

## E0.2 Doublons vérifiés avec les lots A à D

- **Malvorak :** sa mémoire longue reste exclusive. Les autres boss qui « observent » (Hrafn, Kragh) ont été limités dans les lots C et A.
- **Vaelor :**
  - l'Ombre en retard (VAE-06) reste exclusive : l'écho de Nérissa a été recentré sur le son (lot C), et les témoins d'Azhar sur le mensonge (lot B) ;
  - **VAE-10** ressemblait à la Fausse reddition de Bralok (BRA-08). Il est **remplacé** par une création nouvelle, le Duel de volonté où l'écho peut blesser son maître (VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée).
- **Séraphel :** les plateformes et la hauteur lui sont propres. Morne a deux niveaux de pont, mais pas de cadran ni de bascule.
- **Nyrathos :** son réseau de racines doit rester distinct des veines de Durgrim. Distinction proposée : Durgrim **propage** ses attaques dans un réseau fixe. Les foyers de Nyrathos **grandissent** et se **reproduisent**.
- **Oracle :** la « Voix du Croissant, mémoire décalée » (ORA-04) rejoue une attaque passée. La distinction avec Vaelor est fixée plus bas.

## E0.3 Implémentation UE5 commune aux boss centraux

- Ils utilisent le cadre commun (IV.1).
- Leur règle propre fait l'objet d'un **module séparé**, testé seul dans le noyau :
  - `LectureSouverain` pour Malvorak ;
  - `OmbreRetard` pour Vaelor ;
  - `Cadran` pour Séraphel ;
  - `Foyers` pour Nyrathos ;
  - `TroisVoix` pour l'Oracle.
- **Prototype vertical :** l'audit v1.0 recommande de prototyper **un seul** boss central avant les quatre autres. Ce sera **Vaelor** (DÉCIDÉ (créateur, 8 décembre 2026, carte blanche) :), parce que son module (ombre à retard fixe) est le plus simple à tester de façon déterministe et réutilise le plus d'outils du joueur déjà portés.
