# P1-08 — Les 7 styles d'armes

Statut : **programmé et testé** (GUT + captures en rendu réel). Rythmes, fenêtres, garde et esquive = paramètres de test.

## Livré (`scripts/phase1/weapon_style_system.gd`, `p1_arrow.gd`)
- **Données du jeu** : fiches `WeaponStyleData` (combos, angle, technique) et arme de départ de chaque style (`ItemData` : dégâts, vitesse, portée, critique), toutes tirées de jeu3d gelé.
- **Règles de frappe de jeu3d** (`doAttackHit`) :
  - portée = portée de l'arme (× 1,4 en lourde) + 8 px ;
  - demi-angle du style (π en lourde, 0,6 pour la lance) ;
  - recul 110 (bouclier 220, faux 150, lourde 260) ;
  - étourdissement 0,35 s (bouclier et lourdes) ;
  - lourde × (1,6 + charge × 1,4) ;
  - flèches à 330 px/s pendant 0,9 s, tir chargé perforant à 420 px/s.

| Style | Combo | Coup | Allonge | Identité |
|---|---|---|---|---|
| Katana | 3 coupes | 0,30 s | 1,44 m | rapide ; **lourde = ruée « iai »** de 4 m, invulnérable, qui tranche tout sur le trajet |
| Épée | 3 coups | 0,42 s | 1,38 m | polyvalente ; **synergie Feu « Lame ardente »** : la lourde enflamme (3 mana) |
| Arc | tir | 0,45 s | ~9,3 m | à distance ; le tir chargé traverse les cibles ; pas de parade |
| Faux | 2 balayages | 0,61 s | 1,62 m | très large (demi-angle 1,75) ; repousse fort |
| Bouclier | 2 coups | 0,45 s | 1,19 m | étourdit à chaque coup ; **garde × 0,15**, parade plus longue (0,3 s) |
| Dagues | 4 coups | 0,19 s | 1,06 m | très rapides, 15 % de critique, **esquive à moitié prix** |
| Lance | 3 estocs | 0,53 s | 1,88 m | grande allonge, angle étroit |

- **Combos enchaînés** : mémoire tampon pendant la seconde moitié d'un coup ; fenêtre de 0,6 s pour enchaîner, sinon retour au premier coup.
- **Commandes** : clic gauche / X coup léger, R / Y coup lourd, T / RB changer d'arme. Le HUD affiche l'arme et le coup du combo.
- **Avec la magie** : Fourreau solaire et Cœur du volcan ajoutent du feu à chaque coup d'arme (G-04) ; synergie Épée + Feu.
- Modèle d'arme provisoire propre à chaque style, et mouvement de frappe (taille, estoc, tir).

## Preuves
- `tests/test_p1_08_armes.gd` (10 tests) :
  - les 7 styles s'équipent ; **7 profils tous différents** ;
  - allonge réelle de chaque arme : touche juste avant la portée, rate juste après ;
  - faux large et lance étroite ; combos et fenêtre ;
  - recul et étourdissement du bouclier ; rapport lourde / légère ;
  - flèches : touche à 7 m, rien à 12 m, le tir chargé perce ;
  - ruée « iai » ; garde et esquive selon le style ; synergie Épée + Feu et Fourreau.
- Toutes les suites : **172 sur 172**.
- 7 captures en rendu réel, une par arme. Journal : chaque arme touche le mannequin à sa portée.

## Limites
- Pas d'animations riggées : de dos, les modèles d'arme provisoires se voient peu.
- La lourde n'a pas de vraie charge maintenue : la charge est fixée par style (0,4 à 0,8).
- Les synergies avec d'autres magies que le Feu existent dans les données, mais ne sont pas branchées (seul le Feu est traduit).
