"""Mini-sculpt Vélorne : brosses en code (Blender n'expose pas brush_stroke sans fenêtre)."""
import bpy, bmesh, numpy as np, math
from mathutils import Vector, kdtree

class Sculpt:
    def __init__(self, obj):
        self.o=obj; self.me=obj.data; self._rebuild()
    def _rebuild(self):
        n=len(self.me.vertices)
        self.co=np.empty(n*3,dtype=np.float64); self.me.vertices.foreach_get('co',self.co); self.co=self.co.reshape(n,3)
        self.kd=kdtree.KDTree(n)
        for i,c in enumerate(self.co): self.kd.insert(c,i)
        self.kd.balance(); self._normals()
    def _normals(self):
        self.me.calc_normals() if hasattr(self.me,'calc_normals') else None
        nn=np.empty(len(self.me.vertices)*3); self.me.vertices.foreach_get('normal',nn); self.nor=nn.reshape(-1,3)
    def commit(self):
        self.me.vertices.foreach_set('co',self.co.reshape(-1)); self.me.update(); self._normals()
    def _hit(self,c,r):
        idx=[]; d=[]
        for co,i,dist in self.kd.find_range(Vector(c),r): idx.append(i); d.append(dist)
        idx=np.array(idx,dtype=int); d=np.array(d)
        w=(1-(d/r)**2)**2 if len(d) else d   # falloff lisse
        return idx,w
    def draw(self,c,r,s,sign=1):
        i,w=self._hit(c,r); 
        if len(i): n=self.nor[i].mean(0); n/=np.linalg.norm(n)+1e-9; self.co[i]+=sign*s*w[:,None]*n
    def inflate(self,c,r,s):
        i,w=self._hit(c,r); self.co[i]+=s*w[:,None]*self.nor[i]
    def grab(self,c,r,delta):
        i,w=self._hit(c,r); self.co[i]+=w[:,None]*np.array(delta)
    def crease(self,c,r,s,axis):
        i,w=self._hit(c,r)
        if not len(i): return
        a=np.array(axis,float); a/=np.linalg.norm(a)
        rel=self.co[i]-np.array(c); perp=rel-np.outer(rel@a,a)
        self.co[i]-=0.6*s*w[:,None]*perp/ (np.linalg.norm(perp,axis=1,keepdims=True)+1e-9)*r*0.1
        self.co[i]-=s*w[:,None]*self.nor[i]
    def smooth(self,c,r,s,iters=2):
        i,w=self._hit(c,r)
        if not len(i): return
        for _ in range(iters):
            m=self.co[i].mean(0); self.co[i]+= s*w[:,None]*(m-self.co[i])*0.3
    def stamp(self,c,r,s,fn):
        """alpha : fn(u,v)->[0,1] dans le repère tangent du point ; déplace le long de la normale."""
        i,w=self._hit(c,r)
        if not len(i): return
        n=self.nor[i].mean(0); n/=np.linalg.norm(n)
        t=np.cross(n,[0,0,1.0]); 
        if np.linalg.norm(t)<1e-6: t=np.cross(n,[0,1.0,0])
        t/=np.linalg.norm(t); b=np.cross(n,t)
        rel=self.co[i]-np.array(c); u=(rel@t)/r; v=(rel@b)/r
        self.co[i]+=s*(fn(u,v)*w)[:,None]*self.nor[i]
    def stroke(self,pts,fn,**k):
        for p in pts: fn(p,**k)

def scale_alpha(u,v):  # écaille : bombement arrondi + arête
    r=np.sqrt(u*u+v*v); return np.clip(1-r**2,0,1)**0.6 * (0.7+0.3*np.cos(5*np.arctan2(v,u)))
