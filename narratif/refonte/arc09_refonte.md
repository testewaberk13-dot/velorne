# Arc 9 — Le reflet qui se brise (Forêt de Cristal) — refonte `[PROPOSITION]`
Niveaux 35–37 `[ÉTABLI]`. Entrée `arc08_termine` → sortie `arc09_termine` (départ vers la Jungle Sangvert).
**Existant `[ÉTABLI]` :** balises d'Aelion, fragments-souvenirs de Miriel (l'éclat de la Couronne), résonance d'Elyndra, récolteurs clandestins, épreuve des prismes (quatre notes des sylphes, bible), créature de verre, panneau des deux puissances (écho du Temple Enfoui), boss Lumenor (16 675 PV), Q041, Q042. `a9_envol` (vol appris) ajoutée à ta demande.
**Bestiaire :** œil prismatique 520, golem de cristal 820, sylphe de cristal 460, sylphe céleste 2 000, boss Lumenor.
**Lieux :** balises (225,170) (235,190), éclat de la Couronne (240,165), récolteurs (255,200), cercle des sylphes (270,205), galerie des images (262,175).
**Mécanique transverse `[PROPOSITION]` :** **reflets** (miroirs qui dévoilent des chemins ; la lumière change la visibilité).

## M1 — Aelion, gardien du sentier (`a9_balises`) — 3 actes
- *I — Les balises :* replacer deux balises, une en hauteur (grimper).
- *II — Le sentier :* 3 yeux prismatiques (rayon focalisé), couvert nécessaire.
- *III — Aelion :* dialogue.

## M2 — Miriel et les souvenirs (`a9_reflets`) — 3 actes
- *I — L'éclat (240,165) :* examiner ; fragments-souvenirs (visions courtes, **jouables** : marcher dans un souvenir, 90 s, sans combat).
- *II — Le souvenir qui s'abîme :* un golem de cristal s'éveille, en lien avec la vision.
- *III — Miriel :* dialogue ; aucune conclusion sur Aether/Nyx.

## M3 — Les récolteurs clandestins (`a9_recolteurs`) — 4 actes
- *I — La piste (255,200) :* traces d'extraction.
- *II — Le camp :* 2 récolteurs humains + 2 golems qu'ils contrôlent (justifié : outils illégaux).
- *III — Elyndra :* résonance ; elle est blessée par l'exploitation.
- *IV — Le choix `[ÉTABLI]` :* les laisser partir sans outils / les remettre au village.

## M4 — La galerie des images (`a9_galerie`) — 5 actes
- *I — Le cercle des sylphes (270,205) :* **plus de puzzle de notes en mission** `[décision 12/12]` : le cercle est un lieu à franchir en combat : 3 sylphes de cristal (vol, éclats prismatiques). Les « quatre notes » deviennent l'**ambiance sonore** du lieu et une **clé de donjon** pour la galerie (la porte de la galerie s'ouvre quand les quatre pierres du cercle sont éclairées par les sylphes vaincus) `[VALIDÉ 12/12]`.
- *II — La galerie (262,175) :* donjon court : salles de miroirs, 4 pièges de lumière.
- *III — Les images :* panneau des deux puissances (écho du Temple Enfoui) `[ÉTABLI]` ; **aucune morale imposée à Aether ou Nyx**.
- *IV — La créature de verre :* élite (golem de cristal comme base, rôle élite) dans la dernière salle.
- *V — Elyndra :* réplique repère.

## M5 — Le premier envol (`a9_envol`) — 5 actes (refonte) `[VALIDÉ 12/12 : sylphes célestes, sans notes]`
- *Raison :* le vol est appris vers le milieu du jeu `[décision créateur 12/12]` ; pas de notes.
- *I — La demande de Miriel :* elle accepte d'enseigner si le joueur prouve qu'il sait **tenir en l'air**.
- *II — Le saut :* épreuve de plateformes aériennes avec **levitation** limitée ; chutes mortelles évitées (récupération).
- *III — Les sylphes célestes :* 2 sylphes célestes (2 000 PV, salve de plumes) en combat aérien ; le joueur utilise la lévitation pour esquiver.
- *IV — Le choix :* Miriel demande ce qu'on fera avec ce pouvoir (3 réponses, sans effet gameplay).
- *V — L'envol :* drapeau `vol_appris`. Flag/lien `mission_vol` inchangés.

## M6 — Le cœur de la forêt : Lumenor (`q042`) — 5 actes
- *I — L'est de la forêt :* golems et yeux ; point de repos.
- *II — Les rails de lumière :* puzzle environnemental : orienter 3 miroirs pour ouvrir la porte.
- *III — Lumenor (boss, 16 675 PV `[ÉTABLI]`) :* colosse né de la Couronne brisée ; 3 phases : (1) poings cristallins ; (2) éclats lancés en cercle ; (3) la couronne se fissure ; **mécanique** : renvoyer ses rayons avec un reflet.
- *IV — Ce qu'il protège :* un fragment (petit, non nommé).
- *V — Aelion :* réaction.

## M7 — Départ vers la Jungle Sangvert (`a9_depart`) — 1 acte (scène)
## Secondaires `[HÉRITÉ]` et vérification
- `q041` (5 golems). **Dépendances :** M1→M2→M3→M4→M5(optionnelle, parallèle)→M6→M7. **Vérification :** pas de puzzle de notes en mission ✔ ; vol appris mid-game ✔ ; Lumenor atteint seulement après l'éclat ✔.
