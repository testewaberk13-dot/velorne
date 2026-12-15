import bpy,time,math
t0=time.time()
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_HP.blend')
hp=bpy.data.objects['loup_HP']
lp=hp.copy(); lp.data=hp.data.copy(); lp.name='SK_BETE_LOUP_loup_dore'; bpy.context.collection.objects.link(lp)
bpy.context.view_layer.objects.active=lp
for o in bpy.context.selected_objects: o.select_set(False)
lp.select_set(True)
# lisser la fourrure fine puis réduire
m=lp.modifiers.new('sm','SMOOTH'); m.factor=1.0; m.iterations=12
d=lp.modifiers.new('dec','DECIMATE'); d.ratio=0.08
with bpy.context.temp_override(object=lp,active_object=lp):
    bpy.ops.object.modifier_apply(modifier='sm'); bpy.ops.object.modifier_apply(modifier='dec')
    bpy.ops.object.quadriflow_remesh(target_faces=9000, use_preserve_sharp=False, use_mesh_symmetry=True, smooth_normals=True, seed=3)
print('LP faces',len(lp.data.polygons),round(time.time()-t0,1))
for p in lp.data.polygons: p.use_smooth=True
# UV
with bpy.context.temp_override(object=lp,active_object=lp):
    bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT')
    bpy.ops.uv.smart_project(angle_limit=math.radians(60), island_margin=0.004)
    bpy.ops.object.mode_set(mode='OBJECT')
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
print('ok',round(time.time()-t0,1))
