import bpy
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_RIG.blend')
lp=bpy.data.objects['SK_BETE_LOUP_loup_dore']; arm=bpy.data.objects['Armature']
def tris(o): return sum(len(p.vertices)-2 for p in o.data.polygons)
opts=dict(add_leaf_bones=False,bake_anim=False,apply_scale_options='FBX_SCALE_ALL',axis_forward='-Z',axis_up='Y',mesh_smooth_type='FACE',use_tspace=True,use_selection=True,object_types={'ARMATURE','MESH'},primary_bone_axis='Y',secondary_bone_axis='X',armature_nodetype='NULL')
tr=lp.modifiers.new('tri','TRIANGULATE'); tr.quad_method='BEAUTY'
print('LOD0',tris(lp))
for o in bpy.context.view_layer.objects: o.select_set(o in (lp,arm))
bpy.ops.export_scene.fbx(filepath='/home/claude/loup/export/SK_BETE_LOUP_loup_dore.fbx',**opts)
lp.modifiers.remove(tr)
for i,target in ((1,9000),(2,3500),(3,900)):
    c=lp.copy(); c.data=lp.data.copy(); c.name=f'SK_BETE_LOUP_loup_dore_LOD{i}'; bpy.context.collection.objects.link(c)
    d=c.modifiers.new('dec','DECIMATE'); d.ratio=target/tris(lp)
    bpy.context.view_layer.objects.active=c
    with bpy.context.temp_override(object=c,active_object=c): bpy.ops.object.modifier_move_to_index(modifier='dec',index=0); bpy.ops.object.modifier_apply(modifier='dec')
    tr=c.modifiers.new('tri','TRIANGULATE')
    print(f'LOD{i}',tris(c))
    for o in bpy.context.view_layer.objects: o.select_set(o in (c,arm))
    bpy.ops.export_scene.fbx(filepath=f'/home/claude/loup/export/SK_BETE_LOUP_loup_dore_LOD{i}.fbx',**opts)
    c.hide_render=True; c.hide_viewport=True
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_RIG.blend')
