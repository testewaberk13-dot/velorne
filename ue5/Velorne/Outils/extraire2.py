# Lot 2 : équipement restant, portrait, halo, vignette, fond (planches q0 = damier, q1/q2 = vraie transparence)
import numpy as np, cv2, os
from PIL import Image, ImageDraw, ImageFilter
P='/tmp/planches'; OUT='/home/claude/velorne_repo/ue5/Velorne/Interface'
q0=Image.fromarray(np.dstack([np.load(f'{P}/q0_rgb.npy'),np.load(f'{P}/q0_a.npy')]),'RGBA')
q2=Image.open(f'{P}/q2.png').convert('RGBA')
def trim(im):
    bb=im.getchannel('A').point(lambda v:255 if v>30 else 0).getbbox(); return im.crop(bb) if bb else im
def fit(im,w,h,m=0.94):
    im=trim(im); s=min(w/im.width,h/im.height)*m
    im=im.resize((max(1,round(im.width*s)),max(1,round(im.height*s))),Image.LANCZOS)
    c=Image.new('RGBA',(w,h),(0,0,0,0)); c.alpha_composite(im,((w-im.width)//2,(h-im.height)//2)); return c
R={}
for n,b in {'slot_gants':(33,81,375,399),'slot_jambes':(424,17,334,500),'slot_acc1':(760,30,368,452),'slot_acc3':(1135,140,387,366)}.items():
    x,y,w,h=b; R[n]=fit(q0.crop((x,y,x+w,y+h)),128,128)
# portrait : disque intérieur du cadre (l'anneau est ajouté par le code)
pt=q2.crop((148,0,148+523,474)); a=np.array(pt)[...,3]; ys,xs=np.where(a>40); cx,cy=(xs.min()+xs.max())/2,(ys.min()+ys.max())/2
rad=min(xs.max()-xs.min(),ys.max()-ys.min())/2*0.68
S=int(rad*2)+2; face=pt.crop((int(cx-S/2),int(cy-S/2),int(cx-S/2)+S,int(cy-S/2)+S)).convert('RGBA')
mk=Image.new('L',face.size,0); ImageDraw.Draw(mk).ellipse((1,1,S-2,S-2),fill=255); mk=mk.filter(ImageFilter.GaussianBlur(1.2))
face.putalpha(Image.fromarray(np.minimum(np.array(face.getchannel('A')),np.array(mk))))
R['portrait_rond']=face.resize((256,256),Image.LANCZOS)
# halo : lueur de la planche (vraie transparence), carrée, centrée
hl=q2.crop((952,6,952+514,6+469)); s=max(hl.size); c=Image.new('RGBA',(s,s),(0,0,0,0)); c.alpha_composite(hl,((s-hl.width)//2,(s-hl.height)//2))
R['ui_halo']=c.resize((128,128),Image.LANCZOS)
# vignette : transparence d'origine + bord franc garanti sur tout le pourtour
vg=q2.crop((19,476,19+716,476+452)); vg=vg.resize((960,540),Image.LANCZOS); a=np.array(vg).astype(float)
a[...,:3]=(8,9,14)
yy,xx=np.mgrid[0:540,0:960]; d=np.minimum(np.minimum(xx,959-xx)/960,np.minimum(yy,539-yy)/540)
edge=np.clip(1-d/0.055,0,1)**1.3
a[...,3]=np.maximum(a[...,3],edge*255)
R['ui_vignette']=Image.fromarray(a.clip(0,255).astype(np.uint8),'RGBA')
# fond : fenêtre 16:9 dans la peinture (garde le château), mise à 1920x1080
fd=q2.crop((760,484,754+899,476+444)).convert('RGB'); w=int(fd.height*16/9); x0=fd.width-w-12
fd=fd.crop((x0,0,x0+w,fd.height)).resize((1920,1080),Image.LANCZOS).filter(ImageFilter.UnsharpMask(2,60,2))
R['ui_fond']=fd
for n,im in R.items(): im.save(os.path.join(OUT,n+'.png')); print(n,im.size,im.mode)
names=list(R); sheet=Image.new('RGBA',(1500,420),(40,60,90,255)); x=10
for n in names:
    im=R[n].convert('RGBA'); s=min(340/im.width,380/im.height) if im.width>300 else 1; t=im.resize((int(im.width*s),int(im.height*s))); sheet.alpha_composite(t,(x,20)); x+=t.width+12
sheet.convert('RGB').save(f'{P}/controle2.png')
