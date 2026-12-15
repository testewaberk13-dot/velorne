import numpy as np, cv2, os
from PIL import Image, ImageDraw
P = '/tmp/planches'; OUT = '/home/claude/velorne_repo/ue5/Velorne/Interface'
S = {k: Image.fromarray(np.dstack([np.load(f'{P}/{k}_rgb.npy'), np.load(f'{P}/{k}_a.npy')]), 'RGBA') for k in ('p1', 'p2', 'p3')}
def raw(k, x, y, w, h): return S[k].crop((x, y, x + w, y + h))
def trim(im):
    bb = im.getchannel('A').point(lambda v: 255 if v > 30 else 0).getbbox(); return im.crop(bb) if bb else im
def fit(im, w, h, marge=0.94):
    im = trim(im); s = min(w / im.width, h / im.height) * marge
    im = im.resize((max(1, round(im.width * s)), max(1, round(im.height * s))), Image.LANCZOS)
    c = Image.new('RGBA', (w, h), (0, 0, 0, 0)); c.alpha_composite(im, ((w - im.width) // 2, (h - im.height) // 2)); return c
def inner(k, x, y, w, h, ins=0.13):   # intérieur d'une case : retire le cadre peint
    dx, dy = round(w * ins), round(h * ins); return raw(k, x + dx, y + dy, w - 2 * dx, h - 2 * dy)
def cell(k, box, i, n):   # i-ème élément d'une rangée de n éléments égaux
    x, y, w, h = box; cw = w / n; return raw(k, round(x + i * cw), y, round(cw), h)
def nine(src, W, H, b, cs, fx=0.5, fy=0.5):
    """reconstruit une texture 9 tranches régulière : coins cs px de la source -> b px, bords échantillonnés hors ornements"""
    a = np.array(src.convert('RGBA')); sh, sw = a.shape[:2]; out = np.zeros((H, W, 4), np.uint8)
    R = lambda p, w, h: cv2.resize(p, (w, h), interpolation=cv2.INTER_AREA if p.shape[1] > w else cv2.INTER_CUBIC)
    for (sy, dy) in ((slice(0, cs), slice(0, b)), (slice(sh - cs, sh), slice(H - b, H))):
        for (sx, dx) in ((slice(0, cs), slice(0, b)), (slice(sw - cs, sw), slice(W - b, W))): out[dy, dx] = R(a[sy, sx], b, b)
    xs = int(sw * fx); ys = int(sh * fy); k = 4
    out[0:b, b:W - b] = R(a[0:cs, xs:xs + k], W - 2 * b, b); out[H - b:H, b:W - b] = R(a[sh - cs:sh, xs:xs + k], W - 2 * b, b)
    out[b:H - b, 0:b] = R(a[ys:ys + k, 0:cs], b, H - 2 * b); out[b:H - b, W - b:W] = R(a[ys:ys + k, sw - cs:sw], b, H - 2 * b)
    out[b:H - b, b:W - b] = R(a[cs:sh - cs, cs:sw - cs], W - 2 * b, H - 2 * b)
    return Image.fromarray(out, 'RGBA')
def hue(im, deg):
    a = np.array(im); hsv = cv2.cvtColor(a[..., :3], cv2.COLOR_RGB2HSV); hsv[..., 0] = (hsv[..., 0].astype(int) + deg // 2) % 180
    a[..., :3] = cv2.cvtColor(hsv, cv2.COLOR_HSV2RGB); return Image.fromarray(a, 'RGBA')
R = {}
# structure
R['ui_cadre'] = nine(raw('p1', 14, 12, 456, 473), 256, 256, 64, 112, 0.31, 0.31)
R['ui_case'] = nine(raw('p1', 15, 726, 181, 173), 128, 128, 32, 44)
R['ui_bouton'] = nine(raw('p1', 470, 440, 288, 129), 128, 128, 32, 40)
R['ui_bouton_actif'] = nine(raw('p1', 770, 439, 296, 130), 128, 128, 32, 40)
R['ui_barre_cadre'] = nine(raw('p3', 1355, 438, 168, 46), 128, 32, 12, 15)
R['ui_embout'] = fit(raw('p1', 862, 16, 116, 141), 96, 48, 1.0)
R['ui_coin'] = fit(raw('p2', 4, 8, 92, 92), 64, 64, 1.0)
m = fit(raw('p3', 1440, 315, 90, 90), 64, 64, 1.0); d = ImageDraw.Draw(m); d.ellipse((17, 17, 47, 47), fill=(12, 14, 22, 255)); R['ui_medaillon'] = m
R['ui_anneau'] = fit(raw('p1', 1091, 573, 292, 342), 128, 128, 1.0)
R['ui_puce'] = fit(raw('p2', 92, 940, 80, 62), 48, 48)
R['ui_embleme'] = fit(raw('p2', 297, 375, 207, 243), 128, 160, 1.0)
g = np.array(raw('p3', 850, 146, 420, 22).convert('L')).astype(float); g = 140 + 115 * (g - g.min()) / max(1, g.max() - g.min())
R['ui_barre_eclat'] = Image.fromarray(cv2.resize(g.clip(0, 255).astype(np.uint8), (256, 32), interpolation=cv2.INTER_CUBIC)).convert('RGB')
# navigation
r14 = (1007, 518, 336, 73); r20 = (1007, 597, 336, 72); r12 = (1007, 436, 336, 75)
R['icone_perso'] = fit(raw('p2', 10, 745, 112, 125), 128, 128)
R['icone_sac'] = fit(raw('p3', 435, 558, 100, 101), 128, 128)
R['icone_carte'] = fit(cell('p3', r20, 4, 5), 128, 128)
R['icone_quetes'] = fit(cell('p3', r20, 1, 5), 128, 128)
R['icone_groupe'] = fit(cell('p3', r20, 3, 5), 128, 128)
R['icone_reglages'] = fit(cell('p3', r20, 0, 5), 128, 128)
R['icone_menu'] = fit(cell('p3', r14, 4, 5), 128, 128)
R['icone_epee'] = fit(cell('p3', r14, 0, 5), 128, 128)
# magies
R['icone_ombre'] = fit(raw('p3', 537, 733, 131, 131), 256, 256)
R['icone_glace'] = fit(raw('p3', 671, 733, 129, 131), 256, 256)
R['icone_feu'] = fit(raw('p3', 803, 733, 118, 129), 256, 256)
R['icone_arcane'] = fit(raw('p3', 923, 733, 109, 129), 256, 256)
R['icone_nature'] = fit(raw('p3', 1033, 733, 111, 129), 256, 256)
R['icone_lumiere'] = fit(raw('p2', 489, 748, 112, 122), 256, 256)
R['icone_foudre'] = fit(cell('p3', (545, 875, 593, 112), 2, 6), 256, 256)
R['icone_vent'] = fit(raw('p2', 1311, 636, 87, 102), 256, 256)
# attributs, ressources, statistiques
R['attr_force'] = fit(raw('p2', 128, 745, 115, 125), 128, 128)
R['attr_magie'] = fit(raw('p2', 1014, 528, 71, 88), 128, 128)
R['attr_intelligence'] = fit(raw('p2', 617, 629, 115, 115), 128, 128)
R['attr_vitalite'] = fit(raw('p2', 932, 530, 77, 87), 128, 128)
R['attr_agilite'] = fit(cell('p3', r14, 2, 5), 128, 128)
R['res_pv'] = fit(raw('p2', 667, 531, 90, 86), 128, 128)
R['res_pm'] = fit(raw('p2', 765, 525, 74, 92), 128, 128)
R['res_end'] = fit(raw('p2', 847, 524, 79, 102), 128, 128)
R['stat_defphys'] = fit(cell('p3', r14, 1, 5), 128, 128)
R['stat_defmag'] = hue(R['stat_defphys'], 200)
# équipement (intérieur des cases peintes), consommables, objets
R['slot_tete'] = fit(inner('p3', 20, 443, 105, 107), 128, 128, 1.0)
R['slot_torse'] = fit(inner('p3', 127, 443, 103, 104), 128, 128, 1.0)
R['slot_arme'] = fit(inner('p3', 231, 443, 101, 104), 128, 128, 1.0)
R['slot_bottes'] = fit(cell('p3', r14, 2, 5), 128, 128)
R['slot_acc2'] = fit(inner('p3', 20, 558, 105, 102), 128, 128, 1.0)
R['slot_acc4'] = fit(inner('p3', 333, 558, 101, 101), 128, 128, 1.0)
R['conso_vie'] = fit(raw('p2', 27, 622, 84, 118), 128, 128)
R['conso_mana'] = fit(raw('p2', 124, 622, 83, 118), 128, 128)
R['conso_autre'] = fit(raw('p2', 220, 621, 84, 118), 128, 128)
R['item_materiau'] = fit(raw('p2', 927, 634, 100, 107), 128, 128)
R['item_quete'] = fit(raw('p2', 509, 627, 101, 118), 128, 128)
for n, im in R.items(): im.save(os.path.join(OUT, n + '.png'))
print(len(R), 'fichiers écrits')
# planche de contrôle
names = list(R); cols = 10; sz = 140; H = (len(names) + cols - 1) // cols
sheet = Image.new('RGBA', (cols * sz, H * (sz + 16)), (26, 28, 38, 255)); d = ImageDraw.Draw(sheet)
for i, n in enumerate(names):
    im = R[n]; s = min(128 / im.width, 128 / im.height); t = im.resize((max(1, int(im.width * s)), max(1, int(im.height * s))))
    x, y = (i % cols) * sz, (i // cols) * (sz + 16); sheet.alpha_composite(t.convert('RGBA'), (x + 6, y + 4)); d.text((x + 4, y + 134), n, fill=(230, 210, 150))
sheet.convert('RGB').save('/tmp/planches/controle.png')
