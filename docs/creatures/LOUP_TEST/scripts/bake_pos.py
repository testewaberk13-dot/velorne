import bpy,numpy as np
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
sc=bpy.context.scene; sc.render.engine='CYCLES'; sc.cycles.samples=1
lp=bpy.data.objects['SK_BETE_LOUP_loup_dore']; mat=lp.data.materials[0]; nt=mat.node_tree
for n in list(nt.nodes):
    if n.type not in('OUTPUT_MATERIAL',): nt.nodes.remove(n)
out=[n for n in nt.nodes if n.type=='OUTPUT_MATERIAL'][0]
tc=nt.nodes.new('ShaderNodeTexCoord'); em=nt.nodes.new('ShaderNodeEmission'); nt.links.new(tc.outputs['Object'],em.inputs['Color']); nt.links.new(em.outputs[0],out.inputs[0])
tn=nt.nodes.new('ShaderNodeTexImage'); R=2048
def go(name,kind,**kw):
    im=bpy.data.images.new(name,R,R,float_buffer=True); im.colorspace_settings.name='Non-Color'; tn.image=im; nt.nodes.active=tn
    for o in bpy.context.view_layer.objects: o.select_set(False)
    lp.select_set(True); bpy.context.view_layer.objects.active=lp
    bpy.ops.object.bake(type=kind,margin=8,**kw)
    a=np.array(im.pixels[:],dtype=np.float32).reshape(R,R,4); np.save(f'/home/claude/loup/tex/{name}.npy',a[...,:3]); print(name,'ok')
go('pos','EMIT')
go('nobj','NORMAL',normal_space='OBJECT')
