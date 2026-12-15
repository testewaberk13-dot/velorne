# Génère les éléments graphiques de l'interface (PNG, fond transparent) dans Interface/ : ornements d'angle, icônes d'attributs,
# de ressources, de résistances, silhouettes d'emplacements d'équipement, emblème, médaillons de touches.
# Dessin vectoriel suréchantillonné (x4) puis réduit : bords lisses. Les icônes restent PROVISOIRES (celles de l'artiste les remplaceront).
import math, os
from PIL import Image, ImageDraw, ImageFilter

OUT = os.path.join(os.path.dirname(__file__), '..', 'Interface'); os.makedirs(OUT, exist_ok=True)
N = 96          # taille finale des icônes
SS = 4          # suréchantillonnage
S = N * SS

GOLD = (212, 170, 86, 255); GOLD_D = (140, 108, 52, 255); IVORY = (236, 230, 214, 255)
def canvas(size=S): return Image.new('RGBA', (size, size), (0, 0, 0, 0))
def P(pts, size=S): return [(x * size, y * size) for x, y in pts]
def save(im, name, size=N):
    im.resize((size, size), Image.LANCZOS).save(os.path.join(OUT, name + '.png'))
def glow(im, col, rad, strength=1.0):
    g = Image.new('RGBA', im.size, (0, 0, 0, 0)); a = im.split()[3].point(lambda v: int(v * strength))
    tint = Image.new('RGBA', im.size, col); g = Image.composite(tint, g, a).filter(ImageFilter.GaussianBlur(rad)); return g
def shaded(poly_pts, top, bot, size=S, outline=None, w=0):
    """Polygone rempli d'un dégradé vertical."""
    m = Image.new('L', (size, size), 0); ImageDraw.Draw(m).polygon(P(poly_pts, size), fill=255)
    return gradient_mask(m, top, bot, size, outline, w, poly_pts)
def gradient_mask(m, top, bot, size, outline=None, w=0, poly_pts=None):
    g = Image.new('RGBA', (size, size)); gd = ImageDraw.Draw(g)
    for y in range(size):
        t = y / (size - 1); gd.line((0, y, size, y), fill=tuple(int(top[i] + (bot[i] - top[i]) * t) for i in range(4)))
    out = Image.new('RGBA', (size, size), (0, 0, 0, 0)); out.paste(g, (0, 0), m)
    if outline and poly_pts:
        ImageDraw.Draw(out).line(P(poly_pts + [poly_pts[0]], size), fill=outline, width=w, joint='curve')
    return out
def lerp(a, b, t): return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(len(a)))

# ───────────────────────── ornements ─────────────────────────
def corner_ornament():
    """Angle haut-gauche d'un cadre : équerre dorée fine, petit losange, filet intérieur. 64 px."""
    n = 64; k = 4; s = n * k
    im = Image.new('RGBA', (s, s), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.line([(6 * k, 40 * k), (6 * k, 6 * k), (40 * k, 6 * k)], fill=GOLD, width=3 * k // 2, joint='curve')
    d.line([(11 * k, 30 * k), (11 * k, 11 * k), (30 * k, 11 * k)], fill=GOLD_D, width=k // 2 + 1, joint='curve')
    cx = cy = 6 * k
    d.polygon([(cx, cy - 6 * k), (cx + 6 * k, cy), (cx, cy + 6 * k), (cx - 6 * k, cy)], fill=(20, 16, 10, 255), outline=GOLD, width=k // 2 + 1)
    d.polygon([(cx, cy - 3 * k), (cx + 3 * k, cy), (cx, cy + 3 * k), (cx - 3 * k, cy)], fill=GOLD)
    for a in (40, 46):   # petites perles le long des bras
        d.ellipse((6 * k - 1.2 * k, a * k - 1.2 * k, 6 * k + 1.2 * k, a * k + 1.2 * k), fill=GOLD); d.ellipse((a * k - 1.2 * k, 6 * k - 1.2 * k, a * k + 1.2 * k, 6 * k + 1.2 * k), fill=GOLD)
    im.resize((n, n), Image.LANCZOS).save(os.path.join(OUT, 'ui_coin.png'))

def cap_ornament():
    """Embout de barre de boss (côté gauche) : pointe dorée. 96x48."""
    w, h, k = 96, 48, 4
    im = Image.new('RGBA', (w * k, h * k), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    pts = [(2, 24), (22, 6), (46, 6), (46, 42), (22, 42)]
    d.polygon([(x * k, y * k) for x, y in pts], fill=(22, 18, 12, 255), outline=GOLD, width=3 * k // 2)
    d.polygon([(10 * k, 24 * k), (24 * k, 14 * k), (24 * k, 34 * k)], fill=GOLD)
    d.line([(52 * k, 8 * k), (94 * k, 8 * k)], fill=GOLD_D, width=k); d.line([(52 * k, 40 * k), (94 * k, 40 * k)], fill=GOLD_D, width=k)
    d.ellipse((50 * k, 21 * k, 56 * k, 27 * k), fill=GOLD)
    im.resize((w, h), Image.LANCZOS).save(os.path.join(OUT, 'ui_embout.png'))

def medallion():
    """Médaillon rond de touche / bouton. 64 px."""
    n = 64; k = 4; s = n * k
    im = Image.new('RGBA', (s, s), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.ellipse((4 * k, 4 * k, 60 * k, 60 * k), fill=(8, 9, 13, 235), outline=GOLD, width=3 * k // 2)
    d.ellipse((9 * k, 9 * k, 55 * k, 55 * k), outline=GOLD_D, width=k // 2 + 1)
    im.resize((n, n), Image.LANCZOS).save(os.path.join(OUT, 'ui_medaillon.png'))

def portrait_ring():
    """Anneau de portrait (transparent au centre) : or, filet sombre, petites pointes aux quatre points cardinaux. 128 px."""
    n = 128; k = 4; s = n * k; c = s // 2
    im = Image.new('RGBA', (s, s), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.ellipse((2 * k, 2 * k, 126 * k, 126 * k), outline=(10, 8, 6, 255), width=5 * k)
    d.ellipse((4 * k, 4 * k, 124 * k, 124 * k), outline=GOLD, width=3 * k)
    d.ellipse((9 * k, 9 * k, 119 * k, 119 * k), outline=GOLD_D, width=k)
    for a in range(4):
        ang = math.radians(a * 90 - 90)
        cx = c + math.cos(ang) * 60 * k; cy = c + math.sin(ang) * 60 * k
        d.polygon([(cx + math.cos(ang) * 4 * k, cy + math.sin(ang) * 4 * k), (cx - math.sin(ang) * 4 * k, cy + math.cos(ang) * 4 * k),
                   (cx - math.cos(ang) * 4 * k, cy - math.sin(ang) * 4 * k), (cx + math.sin(ang) * 4 * k, cy - math.cos(ang) * 4 * k)], fill=GOLD)
    im.resize((n, n), Image.LANCZOS).save(os.path.join(OUT, 'ui_anneau.png'))

def portrait_hero():
    """Portrait provisoire rond (silhouette de héros casquée), à remplacer par le vrai portrait. 128 px."""
    n = 128; k = 4; s = n * k
    im = Image.new('RGBA', (s, s), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    bg = Image.new('RGBA', (s, s)); bd = ImageDraw.Draw(bg)
    for y in range(s): bd.line((0, y, s, y), fill=lerp((46, 52, 74, 255), (14, 16, 24, 255), y / s))
    m = Image.new('L', (s, s), 0); ImageDraw.Draw(m).ellipse((6 * k, 6 * k, 122 * k, 122 * k), fill=255)
    im.paste(bg, (0, 0), m)
    d = ImageDraw.Draw(im)
    d.pieslice((22 * k, 76 * k, 106 * k, 190 * k), 180, 360, fill=(70, 76, 96, 255))                         # épaules
    d.ellipse((44 * k, 30 * k, 84 * k, 82 * k), fill=(196, 168, 140, 255))                                  # visage
    d.pieslice((40 * k, 22 * k, 88 * k, 64 * k), 180, 360, fill=(36, 30, 28, 255))                          # cheveux
    d.rectangle((40 * k, 40 * k, 46 * k, 70 * k), fill=(36, 30, 28, 255)); d.rectangle((82 * k, 40 * k, 88 * k, 70 * k), fill=(36, 30, 28, 255))
    im2 = Image.new('RGBA', (s, s), (0, 0, 0, 0)); im2.paste(im, (0, 0), m)
    im2.resize((n, n), Image.LANCZOS).save(os.path.join(OUT, 'portrait_rond.png'))

def emblem():
    """Emblème de l'arbre blanc (bannière de la fiche). 128x160."""
    w, h, k = 128, 160, 4
    im = Image.new('RGBA', (w * k, h * k), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    pts = [(6, 4), (122, 4), (122, 128), (64, 156), (6, 128)]
    d.polygon([(x * k, y * k) for x, y in pts], fill=(18, 30, 58, 255), outline=GOLD, width=3 * k // 2)
    d.polygon([(12 * k, 10 * k), (116 * k, 10 * k), (116 * k, 122 * k), (64 * k, 148 * k), (12 * k, 122 * k)], outline=GOLD_D, width=k)
    W = (226, 232, 244, 255)
    d.line([(64 * k, 120 * k), (64 * k, 52 * k)], fill=W, width=4 * k)
    for (x1, y1, x2, y2) in [(64, 100, 40, 76), (64, 100, 88, 76), (64, 82, 34, 58), (64, 82, 94, 58), (64, 66, 46, 40), (64, 66, 82, 40), (64, 54, 64, 30)]:
        d.line([(x1 * k, y1 * k), (x2 * k, y2 * k)], fill=W, width=3 * k)
        d.ellipse(((x2 - 4) * k, (y2 - 4) * k, (x2 + 4) * k, (y2 + 4) * k), fill=W)
    d.ellipse((50 * k, 118 * k, 78 * k, 130 * k), fill=W)
    im.resize((w, h), Image.LANCZOS).save(os.path.join(OUT, 'ui_embleme.png'))

# ───────────────────────── icônes ─────────────────────────
def icon(name, drawer, tint=None):
    im = canvas(); d = ImageDraw.Draw(im); drawer(d, im)
    if tint: im.alpha_composite(glow(im, tint, 10 * SS // 2, 0.7), (0, 0)); im2 = canvas(); im2.alpha_composite(glow(im, tint, 10 * SS // 2, 0.7)); im2.alpha_composite(im); im = im2
    save(im, name)

def grad_poly(im, pts, top, bot, outline=None, w=0):
    im.alpha_composite(shaded(pts, top, bot, S, outline, w))

def heart(d, im):
    pts = []
    for i in range(100):
        t = i / 100 * 2 * math.pi
        x = 16 * math.sin(t) ** 3; y = -(13 * math.cos(t) - 5 * math.cos(2 * t) - 2 * math.cos(3 * t) - math.cos(4 * t))
        pts.append((0.5 + x / 36, 0.46 + y / 36))
    grad_poly(im, pts, (255, 110, 110, 255), (150, 20, 30, 255), (70, 8, 12, 255), 3 * SS)
def drop(d, im):
    pts = [(0.5, 0.1), (0.72, 0.46), (0.74, 0.62), (0.66, 0.78), (0.5, 0.86), (0.34, 0.78), (0.26, 0.62), (0.28, 0.46)]
    grad_poly(im, pts, (130, 210, 255, 255), (30, 90, 220, 255), (10, 30, 90, 255), 3 * SS)
    d.ellipse(P([(0.40, 0.50), (0.48, 0.60)])[0] + P([(0.40, 0.50), (0.48, 0.60)])[1], fill=(255, 255, 255, 140))
def bolt(d, im):
    pts = [(0.58, 0.08), (0.28, 0.54), (0.47, 0.54), (0.38, 0.92), (0.74, 0.42), (0.54, 0.42)]
    grad_poly(im, pts, (255, 240, 130, 255), (240, 150, 20, 255), (90, 50, 5, 255), 3 * SS)
def fist(d, im):
    grad_poly(im, [(0.26, 0.40), (0.34, 0.26), (0.66, 0.26), (0.76, 0.40), (0.76, 0.66), (0.62, 0.84), (0.38, 0.84), (0.26, 0.66)], (255, 130, 110, 255), (170, 30, 30, 255), (70, 8, 10, 255), 3 * SS)
    for i in range(4):
        x = 0.30 + i * 0.12
        d.line(P([(x, 0.30), (x, 0.50)]), fill=(90, 12, 14, 255), width=2 * SS)
    d.line(P([(0.30, 0.52), (0.72, 0.52)]), fill=(90, 12, 14, 255), width=2 * SS)
def starburst(d, im):
    pts = []
    for i in range(16):
        a = math.radians(-90 + i * 22.5); r = 0.42 if i % 2 == 0 else 0.16
        pts.append((0.5 + r * math.cos(a), 0.5 + r * math.sin(a)))
    grad_poly(im, pts, (240, 170, 255, 255), (130, 50, 200, 255), (50, 10, 90, 255), 3 * SS)
    d.ellipse(P([(0.43, 0.43), (0.57, 0.57)])[0] + P([(0.43, 0.43), (0.57, 0.57)])[1], fill=(255, 255, 255, 230))
def book(d, im):
    grad_poly(im, [(0.14, 0.24), (0.48, 0.30), (0.48, 0.84), (0.14, 0.76)], (120, 190, 255, 255), (30, 80, 190, 255), (10, 25, 80, 255), 3 * SS)
    grad_poly(im, [(0.86, 0.24), (0.52, 0.30), (0.52, 0.84), (0.86, 0.76)], (90, 160, 245, 255), (25, 65, 170, 255), (10, 25, 80, 255), 3 * SS)
    for y in (0.42, 0.52, 0.62):
        d.line(P([(0.20, y), (0.42, y + 0.04)]), fill=(220, 238, 255, 200), width=2 * SS); d.line(P([(0.80, y), (0.58, y + 0.04)]), fill=(220, 238, 255, 200), width=2 * SS)
def leafheart(d, im):
    pts = []
    for i in range(100):
        t = i / 100 * 2 * math.pi
        x = 16 * math.sin(t) ** 3; y = -(13 * math.cos(t) - 5 * math.cos(2 * t) - 2 * math.cos(3 * t) - math.cos(4 * t))
        pts.append((0.5 + x / 36, 0.46 + y / 36))
    grad_poly(im, pts, (150, 240, 130, 255), (30, 140, 50, 255), (10, 60, 20, 255), 3 * SS)
def wing(d, im):
    pts = [(0.14, 0.78), (0.20, 0.50), (0.38, 0.24), (0.66, 0.12), (0.86, 0.16), (0.70, 0.30), (0.78, 0.34), (0.62, 0.48), (0.68, 0.54), (0.50, 0.66), (0.52, 0.76), (0.34, 0.78)]
    grad_poly(im, pts, (255, 232, 140, 255), (220, 140, 30, 255), (100, 60, 8, 255), 3 * SS)
def shield(top, bot, ol):
    def f(d, im):
        grad_poly(im, [(0.5, 0.10), (0.80, 0.20), (0.78, 0.55), (0.5, 0.90), (0.22, 0.55), (0.20, 0.20)], top, bot, ol, 3 * SS)
        d.line(P([(0.5, 0.18), (0.5, 0.80)]), fill=(255, 255, 255, 110), width=2 * SS)
    return f
def flame(d, im):
    pts = [(0.5, 0.08), (0.66, 0.34), (0.76, 0.52), (0.72, 0.74), (0.58, 0.88), (0.42, 0.88), (0.28, 0.74), (0.26, 0.52), (0.36, 0.40), (0.42, 0.52), (0.46, 0.30)]
    grad_poly(im, pts, (255, 220, 90, 255), (230, 60, 20, 255), (100, 20, 6, 255), 3 * SS)
def snow(d, im):
    for a in range(0, 180, 60):
        r = math.radians(a); x, y = 0.4 * math.cos(r), 0.4 * math.sin(r)
        d.line(P([(0.5 - x, 0.5 - y), (0.5 + x, 0.5 + y)]), fill=(180, 230, 255, 255), width=4 * SS)
    for a in range(0, 360, 60):
        r = math.radians(a); bx, by = 0.5 + 0.30 * math.cos(r), 0.5 + 0.30 * math.sin(r)
        for da in (-35, 35):
            r2 = math.radians(a + da); d.line(P([(bx, by), (bx + 0.11 * math.cos(r2), by + 0.11 * math.sin(r2))]), fill=(180, 230, 255, 255), width=3 * SS)
def moon(d, im):
    m = Image.new('L', (S, S), 0); md = ImageDraw.Draw(m); md.ellipse(P([(0.18, 0.14), (0.82, 0.86)])[0] + P([(0.18, 0.14), (0.82, 0.86)])[1], fill=255)
    md.ellipse(P([(0.36, 0.06), (1.0, 0.78)])[0] + P([(0.36, 0.06), (1.0, 0.78)])[1], fill=0)
    im.alpha_composite(gradient_mask(m, (200, 130, 255, 255), (90, 30, 170, 255), S))
def bolt_res(d, im): bolt(d, im)

# silhouettes d'équipement (trait doré fin sur transparence, remplissage sombre)
def sil(draw_fn):
    def f(d, im):
        draw_fn(d)
    return f
def L(d, pts, closed=True, w=3):
    p = P(pts + ([pts[0]] if closed else []))
    return d.line(p, fill=GOLD, width=w * SS, joint='curve')
def Fill(d, pts): d.polygon(P(pts), fill=(30, 26, 20, 255))
def s_arme(d):
    Fill(d, [(0.50, 0.06), (0.58, 0.18), (0.58, 0.62), (0.42, 0.62), (0.42, 0.18)]); L(d, [(0.50, 0.06), (0.58, 0.18), (0.58, 0.62), (0.42, 0.62), (0.42, 0.18)])
    L(d, [(0.30, 0.64), (0.70, 0.64)]); L(d, [(0.50, 0.64), (0.50, 0.86)], False, 5); d.ellipse(P([(0.45, 0.86), (0.55, 0.94)])[0] + P([(0.45, 0.86), (0.55, 0.94)])[1], outline=GOLD, width=3 * SS)
def s_casque(d):
    pts = [(0.22, 0.60), (0.22, 0.38), (0.34, 0.20), (0.50, 0.14), (0.66, 0.20), (0.78, 0.38), (0.78, 0.60), (0.66, 0.78), (0.58, 0.78), (0.58, 0.56), (0.42, 0.56), (0.42, 0.78), (0.34, 0.78)]
    Fill(d, pts); L(d, pts); L(d, [(0.50, 0.14), (0.50, 0.50)], False)
def s_torse(d):
    pts = [(0.30, 0.16), (0.42, 0.22), (0.58, 0.22), (0.70, 0.16), (0.88, 0.30), (0.80, 0.46), (0.72, 0.42), (0.72, 0.86), (0.28, 0.86), (0.28, 0.42), (0.20, 0.46), (0.12, 0.30)]
    Fill(d, pts); L(d, pts); L(d, [(0.50, 0.26), (0.50, 0.84)], False, 2)
def s_gants(d):
    pts = [(0.30, 0.46), (0.30, 0.20), (0.38, 0.20), (0.38, 0.40), (0.44, 0.14), (0.52, 0.14), (0.52, 0.40), (0.58, 0.16), (0.66, 0.16), (0.64, 0.46), (0.74, 0.34), (0.82, 0.38), (0.70, 0.62), (0.70, 0.84), (0.34, 0.84), (0.34, 0.66)]
    Fill(d, pts); L(d, pts)
def s_jambes(d):
    pts = [(0.26, 0.14), (0.74, 0.14), (0.78, 0.52), (0.64, 0.90), (0.52, 0.90), (0.50, 0.46), (0.48, 0.90), (0.36, 0.90), (0.22, 0.52)]
    Fill(d, pts); L(d, pts); L(d, [(0.26, 0.24), (0.74, 0.24)], False, 2)
def s_bottes(d):
    pts = [(0.34, 0.14), (0.62, 0.14), (0.62, 0.62), (0.84, 0.74), (0.84, 0.88), (0.30, 0.88), (0.34, 0.60)]
    Fill(d, pts); L(d, pts); L(d, [(0.34, 0.26), (0.62, 0.26)], False, 2)
def s_collier(d):
    d.arc(P([(0.20, 0.10), (0.80, 0.70)])[0] + P([(0.20, 0.10), (0.80, 0.70)])[1], 20, 160, fill=GOLD, width=3 * SS)
    pts = [(0.50, 0.58), (0.60, 0.70), (0.50, 0.86), (0.40, 0.70)]; Fill(d, pts); L(d, pts)
def s_bague(d):
    d.ellipse(P([(0.26, 0.34), (0.74, 0.84)])[0] + P([(0.26, 0.34), (0.74, 0.84)])[1], outline=GOLD, width=5 * SS)
    pts = [(0.50, 0.12), (0.62, 0.28), (0.50, 0.40), (0.38, 0.28)]; Fill(d, pts); L(d, pts)
def s_ceinture(d):
    d.rounded_rectangle(P([(0.10, 0.38), (0.90, 0.62)])[0] + P([(0.10, 0.38), (0.90, 0.62)])[1], 6 * SS, fill=(30, 26, 20, 255), outline=GOLD, width=3 * SS)
    d.rectangle(P([(0.42, 0.34), (0.58, 0.66)])[0] + P([(0.42, 0.34), (0.58, 0.66)])[1], outline=GOLD, width=3 * SS)
def s_gemme(d):
    pts = [(0.50, 0.12), (0.76, 0.34), (0.50, 0.88), (0.24, 0.34)]; Fill(d, pts); L(d, pts)
    L(d, [(0.24, 0.34), (0.76, 0.34)], False, 2); L(d, [(0.50, 0.12), (0.40, 0.34), (0.50, 0.88)], False, 2); L(d, [(0.50, 0.12), (0.60, 0.34), (0.50, 0.88)], False, 2)
def s_bouclier(d):
    pts = [(0.50, 0.10), (0.80, 0.20), (0.78, 0.56), (0.50, 0.90), (0.22, 0.56), (0.20, 0.20)]; Fill(d, pts); L(d, pts); L(d, [(0.50, 0.18), (0.50, 0.82)], False, 2)

def cat(name, fn, col):
    im = canvas(); d = ImageDraw.Draw(im); fn(d, im); save(im, name)

def run():
    corner_ornament(); cap_ornament(); medallion(); portrait_ring(); portrait_hero(); emblem()
    I = lambda n, f: icon(n, f)
    I('res_pv', heart); I('res_pm', drop); I('res_end', bolt)
    I('attr_force', fist); I('attr_magie', starburst); I('attr_intelligence', book); I('attr_vitalite', leafheart); I('attr_agilite', wing)
    I('stat_defphys', shield((205, 214, 232, 255), (92, 108, 140, 255), (30, 38, 60, 255)))
    I('stat_defmag', shield((140, 200, 255, 255), (40, 90, 200, 255), (12, 30, 90, 255)))
    I('res_feu', flame); I('res_foudre', bolt); I('res_glace', snow); I('res_tenebres', moon)
    for n, f in [('slot_arme', s_arme), ('slot_tete', s_casque), ('slot_torse', s_torse), ('slot_gants', s_gants), ('slot_jambes', s_jambes), ('slot_bottes', s_bottes),
                 ('slot_acc1', s_collier), ('slot_acc2', s_bague), ('slot_acc3', s_ceinture), ('slot_acc4', s_gemme), ('slot_bouclier', s_bouclier)]:
        cat(n, lambda d, im, f=f: f(d), None)
    # flacons de consommables
    def flask(top, bot):
        def f(d, im):
            grad_poly(im, [(0.42, 0.10), (0.58, 0.10), (0.58, 0.34), (0.78, 0.66), (0.70, 0.88), (0.30, 0.88), (0.22, 0.66), (0.42, 0.34)], top, bot, (20, 14, 14, 255), 3 * SS)
            d.rectangle(P([(0.40, 0.06), (0.60, 0.14)])[0] + P([(0.40, 0.06), (0.60, 0.14)])[1], fill=(150, 110, 60, 255))
            d.ellipse(P([(0.34, 0.60), (0.44, 0.70)])[0] + P([(0.34, 0.60), (0.44, 0.70)])[1], fill=(255, 255, 255, 120))
        return f
    I('conso_vie', flask((255, 120, 120, 255), (160, 20, 30, 255))); I('conso_mana', flask((140, 200, 255, 255), (30, 80, 210, 255))); I('conso_autre', flask((170, 255, 170, 255), (30, 150, 60, 255)))
    # matériau (cristal) et objet de quête (parchemin scellé)
    def cristal(d, im):
        grad_poly(im, [(0.50, 0.10), (0.78, 0.36), (0.64, 0.88), (0.36, 0.88), (0.22, 0.36)], (210, 235, 255, 255), (70, 120, 190, 255), (20, 20, 30, 255), 3 * SS)
        L(d, [(0.22, 0.36), (0.78, 0.36)], False, 2); L(d, [(0.50, 0.10), (0.42, 0.36), (0.50, 0.88)], False, 2)
    def parchemin(d, im):
        grad_poly(im, [(0.24, 0.12), (0.76, 0.12), (0.76, 0.86), (0.24, 0.86)], (245, 230, 190, 255), (190, 160, 100, 255), (60, 40, 20, 255), 3 * SS)
        for y in (0.30, 0.42, 0.54): L(d, [(0.34, y), (0.66, y)], False, 2)
        d.ellipse(P([(0.44, 0.64), (0.56, 0.78)])[0] + P([(0.44, 0.64), (0.56, 0.78)])[1], fill=(170, 30, 30, 255))
    cat('item_materiau', cristal, None); cat('item_quete', parchemin, None)
    print(sorted(f for f in os.listdir(OUT) if f.startswith(('ui_', 'res_', 'attr_', 'stat_', 'slot_', 'conso_', 'item_', 'portrait_rond'))))

if __name__ == '__main__':
    run()
