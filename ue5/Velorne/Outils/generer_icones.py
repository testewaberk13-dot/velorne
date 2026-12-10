# Génère les icônes provisoires de l'interface (PNG 128x128, fond transparent) dans Interface/.
# Elles sont PROVISOIRES : les icônes finales viendront de Blender / de l'artiste.
import math, os
from PIL import Image, ImageDraw, ImageFilter
OUT = os.path.join(os.path.dirname(__file__), '..', 'Interface'); os.makedirs(OUT, exist_ok=True)
S = 512; F = 4  # dessin 512 px, réduit en 128
def base(col):
    im = Image.new('RGBA', (S, S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rounded_rectangle((8, 8, S-8, S-8), 56, fill=(10, 12, 18, 255))
    g = Image.new('RGBA', (S, S), (0, 0, 0, 0)); gd = ImageDraw.Draw(g)
    gd.ellipse((60, 60, S-60, S-60), fill=col + (120,)); g = g.filter(ImageFilter.GaussianBlur(70)); im.alpha_composite(g)
    return im
def finish(im, name):
    d = ImageDraw.Draw(im); d.rounded_rectangle((8, 8, S-8, S-8), 56, outline=(150, 118, 58, 255), width=10)
    im.resize((128, 128), Image.LANCZOS).save(os.path.join(OUT, name + '.png'))
def star(d, c, n, r1, r2, col, rot=-90):
    pts = []
    for i in range(n*2):
        a = math.radians(rot + i*180/n); r = r1 if i % 2 == 0 else r2
        pts.append((S/2 + r*math.cos(a), S/2 + r*math.sin(a)))
    d.polygon(pts, fill=col)
def poly(d, pts, col): d.polygon([(x*S, y*S) for x, y in pts], fill=col)
def glyph(name, col, draw):
    im = base(col); d = ImageDraw.Draw(im); draw(d, col); finish(im, name)
W = (235, 228, 210, 255)
# magies (couleur = élément ; mapping vers les compétences à valider)
glyph('icone_arcane', (150, 90, 255), lambda d, c: star(d, 0, 8, 190, 60, (200, 160, 255, 255)))
glyph('icone_feu', (255, 120, 40), lambda d, c: poly(d, [(.5,.12),(.72,.45),(.66,.8),(.5,.9),(.34,.8),(.28,.45),(.42,.55)], (255, 170, 60, 255)))
glyph('icone_glace', (80, 170, 255), lambda d, c: star(d, 0, 6, 200, 70, (170, 220, 255, 255)))
glyph('icone_foudre', (255, 225, 90), lambda d, c: poly(d, [(.58,.1),(.3,.55),(.48,.55),(.4,.9),(.72,.4),(.52,.4)], (255, 235, 120, 255)))
glyph('icone_nature', (90, 200, 110), lambda d, c: (d.ellipse((130, 150, 380, 400), fill=(120, 220, 130, 255)), d.line((256, 420, 256, 150), fill=(20, 60, 30, 255), width=14)))
glyph('icone_ombre', (120, 60, 200), lambda d, c: (d.ellipse((120, 120, 400, 400), fill=(170, 110, 240, 255)), d.ellipse((190, 100, 450, 360), fill=(10, 12, 18, 255))))
glyph('icone_lumiere', (255, 215, 130), lambda d, c: star(d, 0, 12, 200, 110, (255, 230, 160, 255)))
glyph('icone_vent', (160, 220, 230), lambda d, c: [d.arc((90, 130+i*80, 420, 330+i*80), 200, 340, fill=(190, 235, 245, 255), width=18) for i in range(3)])
# armes et accès
glyph('icone_epee', (200, 200, 210), lambda d, c: (poly(d, [(.5,.08),(.56,.62),(.44,.62)], W), d.rectangle((150, 300, 362, 330), fill=(190, 150, 70, 255)), d.rectangle((236, 330, 276, 440), fill=(150, 110, 60, 255))))
glyph('icone_menu', (190, 150, 70), lambda d, c: [d.rectangle((120, 150+i*90, 392, 180+i*90), fill=W) for i in range(3)])
glyph('icone_carte', (90, 170, 130), lambda d, c: (poly(d, [(.15,.25),(.38,.18),(.62,.28),(.85,.2),(.85,.78),(.62,.86),(.38,.76),(.15,.83)], (200, 180, 120, 255))))
glyph('icone_quetes', (200, 160, 70), lambda d, c: (d.rectangle((140, 110, 372, 400), fill=(225, 210, 170, 255)), [d.line((180, 170+i*60, 332, 170+i*60), fill=(60, 45, 20, 255), width=10) for i in range(4)]))
glyph('icone_sac', (190, 140, 70), lambda d, c: (d.ellipse((120, 170, 392, 430), fill=(170, 120, 60, 255)), d.rectangle((200, 120, 312, 190), fill=(130, 90, 45, 255))))
glyph('icone_perso', (200, 190, 170), lambda d, c: (d.ellipse((196, 100, 316, 220), fill=W), d.pieslice((130, 240, 382, 520), 180, 360, fill=W)))
glyph('icone_groupe', (150, 160, 190), lambda d, c: [ (d.ellipse((x-45, 150, x+45, 240), fill=W), d.pieslice((x-80, 250, x+80, 470), 180, 360, fill=W)) for x in (180, 332)])
glyph('icone_reglages', (170, 170, 180), lambda d, c: (star(d, 0, 8, 190, 150, W), d.ellipse((196, 196, 316, 316), fill=(10, 12, 18, 255))))
glyph('icone_potion', (220, 60, 70), lambda d, c: (d.ellipse((140, 220, 372, 440), fill=(220, 60, 70, 255)), d.rectangle((226, 110, 286, 240), fill=(200, 200, 215, 255))))
# portrait provisoire (silhouette), rond
im = Image.new('RGBA', (S, S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.ellipse((8, 8, S-8, S-8), fill=(26, 30, 44, 255)); d.ellipse((196, 120, 316, 250), fill=(120, 126, 150, 255)); d.pieslice((120, 270, 392, 560), 180, 360, fill=(120, 126, 150, 255))
mask = Image.new('L', (S, S), 0); ImageDraw.Draw(mask).ellipse((8, 8, S-8, S-8), fill=255); im.putalpha(mask)
ImageDraw.Draw(im).ellipse((8, 8, S-8, S-8), outline=(150, 118, 58, 255), width=12)
im.resize((128, 128), Image.LANCZOS).save(os.path.join(OUT, 'portrait_provisoire.png'))
print(sorted(os.listdir(OUT)))
