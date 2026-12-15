import bpy,time,sys
t0=time.time()
RES=int(sys.argv[-1]) if sys.argv[-1].isdigit() else 2048
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
sc=bpy.context.scene; sc.render.engine='CYCLES'; sc.cycles.device='CPU'
hp=bpy.data.objects['loup_HP']; lp=bpy.data.objects['SK_BETE_LOUP_loup_dore']
lp.data.materials.clear()
mat=bpy.data.materials.new('M_loup_dore_bake'); lp.data.materials.append(mat); nt=mat.node_tree
def img(n,res,non_color=True):
    im=bpy.data.images.new(n,res,res,float_buffer=False); 
    if non_color: im.colorspace_settings.name='Non-Color'
    return im
tn=nt.nodes.new('ShaderNodeTexImage')
def bake(kind,im,sel=True,samples=1,**kw):
    tn.image=im; nt.nodes.active=tn
    sc.cycles.samples=samples
    for o in bpy.context.view_layer.objects: o.select_set(False)
    lp.select_set(True); bpy.context.view_layer.objects.active=lp
    if sel: hp.select_set(True)
    bpy.ops.object.bake(type=kind,use_selected_to_active=sel,cage_extrusion=0.03,max_ray_distance=0.09,margin=8,**kw)
    im.filepath_raw=f'/home/claude/loup/tex/{im.name}.png'; im.file_format='PNG'; im.save()
    print(kind,'ok',round(time.time()-t0,1)); sys.stdout.flush()
bake('NORMAL',img('T_loup_dore_N',RES))
bake('AO',img('T_loup_dore_AO',RES//2),samples=16)
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
