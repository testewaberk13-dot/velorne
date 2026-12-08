# DR-02 — NÉRAGOR, LE FLÉAU DES ABYSSES

**Langage de combat :** la **profondeur**. La fosse a trois anneaux de profondeur. Plus on descend, plus la pression écrase et plus Néragor est chez lui. Le joueur doit choisir à chaque instant entre descendre pour frapper et remonter pour respirer.

**Introduction (PROPOSITION v1.2) :** l'Archipel est sous une tempête. Dans la fosse, l'eau est noire et calme. Un chapelet de bulles monte au centre, puis Néragor émerge à moitié, la tête au ras de l'eau. Il tourne autour des arches sans s'arrêter, comme s'il cherchait quelque chose qu'il a perdu. C'est sa folie. Il plonge.

## Mécanique signature : les trois profondeurs (PROPOSITION v1.2, À ARBITRER)

| Anneau | Pression | Ce qu'il permet |
|---|---|---|
| **Haut** | Aucune | Le joueur est en sécurité, mais loin de lui |
| **Moyen** | La pression monte lentement, par paliers | Le joueur peut l'atteindre |
| **Bas** | La pression monte vite | Il est au contact, la fenêtre de punition est maximale |

- **Signal de pression :** le bord de l'écran se resserre et le son devient sourd. Ce n'est jamais un compte à rebours caché.
- **Cavités de décompression** (v0.2) : la pression y retombe.
- **Néragor plongé** (document des dragons) : il encaisse 30 % des dégâts, jamais zéro. Il surgit sous la position annoncée.

**Recentrage de DR-02-P01 :** la « Pression des profondeurs » n'est plus un cercle autour du joueur, qui faisait doublon avec Skald. C'est **la pression de l'anneau où se trouve le joueur**, accélérée par Néragor (voir D0.4).

Implémentation : une profondeur par zone (donnée de l'arène), une jauge de pression du joueur, des seuils d'effet (ralentissement léger, puis dégâts périodiques faibles), et une remise à zéro dans les cavités et l'anneau haut.

## Patterns

### DR-02-P01 — Pression des profondeurs *(recentré)*
1. **Identité :** il grogne, et la pression de l'anneau du joueur monte d'un coup.
2. **Déclenchement :** joueur dans l'anneau moyen ou bas depuis longtemps.
3. **Comportement :** grondement grave, puis trois paliers rapides de pression (v0.2 : trois étapes).
4. **Télégraphie :** le grondement grave, et le bord d'écran qui se resserre par paliers.
5. **Zone :** l'anneau entier où se trouve le joueur.
6. **Conséquences :** au troisième palier, dégâts élevés.
7. **Contre-jeu :** remonter d'un anneau, ou gagner une cavité avant le troisième palier (v0.2).
8. **Variantes :** dans l'anneau bas, les paliers sont plus rapprochés.
9. **Enchaînements :** dernier temps de P10.
10. **Implémentation UE5 :** accélération de la jauge de pression du joueur, en trois paliers.

### DR-02-P02 — Courants contraires
1. **Identité :** deux couloirs d'eau opposés.
2. **Déclenchement :** milieu de cycle.
3. **Comportement :** deux couloirs, dans une direction stable (v0.2).
4. **Télégraphie :** des particules (v0.2).
5. **Zone :** deux bandes de courant.
6. **Conséquences :** poussée plus faible que la marche (règle commune).
7. **Contre-jeu :** utiliser le courant favorable pour **descendre vite** vers lui, ou se mettre derrière une arche (v0.2).
8. **Variantes :** un courant mène toujours vers un anneau plus haut. C'est la sortie.
9. **Enchaînements :** premier temps de P10.
10. **Implémentation UE5 :** volumes de force.

### DR-02-P03 — Morsure abyssale
1. **Identité :** il replie son corps et charge en ligne, les bulles alignées sur l'axe.
2. **Déclenchement :** joueur dans le même anneau que lui.
3. **Comportement :** repli, puis charge en ligne droite (v0.2).
4. **Télégraphie :** les bulles alignées. Annonce jaune : la morsure est parable (document des dragons).
5. **Zone :** ligne.
6. **Conséquences :** dégâts très élevés.
7. **Contre-jeu :** esquive perpendiculaire ou parade, puis punir la tête engagée (v0.2).
8. **Variantes :** dans l'anneau bas, la tête reste plus longtemps engagée. C'est la récompense de la prise de risque.
9. **Enchaînements :** troisième temps de P10.
10. **Implémentation UE5 :** charge figée.

### DR-02-P04 — Fouet de queue
1. **Identité :** la queue se courbe à l'opposé, puis un grand arc arrière.
2. **Déclenchement :** joueur derrière ou sur les flancs.
3. **Comportement :** queue courbée, puis grand arc (v0.2).
4. **Télégraphie :** la courbure. Annonce bleue.
5. **Zone :** arc arrière et flancs (document des dragons).
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** passer devant la tête, ou sortir de l'arc (v0.2).
8. **Variantes :** aucune.
9. **Enchaînements :** répond au contournement.
10. **Implémentation UE5 :** volume `arc`.

### DR-02-P05 — Voile des profondeurs
1. **Identité :** il disparaît dans l'eau sombre.
2. **Déclenchement :** après avoir subi une fenêtre de punition.
3. **Comportement :** disparition. Un chapelet de bulles et un son indiquent sa position (v0.2).
4. **Télégraphie :** les bulles, et un son directionnel.
5. **Zone :** aucune pendant le voile.
6. **Conséquences :** il encaisse 30 %, jamais d'invincibilité.
7. **Contre-jeu :** suivre les indices, puis esquiver au dernier signal (v0.2).
8. **Variantes :** c'est la « Plongée » du document des dragons.
9. **Enchaînements :** deuxième temps de P10.
10. **Implémentation UE5 :** état `Plonge` avec un multiplicateur de dégâts de 0,3. Bulles émises le long de sa trajectoire.

### DR-02-P06 — Puits de pression
1. **Identité :** il tourne sur lui-même et crée un tourbillon qui attire vers le centre.
2. **Déclenchement :** phase III.
3. **Comportement :** vortex qui attire lentement (v0.2).
4. **Télégraphie :** la spirale à la surface.
5. **Zone :** le centre est dangereux.
6. **Conséquences :** attraction plus faible que la marche (règle commune).
7. **Contre-jeu :** marcher à contre-courant en diagonale, ou s'ancrer à une arche (v0.2 et document des dragons).
8. **Variantes :** c'est le « Tourbillon » du document des dragons. Il est **fixe**, ce qui le distingue du vortex dérivant de Skald.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** force centripète bornée.

### DR-02-P07 — Éperons de fond
1. **Identité :** un choc au fond, et trois éperons surgissent en ligne.
2. **Déclenchement :** joueur dans l'anneau bas.
3. **Comportement :** trois éperons sur une ligne dessinée par les fissures et les bulles (v0.2).
4. **Télégraphie :** fissures et bulles.
5. **Zone :** ligne.
6. **Conséquences :** dégâts élevés. Les éperons deviennent un couvert (v0.2).
7. **Contre-jeu :** sortir de la ligne.
8. **Variantes :** un éperon sert d'ancrage contre P06.
9. **Enchaînements :** prépare P06.
10. **Implémentation UE5 :** acteurs éperons persistants, qui servent d'ancres.

### DR-02-P08 — Chasse verticale
1. **Identité :** il passe sous l'arène et remonte dans un puits.
2. **Déclenchement :** joueur immobile.
3. **Comportement :** passage sous l'arène, puis remontée dans un puits marqué (v0.2).
4. **Télégraphie :** la colonne de bulles. Annonce rouge.
5. **Zone :** le puits.
6. **Conséquences :** dégâts très élevés.
7. **Contre-jeu :** quitter le puits, puis punir la sortie (v0.2).
8. **Variantes :** « surgit sous la position annoncée » (document des dragons).
9. **Enchaînements :** après P05.
10. **Implémentation UE5 :** volume `cercle` différé.

### DR-02-P09 — Noyade du silence
1. **Identité :** le son tombe, trois impulsions de lumière, puis il remonte depuis un angle marqué par un courant inversé.
2. **Déclenchement :** phase III.
3. **Comportement :** son coupé, trois impulsions, puis remontée (v0.2).
4. **Télégraphie :** le courant inversé. L'angle est verrouillé avant la disparition (v0.2).
5. **Zone :** ligne de remontée.
6. **Conséquences :** dégâts très élevés.
7. **Contre-jeu :** lire le courant inversé (v0.2).
8. **Variantes :** il finit par un moment de lucidité (D0.3).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** angle verrouillé au départ.

### DR-02-P10 — Fléau des abysses
1. **Identité :** courant, voile, morsure, pression.
2. **Déclenchement :** phase III.
3. **Comportement :** P02, P05, P03, puis P01 (v0.2).
4. **Télégraphie :** ordre fixe.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** garder une arche pour la morsure, puis punir après la pression (v0.2).
8. **Variantes :** aucune.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## Structure

- **I (100–66 %) :** P02, P03, P04, P07. La pression est lente. Le joueur apprend les anneaux.
- **II (66–33 %) :** P01, P05, P08, plus la Marée du document des dragons (trois vagues en anneau avec un creux entre chacune, proposée comme variante de P02).
- **III (33–0 %) :** P06, P09, P10, et des moments de lucidité.

**Fin (canon) :** il remonte à la surface et s'immobilise. Il reprend ses esprits, se retire et remercie (texte à écrire par la narration). **Conséquence :** moins de tempêtes dans l'Archipel. **Condition du seuil :** Néragor vaincu (validé).

**À ARBITRER :**
- les trois profondeurs ;
- P01 recentré ;
- la Marée comme variante de P02.
