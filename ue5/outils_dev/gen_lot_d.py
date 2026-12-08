from boss_dsl import *
S = "PROTOTYPE — valeurs provisoires à régler en jeu (dossier PvE v1.2, {}). Règle commune des dragons : annonce d'au moins 0,9 s (min_lecture). Phases à 66 et 33 % (décision du 08/12/2026)."
I, II, III = [1,2,3], [2,3], [3]
R = dict(min_lecture=0.9, grace=1.5, budget_pression=3, respiration=1.8, seuil_interruption=200, duree_transition=2.5, seuils=[0.66, 0.33])

boss("varkharys.json", "DR-01_varkharys", "Varkharys, le Dévoreur de soleils", "boss_varkharys", statut=S.format("D1"),
 non_programme=["soleil captif (ombres mobiles des piliers qui protègent de la lumière) et sol brûlant persistant : à brancher côté Unreal",
                "moments de lucidité de la phase III : respirations normales pour l'instant"],
 pv_max=150000, distance_ideale=6.0, vitesse=4.0, rotation=120, **R,
 patterns=[
  P("DR-01-P01","Souffle solaire",I,[T("gorge",1.0,0.6,1.0,60,[cone(10,60)])],poids=2.5,cooldown=3,angle_max=60),
  P("DR-01-P02","Plongée du zénith",I,[T("ombre",1.1,0.5,1.2,0,[ligne(1.6,3.0,suit_boss=True)],avance=10)],poids=1.5,cooldown=6,dist_min=6),
  P("DR-01-P03","Ailes de fournaise",I,[T("membranes",0.9,0.3,0.9,0,[arc(4.0,80,rotation=90),arc(4.0,80,rotation=-90)])],poids=2,cooldown=3,dist_max=5,angle_min=40),
  P("DR-01-P04","Éclipse ardente",II,[T("foyers",1.0,1.6,0.8,0,[cercle(2.6,ancre="joueur",dx=2,debut=0.0,fin=0.4),cercle(2.6,ancre="joueur",dy=-2.5,debut=0.6,fin=1.0),
     cercle(2.6,ancre="joueur",dy=2.5,debut=1.2,fin=1.6)])],poids=1.2,cooldown=7),
  P("DR-01-P05","Griffe du levant",I,[T("vol_bas",0.9,0.6,1.0,0,[ligne(1.6,3.0,suit_boss=True,dy=1.5)],avance=9)],poids=1.5,cooldown=5,dist_min=4),
  P("DR-01-P06","Pluie de braises",I,[T("braises",0.9,1.0,0.6,0,[cercle(1.4,ancre="joueur",debut=0.0,fin=0.3),cercle(1.4,ancre="joueur",dx=2.5,debut=0.3,fin=0.6),
     cercle(1.4,ancre="joueur",dy=2.5,debut=0.6,fin=0.9)])],poids=1.5,cooldown=4),
  P("DR-01-P07","Rayon du zénith",II,[T("rayon",1.0,1.2,1.0,0,[ligne(14,1.2,rotation=-40,debut=0.0,fin=0.4),ligne(14,1.2,debut=0.4,fin=0.8),ligne(14,1.2,rotation=40,debut=0.8,fin=1.2)])],poids=1.2,cooldown=6,angle_max=60),
  P("DR-01-P08","Cercle de chaleur",II,[T("anneau",1.1,1.0,0.8,0,[anneau(9,6.5,debut=0.4,fin=1.0)])],poids=1,cooldown=10),
  P("DR-01-P09","Cœur solaire",III,[T("plaques",1.0,0.5,2.4,0,[cercle(8.0)])],poids=1,cooldown=14,pression=2),
  P("DR-01-P10","Dernier zénith",III,[T("souffle",1.0,0.6,0.2,60,[cone(10,60)]),T("pique",0.9,0.5,0.2,0,[ligne(1.6,3.0,suit_boss=True)],avance=9),
     T("eclipse",0.9,1.2,2.0,0,[cercle(2.6,ancre="joueur",debut=0.0,fin=0.4),cercle(2.6,ancre="joueur",dx=2.5,debut=0.7,fin=1.1)])],poids=1,cooldown=18,pression=3),
 ])

boss("neragor.json", "DR-02_neragor", "Néragor, le Fléau des abysses", "boss_neragor", statut=S.format("D2"),
 non_programme=["trois profondeurs et jauge de pression du joueur (P01 recentré), cavités de décompression : à brancher côté Unreal",
                "plongée : 30 % des dégâts encaissés (règle commune) à appliquer dans le pont Unreal ; courants et tourbillon : forces à brancher"],
 pv_max=165000, distance_ideale=6.0, vitesse=3.6, rotation=120, **R,
 patterns=[
  P("DR-02-P01","Pression des profondeurs",II,[T("grondement",1.0,1.2,0.8,0,[cercle(4.0,ancre="joueur",debut=0.8,fin=1.2)])],poids=1.2,cooldown=8),
  P("DR-02-P02","Courants contraires",I,[T("courants",1.0,1.4,0.6,0,[ligne(16,2.0,ancre="joueur",dx=-8,dy=2.5),ligne(16,2.0,ancre="joueur",dx=8,dy=-2.5,rotation=180)])],poids=1.5,cooldown=6),
  P("DR-02-P03","Morsure abyssale",I,[T("morsure",0.9,0.4,1.3,80,[ligne(1.6,2.4,suit_boss=True)],avance=7)],poids=2.5,cooldown=2.5,angle_max=45),
  P("DR-02-P04","Fouet de queue",I,[T("queue",0.9,0.3,1.0,0,[arc(5,220,rotation=180)])],poids=2,cooldown=3,dist_max=6,angle_min=80),
  P("DR-02-P05","Voile des profondeurs",II,[T("plongee",0.9,1.2,0.0,0,[],teleport=0),T("surgissement",0.9,0.3,1.2,0,[cercle(2.4,ancre="joueur")])],poids=1.2,cooldown=8),
  P("DR-02-P06","Puits de pression",III,[T("tourbillon",1.0,2.0,1.0,0,[cercle(2.0,debut=1.2,fin=2.0)])],poids=1,cooldown=10),
  P("DR-02-P07","Éperons de fond",I,[T("eperons",0.9,0.9,0.7,0,[ligne(3,1.2,ancre="joueur",dx=-3,debut=0.0,fin=0.3),ligne(3,1.2,ancre="joueur",debut=0.3,fin=0.6),ligne(3,1.2,ancre="joueur",dx=3,debut=0.6,fin=0.9)])],poids=1.2,cooldown=5),
  P("DR-02-P08","Chasse verticale",II,[T("colonne",1.0,0.4,1.2,0,[cercle(2.2,ancre="joueur")])],poids=1.2,cooldown=6),
  P("DR-02-P09","Noyade du silence",III,[T("silence",1.0,1.0,0.0,0,[],teleport=1),T("remontee",0.9,0.5,1.4,0,[ligne(1.6,2.4,suit_boss=True)],avance=8)],poids=1,cooldown=12),
  P("DR-02-P10","Fléau des abysses",III,[T("courant",0.9,1.0,0.1,0,[ligne(16,2.0,ancre="joueur",dx=-8)]),T("voile",0.9,0.8,0.0,0,[],teleport=2),
     T("morsure",0.9,0.4,0.2,60,[ligne(1.6,2.4,suit_boss=True)],avance=6),T("pression",0.9,0.6,2.0,0,[cercle(4.0,ancre="joueur")])],poids=1,cooldown=18,pression=3),
 ], points_arene=[[7,-6],[-7,6],[0,8]])

boss("tharzul.json", "DR-03_tharzul", "Tharz'ul, le Briseur des cieux", "boss_tharzul", statut=S.format("D3") + " Graphie Tharz'ul (décision du 08/12/2026).",
 non_programme=["paratonnerres (protection, cible de P09), charge statique du joueur immobile, plateformes chargées, nuée basse : mécaniques d'arène à brancher côté Unreal",
                "vent tournant de la phase III : force à brancher, jamais vers le vide"],
 pv_max=175000, distance_ideale=7.0, vitesse=4.0, rotation=120, **R,
 patterns=[
  P("DR-03-P01","Foudre de poursuite",I,[T("marques",1.0,1.0,0.6,0,[cercle(1.6,ancre="joueur",dx=1.5,debut=0.0,fin=0.3),cercle(1.6,ancre="joueur",dy=-1.8,debut=0.35,fin=0.65),
     cercle(1.6,ancre="joueur",dy=1.8,debut=0.7,fin=1.0)])],poids=2.5,cooldown=3),
  P("DR-03-P02","Nuée basse",I,[T("nuage",1.0,2.5,0.4,0,[cercle(3.0,ancre="joueur",debut=1.8,fin=2.1)])],poids=1.2,cooldown=8),
  P("DR-03-P03","Charge des nuées",I,[T("passage_haut",1.0,0.5,0.1,0,[ligne(1.6,3.0,suit_boss=True)],avance=9),T("passage_bas",0.9,0.5,0.1,60,[ligne(1.6,3.0,suit_boss=True)],avance=-9),
     T("passage_haut_final",0.9,0.5,1.4,60,[ligne(1.6,3.0,suit_boss=True)],avance=9)],poids=1.2,cooldown=8,dist_min=5),
  P("DR-03-P04","Orage suspendu",II,[T("plateformes",1.0,1.0,0.6,0,[cercle(3.0,ancre="point",point=[6,4],debut=0.6,fin=1.0),cercle(3.0,ancre="point",point=[-6,-4],debut=0.6,fin=1.0)])],poids=1,cooldown=9),
  P("DR-03-P05","Serres du tonnerre",I,[T("serre",1.0,0.3,1.4,0,[cercle(2.0,ancre="joueur")])],poids=1.5,cooldown=4),
  P("DR-03-P06","Éclair en chaîne",II,[T("chaine",1.0,1.0,0.6,0,[ligne(10,1.0,ancre="point",point=[6,4],rotation=180,debut=0.0,fin=0.3),ligne(10,1.0,ancre="point",point=[-4,4],rotation=-90,debut=0.4,fin=0.7)])],poids=1.2,cooldown=6),
  P("DR-03-P07","Anneau de cisaillement",II,[T("anneau",1.1,1.0,0.8,0,[anneau(9,6.5,debut=0.4,fin=1.0)])],poids=1,cooldown=10),
  P("DR-03-P08","Plongeon de nuage",III,[T("disparition",0.9,1.0,0.0,0,[],teleport=0),T("sortie",0.9,0.5,1.4,0,[ligne(1.6,3.0,suit_boss=True)],avance=9)],poids=1.2,cooldown=8),
  P("DR-03-P09","Cœur d'orage",III,[T("boule",1.0,1.2,2.2,0,[cercle(3.0,ancre="joueur",dx=1.0,debut=0.8,fin=1.2)])],poids=1,cooldown=14,pression=2),
  P("DR-03-P10","Briseur des cieux",III,[T("marques",0.9,1.0,0.1,0,[cercle(1.6,ancre="joueur",debut=0.0,fin=0.3),cercle(1.6,ancre="joueur",dx=2,debut=0.4,fin=0.7)]),
     T("nuee",0.9,1.2,0.1,0,[cercle(3.0,ancre="joueur",debut=0.8,fin=1.1)]),T("charge",0.9,0.5,2.0,60,[ligne(1.6,3.0,suit_boss=True)],avance=9)],poids=1,cooldown=18,pression=3),
 ], points_arene=[[8,6]])
print("lot D ok")
