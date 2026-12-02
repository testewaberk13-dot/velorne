# P11-O — Océan : rapport

Branche : `godot/p11-ocean`, créée depuis `godot/p10-mines`. Rien n'a été fusionné dans `main`.

| Sous-phase | Fait | Statut |
|---|---|---|
| O-1 Surface et navigation | `OceanSurface.get_height` déterministe (3 ondes, vent, tempête) ; bateau avec poussée, gouvernail, inertie, tangage et roulis, vitesse limitée par le vent ; pontons aux ports ; récifs ; retour au dernier port | programmé, testé |
| O-2 Transition | états SURFACE_SWIM, DIVING, UNDERWATER_IDLE, SURFACING ; plongée sur les points à bulles ; nage 3D (haut, bas, vitesse réduite) ; sauvegarde de la position, de la profondeur, de l'air et du bateau | programmé, testé |
| O-3 Vue sous-marine | brouillard par zone (4 profils du prompt), saturation, plan de surface ; rayons, caustiques et particules calculés mais pas dessinés | partiel |
| O-4 Souffle et pression | air 45 s, effort, poches d'air, Fiole de Poix, remontée forcée sans mort instantanée, pression, assistance | programmé, testé |
| O-5 Contenu | 9 sites (Cimetière des Coques, Fanal Mort, Brèche, Jardins de Corail, Forêt d'Algues, Palais Englouti, Dessous de la Banquise, Cimetière des Baleines, Fosse du Fjord), poches d'air, récompenses, Lame de Marée Noire à la Brèche | programmé, testé ; volumes en boîtes provisoires |
| O-6 Combat et dangers | événements marins (tempête, monstre, abordage de nuit) hors port ; grappin du Harpon | programmé, testé |
| O-7 Monde vivant | navires de PNJ et quêtes marines | **non fait** |
| O-8 Qualité | 4 niveaux (haute, standard, basse, test léger) | programmé, testé |

Moteur de rendu : Forward+ pour le bureau ; captures en Compatibility (OpenGL logiciel, sans GPU). Le brouillard est le repli commun.

Tests : 9 tests dans `test_p11o_ocean.gd` ; suite complète dans le rapport final.

CHOIX 80 à 84.
