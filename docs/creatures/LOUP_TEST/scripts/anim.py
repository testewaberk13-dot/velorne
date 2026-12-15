import bpy,math,sys
from mathutils import Vector, Euler
NAME=sys.argv[-1]; POLE=float(sys.argv[-2]) if len(sys.argv)>2 and sys.argv[-2].lstrip('-').isdigit() else -90
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_RIG.blend')
sc=bpy.context.scene; sc.render.fps=30
arm=bpy.data.objects['Armature']; pb=arm.pose.bones
CFG={'idle':dict(n=90),'marche':dict(n=28,L=0.34,duty=0.64,lift=0.07,ph={'hand_l':0.25,'hand_r':0.75,'foot_l':0.0,'foot_r':0.5},bob=0.012,spine=3),
     'course':dict(n=16,L=0.56,duty=0.36,lift=0.13,ph={'foot_l':0.0,'foot_r':0.1,'hand_r':0.5,'hand_l':0.6},bob=0.035,spine=12)}
c=CFG[NAME]; N=c['n']; sc.frame_start=1; sc.frame_end=N+1
def ease(t): return 0.5-0.5*math.cos(math.pi*t)
# cibles IK (objets vides, non exportés)
legs={'hand_l':('forearm_l',-1),'hand_r':('forearm_r',-1),'foot_l':('calf_l',1),'foot_r':('calf_r',1)}
T={}
for end,(mid,sgn) in legs.items():
    tip=arm.matrix_world@arm.data.bones[end].tail_local
    joint=arm.matrix_world@arm.data.bones[end].head_local
    e=bpy.data.objects.new('ik_'+end,None); sc.collection.objects.link(e); e.location=tip; T[end]=(e,tip.copy())
    j=bpy.data.objects.new('ikj_'+end,None); sc.collection.objects.link(j); j.parent=e; j.location=joint-tip
    pole=bpy.data.objects.new('pole_'+end,None); sc.collection.objects.link(pole)
    knee=arm.matrix_world@arm.data.bones[mid].head_local
    pole.location=knee+Vector((0,0.5*sgn,0.0))
    k=pb[mid].constraints.new('IK'); k.target=j; k.chain_count=2; k.pole_target=pole; k.pole_angle=math.radians(-90 if end.startswith('hand') else 90)
    d=pb[end].constraints.new('DAMPED_TRACK'); d.target=e; d.track_axis='TRACK_Y'
def key(b,f):
    p=pb[b]; p.rotation_mode='XYZ'; p.keyframe_insert('rotation_euler',frame=f); p.keyframe_insert('location',frame=f)
for f in range(1,N+2):
    t=((f-1)%N)/N
    for b in pb: b.rotation_mode='XYZ'
    if NAME=='idle':
        br=math.sin(2*math.pi*t*3)  # 3 respirations
        pb['chest'].scale=(1+0.012*br,1,1+0.015*br)
        pb['spine_02'].rotation_euler=(0.01*br,0,0)
        pb['neck_01'].rotation_euler=(0.04*math.sin(2*math.pi*t),0,0.10*math.sin(2*math.pi*t))
        pb['head'].rotation_euler=(-0.03*math.sin(2*math.pi*t+1),0.05*math.sin(2*math.pi*t*2),0.18*math.sin(2*math.pi*t))
        pb['jaw'].rotation_euler=(0.04+0.03*max(0,math.sin(2*math.pi*t*3)),0,0)
        fl=max(0,math.sin(2*math.pi*(t*2-0.3)))**8
        pb['ear_l'].rotation_euler=(0.25*fl,0,0); pb['ear_r'].rotation_euler=(0,0,-0.05*math.sin(2*math.pi*t))
        for i in range(1,6): pb[f'tail_0{i}'].rotation_euler=(0.02*i*math.sin(2*math.pi*t),0,0.07*i*math.sin(2*math.pi*t*2-i*0.4))
        pb['pelvis'].location=(0.004*math.sin(2*math.pi*t),0,0.003*br)
        for end,(e,tip) in T.items(): e.location=tip; e.keyframe_insert('location',frame=f)
        for b in ('chest','spine_02','neck_01','head','jaw','ear_l','ear_r','pelvis')+tuple(f'tail_0{i}' for i in range(1,6)):
            pb[b].keyframe_insert('scale',frame=f); key(b,f)
        continue
    L,du,lift=c['L'],c['duty'],c['lift']
    for end,(e,tip) in T.items():
        p=(t-c['ph'][end])%1.0
        if p<du: dy=L*(0.5-p/du); dz=0
        else:
            q=(p-du)/(1-du); dy=L*(-0.5+ease(q)); dz=lift*math.sin(math.pi*q)**0.8
        e.location=tip+Vector((0,dy,dz)); e.keyframe_insert('location',frame=f)
        # paume qui se replie en vol
        tip_b='fingers_'+end[-1] if end.startswith('hand') else 'toes_'+end[-1]
        pb[tip_b].rotation_euler=((0.9 if end.startswith('hand') else 0.6)*(math.sin(math.pi*q) if p>=du else 0),0,0); key(tip_b,f)
    w=2*math.pi*t*(2 if NAME=='marche' else 1)
    pb['pelvis'].location=(0,0,-c['bob']*0.5+c['bob']*0.5*math.cos(w)); key('pelvis',f)
    sp=math.radians(c['spine'])*math.sin(2*math.pi*t)
    for b in ('spine_01','spine_02','spine_03'): pb[b].rotation_euler=(sp/3,0,math.radians(1.5)*math.sin(2*math.pi*t) if NAME=='marche' else 0); key(b,f)
    pb['neck_01'].rotation_euler=(-0.06*math.cos(w)-(0.15 if NAME=='course' else 0),0,0); key('neck_01',f)
    pb['head'].rotation_euler=(0.05*math.cos(w)+(0.12 if NAME=='course' else 0),0,0); key('head',f)
    pb['jaw'].rotation_euler=((0.18 if NAME=='course' else 0.03),0,0); key('jaw',f)
    for i in range(1,6):
        pb[f'tail_0{i}'].rotation_euler=((-0.25 if NAME=='course' else 0)+0.04*i*math.sin(w-i*0.5),0,0.05*i*math.sin(2*math.pi*t-i*0.6)); key(f'tail_0{i}',f)
    for n in ('ear_l','ear_r'): pb[n].rotation_euler=((-0.35 if NAME=='course' else 0),0,0); key(n,f)
for fc in (arm.animation_data.action.fcurves if hasattr(arm.animation_data.action,'fcurves') else []):
    for k in fc.keyframe_points: k.interpolation='LINEAR'
arm.animation_data.action.name=f'A_loup_dore_{NAME}'
bpy.ops.wm.save_as_mainfile(filepath=f'/home/claude/loup/loup_ANIM_{NAME}.blend')
# export FBX (mesh + armature, animation cuite)
for o in bpy.context.view_layer.objects: o.select_set(o.type in('ARMATURE','MESH'))
bpy.ops.export_scene.fbx(filepath=f'/home/claude/loup/export/A_loup_dore_{NAME}.fbx',use_selection=True,object_types={'ARMATURE','MESH'},
  add_leaf_bones=False,bake_anim=True,bake_anim_use_all_actions=False,bake_anim_use_nla_strips=False,bake_anim_force_startend_keying=True,
  bake_anim_step=1.0,bake_anim_simplify_factor=0.0,apply_scale_options='FBX_SCALE_ALL',axis_forward='-Z',axis_up='Y',mesh_smooth_type='FACE',use_tspace=True,primary_bone_axis='Y',secondary_bone_axis='X',armature_nodetype='NULL')
print('export',NAME)
