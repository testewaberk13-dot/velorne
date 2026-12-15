import bpy,sys
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_RIG.blend')
lp=bpy.data.objects['SK_BETE_LOUP_loup_dore']
g=bpy.data.materials.new('g'); g.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value=(0.75,0.75,0.75,1)
k=bpy.data.materials.new('k'); k.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value=(0.02,0.05,0.12,1)
lp.data.materials.clear(); lp.data.materials.append(g); lp.data.materials.append(k)
w=lp.modifiers.new('w','WIREFRAME'); w.thickness=0.0012; w.use_replace=False; w.material_offset=1
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_WIRE.blend')
