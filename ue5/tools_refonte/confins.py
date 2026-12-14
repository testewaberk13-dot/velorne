# -*- coding: utf-8 -*-
"""Génère la région « Les Confins du Premier Souffle » (id confins) : terrain, eau, masques, apparitions, décor.
Base : le relief du Temple Enfoui décalé de 72 cases vers le sud (même grille 217x169), puis transformé :
Mer des Reflets (lac), Escalier des Sceaux (4 paliers) montant au Foyer. Rejouable (lit le temple, écrit confins)."""
import json, base64, math, os, collections
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M = os.path.join(R, 'Velorne', 'Content', 'Data', 'monde')
def lire(p): return json.load(open(p, encoding='utf-8-sig'))
t = lire(os.path.join(M, 'regions', 'temple', 'region.json'))
nx, nz, step, x0, z0 = t['nx'], t['nz'], t['step'], t['x0'], t['z0'] + 72
H = [row[:] for row in t['heights']]
B = bytearray(base64.b64decode(t['blocked_b64'])); W = bytearray(base64.b64decode(t['water_b64']))
def cell(x, y): return int(round((y - z0) / step)), int(round((x - x0) / step))   # (j, i)
def xy(j, i): return x0 + i * step, z0 + j * step
def dist_seg(px, py, ax, ay, bx, by):
    dx, dy = bx - ax, by - ay; L = dx * dx + dy * dy
    u = max(0, min(1, ((px - ax) * dx + (py - ay) * dy) / L)) if L else 0
    return math.hypot(px - (ax + u * dx), py - (ay + u * dy)), u
LAC = (214, 538, 13)                       # Mer des Reflets
STAIR = (262, 545, 240, 566)               # Escalier des Sceaux -> Foyer
for j in range(nz):
    for i in range(nx):
        x, y = xy(j, i); k = j * nx + i
        d = math.hypot(x - LAC[0], y - LAC[1])
        if d < LAC[2]:                      # lac : eau, franchissable (gué de reflets)
            H[j][i] = -0.95 - 0.5 * (1 - d / LAC[2]); W[k] = 1; B[k] = 0
        ds, u = dist_seg(x, y, *STAIR)
        if ds < 3.2:                        # escalier : 4 paliers
            B[k] = 0; W[k] = 0; H[j][i] = round(0.3 + 0.6 * min(3, int(u * 4)), 3)
        df = math.hypot(x - 240, y - 566)
        if df < 9:                          # le Foyer : plateau dégagé
            B[k] = 0; W[k] = 0; H[j][i] = 2.7
        if df < 12 and df >= 9: B[k] = 0
        if math.hypot(x - 240, y - 512) < 6: B[k] = 0   # seuil dégagé
        if math.hypot(x - 206, y - 560) < 4: B[k] = 0   # salle des absents (secret)
        if y < 504 or y > 576 or x < 192 or x > 288: B[k] = 1   # hors rect
# atteignabilité depuis le seuil
reach = bytearray(nx * nz); j0, i0 = cell(240, 512); q = collections.deque([(j0, i0)]); reach[j0 * nx + i0] = 1; n = 1
while q:
    j, i = q.popleft()
    for dj, di in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        jj, ii = j + dj, i + di
        if 0 <= jj < nz and 0 <= ii < nx and not B[jj * nx + ii] and not reach[jj * nx + ii]:
            reach[jj * nx + ii] = 1; n += 1; q.append((jj, ii))
for nom, (x, y) in {'Foyer': (240, 566), 'Escalier': (262, 545), 'Seuil': (240, 512), 'Absents': (206, 560), 'Reflets': (214, 538)}.items():
    j, i = cell(x, y); assert reach[j * nx + i], nom + ' inaccessible'
enc = lambda b: base64.b64encode(bytes(b)).decode()
sp = lambda kind, x, y, n, r, boss=False: {'kind': kind, 'x': x, 'y': y, 'n': n, 'r': r, 'boss': boss}
reg = {'source': 'refonte missions 12/12/2026 — arc17_region_confins.md (relief dérivé du Temple Enfoui, transformé par tools_refonte/confins.py)',
       'id': 'confins', 'name': 'Les Confins du Premier Souffle', 'rect': [192, 504, 288, 576], 'dark': 0.3, 'music': 'temple', 'water_kind': 'dark',
       'x0': x0, 'z0': z0, 'step': step, 'nx': nx, 'nz': nz, 'heights': H, 'blocked_b64': enc(B), 'water_b64': enc(W), 'reach_b64': enc(reach),
       'reach_from': [240, 512], 'reach_count': n,
       'spawns': [sp('horreur', 240, 522, 2, 3), sp('horreur', 256, 530, 2, 3), sp('ombre_errante', 216, 540, 3, 4), sp('cultiste_nyx', 220, 548, 3, 4),
                  sp('loup_corrompu', 264, 552, 3, 4), sp('horreur', 252, 564, 2, 3), sp('boss_corrompues', 240, 566, 1, 3, True)],
       'npcs': [], 'chests': [{'x': 206.5, 'y': 560.5, 'items': ['fragment_runique', 'gold:2500', 'cristal_magique']},
                              {'x': 280.5, 'y': 520.5, 'items': ['eclat_exception', 'gold:2200']},
                              {'x': 226.5, 'y': 552.5, 'items': ['mithril', 'gold:1800']}],
       'travel': {'id': 'confins', 'n': 'Seuil des Cendres blanches (Confins)', 'x': 240, 'y': 512}}
# décor : celui du Temple, décalé de 72 vers le sud, hors lac / escalier / foyer / seuil
ti = lire(os.path.join(M, 'regions', 'temple', 'instances.json'))['instances']
def libre(x, z):
    if math.hypot(x - LAC[0], z - LAC[1]) < LAC[2] + 1: return False
    if dist_seg(x, z, *STAIR)[0] < 4: return False
    return math.hypot(x - 240, z - 566) > 12 and math.hypot(x - 240, z - 512) > 6
out = []; total = 0
for g in ti:
    xs, cs = [], []
    for k, e in enumerate(g['xf']):
        e2 = e[:]; e2[11] = round(e[11] + 72, 3)
        if libre(e2[9], e2[11]):
            xs.append(e2)
            if g.get('colors'): cs.append(g['colors'][k])
    if xs:
        d = {'mesh': g['mesh'], 'xf': xs}
        if g.get('colors'): d['colors'] = cs
        elif 'colors' in g: d['colors'] = None
        out.append(d); total += len(xs)
reg['instances'] = total
os.makedirs(os.path.join(M, 'regions', 'confins'), exist_ok=True)
json.dump(reg, open(os.path.join(M, 'regions', 'confins', 'region.json'), 'w', encoding='utf-8-sig'), ensure_ascii=False, separators=(',', ':'))
json.dump({'instances': out}, open(os.path.join(M, 'regions', 'confins', 'instances.json'), 'w', encoding='utf-8-sig'), ensure_ascii=False, separators=(',', ':'))
# index + carte
ip = os.path.join(M, 'regions_index.json'); idx = lire(ip)
if not any(x['id'] == 'confins' for x in idx):
    idx.append({'id': 'confins', 'nom': 'Les Confins du Premier Souffle', 'rect': [192, 504, 288, 576], 'voyage': 'confins', 'voyage_nom': 'Seuil des Cendres blanches (Confins)', 'voyage_xy': [240, 512], 'procedural': False, 'music': 'temple'})
    json.dump(idx, open(ip, 'w', encoding='utf-8-sig'), ensure_ascii=False, separators=(',', ':'))
gp = os.path.join(M, 'regions.json'); g = lire(gp); g['map']['h'] = 576
json.dump(g, open(gp, 'w', encoding='utf-8-sig'), ensure_ascii=False, separators=(',', ':'))
# Nyrathos quitte les Terres Corrompues
cp = os.path.join(M, 'regions', 'corrompues', 'region.json'); c = lire(cp)
c['spawns'] = [s for s in c['spawns'] if s['kind'] != 'boss_corrompues']
json.dump(c, open(cp, 'w', encoding='utf-8-sig'), ensure_ascii=False, separators=(',', ':'))
print('confins : atteignables', n, 'instances', total)
