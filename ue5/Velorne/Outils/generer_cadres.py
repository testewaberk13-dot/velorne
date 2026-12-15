# Textures d'interface « qualité » (9 tranches) : cadres métalliques ornés, boutons, cases, barres, fonds.
# Dessin antialiasé (cairo) + grain (numpy). Sortie : ../Interface/*.png. Usage : python generer_cadres.py
import math, os
import numpy as np
import cairocffi as cairo
from PIL import Image, ImageFilter
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'Interface')
rng = np.random.default_rng(7)

def surf(w, h):
    s = cairo.ImageSurface(cairo.FORMAT_ARGB32, w, h); return s, cairo.Context(s)
def to_pil(s):
    w, h = s.get_width(), s.get_height()
    a = np.frombuffer(s.get_data(), np.uint8).reshape(h, w, 4).copy()
    rgba = a[..., [2, 1, 0, 3]].astype(float)
    al = rgba[..., 3:4] / 255.0
    rgba[..., :3] = np.where(al > 0, rgba[..., :3] / np.maximum(al, 1e-6), 0)   # dé-prémultiplie
    return Image.fromarray(rgba.clip(0, 255).astype(np.uint8), 'RGBA')
def save(im, n): im.save(os.path.join(OUT, n + '.png')); print(n, im.size)

def gold(ctx, x0, y0, x1, y1, dark=False):
    g = cairo.LinearGradient(x0, y0, x1, y1)
    st = [(0, (0.98, 0.88, 0.62)), (0.35, (0.80, 0.60, 0.28)), (0.55, (0.45, 0.30, 0.12)), (0.75, (0.88, 0.70, 0.36)), (1, (0.55, 0.38, 0.16))]
    for o, c in st: g.add_color_stop_rgba(o, *(v * (0.7 if dark else 1) for v in c), 1)
    return g

def interior(w, h, top=(22, 26, 40), bot=(7, 8, 14), grain=3, vign=0.45):
    y = np.linspace(0, 1, h)[:, None, None]; x = np.linspace(-1, 1, w)[None, :, None]; yy = np.linspace(-1, 1, h)[:, None, None]
    c = np.array(top) * (1 - y) + np.array(bot) * y
    c = c * (1 - vign * np.clip(x ** 2 * 0.6 + yy ** 2 * 0.4, 0, 1))
    c = c + rng.normal(0, grain, (h, w, 1))
    return np.dstack([c.clip(0, 255), np.full((h, w), 255)]).astype(np.uint8)

def scroll(ctx, cx, cy, r, a0, turns, sgn):
    ctx.move_to(cx + r * math.cos(a0), cy + r * math.sin(a0))
    n = 40
    for i in range(1, n + 1):
        t = i / n; a = a0 + sgn * t * turns * 2 * math.pi; rr = r * (1 - 0.75 * t)
        ctx.line_to(cx + rr * math.cos(a), cy + rr * math.sin(a))

def ornate_frame(W, H, B, corner=True, inset=None, alpha=0.96, top=(22, 26, 40), bot=(7, 8, 14), gem=(0.55, 0.75, 1.0)):
    # fond
    im = Image.fromarray(interior(W, H, top, bot), 'RGBA')
    s, c = surf(W, H)
    inset = inset if inset is not None else B * 0.30
    # ombre interne
    for i in range(10):
        c.set_source_rgba(0, 0, 0, 0.06); c.set_line_width(2); c.rectangle(inset + 3 + i, inset + 3 + i, W - 2 * (inset + 3 + i), H - 2 * (inset + 3 + i)); c.stroke()
    # double filet doré à biseau
    for off, lw, dk in [(inset, 3.2, False), (inset + 6, 1.2, True)]:
        c.set_source(gold(c, 0, 0, W, H, dk)); c.set_line_width(lw); c.rectangle(off, off, W - 2 * off, H - 2 * off); c.stroke()
    c.set_source_rgba(0, 0, 0, 0.8); c.set_line_width(1); c.rectangle(inset - 2.2, inset - 2.2, W - 2 * inset + 4.4, H - 2 * inset + 4.4); c.stroke()
    if corner:
        for sx, sy in [(0, 0), (1, 0), (0, 1), (1, 1)]:
            c.save()
            c.translate(W if sx else 0, H if sy else 0); c.scale(-1 if sx else 1, -1 if sy else 1)
            k = B / 48.0
            # équerre ornée
            c.set_source(gold(c, 0, 0, B, B)); c.set_line_width(2.6 * k)
            c.move_to(inset - 4 * k, B * 0.95); c.line_to(inset - 4 * k, inset - 4 * k); c.line_to(B * 0.95, inset - 4 * k); c.stroke()
            # volutes
            c.set_line_width(1.6 * k)
            scroll(c, inset + 10 * k, inset + 10 * k, 8 * k, math.pi, 1.1, 1); c.stroke()
            c.move_to(inset + 2 * k, inset + 20 * k); c.curve_to(inset + 6 * k, inset + 30 * k, inset + 2 * k, inset + 34 * k, inset - 4 * k, B * 0.9); c.stroke()
            c.move_to(inset + 20 * k, inset + 2 * k); c.curve_to(inset + 30 * k, inset + 6 * k, inset + 34 * k, inset + 2 * k, B * 0.9, inset - 4 * k); c.stroke()
            # gemme en losange
            gx = gy = inset - 2 * k; r = 7 * k
            c.move_to(gx, gy - r); c.line_to(gx + r, gy); c.line_to(gx, gy + r); c.line_to(gx - r, gy); c.close_path()
            c.set_source(gold(c, gx - r, gy - r, gx + r, gy + r)); c.fill_preserve(); c.set_source_rgba(0, 0, 0, .7); c.set_line_width(1); c.stroke()
            rg = cairo.RadialGradient(gx - r * .2, gy - r * .2, 0, gx, gy, r * .6)
            rg.add_color_stop_rgba(0, 1, 1, 1, 1); rg.add_color_stop_rgba(.4, *gem, 1); rg.add_color_stop_rgba(1, gem[0] * .3, gem[1] * .3, gem[2] * .4, 1)
            c.move_to(gx, gy - r * .55); c.line_to(gx + r * .55, gy); c.line_to(gx, gy + r * .55); c.line_to(gx - r * .55, gy); c.close_path(); c.set_source(rg); c.fill()
            c.restore()
    fr = to_pil(s)
    # lueur dorée douce autour du filet
    glow = fr.split()[3].filter(ImageFilter.GaussianBlur(3)).point(lambda v: int(v * 0.35))
    gl = Image.new('RGBA', (W, H), (255, 200, 110, 0)); gl.putalpha(glow)
    im.alpha_composite(gl); im.alpha_composite(fr)
    # transparence hors du filet
    a = np.asarray(im).copy(); o = int(inset - 4)
    mask = np.zeros((H, W), bool); mask[o:H - o, o:W - o] = True
    a[..., 3] = np.where(mask, (a[..., 3] * alpha).astype(np.uint8), np.asarray(fr)[..., 3])
    return Image.fromarray(a, 'RGBA')

def bar_fill(W=256, H=32):
    # éclat de remplissage gris (teinté par le code) : reflet haut, cœur, ombre basse, stries fines
    y = np.linspace(0, 1, H)[:, None]
    v = 0.55 + 0.45 * np.exp(-((y - 0.28) / 0.16) ** 2) - 0.30 * y
    v = v + 0.05 * np.sin(np.linspace(0, 60 * np.pi, W))[None, :] * (1 - y)
    v = np.broadcast_to(v, (H, W)) + rng.normal(0, 0.015, (H, W))
    g = (v.clip(0, 1) * 255).astype(np.uint8)
    return Image.fromarray(np.dstack([g, g, g, np.full_like(g, 255)]), 'RGBA')

def backdrop(W=1920, H=1080):
    x = np.linspace(-1, 1, W)[None, :]; y = np.linspace(-1, 1, H)[:, None]
    base = np.array([14, 18, 30])[None, None, :] * (1 - 0.35 * (y[..., None] + 1) / 2)
    # nébuleuse : bruit lissé
    small = rng.normal(0, 1, (H // 24, W // 24)); n = np.asarray(Image.fromarray(((small - small.min()) / (np.ptp(small)) * 255).astype(np.uint8)).resize((W, H), Image.BICUBIC).filter(ImageFilter.GaussianBlur(20))) / 255.0
    neb = (n[..., None] - 0.5) * np.array([18, 22, 40])
    halo = np.exp(-((x * 1.1) ** 2 + ((y + 0.15) * 1.6) ** 2))[..., None] * np.array([26, 30, 44])
    v = 1 - 0.55 * np.clip(x ** 2 * 0.7 + y ** 2 * 0.6, 0, 1)[..., None]
    c = (base + neb + halo) * v + rng.normal(0, 2.5, (H, W, 1))
    return Image.fromarray(c.clip(0, 255).astype(np.uint8), 'RGB')

def glow(D=128, col=(255, 210, 120)):
    r = np.hypot(*np.meshgrid(np.linspace(-1, 1, D), np.linspace(-1, 1, D)))
    a = (np.clip(1 - r, 0, 1) ** 2.2 * 255).astype(np.uint8)
    return Image.fromarray(np.dstack([np.full((D, D), col[0]), np.full((D, D), col[1]), np.full((D, D), col[2]), a]).astype(np.uint8), 'RGBA')


def vignette(W=960, H=540):
    x = np.linspace(0, 1, W)[None, :]; y = np.linspace(0, 1, H)[:, None]
    left = np.clip((0.36 - x) / 0.36, 0, 1) ** 1.3 * 0.78
    right = np.clip((x - 0.60) / 0.40, 0, 1) ** 1.1 * 0.72
    top = np.clip((0.12 - y) / 0.12, 0, 1) * 0.5; bot = np.clip((y - 0.82) / 0.18, 0, 1) * 0.6
    a = np.clip(np.maximum.reduce([left + 0 * y, right + 0 * y, top + 0 * x, bot + 0 * x]), 0, 0.85)
    c = np.zeros((H, W, 4)); c[..., 0] = 4; c[..., 1] = 6; c[..., 2] = 12; c[..., 3] = a * 255
    return Image.fromarray(c.astype(np.uint8), 'RGBA')

def puce(D=48):
    s, c = surf(D, D); r = D * 0.30; m = D / 2
    c.move_to(m, m - r); c.line_to(m + r, m); c.line_to(m, m + r); c.line_to(m - r, m); c.close_path()
    c.set_source(gold(c, m - r, m - r, m + r, m + r)); c.fill()
    return to_pil(s)

def run():
    save(ornate_frame(256, 256, 64), 'ui_cadre')                                                     # grand panneau (bordure 64)
    save(ornate_frame(128, 128, 32, corner=True, inset=8, top=(30, 33, 46), bot=(10, 11, 17)), 'ui_case')          # case / emplacement (bordure 32)
    save(ornate_frame(128, 128, 32, corner=False, inset=6, top=(40, 42, 52), bot=(14, 15, 20)), 'ui_bouton')
    save(ornate_frame(128, 128, 32, corner=False, inset=6, top=(96, 70, 28), bot=(36, 26, 10), gem=(1, .8, .4)), 'ui_bouton_actif')
    save(ornate_frame(128, 32, 12, corner=False, inset=3, top=(8, 8, 12), bot=(20, 20, 26), alpha=0.95), 'ui_barre_cadre')
    save(bar_fill(), 'ui_barre_eclat')
    backdrop().save(os.path.join(OUT, 'ui_fond.png')); print('ui_fond')
    save(glow(), 'ui_halo')
    save(vignette(), 'ui_vignette')
    save(puce(), 'ui_puce')

if __name__ == '__main__':
    run()
