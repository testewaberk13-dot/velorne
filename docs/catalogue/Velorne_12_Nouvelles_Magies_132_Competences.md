# VÉLORNE — DOSSIER DES 12 NOUVELLES MAGIES

**Version de travail consolidée — document autonome destiné à Claude**  
**Périmètre exclusif : 12 nouvelles familles, 132 compétences (120 compétences normales + 12 ultimes).**

> Règle de conservation : les 12 familles ci-dessous sont conservées sous leurs noms validés. Les 27 familles historiques et leurs 270 compétences ne sont pas modifiées. Ce document ajoute uniquement du contenu.

## 1. Répartition canonique

| Catégorie | Familles | Nombre |
|---|---|---:|
| Épiques — transformation | Yamata no Orochi, Phénix, Titan, Kitsune, Dix Ombres | 5 |
| Épiques — non transformationnelles | Arsenal du Roi déchu, Architecte des structures, Manipulation de l'Énergie, Art de la Découpe, Sceau de Possession | 5 |
| Légendaires | Dragon divin, Léviathan | 2 |
| **Total** | **12 familles** | **132 compétences** |

Chaque famille comprend exactement 10 compétences normales et 1 ultime. Les ressources, durées et chiffres de prototype mentionnés ici sont des paramètres de conception à tester, non des valeurs d'équilibrage finales. Les identités, noms et mécaniques signatures constituent la direction à préserver.

## 2. Règles transversales

- Les magies et les sept styles d'armes progressent indépendamment. Aucune magie ne doit forcer un style d'arme.
- Les cinq magies épiques de transformation modifient temporairement la forme ou la présence du joueur, sans devenir des systèmes de transformation permanents.
- Les cinq magies épiques non transformationnelles reposent sur des systèmes de manipulation distincts. Le Sceau de Possession conserve sa classification non transformationnelle : sa possession temporaire est un état de coexistence, pas une famille de transformation permanente.
- Les deux légendaires doivent offrir une ampleur, une présence et des ultimes supérieurs aux magies épiques, sans neutraliser automatiquement les boss.
- Chaque compétence doit avoir une fonction de combat identifiable, une animation lisible, une anticipation juste, un impact visuel/sonore distinct et des règles de collision cohérentes.
- Aucun contrôle ne doit garantir l'immobilisation d'un boss. Les boss reçoivent des dégâts et réactions adaptés à leur résistance et à leurs phases.
- Les coûts, durées et nombres de cibles sont des valeurs initiales de prototypage. Claude doit les implémenter en données configurables et les équilibrer par tests, sans changer les identités mécaniques.
- Toute ressemblance doit être évaluée par fonctionnement, boucle de jeu, condition d'activation, résultat tactique et interactions — pas seulement par le nom ou l'apparence.

## 3. Fiches détaillées des familles

### 1. Yamata no Orochi

**Rareté / catégorie :** Épique — transformation

**Mécanique signature :** Un seul organisme ancestral à huit têtes, reliées à un même corps et à une réserve de coordination. Chaque tête possède une fonction et une fenêtre d'action ; le joueur choisit les ordres, les têtes ne sont pas huit familiers indépendants.

**Ressource et progression :** Coordination des huit têtes (0–100). Les actions coordonnées consomment la jauge ; les attaques simples la remplissent. Une tête engagée ne peut pas être réutilisée avant son retour.

#### Compétence 1 — Morsure du premier chef

**Fonctionnement :** Une tête jaillit devant le joueur et mord une cible en ligne courte. Si la cible est marquée par une autre tête, la morsure inflige un impact de suivi.

**Direction visuelle / animation :** Tête écailleuse sombre, mâchoire cerclée de motifs anciens ; claquement sec.

#### Compétence 2 — Balayage des cous sinueux

**Fonctionnement :** Deux cous balaient des arcs opposés autour du personnage. Le premier déplace les ennemis légers, le second frappe ceux qui ont perdu l'équilibre.

**Direction visuelle / animation :** Deux trajectoires courbes qui se croisent sans se confondre.

#### Compétence 3 — Regard des huit

**Fonctionnement :** Les huit têtes fixent brièvement une cible. Le joueur voit ses ouvertures d'attaque et la prochaine compétence Orochi gagne un bonus si elle touche une zone exposée.

**Direction visuelle / animation :** Huit iris différents s'allument successivement ; aucune paralysie gratuite.

#### Compétence 4 — Garde des cous entrelacés

**Fonctionnement :** Les cous s'entrelacent devant le joueur pour former une garde mobile. Elle absorbe un nombre limité d'impacts frontaux puis se défait en contre-coup.

**Direction visuelle / animation :** Tressage organique, écailles qui encaissent puis éclatent en fragments.

#### Compétence 5 — Morsure en relais

**Fonctionnement :** Trois têtes mordent successivement la même cible depuis des angles alternés. Chaque morsure prépare la suivante ; manquer une frappe interrompt le relais.

**Direction visuelle / animation :** Rythme de morsures clairement télégraphié, angles distincts.

#### Compétence 6 — Souffle des chefs

**Fonctionnement :** Jusqu'à quatre têtes libèrent chacune un souffle de nature physique différente : pression, chaleur, venin corrosif ou onde de choc. Le joueur choisit l'ordre, pas un élément magique autonome.

**Direction visuelle / animation :** Souffles courts et synchronisés ; pas de simple mélange des magies élémentaires.

#### Compétence 7 — Anneau des huit cous

**Fonctionnement :** Les cous forment un cercle protecteur qui tourne autour du joueur et frappe les ennemis qui tentent de traverser. Les impacts consomment progressivement la coordination.

**Direction visuelle / animation :** Silhouette circulaire mouvante ; points de contact lisibles.

#### Compétence 8 — Frappe convergente

**Fonctionnement :** Les têtes désignées frappent simultanément un point au sol. Plus les angles sont différents, plus la zone d'impact est large ; les dégâts restent concentrés au centre.

**Direction visuelle / animation :** Convergence visible des cous vers un seul point.

#### Compétence 9 — Rugissement polyphonique

**Fonctionnement :** Les huit têtes rugissent en décalé. Les ennemis ordinaires sont désorientés et leurs actions interrompables sont perturbées ; les boss subissent seulement une pression offensive sans étourdissement forcé.

**Direction visuelle / animation :** Ondes sonores superposées, huit timbres distincts.

#### Compétence 10 — Corps du serpent-roi

**Fonctionnement :** Transformation avancée : le torse et les épaules du joueur se couvrent d'écailles, huit cous ancestraux émergent derrière lui et deviennent contrôlables par commandes contextuelles. La mobilité reste celle du personnage.

**Direction visuelle / animation :** Silhouette humanoïde reconnaissable prolongée par huit cous articulés.

#### Ultime — Ultime — Huit Couronnes, une seule gueule

**Fonctionnement :** Les huit têtes encerclent une vaste zone, frappent selon une séquence choisie puis convergent en une morsure colossale. Les boss peuvent esquiver les phases annoncées ; le coup final inflige des dégâts majeurs s'il est préparé.

**Direction visuelle / animation :** Arène assombrie, huit trajectoires annoncées, convergence spectaculaire.

### 2. Phénix

**Rareté / catégorie :** Épique — transformation

**Mécanique signature :** Cycle de combustion, dispersion en cendres et reconstruction. La renaissance est une mécanique conditionnelle limitée, pas une résurrection automatique ni une copie du Phénix incandescent du Feu, qui est une attaque en ligne explosive.

**Ressource et progression :** Cycle de Cendres (0–100). Les attaques alimentent la chaleur ; les techniques de dispersion consomment la réserve. Une renaissance éventuelle consomme toute la jauge et possède un long délai interne.

#### Compétence 1 — Plumes de braise

**Fonctionnement :** Projette un éventail de plumes qui se plantent dans le sol ou la cible. Les plumes restent quelques secondes et peuvent être rappelées en une salve convergente.

**Direction visuelle / animation :** Plumes individuelles avec traînée de cendre, pas un projectile-oiseau.

#### Compétence 2 — Ailes de remontée

**Fonctionnement :** Un battement d'ailes soulève le joueur et lui permet de franchir un obstacle bas ou une attaque au sol. Ne donne pas de vol libre.

**Direction visuelle / animation :** Battement vertical, poussière de cendre et retombée contrôlée.

#### Compétence 3 — Cercle de cendres

**Fonctionnement :** Le joueur disperse un anneau de cendres autour de lui. Les ennemis qui le traversent sont marqués ; la prochaine attaque Phénix sur eux déclenche une combustion secondaire.

**Direction visuelle / animation :** Anneau gris incandescent, marques qui s'allument au contact.

#### Compétence 4 — Mue ardente

**Fonctionnement :** Le joueur laisse derrière lui une enveloppe de cendres et effectue une esquive directionnelle. L'enveloppe éclate si elle est touchée, sans attirer ni contrôler les ennemis.

**Direction visuelle / animation :** Silhouette qui se défait en cendres puis se recompose plus loin.

#### Compétence 5 — Plongée du plumage

**Fonctionnement :** Après un saut bref, le joueur plonge sur une cible marquée. L'impact disperse les marques en éclats brûlants autour du point d'arrivée.

**Direction visuelle / animation :** Ailes repliées en flèche, impact en cercle de plumes.

#### Compétence 6 — Cocon de braises

**Fonctionnement :** Forme un cocon défensif immobile pendant un court instant. Il réduit fortement les dégâts frontaux mais peut être brisé par plusieurs impacts ou attaques de rupture.

**Direction visuelle / animation :** Cocon ovoïde de plumes superposées, fissures lumineuses à l'usure.

#### Compétence 7 — Rappel des cendres

**Fonctionnement :** Rappelle les plumes déposées sur le terrain vers le joueur. Chaque plume récupérée restaure une petite portion du Cycle de Cendres ; les plumes déjà détruites ne reviennent pas.

**Direction visuelle / animation :** Filets de cendres remontant au bras et se reformant en plumes.

#### Compétence 8 — Aube incandescente

**Fonctionnement :** Les cendres déposées sur une zone s'embrasent en vagues successives. La zone est dangereuse par pulsations, laissant des intervalles pour esquiver.

**Direction visuelle / animation :** Fissures lumineuses en vagues concentriques.

#### Compétence 9 — Mue du grand Phénix

**Fonctionnement :** Transformation partielle : ailes, plumage d'épaule et queue de feu apparaissent. Les esquives deviennent des bonds aériens et les attaques de base laissent des plumes marquantes.

**Direction visuelle / animation :** Morphologie aviaire majestueuse sans devenir un simple oiseau projectile.

#### Compétence 10 — Renaissance conditionnelle

**Fonctionnement :** Une fois par longue période de recharge, si la jauge est pleine et si la compétence est prête, un coup fatal peut déclencher une reconstruction avec une fraction de vie. Ne fonctionne pas dans les zones interdites, ne s'empile pas et ne garantit pas la victoire.

**Direction visuelle / animation :** Le corps se disperse, cœur de braise persiste, puis reconstruction visible avec fenêtre vulnérable.

#### Ultime — Ultime — Seconde Aube

**Fonctionnement :** Le joueur se consume volontairement, se disperse en une nuée de cendres couvrant une grande zone puis se reconstitue au centre d'une explosion en anneaux. Les ennemis marqués subissent plusieurs vagues ; le joueur revient avec une jauge partiellement restaurée.

**Direction visuelle / animation :** Séquence de désagrégation, cœur incandescent, renaissance en plusieurs couronnes de plumes.

### 3. Titan

**Rareté / catégorie :** Épique — transformation

**Mécanique signature :** Contrôle de la masse corporelle, de l'inertie, de l'ancrage et de la force physique. Aucun contrôle de roche, de magma ou de terrain. Le joueur devient un colosse vivant, pas un golem.

**Ressource et progression :** Inertie (0–100). Les déplacements et charges construisent l'élan ; les changements brusques de direction le dissipent. Les attaques lourdes dépensent l'inertie.

#### Compétence 1 — Poing d'inertie

**Fonctionnement :** Un coup de poing direct dont la puissance augmente avec la distance parcourue juste avant l'impact. Sans élan, il reste une frappe fiable mais modérée.

**Direction visuelle / animation :** Bras qui s'épaissit au moment de l'impact ; onde circulaire basse.

#### Compétence 2 — Pas sismique

**Fonctionnement :** Un pas lourd frappe le sol et crée une onde courte autour du pied. L'effet vient du poids du corps, pas d'une fissure de terre persistante.

**Direction visuelle / animation :** Empreinte profonde et poussière comprimée, sans rochers projetés.

#### Compétence 3 — Ancrage colossal

**Fonctionnement :** Le joueur plante ses pieds et devient très difficile à déplacer pendant un court instant. Les dégâts reçus alimentent une partie de l'inertie, mais l'ancrage réduit la mobilité.

**Direction visuelle / animation :** Jambes élargies, muscles contractés, lignes de pression au sol.

#### Compétence 4 — Charge inexorable

**Fonctionnement :** Charge en ligne droite qui gagne en puissance avec la durée d'accélération. Virer ou heurter un obstacle arrête la charge et provoque une perte d'élan.

**Direction visuelle / animation :** Corps penché, foulées lourdes, caméra légèrement secouée à l'impact.

#### Compétence 5 — Saisie du géant

**Fonctionnement :** Saisit un ennemi de taille compatible, le soulève et le projette dans une direction choisie. Les ennemis lourds et boss ne sont pas attrapés ; ils encaissent un coup de paume à la place.

**Direction visuelle / animation :** Main gigantesque, animation de prise lisible et fenêtre d'évasion.

#### Compétence 6 — Épaules indomptables

**Fonctionnement :** Le joueur avance en gardant une garde corporelle. Les petits projectiles frontaux sont déviés et les ennemis légers repoussés ; les attaques lourdes interrompent la marche.

**Direction visuelle / animation :** Épaules et avant-bras se densifient, impacts sourds et visibles.

#### Compétence 7 — Compression musculaire

**Fonctionnement :** Concentre la masse dans un membre pendant un bref instant. Le prochain coup de ce membre gagne portée d'impact et puissance, au prix d'une récupération plus longue.

**Direction visuelle / animation :** Muscles contractés, distorsion d'air autour du membre.

#### Compétence 8 — Bond des hauteurs

**Fonctionnement :** Un saut puissant franchit une distance importante et permet un atterrissage offensif. La direction est choisie avant le décollage ; l'atterrissage est télégraphié.

**Direction visuelle / animation :** Silhouette massive en arc, ombre au sol indiquant la zone d'arrivée.

#### Compétence 9 — Forme du Titan

**Fonctionnement :** Transformation partielle puis complète du gabarit : croissance contrôlée, membres massifs, démarche lourde et portée de mêlée accrue. Les passages étroits peuvent limiter cette forme.

**Direction visuelle / animation :** Proportions colossales, peau marquée de lignes de tension, aucune armure minérale.

#### Compétence 10 — Rupture d'inertie

**Fonctionnement :** Libère d'un seul coup l'inertie accumulée en une frappe au sol ou une charge courte. Plus l'inertie est haute, plus l'onde physique est large ; la jauge retombe à zéro.

**Direction visuelle / animation :** Compression du corps puis relâchement brutal, anneau de pression.

#### Ultime — Ultime — Le Poids du Premier Géant

**Fonctionnement :** Le Titan s'ancre, absorbe l'élan de ses propres déplacements puis effectue trois frappes annoncées : poing, coude, impact total. La dernière frappe libère une onde massive ; les boss subissent les dégâts mais ne sont pas projetés automatiquement.

**Direction visuelle / animation :** Montée en puissance corporelle, impacts graduels et dernier coup monumental.

### 4. Kitsune

**Rareté / catégorie :** Épique — transformation

**Mécanique signature :** Maîtrise des queues ancestrales et des sceaux tactiques. Les queues sont des membres énergétiques spécialisés qui exécutent des actions choisies. Les illusions sont secondaires et ne constituent pas le cœur de la magie.

**Ressource et progression :** Sceaux-renards (0–9). Les techniques posent ou consomment des sceaux. Les queues supplémentaires se débloquent par maîtrise ; le nombre de queues visibles reflète la progression, sans donner neuf actions gratuites simultanées.

#### Compétence 1 — Queue gardienne

**Fonctionnement :** Une queue s'interpose sur un côté choisi et absorbe un impact. Elle se rétracte ensuite pendant un temps de récupération.

**Direction visuelle / animation :** Queue blanche à extrémité rouge, posture défensive lisible.

#### Compétence 2 — Griffe du renard

**Fonctionnement :** Une queue se raidit en pointe et frappe une cible à moyenne portée. Si un sceau est présent, elle revient par un angle secondaire.

**Direction visuelle / animation :** Pointe lumineuse qui se replie comme une queue vivante.

#### Compétence 3 — Sceau du seuil

**Fonctionnement :** Pose au sol un sceau discret. Le joueur peut s'y élancer une fois pour une esquive directionnelle ; le sceau disparaît après usage.

**Direction visuelle / animation :** Motif calligraphique rouge-or, activation brève sous les pieds.

#### Compétence 4 — Pas des neuf chemins

**Fonctionnement :** La queue désigne une direction et le joueur effectue une succession de pas courts en zigzag. Ce n'est pas une téléportation et les obstacles bloquent la trajectoire.

**Direction visuelle / animation :** Après-images de déplacement très courtes, trajectoire lisible.

#### Compétence 5 — Queue entravante

**Fonctionnement :** Deux queues croisent leur trajectoire autour d'une cible et limitent ses déplacements pendant un court instant. Les boss ne sont pas immobilisés ; ils subissent un ralentissement d'animation local si approprié.

**Direction visuelle / animation :** Rubans vivants qui dessinent un nœud, rupture visible à la fin.

#### Compétence 6 — Feu follet-guide

**Fonctionnement :** Un feu follet est lancé vers un point ciblé et y reste brièvement. La prochaine compétence Kitsune peut être déclenchée depuis ce point, une seule fois.

**Direction visuelle / animation :** Petite flamme spirituelle flottante, pas une boule de feu offensive.

#### Compétence 7 — Sceau de permutation

**Fonctionnement :** Échange la position du joueur avec un sceau actif placé au sol. L'échange échoue si le point est bloqué ou hors portée.

**Direction visuelle / animation :** Le corps se plie en ruban lumineux puis se reforme sur le sceau.

#### Compétence 8 — Éventail des queues

**Fonctionnement :** Les queues frappent en éventail selon une séquence choisie : balayage, piqué ou garde. Chaque séquence a un profil et une récupération propres.

**Direction visuelle / animation :** Neuf arcs distincts, les queues ne se confondent pas en simple cyclone.

#### Compétence 9 — Masque du renard ancien

**Fonctionnement :** Transformation partielle : oreilles, marques faciales, queues et posture deviennent celles du Kitsune. Les sceaux posés durent plus longtemps et les actions de queue gagnent une option de suivi.

**Direction visuelle / animation :** Masque facial spectral, yeux dorés/rouges selon l'effet, queues entièrement animées.

#### Compétence 10 — Palais des sceaux

**Fonctionnement :** Crée un réseau de trois sceaux reliés. Le joueur peut enchaîner des déplacements et attaques entre eux ; chaque sceau est consommé et le réseau s'effondre après trois utilisations.

**Direction visuelle / animation :** Géométrie triangulaire au sol, lignes fines reliant les points.

#### Ultime — Ultime — Les Neuf Portes du Renard

**Fonctionnement :** Neuf queues tracent neuf sceaux autour de l'arène. Le joueur choisit leur ordre d'activation : chaque porte déclenche une frappe, une garde ou un déplacement. La neuvième ferme le réseau par une attaque convergente.

**Direction visuelle / animation :** Séquence chorégraphiée de neuf sceaux, spectaculaire mais entièrement lisible.

### 5. Dix Ombres

**Rareté / catégorie :** Épique — transformation

**Mécanique signature :** Dix créatures d'ombre incarnées, chacune avec une fonction de combat propre. Elles ne sont ni des morts-vivants ni des doubles illusoires. Elles sont des formes d'ombre tangibles, liées à des emplacements de commandement et à une réserve commune.

**Ressource et progression :** Commandement (0–100) et disponibilité individuelle des familiers. Une créature mise hors combat devient indisponible jusqu'à récupération au sanctuaire ou condition de maîtrise définie ; pas de réinvocation infinie immédiate.

#### Compétence 1 — Appel du premier familier

**Fonctionnement :** Invoque une créature d'éclaireur qui révèle les ennemis proches et marque une cible sans lui infliger de dégâts importants.

**Direction visuelle / animation :** Petit quadrupède d'ombre à silhouette basse, yeux ponctuels.

#### Compétence 2 — Traque du second familier

**Fonctionnement :** Invoque un chasseur rapide qui poursuit une cible marquée et frappe une fois avant de revenir. Il ne traverse pas les murs.

**Direction visuelle / animation :** Silhouette féline allongée, mouvement rasant et précis.

#### Compétence 3 — Garde du troisième familier

**Fonctionnement :** Invoque un protecteur qui se place entre le joueur et une direction ciblée. Il intercepte un nombre limité d'attaques puis se dissipe.

**Direction visuelle / animation :** Créature trapue, posture de bouclier, fissures lumineuses à l'usure.

#### Compétence 4 — Bond du quatrième familier

**Fonctionnement :** Invoque un sauteur qui attaque une zone au sol après un bond annoncé. Il peut atteindre une plateforme basse mais pas ignorer la géométrie.

**Direction visuelle / animation :** Silhouette bondissante, ombre portée indiquant la zone d'impact.

#### Compétence 5 — Lien des deux ombres

**Fonctionnement :** Relie deux familiers actifs : quand l'un frappe, l'autre effectue un déplacement de repositionnement. Le lien ne duplique pas les dégâts.

**Direction visuelle / animation :** Fil d'ombre tendu entre les deux créatures.

#### Compétence 6 — Formation de chasse

**Fonctionnement :** Ordonne à trois familiers de prendre des angles distincts autour d'une cible. Ils attaquent seulement après un ordre de déclenchement du joueur.

**Direction visuelle / animation :** Triangles de positionnement discrets, attaques coordonnées.

#### Compétence 7 — Rappel au creux

**Fonctionnement :** Rappelle tous les familiers actifs vers le joueur. Leur retour interrompt leurs actions et réduit le coût de la prochaine invocation.

**Direction visuelle / animation :** Les créatures se replient en rubans d'ombre vers les pieds.

#### Compétence 8 — Fusion des silhouettes

**Fonctionnement :** Deux familiers compatibles fusionnent brièvement en une créature composite avec une attaque combinée unique. Ils restent indisponibles séparément pendant la fusion.

**Direction visuelle / animation :** Fusion visible des silhouettes, anatomie hybride stable et lisible.

#### Compétence 9 — Manifestation des dix

**Fonctionnement :** La silhouette du joueur se couvre de motifs d'ombre et les dix présences apparaissent brièvement autour de lui ; le joueur peut choisir deux commandes rapides sans invoquer les dix simultanément.

**Direction visuelle / animation :** Dix silhouettes distinctes en arrière-plan, pas une armée permanente.

#### Compétence 10 — Maître des ombres incarnées

**Fonctionnement :** Transformation avancée : le joueur prend une apparence partiellement ombragée, avec membres et manteau d'ombre. Les familiers gagnent des ordres de suivi, garde et convergence.

**Direction visuelle / animation :** Corps humain reconnaissable, ombre épaisse et vivante autour des membres.

#### Ultime — Ultime — Le Dixième Serment

**Fonctionnement :** Les dix créatures apparaissent successivement, chacune exécutant son rôle dans une chorégraphie coordonnée. Elles convergent ensuite en une manifestation colossale qui frappe la cible principale. Les créatures sont toutes mises en récupération après l'ultime.

**Direction visuelle / animation :** Dix entrées avec silhouettes distinctes, convergence massive, dissipation en ombre.

### 6. Arsenal du Roi déchu

**Rareté / catégorie :** Épique — non transformationnelle

**Mécanique signature :** Un arsenal de reliques royales historiques, chacune porte un décret et une fonction. Le joueur choisit une relique active et peut la combiner à une seconde par une règle de succession. Ce ne sont pas des lames métalliques orbitantes.

**Ressource et progression :** Autorité royale (0–100). Les actions conformes au décret actif la génèrent ; les combinaisons de reliques la dépensent. Changer de relique en combat a une courte fenêtre d'engagement.

#### Compétence 1 — Décret de la Lame jurée

**Fonctionnement :** Fait apparaître une grande lame-relique pour une frappe unique en arc frontal. La lame disparaît après l'impact ; elle n'orbite pas autour du joueur.

**Direction visuelle / animation :** Lame ancienne gravée d'un sceau royal, apparition depuis un blason spectral.

#### Compétence 2 — Sceptre de commandement

**Fonctionnement :** Plante un sceptre au sol qui crée une zone de commandement. Les attaques du joueur dans cette zone gagnent une meilleure stabilité et une portée légèrement accrue.

**Direction visuelle / animation :** Sceptre vertical, lignes héraldiques au sol.

#### Compétence 3 — Égide du trône brisé

**Fonctionnement :** Déploie un panneau-relique devant le joueur. Il bloque une attaque frontale importante puis se fissure et doit récupérer.

**Direction visuelle / animation :** Bouclier rectangulaire cérémoniel, emblème brisé.

#### Compétence 4 — Chaînes du régent

**Fonctionnement :** Lance une chaîne-relique qui accroche une cible légère et la tire vers un point choisi. Les ennemis lourds sont seulement déséquilibrés brièvement.

**Direction visuelle / animation :** Chaîne à maillons runiques, trajectoire tendue.

#### Compétence 5 — Bannière des légions perdues

**Fonctionnement :** Pose une bannière qui renforce temporairement les attaques du joueur dans son rayon. Elle peut être détruite et ne crée aucun soldat.

**Direction visuelle / animation :** Étendard déchiré, tissu animé par un vent surnaturel.

#### Compétence 6 — Clé des salles scellées

**Fonctionnement :** Projette une clé-relique qui ouvre un verrou magique ou désactive temporairement un mécanisme de donjon. En combat, elle expose brièvement une défense mécanique.

**Direction visuelle / animation :** Clé monumentale, serrure spectrale qui se déverrouille.

#### Compétence 7 — Couronne d'autorité

**Fonctionnement :** Active un décret : assaut, garde ou poursuite. Le prochain outil royal reçoit une variante selon le décret choisi.

**Direction visuelle / animation :** Couronne flottante au-dessus du front, trois insignes distincts.

#### Compétence 8 — Marteau du jugement royal

**Fonctionnement :** Frappe une cible ou un point au sol avec un marteau-relique massif. L'attaque est lente, annoncée et très puissante contre les gardes.

**Direction visuelle / animation :** Marteau cérémoniel, onde de choc rectangulaire et fragments de lumière.

#### Compétence 9 — Ordre de succession

**Fonctionnement :** Enchaîne deux reliques équipées dans un ordre précis. La première prépare la seconde (ex. chaîne attire, marteau frappe) ; aucune combinaison n'est automatique.

**Direction visuelle / animation :** Deux blasons s'allument l'un après l'autre, transition claire.

#### Compétence 10 — Salle du trône éphémère

**Fonctionnement :** Projette une architecture royale spectrale qui délimite une arène temporaire. À l'intérieur, le joueur peut rappeler ses reliques plus vite, mais ne gagne pas de contrôle absolu sur les ennemis.

**Direction visuelle / animation :** Colonnes et dais translucides, limites visibles et destructibles.

#### Ultime — Ultime — Testament du Roi déchu

**Fonctionnement :** Le joueur invoque trois reliques choisies avant le combat. Elles exécutent une séquence commandée : ouverture, condamnation, jugement. Le choix préalable modifie réellement l'ultime et son type de dégâts.

**Direction visuelle / animation :** Trône spectral qui se fracture, trois reliques géantes activées à tour de rôle.

### 7. Architecte des structures

**Rareté / catégorie :** Épique — non transformationnelle

**Mécanique signature :** Construction tactique d'ouvrages temporaires avec pièces physiques assemblables : passerelles, supports, pièges mécaniques, couverts et dispositifs. Ne manipule pas la terre ni les cristaux ; chaque construction a un plan, un coût, une collision et une durée.

**Ressource et progression :** Plans et matériaux éthérés (0–100). Les constructions coûtent selon leur complexité ; elles sont limitées en nombre simultané et disparaissent à durée ou résistance épuisée.

#### Compétence 1 — Planche de franchissement

**Fonctionnement :** Déploie une courte passerelle entre deux surfaces proches et compatibles. Elle permet au joueur et aux compagnons de franchir un vide étroit.

**Direction visuelle / animation :** Pièces articulées qui se verrouillent en segments ; contrôle de portée.

#### Compétence 2 — Pilier d'appui

**Fonctionnement :** Construit un support vertical sous une plateforme ou un mécanisme prévu à cet effet. En combat, il sert de couvert étroit mais ne soulève pas le terrain.

**Direction visuelle / animation :** Poutres qui s'emboîtent, ancrages visibles.

#### Compétence 3 — Piège à ressort

**Fonctionnement :** Pose un mécanisme qui se déclenche au passage d'un ennemi et le projette légèrement en l'air. Les boss ne sont pas lancés ; ils subissent une frappe et un déséquilibre visuel mineur.

**Direction visuelle / animation :** Plaque mécanique, ressort comprimé, déclencheur visible.

#### Compétence 4 — Rempart modulaire

**Fonctionnement :** Assemble un couvert bas orientable qui bloque les projectiles d'une direction. Il peut être détruit par des attaques lourdes.

**Direction visuelle / animation :** Panneaux qui s'emboîtent, points de rupture visibles.

#### Compétence 5 — Treuil de rappel

**Fonctionnement :** Installe un treuil entre deux points d'ancrage valides. Le joueur peut se hisser ou tirer un objet léger ; ne permet pas de traverser des zones interdites.

**Direction visuelle / animation :** Câble tendu, manivelle, crochet et animation de traction.

#### Compétence 6 — Plateforme à bascule

**Fonctionnement :** Construit une plateforme pivotante qui peut lancer le joueur vers une plateforme proche ou déplacer un objet compatible.

**Direction visuelle / animation :** Axe central, balancier, trajectoire anticipée au sol.

#### Compétence 7 — Tourelle à impulsion

**Fonctionnement :** Déploie une tourelle non létale qui tire des impulsions cinétiques sur la cible marquée. Tir lent, ligne de vue requise, nombre limité de tirs.

**Direction visuelle / animation :** Mécanisme articulé avec noyau lumineux, rotation limitée.

#### Compétence 8 — Pont de liaison

**Fonctionnement :** Relie deux ancrages éloignés dans une portée supérieure à la passerelle, avec une durée et une charge maximale. Les ennemis lourds peuvent le faire céder.

**Direction visuelle / animation :** Pont segmenté, tension des câbles, indicateur de charge.

#### Compétence 9 — Atelier instantané

**Fonctionnement :** Déploie une station de réparation temporaire qui restaure une portion de durabilité d'équipement hors d'un échange intense. En combat, elle ne soigne pas le joueur.

**Direction visuelle / animation :** Établi pliant, outils automatiques, animation de réparation.

#### Compétence 10 — Maître bâtisseur

**Fonctionnement :** Débloque un plan avancé au choix : piège en chaîne, double passerelle ou rempart à angle. Le joueur sélectionne le plan avant l'activation ; pas de construction gratuite illimitée.

**Direction visuelle / animation :** Interface de plan holographique, pièces qui s'assemblent en temps réel.

#### Ultime — Ultime — Citadelle en un souffle

**Fonctionnement :** Construit en séquence une petite citadelle temporaire : deux remparts, une passerelle et un dispositif de lancement. Elle crée un avantage tactique de positionnement, mais peut être détruite et ne piège pas automatiquement les boss.

**Direction visuelle / animation :** Assemblage spectaculaire en plusieurs modules avec collisions réelles.

### 8. Manipulation de l'Énergie

**Rareté / catégorie :** Épique — non transformationnelle

**Mécanique signature :** Créer, accumuler, condenser, moduler et libérer sa propre énergie neutre. Ne vole ni ne draine l'énergie ennemie ; n'est ni électricité, ni lumière purificatrice, ni gravité, ni énergie du vide.

**Ressource et progression :** Réserve énergétique (0–100). Les attaques légères et les impacts réussis génèrent une réserve ; les condensations, rayons et amplifications la dépensent. La surcharge augmente la puissance mais impose une récupération contrôlée.

#### Compétence 1 — Impulsion énergétique

**Fonctionnement :** Libère une impulsion neutre courte qui repousse légèrement et ouvre un espace. Sa force dépend de la réserve dépensée.

**Direction visuelle / animation :** Onde sphérique transparente aux bords irisés.

#### Compétence 2 — Sphère de condensation

**Fonctionnement :** Compresse sa réserve dans une sphère lente et dense. Le joueur peut la lancer ou la garder brièvement pour augmenter sa puissance ; elle n'aspire pas les ennemis.

**Direction visuelle / animation :** Noyau lumineux compact avec couches concentriques.

#### Compétence 3 — Rayon concentré

**Fonctionnement :** Canalise un faisceau continu de courte durée. La précision augmente s'il reste immobile ; bouger disperse le rayon et réduit les dégâts.

**Direction visuelle / animation :** Rayon blanc neutre, contours prismatiques, point d'impact qui s'échauffe.

#### Compétence 4 — Onde de libération

**Fonctionnement :** Déploie toute énergie accumulée en une onde circulaire. Plus la réserve est élevée, plus l'onde est large ; elle ne vole aucune ressource aux cibles.

**Direction visuelle / animation :** Anneau qui s'étend en couches et laisse un bref mirage d'air.

#### Compétence 5 — Pas énergétique

**Fonctionnement :** Convertit une portion de réserve en propulsion instantanée dans une direction choisie. Ce n'est pas une téléportation ; les obstacles bloquent le mouvement.

**Direction visuelle / animation :** Traînée de compression et éclat au point de départ.

#### Compétence 6 — Renforcement du noyau

**Fonctionnement :** Distribue l'énergie dans les muscles et le système nerveux du joueur. Augmente temporairement vitesse d'action et stabilité, mais pas les dégâts de toutes les magies équipées.

**Direction visuelle / animation :** Lignes d'énergie neutre circulant sous la peau.

#### Compétence 7 — Orbes orbitaux

**Fonctionnement :** Crée jusqu'à trois noyaux d'énergie qui restent en formation fixe autour du joueur. Ils peuvent être tirés individuellement sur commande ; ils ne frappent pas automatiquement.

**Direction visuelle / animation :** Orbes géométriques à distance constante, sans comportement de lames.

#### Compétence 8 — Compression absolue

**Fonctionnement :** Compresse un petit volume d'énergie jusqu'à un état très dense puis le relâche en impact ponctuel. Très fort contre une cible unique, faible zone.

**Direction visuelle / animation :** Point lumineux minuscule puis détonation brève et dense.

#### Compétence 9 — Champ de maîtrise

**Fonctionnement :** Crée un champ stable où le joueur peut moduler la forme de ses attaques énergétiques : impulsion, nappe ou faisceau. Le champ ne ralentit pas le temps et ne bloque pas les projectiles.

**Direction visuelle / animation :** Dôme discret avec lignes de calibration au sol.

#### Compétence 10 — Déferlement énergétique

**Fonctionnement :** Libère plusieurs vagues directionnelles en alternant les axes choisis. Chaque vague consomme une part de réserve et peut être interrompue volontairement.

**Direction visuelle / animation :** Rubans d'énergie qui partent en salves successives.

#### Ultime — Ultime — Cataclysme originel

**Fonctionnement :** Le joueur rassemble sa réserve et crée un noyau suspendu. Il choisit une libération focalisée (dégâts massifs sur une ligne) ou radiale (zone plus vaste, dégâts répartis). La charge est annoncée et peut être interrompue.

**Direction visuelle / animation :** Accumulation multi-couches, silence bref, libération lumineuse neutre.

### 9. Art de la Découpe

**Rareté / catégorie :** Épique — non transformationnelle

**Mécanique signature :** Marquer une cible ou une surface, tracer des lignes de rupture et déclencher une section précise. Ce ne sont pas des lames de vent, métal ou cristal, ni des déchirures spatiales. La compétence impose une rupture sur une zone définie et résistible.

**Ressource et progression :** Précision de coupe (0–100). Les marquages précis et les déclenchements réussis génèrent la jauge ; les ruptures multiples et différées la dépensent.

#### Compétence 1 — Trait de rupture

**Fonctionnement :** Trace une ligne courte sur une cible ou surface sélectionnée. Après un bref délai, la ligne se déclenche et inflige une coupure localisée.

**Direction visuelle / animation :** Fine marque rouge sombre, puis séparation lumineuse de la ligne.

#### Compétence 2 — Coupe adaptative

**Fonctionnement :** Analyse la résistance d'une cible marquée et choisit une ligne de rupture adaptée à son angle d'armure. Ne traverse pas automatiquement les défenses invulnérables.

**Direction visuelle / animation :** Repères géométriques qui se calent sur les plaques d'armure.

#### Compétence 3 — Double incision

**Fonctionnement :** Trace deux lignes croisées sur une cible. Le joueur choisit leur ordre de déclenchement ; la seconde est plus efficace si la première a touché une zone exposée.

**Direction visuelle / animation :** Deux lignes fines, croisées avec délai lisible.

#### Compétence 4 — Arc de section

**Fonctionnement :** Dessine un arc de rupture sur une zone devant le joueur. Tous les objets fragiles traversés sont sectionnés ; les ennemis reçoivent une coupure de surface.

**Direction visuelle / animation :** Arc immatériel qui se révèle au déclenchement, aucun projectile-lame.

#### Compétence 5 — Quadrillage de rupture

**Fonctionnement :** Pose quatre lignes qui quadrillent une petite zone au sol. Le déclenchement produit des sections simultanées sur les cases touchées ; les ennemis peuvent sortir de la zone avant l'activation.

**Direction visuelle / animation :** Grille dessinée au sol, lignes qui s'allument avant de céder.

#### Compétence 6 — Incision rapprochée

**Fonctionnement :** Marque une ligne à bout portant avec un geste rapide. Très faible coût, utile pour interrompre une attaque ordinaire si le timing est exact.

**Direction visuelle / animation :** Geste de deux doigts ou paume, entaille sans arme visible.

#### Compétence 7 — Pluie de sections

**Fonctionnement :** Marque jusqu'à trois cibles ou points. Les lignes se déclenchent successivement dans l'ordre choisi, créant une séquence de coupes tactiques.

**Direction visuelle / animation :** Marques apparaissant sur les cibles, déclenchements en cadence.

#### Compétence 8 — Section circulaire

**Fonctionnement :** Trace un cercle de rupture autour du joueur. Après un délai, le cercle se ferme et sectionne les objets fragiles qui le traversent ; les ennemis reçoivent un impact périphérique.

**Direction visuelle / animation :** Cercle parfait au sol, fermeture en anneau.

#### Compétence 9 — Coupe différée

**Fonctionnement :** Pose une marque qui ne se déclenche qu'à un signal du joueur ou à la fin d'un délai. Permet de préparer une rupture pendant une esquive ou un combo.

**Direction visuelle / animation :** Marque stable, pulsation qui accélère avant déclenchement.

#### Compétence 10 — Sentence de section

**Fonctionnement :** Concentre toute la précision accumulée sur une seule ligne choisie. Très puissant sur une zone déjà marquée, mais demande une visée nette et une ouverture.

**Direction visuelle / animation :** Ligne unique très fine, puis impact en deux temps.

#### Ultime — Ultime — Verdict des mille sections

**Fonctionnement :** Le joueur marque plusieurs lignes sur une grande zone et déclenche une séquence de ruptures en cascade. Les boss peuvent sortir des zones annoncées et leurs protections spécifiques réduisent l'effet ; aucun découpage automatique de cible.

**Direction visuelle / animation :** Grande zone quadrillée de lignes rouges sombres, activation en cascade et détonation finale en silence.

### 10. Sceau de Possession

**Rareté / catégorie :** Épique — non transformationnelle

**Mécanique signature :** Le joueur est le réceptacle d'une conscience ancestrale qui cohabite avec lui. Ce n'est pas la possession d'un ennemi. La possession change radicalement l'apparence du joueur et transforme toutes ses attaques en versions ancestrales beaucoup plus puissantes.

**Ressource et progression :** Synchronisation (0–100). Les actions réussies et l'utilisation maîtrisée des compétences augmentent la synchronisation. La possession absolue consomme la jauge et possède une durée/recharge clairement indiquée.

#### Compétence 1 — Marque du réceptacle

**Fonctionnement :** Active le sceau sur le corps du joueur et marque une cible. La marque permet à la conscience de lire ses mouvements et prépare les attaques ancestrales.

**Direction visuelle / animation :** Sceau rouge sombre qui s'ouvre sous la peau, pulsation synchronisée.

#### Compétence 2 — Regard de l'Ancien

**Fonctionnement :** La conscience partage brièvement sa perception : révèle les ouvertures d'attaque, les trajectoires dangereuses et les points vulnérables visibles. Ne révèle pas les secrets narratifs automatiquement.

**Direction visuelle / animation :** Les yeux du joueur deviennent rouges ; contours d'ennemis brièvement soulignés.

#### Compétence 3 — Main du Possesseur

**Fonctionnement :** La conscience renforce un coup de paume ou de poing avec une frappe ancestrale concentrée. Puissance élevée à courte portée, récupération marquée.

**Direction visuelle / animation :** Bras blanchi, marques qui remontent jusqu'à l'épaule, empreinte énergétique à l'impact.

#### Compétence 4 — Décharge du Sceau

**Fonctionnement :** Libère une décharge frontale issue de la coexistence des deux consciences. La puissance dépend de la synchronisation consommée.

**Direction visuelle / animation :** Onde blanche bordée de rouge, motifs du sceau visibles dans l'onde.

#### Compétence 5 — Pas du Réceptacle

**Fonctionnement :** L'être ancestral tire le corps du joueur sur une courte trajectoire, esquivant et laissant une empreinte spectrale. Ce n'est pas une téléportation à travers les murs.

**Direction visuelle / animation :** Traînée blanche et rouge, silhouette qui se dédouble une fraction de seconde.

#### Compétence 6 — Résistance du Réceptacle

**Fonctionnement :** La conscience prend momentanément en charge une partie des réflexes et de la posture, réduisant les dégâts d'une attaque frontale ou d'un coup annoncé.

**Direction visuelle / animation :** Marques qui se verrouillent comme une seconde peau, impact absorbé en silence.

#### Compétence 7 — Héritage de la Conscience

**Fonctionnement :** Imprègne l'arme équipée de la signature ancestrale pendant une fenêtre limitée. Chaque style d'arme conserve sa gestuelle mais reçoit une variante d'impact, de portée ou d'enchaînement.

**Direction visuelle / animation :** Arme traversée par des lignes blanches et rouges, sans changer son identité.

#### Compétence 8 — Résonance des Deux Esprits

**Fonctionnement :** Synchronise le joueur et la conscience : la prochaine compétence du Sceau ou attaque d'arme déclenche une seconde frappe spectrale retardée. Une seule répétition, pas un clone autonome.

**Direction visuelle / animation :** Deux impacts superposés avec un léger décalage, silhouette ancestrale derrière le joueur.

#### Compétence 9 — Manifestation partielle

**Fonctionnement :** Fait apparaître les cornes, marques, yeux rouges et une partie de l'apparence ancestrale. Les attaques gagnent leur premier palier de puissance et des animations enrichies.

**Direction visuelle / animation :** Peau qui blanchit par zones, cheveux qui blanchissent progressivement, cornes qui émergent.

#### Compétence 10 — Coexistence absolue

**Fonctionnement :** Déclenche la possession complète : peau entièrement blanche, cheveux entièrement blancs, yeux rouges lumineux, cornes ancestrales et marques sur le corps. Toutes les attaques de base, armes, esquives et compétences deviennent spectaculaires et nettement plus puissantes. Forme temporaire, contrôlée par le joueur.

**Direction visuelle / animation :** Silhouette humanoïde, aura blanche et rouge, marques couvrant le corps ; identité fixe et reconnaissable.

#### Ultime — Ultime — Éveil du Premier Possesseur

**Fonctionnement :** La conscience et le joueur fusionnent totalement. Une séquence d'éveil révèle la forme ancestrale complète ; toutes les attaques deviennent des versions ancestrales renforcées, puis le joueur libère une frappe finale massive. Les styles d'armes restent distincts ; aucune compétence ne neutralise automatiquement un boss.

**Direction visuelle / animation :** Corps blanc, cheveux blancs, yeux rouges, cornes, marques ancestrales ; aura colossale blanche et rouge, impacts multi-couches.

### 11. Dragon divin

**Rareté / catégorie :** Légendaire

**Mécanique signature :** Souveraineté draconique : autorité d'un dragon primordial, présence, souffle originel et maîtrise de l'incarnation. Ce n'est pas une simple addition de Feu, Foudre, Vent, Lumière et Astral.

**Ressource et progression :** Souveraineté draconique (0–100), paliers Éveil (0–33), Autorité (34–66), Souveraineté (67–100). Les techniques draconiques alimentent la jauge ; les incarnations et souffles majeurs la dépensent.

#### Compétence 1 — Écailles de l'Empereur

**Fonctionnement :** Fait apparaître des écailles sur une partie du corps, réduisant les dégâts d'un angle choisi. Les écailles se fissurent selon les impacts reçus.

**Direction visuelle / animation :** Plaques nacrées avec lignes d'or ancien, zones de couverture ciblées.

#### Compétence 2 — Griffes du Dragon céleste

**Fonctionnement :** Combo de trois coups : deux entailles croisées puis une frappe descendante. La troisième frappe gagne en puissance si les deux premières touchent.

**Direction visuelle / animation :** Griffes draconiques translucides, marques d'arc dans l'air.

#### Compétence 3 — Souffle du jugement céleste

**Fonctionnement :** Canalise un souffle concentré en ligne. Le joueur peut balayer lentement un angle limité ; la canalisation expose aux attaques latérales.

**Direction visuelle / animation :** Rayon draconique blanc-or avec particules d'écailles.

#### Compétence 4 — Queue du souverain

**Fonctionnement :** Une queue spectrale balaie une zone arrière ou latérale choisie, utile pour punir les ennemis qui contournent le joueur.

**Direction visuelle / animation :** Queue écailleuse, balayage horizontal lourd.

#### Compétence 5 — Descente impériale

**Fonctionnement :** Bond aérien court suivi d'une plongée sur une zone ciblée. L'impact crée une onde de pression, sans contrôle garanti sur les boss.

**Direction visuelle / animation :** Ailes ouvertes, ombre draconique au sol, atterrissage en trois temps.

#### Compétence 6 — Orbe de l'origine

**Fonctionnement :** Condense une part de souveraineté en un noyau lancé. Maintenir la compétence augmente sa densité mais ralentit le déplacement.

**Direction visuelle / animation :** Orbe blanc-or entouré d'écailles en rotation.

#### Compétence 7 — Couronne des dragons ancestraux

**Fonctionnement :** Trois têtes spectrales apparaissent derrière le joueur et réagissent uniquement aux compétences draconiques activées par le joueur. Elles ne combattent pas de façon autonome.

**Direction visuelle / animation :** Trois profils draconiques distincts, réaction en écho à chaque action.

#### Compétence 8 — Ascension du Dragon divin

**Fonctionnement :** Transformation avancée avec ailes, griffes et queue. Permet de planer et de franchir des zones prévues, sans vol libre illimité.

**Direction visuelle / animation :** Silhouette humanoïde draconique, ailes majestueuses, contrôleur de vol dédié.

#### Compétence 9 — Rugissement de l'Empereur

**Fonctionnement :** Onde frontale qui perturbe les ennemis ordinaires et réduit brièvement leur précision. Les boss ne sont pas étourdis automatiquement.

**Direction visuelle / animation :** Anneaux de pression dorés, particules qui vibrent.

#### Compétence 10 — Incarnation du Dragon divin

**Fonctionnement :** Forme draconique complète temporaire, contrôlable dans les espaces autorisés. Déplacement aérien, morsure, souffle et atterrissage ont des commandes dédiées.

**Direction visuelle / animation :** Dragon complet avec hitboxes, animation de vol et caméra propres.

#### Ultime — Ultime — Apocalypse draconique : Le Dieu parmi les mortels

**Fonctionnement :** Le joueur prend une forme hybride humanoïde-dragon distincte de l'incarnation complète. Une séquence de domination culmine en un souffle du jugement qui frappe une ligne annoncée. Durée prototype 12 s ; jauge entièrement consommée.

**Direction visuelle / animation :** Couronne, ailes et écailles surgissent, silhouette hybride colossale, rayon final télégraphié.

### 12. Léviathan

**Rareté / catégorie :** Légendaire

**Mécanique signature :** Pression abyssale, courants de dérive, compression des profondeurs et physiologie d'un prédateur colossal. Pas une simple magie d'eau, de glace, de vide ou de gravité.

**Ressource et progression :** Profondeur abyssale (0–100), paliers Surface (0–33), Profondeur (34–66), Abysses (67–100). Les techniques de pression et de manifestation consomment la jauge ; les déplacements contrôlés et marques réussies la régénèrent.

#### Compétence 1 — Marque des profondeurs

**Fonctionnement :** Marque une cible pendant une courte durée. Les techniques du Léviathan peuvent consommer la marque pour augmenter leur précision ou déclencher une attaque de suivi ; elle ne paralyse pas.

**Direction visuelle / animation :** Sigil bleu-noir comme une pression concentrique, bioluminescence turquoise.

#### Compétence 2 — Fouet des abysses

**Fonctionnement :** Un appendice du Léviathan frappe en ligne et revient. La trajectoire peut être orientée pendant une courte fenêtre ; toucher une cible marquée renforce le retour.

**Direction visuelle / animation :** Tentacule/appendice sombre à plaques osseuses et liserés turquoise.

#### Compétence 3 — Pression des grands fonds

**Fonctionnement :** Applique une compression ciblée dans une petite zone. Les ennemis légers sont tassés au sol ; les ennemis lourds subissent des dégâts sans immobilisation garantie.

**Direction visuelle / animation :** Air qui se déforme vers le centre, anneaux de pression.

#### Compétence 4 — Courant de dérive

**Fonctionnement :** Crée un courant latéral qui déplace légèrement les ennemis légers et modifie la trajectoire de projectiles simples. Ne contrôle pas la masse ni la gravité générale.

**Direction visuelle / animation :** Ruban d'eau sombre et particules flottantes, mouvement latéral.

#### Compétence 5 — Gueule du Léviathan

**Fonctionnement :** Une tête abyssale émerge brièvement sous la cible et mord la zone. Si la marque est active, la morsure suit une seconde fois avec dégâts réduits.

**Direction visuelle / animation :** Mâchoire colossale, dents pâles, apparition depuis une ombre liquide.

#### Compétence 6 — Noyade silencieuse

**Fonctionnement :** Déploie un champ de pression basse qui réduit progressivement la vitesse des ennemis ordinaires restant dedans. Aucun effet de suffocation ni blocage complet.

**Direction visuelle / animation :** Dôme sombre, bulles lentes, sons étouffés et distorsion.

#### Compétence 7 — Mâchoires des profondeurs

**Fonctionnement :** Jusqu'à trois mâchoires apparaissent successivement sur des cibles marquées. Le joueur choisit l'ordre ; chaque mâchoire ne frappe qu'une fois.

**Direction visuelle / animation :** Mâchoires osseuses émergeant de petites failles d'ombre liquide.

#### Compétence 8 — Éveil de l'hôte abyssal

**Fonctionnement :** Manifestation avancée : plaques osseuses, nageoires, appendices et lueurs bioluminescentes apparaissent sur le joueur. Les appendices deviennent des extensions contrôlées de certaines compétences.

**Direction visuelle / animation :** Forme humanoïde abyssale, pas un serpent marin complet.

#### Compétence 9 — Effondrement abyssal

**Fonctionnement :** Annonce une zone où la pression s'accumule puis s'effondre. Les ennemis légers sont attirés vers le centre ; les boss subissent dégâts et pression sans être forcés à se déplacer.

**Direction visuelle / animation :** Zone qui s'assombrit, anneaux concentriques puis compression lumineuse.

#### Compétence 10 — Incarnation du Léviathan

**Fonctionnement :** Manifestation complète de l'hôte humanoïde, avec plusieurs appendices fonctionnels et attaques dédiées. Durée prototype 22 s ; chaque appendice suit une commande explicite et consomme la jauge.

**Direction visuelle / animation :** Corps humanoïde couvert de plaques abyssales, appendices articulés, lueurs turquoise.

#### Ultime — Ultime — Fin des profondeurs : L'Éveil du Dévoreur

**Fonctionnement :** Le champ s'assombrit, une ombre colossale apparaît, puis plusieurs mâchoires frappent les zones annoncées. Les attaques convergent en une explosion de pression finale. Les boss subissent les dégâts mais ne sont ni avalés ni neutralisés.

**Direction visuelle / animation :** Silence, ombre immense, émergence graduelle et effondrement final.

## 4. Contrôle anti-doublons — LOOP de conception

Ce contrôle est une matrice de différenciation fonctionnelle. Les correspondances signalent les familles historiques à comparer ; elles ne signifient pas que le contenu historique est à modifier. Claude doit exécuter le contrôle compétence par compétence lors de l'intégration.

| Nouvelle magie | Familles / compétences historiques sensibles | Différence fonctionnelle à préserver |
|---|---|---|
| Yamata no Orochi | Poison — Hydre toxique ; Eau — Fouet des marées | Un organisme unique à huit têtes coordonnées, avec commandes et fonctions spécialisées ; pas une hydre venimeuse invoquée. |
| Phénix | Feu — Phénix incandescent ; Feu — Cœur du volcan ; Âmes — Marche des esprits | Cycle de cendres, mue, reconstruction conditionnelle et mobilité aérienne ; pas un oiseau de feu projectile/explosion. |
| Titan | Terre — Carapace du titan ; Terre — Golem ancestral ; Lave — Titan magmatique | Masse corporelle, inertie et force physique du joueur ; aucune roche, armure minérale ou invocation de géant. |
| Kitsune | Illusion — Double illusoire, Mirage, Marionnette illusoire ; Espace — Pas dimensionnel | Queues fonctionnelles, sceaux, réseaux tactiques et permutations conditionnelles ; illusion secondaire seulement. |
| Dix Ombres | Ombre — Nuée d'ombres, Avatar de l'ombre ; Nécromancie — Légion des morts ; Âmes — Gardien spectral ; Nature — Gardien sylvestre | Dix créatures tangibles, rôles distincts, disponibilité individuelle, ordres et récupération ; ni morts-vivants ni doubles. |
| Arsenal du Roi déchu | Métal — Arsenal flottant, Forge spectrale, Pluie de dagues, Jugement de l'arsenal | Reliques royales à décrets et combinaisons séquencées ; pas d'armes métalliques orbitantes. |
| Architecte des structures | Terre — Rempart tellurique, Pilier ascendant, Golem ancestral ; Cristal — Mur de cristal ; Runique — Mur runique | Constructions modulaires avec plans, collisions, résistance et durée ; pas de manipulation du sol ou simple mur élémentaire. |
| Manipulation de l'Énergie | Vide — Étreinte du néant, Bouclier d'absence ; Foudre — Trait fulgurant ; Lumière — Rayon purificateur ; Astrale — Tempête d'étoiles | Création et modulation de sa propre énergie neutre ; aucun drainage, électricité, purification ou pouvoir cosmique. |
| Art de la Découpe | Vent — Lame aérienne, Mille plumes ; Métal — Lame reconstituée ; Cristal — Lame de cristal ; Espace — Déchirure dimensionnelle | Marquage, tracé et déclenchement de lignes de rupture localisées ; pas de projectile-lame ni de déchirure spatiale. |
| Sceau de Possession | Âmes — Possession partielle ; Illusion — Marionnette illusoire ; Sang — Marionnettes de sang ; Malédiction — Marionnettes maudites | Coexistence du joueur-réceptacle avec une conscience ancestrale ; aucune prise de contrôle d'un ennemi. |
| Dragon divin | Feu, Foudre, Vent, Lumière, Astrale ; compétences draconiques historiques | Souveraineté draconique, incarnation, présence et souffle originel ; pas une simple combinaison élémentaire. |
| Léviathan | Eau — Prison abyssale, Vortex des profondeurs, Colonne du Léviathan ; Vide / Gravité — attraction et compression | Pression abyssale, dérive, mâchoires et manifestation de l'hôte ; pas un sort d'eau générique ou un puits gravitationnel. |

### Vérification requise avant toute modification

1. Comparer chaque compétence nouvelle à l'ensemble des 270 compétences historiques, y compris ses interactions et améliorations.
2. Classer le résultat : distincte / proximité de thème seulement / chevauchement mécanique partiel / doublon mécanique.
3. Si chevauchement : modifier uniquement la compétence nouvelle concernée, en conservant le nom de la famille et sa mécanique signature.
4. Refaire le contrôle après modification. Ne jamais réécrire les 270 compétences historiques.
5. Consigner chaque décision et son motif dans un tableau de suivi.

## 5. Directives spécifiques au Sceau de Possession

Apparence de possession absolue : peau entièrement blanche, cheveux entièrement blancs, yeux rouge lumineux, cornes ancestrales et marques sur le corps. La silhouette reste humanoïde. L'aura est blanche et rouge. La forme doit être stable et reconnaissable, et non personnalisable aléatoirement.

Pendant la possession, toutes les attaques du joueur reçoivent une version ancestrale : attaques de base, attaques physiques, esquives, déplacements, compétences d'armes pour les sept styles, compétences du Sceau et attaques de suivi. Elles deviennent visuellement spectaculaires et considérablement plus puissantes. Il faut créer de véritables animations et impacts propres à chaque style, pas appliquer uniquement un multiplicateur de dégâts ou une recoloration.

Les autres magies équipées peuvent recevoir une couche visuelle de synchronisation, mais leurs mécaniques fondamentales ne changent pas. La possession ne donne pas le contrôle des ennemis et ne neutralise pas automatiquement les boss.

## 6. Directives de production pour Claude

- Intégrer ce dossier comme ajout au canon V2, sans remplacer ni réécrire les documents déjà existants.
- Les cinq transformations épiques et les formes transformées/incarnées des deux magies légendaires doivent être de véritables modèles 3D riggés et animés.
- Après achèvement de la conception et des contrôles, intégrer réellement les 12 magies et leurs 132 compétences dans le projet Vélorne existant ; ne pas s'arrêter à la documentation.
- Créer des fiches de données séparées pour les 12 magies et leurs 132 compétences.
- Prévoir pour chaque compétence : identifiant stable, famille, rareté, type (offensive/défensive/mobilité/utilitaire/ultime), coût, recharge, portée, zone, durée, dégâts, conditions, animations, VFX, SFX, hitbox, interactions, améliorations et comportement contre les boss.
- Les valeurs absentes ne doivent pas être inventées comme canon : les marquer « à prototyper » et les rendre configurables.
- Produire un rapport LOOP listant les 132 compétences, les correspondances historiques contrôlées, le verdict et les corrections effectuées.
- Ne pas déclarer le LOOP validé tant que les 132 lignes n'ont pas un verdict documenté.
- Conserver séparément le catalogue historique des 270 compétences comme source immuable.
- Ne pas ajouter de nouvelles familles, ne pas renommer les 12 familles et ne pas supprimer de compétences sans autorisation explicite.

## 7. Comptage de contrôle

- Familles rédigées : 12 / 12.
- Compétences normales : 120 / 120.
- Ultimes : 12 / 12.
- Total : 132 / 132.

**Statut honnête :** les 132 fiches de conception sont rédigées dans ce dossier. La matrice LOOP ci-dessus fixe les risques et règles de différenciation, mais la validation exhaustive de chaque compétence contre les 270 fiches historiques doit être réalisée lors de l'intégration. Aucun résultat non testé n'est présenté comme validé.

## 8. Apparence complète des 12 nouvelles magies — directive artistique obligatoire

Cette section complète les directions visuelles déjà indiquées compétence par compétence. Elle fixe l'identité visuelle globale de chaque famille. Claude doit produire des apparences cohérentes entre le personnage, les manifestations, les compétences, les ultimes, les effets et les interfaces.

### Règle impérative : transformations réellement en 3D

**Toutes les transformations doivent être réalisées en véritables modèles 3D animés**, et non comme de simples sprites 2D, illustrations plaquées, silhouettes plates ou effets de particules qui donnent seulement l'impression d'une transformation. Cela concerne les cinq magies épiques transformationnelles — Yamata no Orochi, Phénix, Titan, Kitsune et Dix Ombres — ainsi que les formes/incarnations 3D des magies légendaires Dragon divin et Léviathan.

Pour chacune de ces formes :
- créer un modèle 3D dédié, avec géométrie, matériaux, textures, volumes et silhouette lisible ;
- créer un rig/squelette adapté à la morphologie et des animations complètes (apparition, transformation, déplacement, attaques, réactions, esquive si applicable, retour à la forme normale) ;
- prévoir des transitions fluides entre le personnage normal et la forme transformée, sans simple changement instantané de sprite ;
- adapter les hitboxes, collisions, points d'ancrage des attaques, ombres, éclairage et effets aux dimensions réelles du modèle ;
- conserver une caméra 2.5D cohérente avec le jeu : le modèle doit être réellement en volume, tout en restant lisible depuis la caméra de jeu ;
- prévoir des LOD ou niveaux de détail et des effets optimisés pour les performances mobiles et PC ;
- créer les animations et VFX des compétences pour qu'ils suivent correctement le rig et les points d'émission du modèle ;
- ne pas remplacer les animations 3D par une simple recoloration ou un agrandissement du personnage.

Les formes transformées doivent s'intégrer aux environnements 3D du jeu. Les personnages ordinaires peuvent conserver la direction artistique habituelle du projet ; **les états de transformation listés ici doivent, eux, être modélisés et animés en 3D**. Les effets des magies non transformationnelles peuvent utiliser des volumes, objets et simulations 3D, mais ne doivent pas transformer le corps du joueur sauf si une compétence le prévoit explicitement.

### 8.1 Yamata no Orochi — apparence

Une créature draconique-serpentine colossale à huit têtes reliées à un seul corps central. Son anatomie doit être clairement celle d'un organisme unique : huit cous articulés partant d'une même masse corporelle, une colonne et une queue communes, des mouvements coordonnés et une seule présence physique. Chaque tête a une forme, une expression et des détails distinctifs correspondant à son rôle. Palette sombre, écailles anciennes, motifs rituels incrustés, cornes et crêtes asymétriques ; l'apparence doit évoquer une créature antique et dangereuse, pas huit dragons indépendants. La transformation 3D doit permettre de voir les cous se déployer autour du joueur, puis se réorganiser selon les attaques. Prévoir une version de transformation adaptée aux espaces étroits afin que le modèle ne traverse pas les murs et ne bloque pas abusivement la caméra.

### 8.2 Phénix — apparence

Forme humanoïde aviaire majestueuse, élancée et lumineuse, avec ailes de plumes réelles en 3D, longues plumes de queue et une crête évoquant une couronne. Le plumage passe de teintes rouge profond et cuivre à l'orange incandescent, à l'or et à des blancs brûlants au cœur de la transformation. Les flammes doivent suivre les plumes et les mouvements au lieu de masquer le modèle. Lors des phases de cendres, le plumage se désagrège en particules puis se recompose progressivement. Les ailes doivent être riggées individuellement pour les battements, le vol, les freinages et les attaques aériennes. La renaissance reste une mécanique conditionnelle et limitée : l'apparence de résurrection ne doit pas laisser croire à une invulnérabilité permanente.

### 8.3 Titan — apparence

Transformation 3D du joueur en une forme humanoïde gigantesque, dense et puissante. Anatomie massive, épaules très larges, bras imposants, jambes épaisses, mains lourdes, proportions qui communiquent le poids et l'inertie. La matière corporelle ne doit pas être simplement de la roche : privilégier une peau surnaturelle dense, des plaques organiques ou minérales discrètes et des lignes d'énergie internes. Chaque pas doit transmettre le poids par l'animation, le son, la poussière et une réaction maîtrisée du décor. Les attaques doivent être lentes à engager mais très impactantes, avec anticipation lisible. Le modèle doit avoir des variantes d'animation selon la vitesse, l'inertie et les changements de direction ; éviter une sensation de personnage normal simplement agrandi.

### 8.4 Kitsune — apparence

Forme humanoïde mystique de renard, élégante et agile, avec oreilles animales, traits faciaux subtils, yeux lumineux et plusieurs queues distinctes animées indépendamment. Les queues doivent être des éléments 3D articulés qui participent à la posture, aux déplacements et aux compétences ; elles ne sont pas de simples traînées lumineuses. Palette claire et contrastée — ivoire, blanc lunaire, rouge vermillon et accents dorés — avec motifs de sceaux visibles sur les queues et le corps. La silhouette doit rester raffinée et mobile, sans devenir une copie d'un personnage existant. Les sceaux apparaissent comme des symboles graphiques originaux, intégrés aux animations et aux objets invoqués.

### 8.5 Dix Ombres — apparence

Le joueur conserve une silhouette humanoïde, mais son ombre devient une matière vivante en volume, noire et profonde, avec des contours animés et des reflets discrets. Les dix créatures d'ombre doivent être des modèles 3D individuels, chacun avec une anatomie, une silhouette, une démarche, une animation de déplacement, des attaques et des réactions qui lui sont propres. Elles doivent être immédiatement reconnaissables même dans une scène sombre. Elles ne doivent pas ressembler à de simples squelettes, animaux naturels ou familiers élémentaires. Leur apparition se fait par émergence depuis l'ombre du joueur ou du sol, avec une transition de matière cohérente. Leur taille, leur occupation de l'espace et leurs collisions doivent être contrôlées pour ne pas obstruer la caméra ou les passages.

### 8.6 Arsenal du Roi déchu — apparence

La magie se manifeste par des reliques royales anciennes, chacune possédant une silhouette et une identité visuelle singulières : armes cérémonielles, sceaux de commandement, fragments d'armure, insignes et objets de souveraineté. Les reliques ne doivent pas former un halo permanent de lames orbitantes. Elles apparaissent à la demande, dans des séquences lisibles, avec gravures royales originales, matériaux patinés, métal sombre, or terni et pierres de pouvoir. Les combinaisons doivent être représentées par des liens visuels de décret, de serment ou d'ordre entre les reliques, pas par une simple multiplication d'armes flottantes.

### 8.7 Architecte des structures — apparence

Les constructions doivent avoir une apparence d'ingénierie fantasy : modules assemblés, pièces porteuses, joints, attaches, mécanismes, renforts et éléments mobiles visibles. Palette de matériaux cohérente et différenciable selon la fonction : pierre taillée, bois renforcé, métal d'assemblage et matériaux composites fantastiques. Chaque structure doit se construire par étapes visibles, avec des pièces qui s'emboîtent réellement. Les pièges, plateformes, passerelles et protections doivent avoir une géométrie 3D claire, des collisions fiables et une durée lisible. Ne pas représenter cette magie par de simples murs de terre ou des murs runiques recolorés.

### 8.8 Manipulation de l'Énergie — apparence

L'énergie produite par le joueur est neutre et personnelle, sans code élémentaire emprunté à la foudre, au feu, à la lumière ou au vide. Direction visuelle : noyau lumineux dense, gradients blanc-bleu ou blanc-violet très subtils, couches de distorsion, filaments et ondes de pression. Les formes condensées doivent présenter un volume et une densité perceptibles ; les rayons doivent avoir un cœur et une périphérie distincts ; les impulsions doivent déformer brièvement l'air et produire une onde spatiale visuelle. Le corps du joueur peut être parcouru de lignes énergétiques pendant la canalisation, sans devenir une transformation corporelle.

### 8.9 Art de la Découpe — apparence

Le signe visuel central est une marque de rupture extrêmement fine, posée sur une cible ou une surface. Le joueur trace des lignes de section géométriques, visibles brièvement comme des traits de tension ou des fissures lumineuses très contrôlées, puis déclenche leur ouverture. L'effet doit donner l'impression que la zone marquée se sépare selon une coupe imposée, pas qu'une lame ou un projectile traverse l'écran. Les lignes doivent épouser les volumes 3D et les surfaces touchées, avec une lecture claire de la zone affectée. Éviter les gerbes de lames, les vagues de vent ou les déchirures dimensionnelles.

### 8.10 Sceau de Possession — apparence

La forme de possession absolue du joueur est impérativement : peau entièrement blanche, cheveux entièrement blancs, yeux rouge lumineux, cornes ancestrales, marques ancestrales visibles sur le corps et aura surnaturelle blanche et rouge. La silhouette reste humanoïde et reconnaissable comme le joueur, mais sa présence doit être radicalement différente. Les cornes doivent être modélisées en 3D et suivre correctement les animations de tête ; les marques doivent être intégrées aux matériaux/textures du corps et rester lisibles en mouvement. Les trois degrés d'éveil font évoluer progressivement les yeux, les cheveux, les marques, les cornes et l'aura jusqu'à la possession absolue. Les attaques des sept styles d'armes reçoivent chacune des animations et effets ancestraux propres. Cette apparence est une forme de possession temporaire et ne change pas la classification de la magie en non transformationnelle.

### 8.11 Dragon divin — apparence

Créer un modèle 3D draconique majestueux, souverain et original, avec une silhouette puissante, des ailes massives, une longue queue, des cornes et des écailles finement travaillées. Palette noble et lumineuse, avec matériaux nacrés, or ancien et accents célestes ; éviter le dragon générique couvert de flammes. Les états partiels doivent faire apparaître progressivement les écailles, griffes, ailes ou attributs draconiques sur le personnage. L'Incarnation du Dragon divin doit utiliser un modèle 3D complet et contrôlable, avec rig de vol, animations de battement, piqué, virage, attaque, atterrissage et transitions. L'ultime hybride doit utiliser un modèle humanoïde-draconique 3D distinct, et non réutiliser simplement le modèle du dragon complet avec une échelle réduite.

### 8.12 Léviathan — apparence

La manifestation doit évoquer une entité abyssale gigantesque et ancienne. Modèle 3D serpentin massif, anatomie longue et fluide, plaques osseuses, nageoires, appendices, mâchoires puissantes et bioluminescence turquoise dans une palette bleu abyssal très sombre. Pour le joueur-hôte, créer un modèle humanoïde 3D partiellement manifesté : appendices fonctionnels, plaques, nageoires et éléments de mâchoire apparaissent progressivement, sans transformer le joueur en simple monstre marin complet. Les appendices doivent être riggés et animés individuellement, avec points d'ancrage précis pour les compétences. Les effets de pression et de courant doivent souligner le poids des profondeurs sans transformer toutes les attaques en vagues d'eau.

## 9. Directive d'intégration réelle dans le jeu — ne pas s'arrêter au document

**Une fois les 12 magies, les 132 compétences, leurs apparences, leurs animations et leurs effets entièrement conçus et vérifiés, Claude doit les intégrer directement au projet de jeu Vélorne existant.** Le travail ne doit pas s'arrêter à la rédaction des fiches, à la création de maquettes ou à la production de fichiers de conception.

Ordre d'exécution obligatoire :

1. **Terminer la conception** des 12 familles et des 132 compétences, avec leurs apparences, transformations 3D, animations, VFX, SFX, règles de combat, ressources et ultimes.
2. **Effectuer le contrôle de cohérence et le LOOP** contre les 270 compétences historiques. Corriger uniquement les nouvelles compétences qui présentent un doublon mécanique réel. Ne jamais modifier les 270 compétences historiques ni les noms des 12 nouvelles familles.
3. **Préparer les ressources de production** : modèles 3D, rigs, animations, matériaux, textures, effets, sons, icônes, données de compétences et paramètres configurables. Si une ressource ne peut pas être produite automatiquement, créer le fichier, le placeholder fonctionnel clairement identifié ou la tâche d'asset précise nécessaire ; ne pas prétendre qu'un asset final existe s'il n'a pas été créé.
4. **Intégrer les 12 magies dans l'architecture existante** : système de magie, inventaire/collection, déblocage, rareté, Magic Spin, équipement, sélection et attribution des compétences, jauges, temps de recharge, améliorations, sauvegardes et chargement.
5. **Connecter toutes les compétences au combat réel** : entrées joueur, animations, hitboxes, dégâts, coûts, recharge, états, collisions, effets, interactions avec ennemis et boss, interruption, invulnérabilité éventuelle strictement encadrée et retours visuels/sonores.
6. **Intégrer les transformations 3D au personnage et au monde** : transitions, rig, caméra 2.5D, collisions, hitboxes, navigation, interactions avec le décor, limites d'espace, performances et retour à la forme normale.
7. **Rendre les systèmes accessibles dans le jeu** : interface de magie, descriptions, icônes, jauges, sélection, apprentissage, attribution des touches et indications de rareté. Respecter les interfaces et conventions déjà présentes dans le projet.
8. **Garantir les commandes sur les plateformes prévues** : manette, tactile mobile et clavier/souris PC, avec indications adaptées au périphérique utilisé.
9. **Tester réellement** chaque compétence, chaque ultime et chaque transformation, individuellement puis en combinaison. Tester aussi les boss, les sauvegardes, les chargements, les changements de zone, les collisions, les performances mobile/PC et les cas limites.
10. **Livrer une intégration jouable** : ne déclarer une magie intégrée que lorsque ses compétences sont déclenchables et fonctionnelles dans le jeu. Fournir un rapport indiquant pour chaque compétence : conçue, asset créé, intégrée, testée, résultat, problèmes restants.

### Règles de vérité et de sécurité du projet

- Ne jamais remplacer le projet existant par une démo isolée ou un prototype parallèle sans autorisation.
- Avant toute modification, examiner l'architecture, les scènes, les ressources, les conventions de code et les systèmes déjà présents.
- Réutiliser les systèmes existants lorsque c'est approprié ; ne pas dupliquer inutilement les systèmes de magie, de sauvegarde, d'input ou de combat.
- Ne pas supprimer, écraser ou simplifier du contenu existant pour faire de la place aux nouvelles magies.
- Ne pas inventer une réussite : distinguer clairement « conçu », « généré », « intégré », « compilé », « testé » et « validé ».
- Si un blocage technique empêche une intégration complète, terminer tout ce qui est réalisable, isoler précisément le blocage, fournir les fichiers concernés et ne jamais présenter le travail comme terminé.
- L'intégration finale doit se faire dans le vrai projet Vélorne, après achèvement et vérification du contenu, et non dans un document séparé uniquement.
