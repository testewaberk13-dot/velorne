import numpy as np, time
from skimage import measure
V=0.006
xs=np.arange(-0.26,0.26,V); ys=np.arange(-0.85,1.02,V); zs=np.arange(-0.01,1.14,V)
X,Y,Z=np.meshgrid(xs,ys,zs,indexing='ij'); X=X.astype(np.float32);Y=Y.astype(np.float32);Z=Z.astype(np.float32)
def ell(c,r):
    p=np.stack([(X-c[0])/r[0],(Y-c[1])/r[1],(Z-c[2])/r[2]]); k0=np.sqrt((p**2).sum(0)); 
    return (k0-1)*min(r)
def cap(a,b,ra,rb):
    a=np.array(a,np.float32); b=np.array(b,np.float32); ba=b-a; L2=(ba**2).sum()
    h=np.clip(((X-a[0])*ba[0]+(Y-a[1])*ba[1]+(Z-a[2])*ba[2])/L2,0,1)
    d=np.sqrt((X-a[0]-ba[0]*h)**2+(Y-a[1]-ba[1]*h)**2+(Z-a[2]-ba[2]*h)**2)
    return d-(ra+(rb-ra)*h)
def smin(a,b,k):
    h=np.clip(0.5+0.5*(b-a)/k,0,1); return b*(1-h)+a*h-k*h*(1-h)
def both(f):  # symétrie X
    return f(1),f(-1)
t=time.time()
D=ell((0,0.27,0.65),(0.15,0.29,0.19))                          # cage thoracique
D=smin(D,ell((0,-0.06,0.67),(0.115,0.25,0.13)),0.08)            # taille / ventre levretté
D=smin(D,ell((0,-0.33,0.68),(0.12,0.16,0.13)),0.07)            # croupe
D=smin(D,ell((0,0.12,0.75),(0.13,0.30,0.10)),0.06)              # dos
for s in (1,-1):
    D=smin(D,ell((s*0.095,0.37,0.74),(0.055,0.12,0.11)),0.04)   # omoplates
D=smin(D,cap((0,0.40,0.74),(0,0.59,0.81),0.125,0.10),0.06)     # cou
D=smin(D,ell((0,0.50,0.73),(0.16,0.13,0.18)),0.05)             # collerette
D=smin(D,ell((0,0.645,0.835),(0.098,0.11,0.088)),0.04)            # crâne
for s in (1,-1): D=smin(D,ell((s*0.07,0.670,0.800),(0.065,0.075,0.06)),0.03)  # joues
D=smin(D,cap((0,0.715,0.83),(0,0.885,0.795),0.064,0.036),0.035)  # museau
D=smin(D,cap((0,0.70,0.775),(0,0.865,0.765),0.048,0.026),0.02)  # mâchoire
D=smin(D,ell((0,0.895,0.80),(0.03,0.024,0.026)),0.01)         # truffe
for s in (1,-1): D=smin(D,ell((s*0.042,0.700,0.865),(0.03,0.03,0.022)),0.02)  # arcades
for s in (1,-1):
    E=cap((s*0.062,0.628,0.885),(s*0.092,0.615,0.985),0.05,0.008); Ei=cap((s*0.062,0.650,0.895),(s*0.090,0.634,0.99),0.037,0.002); E=np.maximum(E,-Ei)
    D=smin(D,E,0.012)                                            # oreilles
for s in (1,-1):
    x=s*0.09
    D=smin(D,cap((s*0.10,0.40,0.66),(x,0.355,0.46),0.078,0.06),0.04)   # bras
    D=smin(D,ell((s*0.10,0.33,0.55),(0.05,0.06,0.09)),0.03)            # triceps
    D=smin(D,cap((x,0.355,0.46),(s*0.082,0.375,0.13),0.052,0.033),0.025) # avant-bras
    D=smin(D,cap((s*0.082,0.375,0.13),(s*0.08,0.41,0.045),0.033,0.031),0.015)
    D=smin(D,ell((s*0.08,0.44,0.03),(0.042,0.06,0.03)),0.02)          # patte
    D=smin(D,cap((s*0.105,-0.36,0.68),(s*0.10,-0.25,0.45),0.088,0.055),0.05) # cuisse
    D=smin(D,ell((s*0.105,-0.32,0.55),(0.055,0.105,0.12)),0.04)
    D=smin(D,cap((s*0.10,-0.25,0.45),(s*0.09,-0.43,0.24),0.058,0.035),0.03)  # jambe
    D=smin(D,ell((s*0.095,-0.33,0.38),(0.04,0.07,0.06)),0.025)              # gastrocnémien
    D=smin(D,cap((s*0.09,-0.43,0.24),(s*0.085,-0.385,0.045),0.034,0.031),0.015) # métatarse
    D=smin(D,ell((s*0.085,-0.35,0.03),(0.042,0.06,0.03)),0.02)
D=smin(D,cap((0,-0.46,0.69),(0,-0.58,0.58),0.06,0.075),0.04)    # queue
D=smin(D,cap((0,-0.58,0.58),(0,-0.66,0.38),0.075,0.045),0.03)
D=smin(D,ell((0,-0.67,0.34),(0.04,0.04,0.05)),0.02)
print('sdf',round(time.time()-t,1))
v,f,n,_=measure.marching_cubes(D,0,spacing=(V,V,V))
v+=np.array([xs[0],ys[0],zs[0]])
np.savez('loup_sdf.npz',v=v.astype(np.float32),f=f.astype(np.int32)); print('verts',len(v),'faces',len(f))
