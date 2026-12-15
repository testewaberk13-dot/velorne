import numpy as np, cv2
P=np.load('tex/pos.npy'); Nn=np.load('tex/nobj.npy')*2-1  # normale objet
R=P.shape[0]; x,y,z=P[...,0],P[...,1],P[...,2]; nx,ny,nz=Nn[...,0],Nn[...,1],Nn[...,2]
valid=(np.abs(P).sum(-1)>1e-6)
def ss(v,a,b): t=np.clip((v-a)/(b-a),0,1); return t*t*(3-2*t)
def hexc(h): h=h.lstrip('#'); return np.array([int(h[i:i+2],16)/255 for i in (0,2,4)])**2.2  # linéaire
rng=np.random.default_rng(3)
def noise(sc,seed):
    r=np.random.default_rng(seed); g=r.random((sc,sc)).astype(np.float32); return cv2.resize(g,(R,R),interpolation=cv2.INTER_CUBIC)
# bruit 3D approximé par positions : somme de sinus
def n3(f,s): return (np.sin(x*f*1.3+s)*np.sin(y*f*0.7+2*s)*np.sin(z*f+3*s)+np.sin(x*f*2.1-s)*np.sin(y*f*1.9+s)*0.5)
main,sec,belly,ext,eye,claw,mark,cheek=map(hexc,['#C79A4E','#9C6B32','#EFE2C4','#6B4A2A','#D49A2A','#4A3A2C','#2A231C','#E6D6B0'])
black=hexc('#151210')
C=np.ones((R,R,3))*main
# secondaire : pattes extérieures et bas des flancs
w=ss(0.55-z,0,0.25)*0.8; C=C*(1-w[...,None])+sec*w[...,None]
# ventre et intérieur des pattes
wb=ss(-nz,0.15,0.6)*ss(z,0.25,0.4)+ss(0.07-np.abs(x)+0.0*y,0,0.03)*ss(0.55-z,0,0.1)*0.7
wb+=ss(ny,0.3,0.7)*ss(z,0.55,0.62)*(1-ss(z,0.78,0.84))*ss(0.08-np.abs(x),0,0.04)*ss(y,0.38,0.46)  # gorge et poitrail
wb=np.clip(wb,0,1); C=C*(1-wb[...,None])+belly*wb[...,None]
# selle noire (dos)
edge=0.03*n3(40,1.0)
ws=ss(nz+edge*4,0.45,0.75)*ss(y,-0.32,-0.24)*(1-ss(y,0.36,0.46))*ss(z,0.70,0.76)
C=C*(1-ws[...,None]*0.9)+mark*(ws[...,None]*0.9)
# extrémités sombres
we=ss(0.16-z,0,0.08); C=C*(1-we[...,None])+ext*we[...,None]
# bout de queue noir
wt=ss(-y,0.60,0.66)*ss(0.46-z,0,0.06); C=C*(1-wt[...,None])+black*wt[...,None]
# masque clair des joues et dessous du museau
wc=np.exp(-((np.abs(x)-0.075)**2+(y-0.67)**2+(z-0.79)**2)/0.0016)+ss(y,0.70,0.74)*ss(-nz,0.1,0.5)*0.8
wc=np.clip(wc,0,1); C=C*(1-wc[...,None])+cheek*wc[...,None]
# arrière des oreilles et bordure sombres
wo=ss(z,0.90,0.93)*ss(0.66-y,0,0.03)*0.8; C=C*(1-wo[...,None])+ext*wo[...,None]
# truffe, lèvres
wn=ss(y,0.875,0.885); wl=ss(y,0.72,0.76)*np.exp(-((z-0.787)/0.006)**2)*ss(np.abs(x),0.02,0.035)
wn=np.clip(wn+wl,0,1); C=C*(1-wn[...,None])+black*wn[...,None]
# yeux : iris ambre, pupille noire
for s in (1,-1):
    d=np.sqrt((x-s*0.043)**2+(y-0.712)**2+(z-0.842)**2)
    wi=ss(0.012-d,0,0.002); C=C*(1-wi[...,None])+eye*wi[...,None]
    wp=ss(0.005-d,0,0.0015); C=C*(1-wp[...,None])+black*wp[...,None]
# griffes
wg=ss(0.022-z,0,0.01)*ss(np.abs(y-0.44)+0.0,0,1)*0+ss(0.02-z,0,0.008)*(ss(y,0.48,0.49)+ss(y,-0.32,-0.31)*(1-ss(y,-0.30,-0.29)))
C=C*(1-np.clip(wg,0,1)[...,None])+claw*np.clip(wg,0,1)[...,None]
# variation de fourrure : mèches + bruit
var=1+0.10*n3(120,0.3)+0.06*n3(300,1.7)+0.05*(noise(64,5)-0.5)
C*=var[...,None]
ao=cv2.resize(cv2.imread('tex/T_loup_dore_AO.png',0),(R,R)).astype(np.float32)[::-1]/255
C*=(0.75+0.25*ao)[...,None]
C=np.clip(C,0,1)**(1/2.2)
C[~valid]=0
img=(C[::-1]*255).astype(np.uint8)  # pixels Blender : origine en bas
cv2.imwrite('tex/T_loup_dore_BC.png',img[...,::-1])
# ORM : R=AO, G=roughness, B=metallic
rough=0.68+0.06*n3(150,2.2); rough=np.where(wn>0.5,0.35,rough); rough=np.where(np.maximum(*[ss(0.012-np.sqrt((x-s*0.043)**2+(y-0.712)**2+(z-0.842)**2),0,0.002) for s in(1,-1)])>0.5,0.08,rough)
orm=np.stack([ao,np.clip(rough,0,1),np.zeros_like(ao)],-1)
cv2.imwrite('tex/T_loup_dore_ORM.png',(orm[::-1]*255).astype(np.uint8)[...,::-1])
print('ok')
