import cv2, numpy as np, sys, json
from PIL import Image, ImageDraw
def alpha_of(path):
    im = Image.open(path)
    if im.mode == 'RGBA':
        a = np.array(im); return a[..., :3].copy(), a[..., 3].copy()
    rgb = np.array(im.convert('RGB')); mx = rgb.max(2).astype(int); mn = rgb.min(2).astype(int)
    bg = ((mx - mn) < 22) & (mn > 185)
    n, lab, st, _ = cv2.connectedComponentsWithStats(bg.astype(np.uint8), 4)
    keep = np.zeros(n, bool); keep[1:] = st[1:, cv2.CC_STAT_AREA] > 150
    if BORD:   # seul le fond relié au bord (préserve lames, arbres et reflets argentés)
        h, w = bg.shape; b = set(np.unique(np.r_[lab[0], lab[-1], lab[:, 0], lab[:, -1]]))
        keep[:] = False
        for i in b:
            if i: keep[i] = True
    bgm = keep[lab]
    a = np.where(bgm, 0, 255).astype(np.uint8)
    # bord adouci : 1 px d'érosion + flou léger
    a = cv2.erode(a, np.ones((3, 3), np.uint8)); a = cv2.GaussianBlur(a, (3, 3), 0)
    return rgb, a
BORD=False
def run(name):
    global BORD; BORD = name == 'p3'
    rgb, a = alpha_of(f'/tmp/planches/{name}.png')
    np.save(f'/tmp/planches/{name}_rgb.npy', rgb); np.save(f'/tmp/planches/{name}_a.npy', a)
    m = cv2.dilate((a > 40).astype(np.uint8), np.ones((7, 7), np.uint8))
    n, lab, st, _ = cv2.connectedComponentsWithStats(m, 8)
    boxes = [tuple(int(v) for v in st[i, :4]) for i in range(1, n) if st[i, 4] > 120]
    boxes.sort(key=lambda b: (b[1] // 60, b[0]))
    json.dump(boxes, open(f'/tmp/planches/{name}_boxes.json', 'w'))
    prev = Image.fromarray(np.dstack([rgb, a])).convert('RGBA')
    bgc = Image.new('RGBA', prev.size, (255, 0, 255, 255)); bgc.alpha_composite(prev)
    d = ImageDraw.Draw(bgc)
    for i, (x, y, w, h) in enumerate(boxes):
        d.rectangle((x, y, x + w, y + h), outline=(0, 255, 0)); d.text((x + 2, y + 2), str(i), fill=(0, 255, 0))
    bgc.convert('RGB').save(f'/tmp/planches/{name}_index.jpg', quality=85)
    print(name, len(boxes))
for n in sys.argv[1:]: run(n)
