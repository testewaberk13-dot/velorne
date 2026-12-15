# Vélorne — Liste des images d'interface à produire

Version du 15/12/2026. **Statut : proposé** (liste vérifiée contre le code, rien n'est encore produit ni intégré).

Cette liste est alignée sur le code : `VelorneHUD.cpp` charge chaque image dans `Interface/<nom>.png`. Un fichier au bon nom et à la bonne taille remplace l'actuel sans recoder. Les tailles et noms viennent du fichier `ue5/Velorne/Outils/assets_interface.py`, qui sert aussi à contrôler les images reçues.

## 1. Références visuelles

Dossier `docs/references_interface/` :

| Fichier | Contenu | Sert pour |
|---|---|---|
| `ref_fiche_A.jpg` | Fiche personnage, cadres dorés épais, banderole à arbre blanc | niveau de finition cible, cadres, cases d'équipement, jauges |
| `ref_fiche_B.jpg` | Fiche personnage, cadres fins, icônes dans la barre d'onglets | icônes de navigation, attributs, statistiques |
| `ref_origine_5.jpg` | Montage des écrans Création, Inventaire, Carte, Magies, Quêtes, Réglages | cases d'inventaire, objets, boutons, fonds |
| `ref_origine_6.jpg` | Fiche personnage d'origine | icônes d'attributs et d'équipement, jauges |
| `ref_origine_1.jpg` | Planche Combat et boss, ensemble des interfaces, interactions | HUD en jeu, barres, barre de compétences, médaillons de touches |
| `ref_origine_2` à `4` | Autres pages de la planche d'origine | contrôle de cohérence |

## 2. Charte artistique commune (à coller dans chaque demande d'image)

- **Matière** : acier noir-bleuté patiné, gravures fines en filigrane, dorure chaude (entre #C9A24C et #E8CE8A), reflets métalliques nets sur les arêtes.
- **Lumière** : venant du haut à gauche, biseau clair en haut et à gauche, ombre en bas et à droite, lueur ambre sur les éléments actifs.
- **Fonds sombres** bleu nuit (#0B0E18 à #1A2036), jamais d'aplat blanc.
- **Motifs récurrents** : rose des vents (logo), arbre argenté (bannière), ornements d'angle en volutes fines.
- **Ton** : MMORPG 3D moderne haut de gamme, réaliste-peint, pas de dessin animé, pas de pixel art, pas de contours épais noirs.
- **Aucun texte, aucune lettre, aucun chiffre dans les images** (le jeu écrit les textes).
- **Lisibilité** : chaque icône doit se reconnaître à 42 px de large. Silhouette claire, un seul sujet, détails fins mais pas indispensables.
- **Cohérence** : même matière, même éclairage et même dorure sur tous les fichiers d'un même lot.

Début de prompt à répéter pour chaque image :
`Élément d'interface de jeu vidéo MMORPG fantasy sombre, acier noir-bleuté patiné, gravures dorées fines, éclairage haut-gauche, finition métallique réaliste peinte, ultra détaillé, sans texte, `
puis la description de l'élément (colonne « Rôle et contenu » ci-dessous), puis `, sur fond uni magenta #FF00FF` pour les images à fond transparent.

## 3. Règles techniques

- Format **PNG 32 bits (RGBA)**, sRGB. Exception : `ui_fond` en PNG ou JPG sans transparence.
- **Nom exact**, en minuscules, sans accent, extension `.png`. Un fichier = un élément. Pas de planche à découper : une image par élément.
- **Dimensions exactes** du tableau. Images carrées là où la taille est carrée. Pour les icônes, génère en grand (1024 px) puis laisse-moi réduire : c'est plus net.
- **Fond transparent** : génère sur fond magenta uni `#FF00FF`, il est retiré automatiquement (`--cle 255,0,255`). Ne jamais utiliser de magenta dans l'élément lui-même.
- **Éléments en 9 tranches** (`ui_cadre`, `ui_case`, `ui_bouton`, `ui_bouton_actif`, `ui_barre_cadre`) : le code étire le milieu et garde les bords. Le dessin doit donc être **symétrique**, avec des coins ornés, des bords unis ou à motif répétable, et un **centre sans motif unique**. Je recompose les coins et les bords à partir de ton image si elle n'est pas parfaitement régulière.
- **Teinte par le code** : `ui_barre_eclat`, `ui_halo` et `ui_medaillon` doivent rester **neutres** (gris clair, blanc, métal), car le code applique la couleur. Les icônes d'équipement sont aujourd'hui teintées par la rareté ; je supprimerai cette teinte à l'intégration, pour que tes icônes gardent leurs vraies couleurs et que la rareté passe par le liseré de la case.

## 4. Fichiers à produire (57)


### Structure : cadres, cases, boutons, barres (étirés par le code)

| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |
|---|---|---|---|---|
| `ui_cadre.png` | 256 × 256 | transparent | bord 64 px | Cadre de tous les panneaux. Coins 64 px ornés ; bords unis ou à motif répétable ; centre sombre uni. |
| `ui_case.png` | 128 × 128 | transparent | bord 32 px | Case d'objet, d'équipement et de magie. Lisible à 42 px à l'écran. |
| `ui_bouton.png` | 128 × 128 | transparent | bord 32 px | Bouton et pastille de touche, état normal. Bord fin sur l'écran (10 px). |
| `ui_bouton_actif.png` | 128 × 128 | transparent | bord 32 px | Même bouton, état sélectionné ou survolé : liseré doré allumé. |
| `ui_barre_cadre.png` | 128 × 32 | transparent | bord 12 px | Cadre des barres PV / PM / Endurance / boss. Centre sombre (la jauge se dessine par-dessus). |
| `ui_barre_eclat.png` | 256 × 32 | opaque | — | Remplissage des jauges : gris clair NEUTRE, reflet vitreux. La couleur (rouge, bleu, jaune) est appliquée par le code. |
| `ui_embout.png` | 96 × 48 | transparent | — | Embout ornemental gauche de la barre de boss. Le code le retourne pour le côté droit. |
| `ui_coin.png` | 64 × 64 | transparent | — | Ornement d'angle HAUT-GAUCHE. Le code le retourne pour les trois autres coins. |
| `ui_medaillon.png` | 64 × 64 | transparent | — | Médaillon rond de touche (centre libre : la lettre est dessinée par le code). Métal neutre. |
| `ui_anneau.png` | 128 × 128 | transparent | — | Anneau doré du portrait. Ouverture centrale transparente d'au moins 88 % de la largeur. |
| `ui_halo.png` | 128 × 128 | transparent | — | Lueur radiale blanche douce, centre opaque, bord transparent (mode additif, teintée par le code). |
| `ui_puce.png` | 48 × 48 | transparent | — | Puce de liste (petit losange ou éclat doré). |
| `ui_embleme.png` | 128 × 160 | transparent | — | Bannière verticale de la fiche personnage : tissu bleu nuit, emblème d'arbre argenté (voir image 6). |
| `ui_vignette.png` | 960 × 540 | centre transparent | — | Assombrissement des bords, centre entièrement transparent (derrière les panneaux de la fiche). |
| `ui_fond.png` | 1920 × 1080 | opaque | — | Fond peint plein écran des menus : citadelle et ciel de nuit, flou, sombre, peu contrasté (le texte doit rester lisible). |

### Icônes de navigation (barre d'onglets, bas d'écran)

| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |
|---|---|---|---|---|
| `icone_perso.png` | 128 × 128 | transparent | — | Personnage : silhouette de chevalier ou casque. |
| `icone_sac.png` | 128 × 128 | transparent | — | Inventaire : sac ou besace. |
| `icone_carte.png` | 128 × 128 | transparent | — | Carte : parchemin ou rose des vents. |
| `icone_quetes.png` | 128 × 128 | transparent | — | Quêtes : parchemin avec sceau ou point d'exclamation. |
| `icone_groupe.png` | 128 × 128 | transparent | — | Social / groupe : deux ou trois silhouettes. |
| `icone_reglages.png` | 128 × 128 | transparent | — | Réglages : engrenage. |
| `icone_menu.png` | 128 × 128 | transparent | — | Menu : sceau ou blason. |
| `icone_epee.png` | 128 × 128 | transparent | — | Compétences, attaque : épée. |

### Familles de magie (barre de compétences, écran Magies)

| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |
|---|---|---|---|---|
| `icone_feu.png` | 256 × 256 | transparent | — | Feu : flamme ou phénix stylisé, rouge-orange. |
| `icone_glace.png` | 256 × 256 | transparent | — | Glace : cristal, bleu givre. |
| `icone_foudre.png` | 256 × 256 | transparent | — | Foudre : éclair, jaune-blanc. |
| `icone_ombre.png` | 256 × 256 | transparent | — | Ombre : volutes violettes (voir Dix Ombres, image 5). |
| `icone_lumiere.png` | 256 × 256 | transparent | — | Lumière : soleil ou étoile, or clair. |
| `icone_vent.png` | 256 × 256 | transparent | — | Vent : spirale ou aile, vert-bleu pâle. Sert aussi pour « Lévitation ». |
| `icone_nature.png` | 256 × 256 | transparent | — | Nature / terre : feuille, racine ou pierre, vert. |
| `icone_arcane.png` | 256 × 256 | transparent | — | Arcane : rune ou sceau violet-bleu. Icône par défaut de toute magie sans famille connue. |

### Attributs, ressources, statistiques

| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |
|---|---|---|---|---|
| `attr_force.png` | 128 × 128 | transparent | — | Force : poing rouge. |
| `attr_magie.png` | 128 × 128 | transparent | — | Magie : étoile ou orbe violet. |
| `attr_intelligence.png` | 128 × 128 | transparent | — | Intelligence : livre ouvert bleu. |
| `attr_vitalite.png` | 128 × 128 | transparent | — | Vitalité : cœur vert. |
| `attr_agilite.png` | 128 × 128 | transparent | — | Agilité : aile dorée. |
| `res_pv.png` | 128 × 128 | transparent | — | Points de vie : cœur rouge. |
| `res_pm.png` | 128 × 128 | transparent | — | Points de magie : cristal bleu. |
| `res_end.png` | 128 × 128 | transparent | — | Endurance : éclair jaune ou doré. |
| `stat_defphys.png` | 128 × 128 | transparent | — | Défense physique : bouclier acier. |
| `stat_defmag.png` | 128 × 128 | transparent | — | Défense magique : bouclier bleu runique. |

### Équipement (une icône par emplacement ; le code choisit selon l'emplacement de l'objet)

| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |
|---|---|---|---|---|
| `slot_arme.png` | 128 × 128 | transparent | — | Arme : épée (image 6). |
| `slot_tete.png` | 128 × 128 | transparent | — | Tête : casque. |
| `slot_torse.png` | 128 × 128 | transparent | — | Torse : plastron. |
| `slot_gants.png` | 128 × 128 | transparent | — | Mains : gantelets. |
| `slot_jambes.png` | 128 × 128 | transparent | — | Jambes : jambières. |
| `slot_bottes.png` | 128 × 128 | transparent | — | Pieds : bottes. |
| `slot_acc1.png` | 128 × 128 | transparent | — | Accessoire 1 : collier à pendentif. |
| `slot_acc2.png` | 128 × 128 | transparent | — | Accessoire 2 : bague à gemme. |
| `slot_acc3.png` | 128 × 128 | transparent | — | Accessoire 3 : ceinture. |
| `slot_acc4.png` | 128 × 128 | transparent | — | Accessoire 4 : gemme ou talisman. |

### Consommables, objets, portrait

| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |
|---|---|---|---|---|
| `conso_vie.png` | 128 × 128 | transparent | — | Potion de soin : fiole rouge. |
| `conso_mana.png` | 128 × 128 | transparent | — | Potion de magie : fiole bleue. |
| `conso_autre.png` | 128 × 128 | transparent | — | Autre consommable : fiole ou ration, teinte neutre verte ou ambrée. |
| `item_materiau.png` | 128 × 128 | transparent | — | Matériau : minerai, cuir ou herbe. |
| `item_quete.png` | 128 × 128 | transparent | — | Objet de quête : lettre ou clé scellée. |
| `portrait_rond.png` | 256 × 256 | transparent | — | Portrait du héros, recadré en cercle, coins transparents (l'anneau est ajouté par le code). |


**Total : 57 fichiers.** Les images actuelles qui ne figurent pas ici ne servent pas dans le code (`icone_potion`, `portrait_provisoire`, `slot_bouclier`, `res_feu`, `res_glace`, `res_foudre`, `res_tenebres`) : **ne pas les recréer**.

## 5. Ordre de production conseillé

1. **Lot 1, structure** : `ui_cadre`, `ui_case`, `ui_bouton`, `ui_bouton_actif`, `ui_barre_cadre`, `ui_barre_eclat`, `ui_coin`, `ui_embout`, `ui_medaillon`, `ui_anneau`, `ui_halo`, `ui_puce`. C'est ce qui change le plus l'aspect, et il fixe la matière pour tout le reste. À valider en jeu avant de continuer.
2. **Lot 2, navigation et fiche** : icônes de navigation, attributs, ressources, statistiques, `ui_embleme`.
3. **Lot 3, équipement et objets** : 10 emplacements, consommables, objets.
4. **Lot 4, magies, portrait, fonds** : 8 familles de magie, `portrait_rond`, `ui_vignette`, `ui_fond`.

À chaque lot : tu m'envoies les images (nommées comme dans le tableau), je lance le contrôle, je les place dans `Interface/`, je les synchronise sur ton PC, et tu vérifies en jeu.

## 6. Ce que les nouvelles références montrent et que le jeu n'a pas (à valider avant de produire)

Les deux fiches `ref_fiche_A/B` contiennent des éléments qui n'existent pas dans le jeu actuel. Je ne les ai **pas** mis dans la liste, car ce seraient des systèmes à créer :

- onglets du bas de la fiche : **Équipement, Apparence, Titres, Récompenses** ;
- **Score d'équipement**, bouton « Masquer l'armure » ;
- statistiques absentes du code : dégâts physiques et critiques, puissance magique, vitesse d'attaque, esquive en pourcentage, résistances élémentaires ;
- icônes individuelles **par objet** (le jeu choisit aujourd'hui une icône par emplacement) ;
- emblème propre à chaque magie (Orochi, Phénix, Titan, Kitsune…) ;
- illustrations de quêtes, de carte et de magies, et héros 3D détaillé.

Décision à prendre pour chacun : l'ajouter au jeu (système à concevoir), ou rester sur la version actuelle.

## 7. Héros 3D

Ressource gratuite de qualité sur Fab, à choisir après la validation technique. Point de vigilance : le projet est en **Unreal 5.0.3** ; beaucoup de ressources Fab récentes exigent une version plus récente. Je cherche donc d'abord des modèles compatibles avec 5.0, et je vérifie la licence avant tout téléchargement.

## 8. Étapes, dans l'ordre

1. **Validation technique** : tu compiles (`Outils\compiler_et_tester.bat`), je lis les journaux et je corrige.
2. **Lot 1** de ressources, intégration, vérification en jeu.
3. Lots 2 à 4, même cycle.
4. Héros 3D.
