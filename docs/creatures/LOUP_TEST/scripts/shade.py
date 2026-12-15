import bpy
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
lp=bpy.data.objects['SK_BETE_LOUP_loup_dore']; lp.data.materials.clear()
m=bpy.data.materials.new('M_loup_dore'); lp.data.materials.append(m); nt=m.node_tree; b=nt.nodes['Principled BSDF']
def tex(p,nc):
    t=nt.nodes.new('ShaderNodeTexImage'); t.image=bpy.data.images.load(p)
    if nc: t.image.colorspace_settings.name='Non-Color'
    return t
bc=tex('/home/claude/loup/tex/T_loup_dore_BC.png',False); nt.links.new(bc.outputs[0],b.inputs['Base Color'])
orm=tex('/home/claude/loup/tex/T_loup_dore_ORM.png',True); sp=nt.nodes.new('ShaderNodeSeparateColor'); nt.links.new(orm.outputs[0],sp.inputs[0]); nt.links.new(sp.outputs[1],b.inputs['Roughness']); nt.links.new(sp.outputs[2],b.inputs['Metallic'])
nm=tex('/home/claude/loup/tex/T_loup_dore_N.png',True); nmn=nt.nodes.new('ShaderNodeNormalMap'); nt.links.new(nm.outputs[0],nmn.inputs['Color']); nt.links.new(nmn.outputs[0],b.inputs['Normal'])
b.inputs['Sheen Weight'].default_value=0.4
hp=bpy.data.objects['loup_HP']; hp.hide_render=True; hp.hide_viewport=True
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
