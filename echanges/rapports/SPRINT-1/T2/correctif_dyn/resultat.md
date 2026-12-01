# Correctif décors dynamiques + activation P3/P4 (01/12/2026, décision du créateur)

Contrôle rapide (pas de longue boucle de non-régression, à la demande du créateur) :
- réglages par défaut : lod = true, ombres = 'eco' (STATE.shadowEvery = 3 en qualité basse automatique) ;
- coffre (case 21,14) : couvercle 0 → -1,9 rad après ouverture (avant le correctif, il ne bougeait jamais) ;
- cachette (case 8,31) : invisible de loin, visible à proximité ;
- aucune erreur JavaScript.
Non vérifié : flammes animées et ressources épuisées (même boucle, non testées séparément) ; tests t3d_270 / t_nm132 / narr2 non relancés.
