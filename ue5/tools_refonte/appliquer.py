# -*- coding: utf-8 -*-
import arc02_06 as A, arc07_17 as B
from _outils import *
import shutil
for n in range(1, 18):   # repart des données figées pour les arcs non réécrits
    shutil.copyfile(os.path.join(BASE, 'arc%02d.json' % n), os.path.join(SORTIE, 'arc%02d.json' % n))
import dialogues_refonte as DR; DR.appliquer()
A.arc02(); A.arc03(); A.arc04(); A.arc05(); A.arc06()
B.arc07(); B.arc08(); B.arc09(); B.arc10(); B.arc11(); B.arc12(); B.arc13(); B.arc14(); B.arc15(); B.arc17()
B.arc01()
arcs = [Q(n) for n in range(2, 18)]
# relecture depuis la sortie pour vérifier
import json
for n in range(1, 18):
    d = json.load(open(os.path.join(SORTIE, 'arc%02d.json' % n), encoding='utf-8-sig'))
    q = Q(n); q.d = d; q.par_id = {x['id']: x for x in d['quetes']}; arcs.append(q)
e = verifier(arcs); print('kinds invalides :', e)
print('quêtes :', sum(len(json.load(open(os.path.join(SORTIE, 'arc%02d.json' % n), encoding='utf-8-sig'))['quetes']) for n in range(1, 18)))
