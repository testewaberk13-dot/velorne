import bpy,sys,math
from mathutils import Vector
f,out,frames,cam=sys.argv[-4],sys.argv[-3],[int(x) for x in sys.argv[-2].split(',')],sys.argv[-1]
bpy.ops.wm.open_mainfile(filepath=f); sc=bpy.context.scene; sc.render.engine='CYCLES'; sc.cycles.samples=8; sc.cycles.use_denoising=True
sc.render.resolution_x=360; sc.render.resolution_y=270
if not sc.world: sc.world=bpy.data.worlds.new('w')
sc.world.node_tree.nodes['Background'].inputs[0].default_value=(0.32,0.34,0.38,1)
bpy.ops.object.light_add(type='SUN',rotation=(0.9,0.2,0.8)); bpy.context.active_object.data.energy=3.5
bpy.ops.mesh.primitive_plane_add(size=6); 
loc={'profil':(2.4,0.0,0.55),'tq':(1.7,1.7,0.9)}[cam]
bpy.ops.object.camera_add(location=loc); c=bpy.context.active_object; c.rotation_euler=(Vector((0,0,0.45))-Vector(loc)).to_track_quat('-Z','Y').to_euler(); sc.camera=c
for fr in frames:
    sc.frame_set(fr); sc.render.filepath=f'{out}_{fr:03d}.png'; bpy.ops.render.render(write_still=True)
