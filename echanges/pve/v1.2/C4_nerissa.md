# LOT C — BOSS 016 : NÉRISSA, REINE DES SIRÈNES — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix codes 016-P01 à P10 sont conservés.

**Langage de combat :** le chant, les échos et les marées. Le chant est une **grammaire** : chaque motif de notes annonce un type d'attaque. Les échos sont des **réflexions** du chant sur les falaises de l'amphithéâtre. Les marées changent les terrasses praticables.

**Problème relevé, doublon avec Vaelor (014) et Azhar (011) — VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée :** P03 « Écho leurre » faisait rejouer une attaque connue, avec retard, par une silhouette. C'est le principe de l'Ombre en retard de Vaelor (VAE-06) et des Témoins de sable d'Azhar.

**Proposition :** chez Nérissa, l'écho n'a **pas de corps**. C'est le **son qui rebondit** sur une paroi de l'amphithéâtre et revient d'un point de réflexion visible. Il rejoue donc **ses attaques de chant** (cônes, anneaux), jamais ses attaques physiques. Vaelor garde le double qui rejoue les coups d'épée, Azhar garde les témoins de sable.

**Accessibilité (obligatoire pour ce boss) :** chaque note a un équivalent visuel : rides à la surface de l'eau, couleur de la gorge, notes de lumière sur les falaises. Le combat doit être jouable sans le son.

**Garde-fous (v0.2) :** ne pas révéler ce qui chante dans la conque après sa mort, et ne pas faire de la conque la source de son pouvoir.

## C4.1 Introduction (PROPOSITION v1.2)

L'amphithéâtre côtier est plein d'eau jusqu'à la deuxième terrasse. Nérissa chante, assise sur un rocher au centre, la conque scellée de cire noire contre elle. Le joueur entre : elle s'interrompt au milieu d'une phrase. Le chant revient seul, en écho, depuis la falaise d'en face. C'est le tutoriel muet du combat : **le chant revient d'ailleurs**. Elle plonge, et la marée descend d'un palier.

## C4.2 Mécaniques transverses (PROPOSITION v1.2, À ARBITRER)

**La grammaire du chant** (le principe existe en v0.2 ; il est formalisé ici) :

| Motif | Attaque | Équivalent visuel |
|---|---|---|
| Trois notes **montantes** | Cône (P01) | Gorge qui s'éclaire du bas vers le haut |
| Une note **grave** tenue | Anneaux (P02) | Rides concentriques sur l'eau |
| Deux notes **qui alternent** | Vague de conque (P08) | La conque levée et ses spirales lumineuses |
| **Silence** | Ruée physique (P09) | L'eau s'immobilise (v0.2) |

**Les échos :**
- **trois points de réflexion fixes** sur les falaises, marqués par des niches de coquillages ;
- après une attaque de chant, la niche **la plus proche du joueur** s'allume, puis rejoue la même attaque depuis sa position, avec un retard constant ;
- **un seul écho à la fois** ;
- **contre-jeu :** se placer de façon à ce que la niche active ne vous vise pas. Ou **briser la niche** (attaque lourde ou tir) pour qu'elle ne réfléchisse plus pendant un moment.

**Les marées** (v0.2) : trois paliers, annoncés par les lignes d'algues.
- **Marée haute :** la terrasse basse est sous l'eau. Nérissa y nage vite, et ses attaques de chant sortent de l'eau.
- **Marée basse :** elle est au sol et plus lente. C'est une fenêtre de mêlée (v0.2 : la zone centrale devient une fenêtre).

Implémentation : une table `motif → pattern`. Des niches `Niche_Echo_*` avec des points de vie et un temps de reconstruction. Une variable d'arène `maree` à trois paliers.

## C4.3 Patterns approfondis

### 016-P01 — Chant de commandement

1. **Identité :** trois notes montantes, puis un cône d'onde sonore orienté par son visage.
2. **Déclenchement :** joueur devant elle, à portée moyenne.
3. **Comportement :** trois notes, puis le cône (v0.2).
4. **Télégraphie :** les notes montantes et la gorge qui s'éclaire.
5. **Zone :** cône orienté par le visage.
6. **Conséquences :** dégâts moyens et petit déséquilibre.
7. **Contre-jeu :** sortir de l'axe du visage, ou interrompre le chant (v0.2).
8. **Variantes :** il est suivi d'un écho depuis la niche la plus proche du joueur.
9. **Enchaînements :** premier temps de P10.
10. **Implémentation UE5 :** volume `cone` attaché à l'os `Head`, figé au `Commit`. Événement `echo_demande`.

### 016-P02 — Anneaux de résonance

1. **Identité :** une note grave, et des anneaux qui s'allument du centre vers l'extérieur.
2. **Déclenchement :** joueur proche d'elle.
3. **Comportement :** note grave, puis anneaux concentriques successifs (v0.2).
4. **Télégraphie :** rides sur l'eau.
5. **Zone :** anneaux successifs.
6. **Conséquences :** dégâts moyens par anneau.
7. **Contre-jeu :** franchir le dernier anneau à son apparition (v0.2), ou se tenir entre deux anneaux.
8. **Variantes :** à marée haute, les anneaux restent dans l'eau. Le joueur sur une terrasse sèche n'est pas touché.
9. **Enchaînements :** second temps de P10.
10. **Implémentation UE5 :** volumes `anneau` successifs, filtrés par la hauteur de marée.

**Note anti-doublon :** la cloche de Grisebrume est un **anneau unique, au troisième battement**. Lumenor a une **réaction en chaîne de cristaux**. Nérissa a **plusieurs anneaux successifs**, limités par l'eau.

### 016-P03 — Écho leurre *(recentré, validé le 8 décembre)*

1. **Identité :** le chant revient d'une falaise, comme si une autre sirène chantait.
2. **Déclenchement :** après une attaque de chant, quand une niche est disponible.
3. **Comportement :** la niche la plus proche du joueur s'allume, puis rejoue l'attaque de chant précédente depuis la falaise, après un retard constant (C4.2).
4. **Télégraphie :** la niche s'allume et des coquillages vibrent. Les notes de lumière courent sur la falaise jusqu'à la niche.
5. **Zone :** celle de l'attaque rejouée, depuis la niche.
6. **Conséquences :** celles de l'attaque rejouée.
7. **Contre-jeu :** se placer hors de l'axe de la niche, ou la briser.
8. **Variantes :** **ne rejoue jamais une attaque physique**, et il n'y a pas de silhouette. C'est la différence avec Vaelor et Azhar.
9. **Enchaînements :** il suit P01, P02 et P08.
10. **Implémentation UE5 :** acteur `Niche` qui joue un pattern à distance. Retard constant dans le JSON.

### 016-P04 — Marée montante

1. **Identité :** elle plonge, et l'eau monte d'un palier.
2. **Déclenchement :** joueur sur la terrasse basse depuis longtemps.
3. **Comportement :** plongée, puis montée d'un palier (v0.2).
4. **Télégraphie :** les lignes d'algues indiquent la hauteur (v0.2), et l'eau qui monte par les marches.
5. **Zone :** la terrasse inondée. Elle ralentit, sans dégâts.
6. **Conséquences :** elle passe en mode nage.
7. **Contre-jeu :** monter à la terrasse supérieure (v0.2).
8. **Variantes :** jamais au-delà du palier maximal. Il y a toujours une terrasse sèche.
9. **Enchaînements :** il précède des attaques de chant depuis l'eau.
10. **Implémentation UE5 :** changement de palier de `maree`.

### 016-P05 — Marée retirée

1. **Identité :** l'eau se retire et laisse des rigoles glissantes.
2. **Déclenchement :** marée haute depuis un moment.
3. **Comportement :** retrait, rigoles glissantes au reflux (v0.2).
4. **Télégraphie :** l'eau qui recule et les rigoles qui brillent.
5. **Zone :** les rigoles, avec un léger glissement (sans perte de contrôle).
6. **Conséquences :** elle est au sol, plus lente. La zone centrale devient une fenêtre (v0.2).
7. **Contre-jeu :** éviter les rigoles et attaquer.
8. **Variantes :** c'est la grande fenêtre de mêlée du combat.
9. **Enchaînements :** elle répond souvent par P09.
10. **Implémentation UE5 :** surfaces glissantes temporaires.

### 016-P06 — Cortège des sirènes

1. **Identité :** une sirène chante depuis un balcon.
2. **Déclenchement :** phase 2, aucune sirène active.
3. **Comportement :** la sirène crée un cône secondaire coloré, et Nérissa suspend son propre cône (v0.2).
4. **Télégraphie :** la couleur du cône secondaire est différente de celle de Nérissa.
5. **Zone :** cône depuis le balcon.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** couper la ligne de vue (v0.2), ou éliminer la sirène.
8. **Variantes :** les cônes des sirènes ne produisent pas d'écho. Ainsi, un seul écho à la fois.
9. **Enchaînements :** une seule sirène à la fois.
10. **Implémentation UE5 :** renfort fixe sur un balcon, avec un volume `cone`.

### 016-P07 — Corsaire à la dérive

1. **Identité :** un corsaire lance un filet depuis une passerelle.
2. **Déclenchement :** phase 2, joueur sur une terrasse.
3. **Comportement :** le filet est lancé au sol et reste visible (v0.2).
4. **Télégraphie :** le corsaire fait tourner le filet.
5. **Zone :** cercle de filet.
6. **Conséquences :** ralentissement dans le filet (pas d'immobilisation).
7. **Contre-jeu :** éviter, ou couper le filet.
8. **Variantes :** limité au périmètre (v0.2).
9. **Enchaînements :** combiné avec un cône.
10. **Implémentation UE5 :** zone de ralentissement temporaire.

### 016-P08 — Vague de conque

1. **Identité :** deux notes alternées, la conque levée, puis deux ondes à intervalle constant.
2. **Déclenchement :** joueur à distance.
3. **Comportement :** une onde circulaire part de la conque, puis une seconde (v0.2).
4. **Télégraphie :** la conque levée et ses spirales lumineuses.
5. **Zone :** deux anneaux larges successifs.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sauter la première, puis se replacer dans son sillage (v0.2).
8. **Variantes :** il produit un écho.
9. **Enchaînements :** il peut ouvrir P10.
10. **Implémentation UE5 :** deux volumes `anneau`, avec un intervalle constant.

### 016-P09 — Silence imposé

1. **Identité :** tout se tait. L'eau s'immobilise, puis elle se rue.
2. **Déclenchement :** après une marée retirée, ou quand une niche est brisée. Elle se met en colère.
3. **Comportement :** le son tombe, l'eau se fige, puis ruée physique (v0.2).
4. **Télégraphie :** **le silence lui-même** (son coupé) et l'eau figée, un signal visuel complet.
5. **Zone :** ligne de ruée.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** esquiver la ruée, puis punir sa récupération (v0.2).
8. **Variantes :** aucune attaque de chant ni d'écho pendant le silence.
9. **Enchaînements :** suivi d'une longue récupération.
10. **Implémentation UE5 :** filtre audio global (atténuation), état de l'eau figé, volume `capsule` en ligne.

### 016-P10 — Dernier chant

1. **Identité :** cône, anneau, écho. Puis la conque se tait.
2. **Déclenchement :** phase 3.
3. **Comportement :** cône, anneau et écho s'enchaînent. Après le troisième motif, la conque reste silencieuse (v0.2).
4. **Télégraphie :** la grammaire du chant, dans l'ordre.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** frapper le vrai corps pendant le silence (v0.2).
8. **Variantes :** si toutes les niches sont brisées, l'écho est remplacé par un temps de silence. La fenêtre est donc plus longue.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## C4.4 Structure du combat (phases v0.2 précisées)

- **I, la voix (100–70 %) :** P01, P02, P04, P05, avec des échos lents. Le joueur apprend la grammaire du chant et les marées.
- **II, le cortège (70–35 %) :** P06, P07, P08, P03 complet. Le joueur apprend à briser les niches.
- **III, le dernier chant (35–0 %) :** P09 et P10.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| L'appel et l'écho | P01 → P03 | Se placer hors de la niche | Entre l'original et l'écho |
| Le reflux | P05 → P09 | Profiter, puis esquiver la ruée | Après la ruée |
| La conque | P08 → P03 | Sauter deux fois | Sillage |
| Le silence | P10 | Grammaire complète | Silence final |

**Conclusion (PROPOSITION v1.2) :** Nérissa coule lentement au centre de l'amphithéâtre. Les échos se taisent un à un. La grande conque, scellée de cire noire, continue de chanter seule (source). Ce qui chante n'est pas révélé.

**À ARBITRER :**
- l'écho recentré, sans silhouette ;
- la table des motifs ;
- les niches qu'on peut briser.
