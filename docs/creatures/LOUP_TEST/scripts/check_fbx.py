import bpy,glob,os
for f in sorted(glob.glob('/home/claude/loup/export/*.fbx')):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=f)
    arm=[o for o in bpy.data.objects if o.type=='ARMATURE']; me=[o for o in bpy.data.objects if o.type=='MESH']
    tri=sum(len(p.vertices)-2 for o in me for p in o.data.polygons)
    act=bpy.data.actions[0] if bpy.data.actions else None
    fr=act.frame_range if act else None
    dims=me[0].dimensions*me[0].matrix_world.to_scale().length/1.732 if me else None
    print(os.path.basename(f),'os',len(arm[0].data.bones) if arm else 0,'tris',tri,'anim',tuple(fr) if fr else '-','dim(m)',[round(v,2) for v in me[0].dimensions] if me else '-','mats',[m.name for m in me[0].data.materials] if me else '')
