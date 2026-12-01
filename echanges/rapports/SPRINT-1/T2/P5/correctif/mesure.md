# P5 — correctif : délai d'apparition des blocs quand l'image est lente

Saut de 100 m vers l'est (Désert d'Arkhan), sans reconstruction forcée ; temps jusqu'à ce que le nombre d'objets du décor ne change plus (rendu logiciel, ~1 image/s) :

| Version | Secondes jusqu'à décor complet | Objets à la fin |
|---|---|---|
| Avant P5 (nr_P1, construction d'un bloc d'un coup) | 2,6 | 7 115 |
| P5 d'origine (budget fixe 3 ms) | 7,1 | 7 145 |
| P5 corrigé (budget 3 ms, porté à 15 % de la durée de l'image si elle est lente, 30 ms au plus) | 2,8 | 7 145 |

Le P5 d'origine ralentissait l'arrivée des blocs sur un appareil lent (régression introduite par P5, corrigée ici).
L'écart 7 115 / 7 145 vient des personnages présents à l'instant de la mesure (objets simples comptés), pas du décor.
