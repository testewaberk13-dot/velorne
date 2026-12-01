# Liste des identifiants de missions du code de jeu3d (sprint1/v2.1)

Généré par `tools/export_jeu3d/export_aventure.mjs`. **74 identifiants** : `q001` à `q072` (72) et `d01`, `d02`.

- **Mission narrative** : définie dans `MISSIONS` (aventure_data.js / aventure_data2.js), avec plusieurs étapes. **44** au total (42 parmi q001-q072, plus d01 et d02). C'est le chiffre « 44 missions » du dossier.
- **Principale de l'arc** : mission narrative de type « Principale de l'arc » (une par arc).
- **Quête secondaire** : `SIDEQ` (row3.js, bosses.js, row5.js…), une seule étape (en général « kill »). **30** au total.

| Id | Nom | Arc | Catégorie | Étapes | Fichier |
|---|---|---|---|---|---|
| d01 | Les Abysses du Silence | a6 · Archéologues d'Aether | Mission narrative | 7 (visit, read, read, riddle, read, kill, talk) | js/aventure_data2.js |
| d02 | Les Ruines d'Aether | a6 · Archéologues d'Aether | Mission narrative | 6 (read, read, riddle, read, kill, talk) | js/aventure_data2.js |
| q001 | Le registre d'Édran | a1 · Débuts à Brumeval | Mission narrative | 4 (read, read, read, talk) | js/aventure_data.js |
| q002 | Les lanternes éteintes | a1 · Débuts à Brumeval | Mission narrative | 5 (read, read, read, kill, talk) | js/aventure_data.js |
| q003 | Ce que Torven a vu | a1 · Débuts à Brumeval | Mission narrative | 3 (read, kill, talk) | js/aventure_data.js |
| q004 | La source amère | a1 · Débuts à Brumeval | Mission narrative | 4 (read, kill, item, talk) | js/aventure_data.js |
| q005 | Le coffre de Bérick | a1 · Débuts à Brumeval | Mission narrative | 2 (read, choice) | js/aventure_data.js |
| q006 | Les noms du cimetière | a1 · Débuts à Brumeval | Mission narrative | 4 (read, read, read, talk) | js/aventure_data.js |
| q007 | La page manquante d'Orlan | a1 · Débuts à Brumeval | Mission narrative | 2 (visit, talk) | js/aventure_data.js |
| q008 | Le souffle du roi | a1 · Débuts à Brumeval | Principale de l'arc | 3 (read, kill, talk) | js/aventure_data.js |
| q009 | Les cols hurlants | a2 · Les Quatre Veilleurs | Quête secondaire | 1 (kill) | js/row3.js |
| q010 | Le géant qui commande au vent | a2 · Les Quatre Veilleurs | Quête secondaire | 1 (kill) | js/row3.js |
| q011 | Le message de Selyne | a2 · Les Quatre Veilleurs | Mission narrative | 3 (talk, read, talk) | js/aventure_data.js |
| q012 | L'écho des cimes | a2 · Les Quatre Veilleurs | Mission narrative | 3 (read, kill, talk) | js/aventure_data.js |
| q013 | Les noms sur la borne | a2 · Les Quatre Veilleurs | Mission narrative | 3 (read, read, talk) | js/aventure_data.js |
| q014 | Ce qui reste de l'Éclipse | a2 · Les Quatre Veilleurs | Principale de l'arc | 2 (kill, talk) | js/aventure_data.js |
| q015 | Le cœur qui bat trop vite | a2 · Les Quatre Veilleurs | Mission narrative | 3 (read, kill, talk) | js/aventure_data.js |
| q016 | Le dernier Veilleur | a2 · Les Quatre Veilleurs | Principale de l'arc | 3 (read, kill, talk) | js/aventure_data.js |
| q017 | Les noyés de la baie | a3 · Peuples de la mer | Quête secondaire | 1 (kill) | js/bosses.js |
| q018 | Le capitaine qui ne meurt pas | a3 · Peuples de la mer | Quête secondaire | 1 (kill) | js/bosses.js |
| q019 | Le chant des baleines | a3 · Peuples de la mer | Quête secondaire | 1 (kill) | js/row3.js |
| q020 | Le roi des pillards | a3 · Peuples de la mer | Quête secondaire | 1 (kill) | js/row3.js |
| q021 | Les corsaires des sirènes | a3 · Peuples de la mer | Quête secondaire | 1 (kill) | js/row4.js |
| q022 | Le chant de Nérissa | a3 · Peuples de la mer | Quête secondaire | 1 (kill) | js/row4.js |
| q023 | Le journal de la Fortune grise | a3 · Peuples de la mer | Mission narrative | 3 (read, read, talk) | js/aventure_data.js |
| q024 | Le chant de la conque | a3 · Peuples de la mer | Principale de l'arc | 3 (read, kill, talk) | js/aventure_data.js |
| q025 | Routes sûres | a4 · Routes commerciales et peuples | Quête secondaire | 1 (kill) | js/bosses.js |
| q026 | La couronne de paille | a4 · Routes commerciales et peuples | Quête secondaire | 1 (kill) | js/bosses.js |
| q027 | Le sel et le sable | a4 · Routes commerciales et peuples | Quête secondaire | 1 (kill) | js/bosses.js |
| q028 | Le djinn qui ment | a4 · Routes commerciales et peuples | Quête secondaire | 1 (kill) | js/bosses.js |
| q029 | Les cols gardés | a4 · Routes commerciales et peuples | Quête secondaire | 1 (kill) | js/bosses.js |
| q030 | Le roi de fer | a4 · Routes commerciales et peuples | Quête secondaire | 1 (kill) | js/bosses.js |
| q031 | La route du sel | a4 · Routes commerciales et peuples | Mission narrative | 3 (read, read, talk) | js/aventure_data.js |
| q032 | Le péage de fer | a4 · Routes commerciales et peuples | Mission narrative | 3 (read, kill, choice) | js/aventure_data.js |
| q033 | Le chant des panthères | a5 · Créatures et liens | Quête secondaire | 1 (kill) | js/bosses.js |
| q034 | La reine-serpent | a5 · Créatures et liens | Quête secondaire | 1 (kill) | js/bosses.js |
| q035 | La clochette du nid | a5 · Créatures et liens | Mission narrative | 3 (read, read, talk) | js/aventure_data.js |
| q036 | Celle qui attend | a5 · Créatures et liens | Mission narrative | 3 (item, visit, talk) | js/aventure_data.js |
| q037 | Les baleines égarées | a5 · Créatures et liens | Mission narrative | 3 (read, visit, talk) | js/aventure_data2.js |
| q038 | Le col des loups | a5 · Créatures et liens | Mission narrative | 3 (visit, read, choice) | js/aventure_data2.js |
| q039 | Le griffon blessé | a5 · Créatures et liens | Mission narrative | 3 (item, visit, talk) | js/aventure_data2.js |
| q040 | Le lien | a5 · Créatures et liens | Principale de l'arc | 2 (visit, talk) | js/aventure_data2.js |
| q041 | Éclats chantants | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/bosses.js |
| q042 | Le cœur de la forêt | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/bosses.js |
| q043 | Les gardiens endormis | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/row4.js |
| q044 | Le dernier gardien | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/row4.js |
| q045 | Les mineurs maudits | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/row5.js |
| q046 | Le roi sous la montagne | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/row5.js |
| q047 | Les gardiens du seuil | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/row5.js |
| q048 | L'Oracle enfoui | a6 · Archéologues d'Aether | Quête secondaire | 1 (kill) | js/row5.js |
| q049 | Ce qui marche dans l'ombre | a7 · Ombres et corruption | Quête secondaire | 1 (kill) | js/row3.js |
| q050 | Le chevalier qui a trahi l'Aube | a7 · Ombres et corruption | Quête secondaire | 1 (kill) | js/row3.js |
| q051 | Purifier le sol | a7 · Ombres et corruption | Quête secondaire | 1 (kill) | js/row4.js |
| q052 | Le rejeton de Nyx | a7 · Ombres et corruption | Quête secondaire | 1 (kill) | js/row4.js |
| q053 | La sève noire | a7 · Ombres et corruption | Mission narrative | 3 (read, kill, talk) | js/aventure_data.js |
| q054 | Le Sans-Nom | a7 · Ombres et corruption | Principale de l'arc | 3 (read, kill, talk) | js/aventure_data.js |
| q055 | Les noms grattés | a7 · Ombres et corruption | Mission narrative | 4 (read, read, read, talk) | js/aventure_data2.js |
| q056 | Le dernier sceau | a7 · Ombres et corruption | Principale de l'arc | 3 (read, kill, talk) | js/aventure_data2.js |
| q057 | Les rubans du chêne | a8 · Destinées personnelles | Mission narrative | 3 (talk, talk, visit) | js/aventure_data.js |
| q058 | Le médaillon de Bérick | a8 · Destinées personnelles | Mission narrative | 2 (read, choice) | js/aventure_data.js |
| q059 | La carte d'Orlan | a8 · Destinées personnelles | Mission narrative | 2 (wait, talk) | js/aventure_data2.js |
| q060 | Les voix de Vélorne | a8 · Destinées personnelles | Mission narrative | 5 (talk, talk, talk, talk, talk) | js/aventure_data2.js |
| q061 | La dernière garde du fossoyeur | a8 · Destinées personnelles | Mission narrative | 3 (read, visit, talk) | js/aventure_data2.js |
| q062 | Les trois lumières de Selyne | a8 · Destinées personnelles | Mission narrative | 4 (visit, visit, visit, talk) | js/aventure_data2.js |
| q063 | Les dettes de Bérick | a8 · Destinées personnelles | Mission narrative | 2 (kill, choice) | js/aventure_data2.js |
| q064 | Kaël le chasseur | a8 · Destinées personnelles | Mission narrative | 2 (kill, talk) | js/aventure_data2.js |
| q065 | Épreuve du magma | a9 · Épreuves légendaires | Quête secondaire | 1 (kill) | js/row5.js |
| q066 | Le cœur de la montagne | a9 · Épreuves légendaires | Quête secondaire | 1 (kill) | js/row5.js |
| q067 | L'épreuve du givre | a9 · Épreuves légendaires | Mission narrative | 2 (kill, talk) | js/aventure_data2.js |
| q068 | L'épreuve des sables | a9 · Épreuves légendaires | Mission narrative | 2 (kill, talk) | js/aventure_data2.js |
| q069 | L'épreuve des âmes | a9 · Épreuves légendaires | Mission narrative | 2 (kill, talk) | js/aventure_data2.js |
| q070 | L'épreuve du volcan | a9 · Épreuves légendaires | Mission narrative | 2 (kill, talk) | js/aventure_data2.js |
| q071 | L'épreuve des astres | a9 · Épreuves légendaires | Mission narrative | 2 (kill, talk) | js/aventure_data2.js |
| q072 | Le seuil des dragons | a9 · Épreuves légendaires | Principale de l'arc | 3 (read, kill, talk) | js/aventure_data2.js |
