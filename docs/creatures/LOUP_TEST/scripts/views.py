import bpy,sys,math,numpy as np
args=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else sys.argv[1:]
src,out=args[0],args[1]; which=args[2].split(',') if len(args)>2 else ['profil','face','trois_quarts']
res=int(args[3]) if len(args)>3 else 420
if src.endswith('.npz'):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    d=np.load(src); me=bpy.data.meshes.new('loup'); me.from_pydata(d['v'].tolist(),[],d['f'].tolist()); me.update()
    o=bpy.data.objects.new('loup',me); bpy.context.collection.objects.link(o)
    for p in me.polygons: p.use_smooth=True
    mat=bpy.data.materials.new('m'); mat.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value=(0.5,0.45,0.4,1); me.materials.append(mat)
else:
    bpy.ops.wm.open_mainfile(filepath=src)
sc=bpy.context.scene; sc.render.engine='CYCLES'; sc.cycles.samples=12; sc.cycles.device='CPU'; sc.cycles.use_denoising=True
sc.render.resolution_x=res; sc.render.resolution_y=int(res*0.75)
if not sc.world: sc.world=bpy.data.worlds.new('w')
sc.world.node_tree.nodes['Background'].inputs[0].default_value=(0.32,0.34,0.38,1)
if not any(o.type=='LIGHT' for o in bpy.data.objects):
    bpy.ops.object.light_add(type='SUN',rotation=(0.9,0.2,0.8)); bpy.context.active_object.data.energy=3.5
    bpy.ops.object.light_add(type='SUN',rotation=(1.2,0,-2.4)); bpy.context.active_object.data.energy=1.2
V={'profil':((2.6,0.05,0.55),(0,0.05,0.5),0.0),'face':((0,2.8,0.65),(0,0,0.5),0),'dos':((0,-2.8,0.7),(0,0,0.5),0),'trois_quarts':((1.9,1.9,1.1),(0,0.05,0.48),0),
   'tete':((0.75,1.35,1.0),(0,0.75,0.86),0),'pattes':((0.9,0.6,0.25),(0.05,0.1,0.18),0),'dessus':((0,0.05,3.0),(0,0.05,0.5),0),'texture':((0.55,0.15,0.72),(0.1,0.15,0.68),0)}
from mathutils import Vector
for n in which:
    loc,tgt,_=V[n]; bpy.ops.object.camera_add(location=loc); cam=bpy.context.active_object
    cam.rotation_euler=(Vector(tgt)-Vector(loc)).to_track_quat('-Z','Y').to_euler(); cam.data.lens={'tete':60,'pattes':60,'texture':70}.get(n,50)
    sc.camera=cam; sc.render.filepath=f'{out}_{n}.png'; bpy.ops.render.render(write_still=True)
