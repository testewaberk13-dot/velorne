import bpy,sys,math,time,numpy as np
sys.path.insert(0,'/home/claude/loup'); import vsculpt as VS
from mathutils import noise, Vector
t0=time.time()
bpy.ops.wm.read_factory_settings(use_empty=True)
d=np.load('/home/claude/loup/loup_sdf.npz'); me=bpy.data.meshes.new('loup_HP'); me.from_pydata(d['v'].tolist(),[],d['f'].tolist()); me.update()
o=bpy.data.objects.new('loup_HP',me); bpy.context.collection.objects.link(o); bpy.context.view_layer.objects.active=o; o.select_set(True)
me.remesh_voxel_size=0.0022
with bpy.context.temp_override(object=o,active_object=o): bpy.ops.object.voxel_remesh()
print('remesh',len(me.vertices),round(time.time()-t0,1))
S=VS.Sculpt(o)
# --- formes secondaires (brosses en code) ---
for s in (1,-1):
    S.draw((s*0.045,0.70,0.835),0.018,0.006,-1)          # orbites
    S.inflate((s*0.04,0.712,0.842),0.010,0.004)          # globes oculaires
    S.draw((s*0.012,0.918,0.805),0.007,0.004,-1)          # narines
    for k in range(5):                                    # commissure des lèvres
        y=0.75+k*0.022; S.crease((s*0.047-s*k*0.003,y,0.785),0.012,0.0012,(0,1,0))
    S.inflate((s*0.115,0.40,0.68),0.05,0.004)            # pointe de l'épaule
    S.inflate((s*0.095,0.33,0.47),0.025,0.004)           # coude (olécrane)
    S.inflate((s*0.095,-0.44,0.245),0.02,0.004)          # pointe du jarret
    for py,pz in ((0.44,0.03),(-0.35,0.03)):              # doigts séparés + griffes
        for dx in (-0.02,0.0,0.02):
            S.crease((s*0.08+dx*0.5,py+0.03,pz),0.008,0.003,(0,1,0))
        for dx in (-0.024,-0.008,0.008,0.024):
            S.inflate((s*0.08+dx,py+0.058,pz-0.01),0.006,0.004)
S.commit(); S._rebuild()
S.crease((0,0.80,0.835),0.03,0.003,(0,1,0))                # arête du chanfrein
for k in range(6): S.crease((0,0.18-k*0.06,0.84),0.03,0.002,(0,1,0))  # sillon dorsal
S.commit(); S._rebuild()
# --- fourrure sculptée : mèches orientées ---
co=S.co; nor=S.nor; N=len(co)
def g(c,r): return np.exp(-((co-np.array(c))**2).sum(1)/(r*r))
def ss(x,a,b): t=np.clip((x-a)/(b-a),0,1); return t*t*(3-2*t)
A=0.008+0.020*g((0,0.50,0.74),0.17)+0.010*sum(g((s*0.085,0.655,0.79),0.05) for s in(1,-1))+0.022*g((0,-0.62,0.52),0.17)+0.004*g((0,0.1,0.82),0.3)
A=A*(0.25+0.75*ss(co[:,2],0.12,0.42))           # pattes : poil court, transition douce
A=A*(1-0.8*ss(co[:,1],0.66,0.76))               # museau : poil ras
A=A*(1-0.75*ss(co[:,2],0.86,0.92)*ss(co[:,1],0.58,0.62))   # oreilles
A=A*(0.15+0.85*ss(co[:,2],0.02,0.07)); A=np.clip(A,0.0004,0.04)
nose=np.array([0,0.90,0.80])
x,y,zc=co[:,0],co[:,1],co[:,2]
legw=[]
for cx,cy in ((0.085,0.39),(-0.085,0.39),(0.095,-0.36),(-0.095,-0.36)):
    w=ss(0.50-zc,0,0.1)*np.exp(-((y-cy)/0.12)**2)*np.exp(-((x-cx)/0.07)**2)
    legw.append((w,-zc,np.arctan2(x-cx,y-cy)*0.035))
wh=ss(y,0.54,0.62); wt=ss(-y,0.44,0.52)*ss(zc,0.2,0.3)
reg=[(wh,np.linalg.norm(co-nose,axis=1),np.arctan2(x,zc-0.80)*0.07),
     (wt,-y*0.5-zc*0.8,np.arctan2(x,y+0.55)*0.06)]+legw
wsum=sum(r[0] for r in reg); wtor=np.clip(1-wsum,0,1)
reg.append((wtor,-y-0.3*(0.75-zc),np.arctan2(x,zc-0.62)*0.16))
tot=sum(r[0] for r in reg)+1e-9
disp=np.zeros(N)
def fur(u,v,seed):
    out=np.empty(len(u))
    for i in range(len(u)):
        n1=noise.noise(Vector((u[i]/0.09, v[i]/0.0065, seed)))
        saw=(u[i]/0.04+1.7*n1)%1.0
        lock=abs(math.sin(v[i]/0.0055+3.0*noise.noise(Vector((u[i]/0.05, v[i]/0.02, seed+7.7)))))
        cl=0.6+0.4*noise.noise(Vector((u[i]/0.09, v[i]/0.014, seed+3.1)))
        out[i]=0.35+cl*(0.55+0.45*lock)*0.95*(1-saw)**0.9
    return out
for k,(w,u,v) in enumerate(reg):
    m=w>0.01
    if m.any(): disp[m]+=w[m]*fur(u[m],v[m],k*5.3)
disp/=tot
S.co+=nor*(A*disp)[:,None]
S.commit()
print('fur',round(time.time()-t0,1))
for p in me.polygons: p.use_smooth=True
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_HP.blend')
print('faces',len(me.polygons),'temps',round(time.time()-t0,1))
