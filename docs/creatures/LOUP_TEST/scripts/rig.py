import bpy,math
from mathutils import Vector
bpy.ops.wm.open_mainfile(filepath='/home/claude/loup/loup_GAME.blend')
lp=bpy.data.objects['SK_BETE_LOUP_loup_dore']
hp=bpy.data.objects.get('loup_HP')
if hp: bpy.data.objects.remove(hp)
# yeux : sphères séparées, matériau 1
eyem=bpy.data.materials.new('M_loup_dore_yeux'); b=eyem.node_tree.nodes['Principled BSDF']; nt=eyem.node_tree
gc=nt.nodes.new('ShaderNodeTexCoord'); gr=nt.nodes.new('ShaderNodeTexGradient'); gr.gradient_type='SPHERICAL'
mp=nt.nodes.new('ShaderNodeMapping'); mp.inputs['Scale'].default_value=(90,90,90)
nt.links.new(gc.outputs['Object'],mp.inputs[0]); nt.links.new(mp.outputs[0],gr.inputs[0])
cr=nt.nodes.new('ShaderNodeValToRGB'); e=cr.color_ramp.elements
e[0].position=0.0; e[0].color=(0.42,0.22,0.02,1); e[1].position=0.55; e[1].color=(0.02,0.015,0.01,1)
e.new(0.45).color=(0.66,0.36,0.05,1)
nt.links.new(gr.outputs[0],cr.inputs[0]); nt.links.new(cr.outputs[0],b.inputs['Base Color']); b.inputs['Roughness'].default_value=0.05; b.inputs['Coat Weight'].default_value=1
eyes=[]
for s,n in ((1,'l'),(-1,'r')):
    dg=bpy.context.evaluated_depsgraph_get()
    ok,hit,nrm,_=lp.ray_cast(Vector((0,0.705,0.848)),Vector((s*0.95,0.25,0.18)).normalized())
    c=hit-nrm*0.003 if ok else Vector((s*0.05,0.715,0.842))
    print('oeil',n,[round(v,3) for v in c])
    bpy.ops.mesh.primitive_uv_sphere_add(segments=12,ring_count=8,radius=0.0135,location=c)
    o=bpy.context.active_object; o.name='eye_'+n; o.data.materials.append(eyem)
    o.rotation_euler=(0,math.radians(90-12*s),math.radians(20*s)); eyes.append(o)
for o in bpy.context.selected_objects: o.select_set(False)
for o in eyes: o.select_set(True)
lp.select_set(True); bpy.context.view_layer.objects.active=lp; bpy.ops.object.join()
# squelette (fiche famille BETE_LOUP : 34 os)
bpy.ops.object.armature_add(location=(0,0,0)); arm=bpy.context.active_object; arm.name='Armature'; arm.data.name='SKEL_BETE_LOUP'
bpy.ops.object.mode_set(mode='EDIT'); eb=arm.data.edit_bones; eb.remove(eb[0])
def B(n,h,t,p=None,conn=False):
    b=eb.new(n); b.head=h; b.tail=t
    if p: b.parent=eb[p]; b.use_connect=conn
    return b
B('root',(0,0,0),(0,0.15,0))
B('pelvis',(0,-0.30,0.70),(0,-0.13,0.72),'root')
B('spine_01',(0,-0.13,0.72),(0,0.04,0.74),'pelvis',True); B('spine_02',(0,0.04,0.74),(0,0.20,0.75),'spine_01',True)
B('spine_03',(0,0.20,0.75),(0,0.33,0.75),'spine_02',True); B('chest',(0,0.33,0.75),(0,0.45,0.74),'spine_03',True)
B('neck_01',(0,0.45,0.74),(0,0.54,0.78),'chest',True); B('neck_02',(0,0.54,0.78),(0,0.61,0.81),'neck_01',True)
B('head',(0,0.61,0.81),(0,0.84,0.82),'neck_02',True); B('jaw',(0,0.68,0.79),(0,0.86,0.768),'head')
for s,n in ((1,'l'),(-1,'r')):
    B('ear_'+n,(s*0.07,0.628,0.90),(s*0.088,0.618,0.98),'head')
    B('clavicle_'+n,(s*0.03,0.42,0.72),(s*0.10,0.40,0.66),'chest')
    B('upperarm_'+n,(s*0.10,0.40,0.66),(s*0.09,0.355,0.46),'clavicle_'+n,True)
    B('forearm_'+n,(s*0.09,0.355,0.46),(s*0.082,0.375,0.13),'upperarm_'+n,True)
    B('hand_'+n,(s*0.082,0.375,0.13),(s*0.08,0.415,0.04),'forearm_'+n,True)
    B('fingers_'+n,(s*0.08,0.415,0.04),(s*0.08,0.48,0.02),'hand_'+n,True)
    B('thigh_'+n,(s*0.105,-0.35,0.68),(s*0.10,-0.25,0.45),'pelvis')
    B('calf_'+n,(s*0.10,-0.25,0.45),(s*0.09,-0.43,0.24),'thigh_'+n,True)
    B('foot_'+n,(s*0.09,-0.43,0.24),(s*0.085,-0.385,0.045),'calf_'+n,True)
    B('toes_'+n,(s*0.085,-0.385,0.045),(s*0.085,-0.32,0.02),'foot_'+n,True)
pts=[(0,-0.46,0.69),(0,-0.53,0.64),(0,-0.59,0.57),(0,-0.63,0.49),(0,-0.66,0.41),(0,-0.68,0.33)]
prev='pelvis'
for i in range(5):
    B(f'tail_0{i+1}',pts[i],pts[i+1],prev,i>0); prev=f'tail_0{i+1}'
for b in eb: b.roll=0
bpy.ops.object.mode_set(mode='OBJECT')
print('os',len(arm.data.bones))
for o in bpy.context.selected_objects: o.select_set(False)
lp.select_set(True); arm.select_set(True); bpy.context.view_layer.objects.active=arm
bpy.ops.object.parent_set(type='ARMATURE_AUTO')
vg=[g.name for g in lp.vertex_groups]; print('groupes',len(vg))
# 4 influences max, normalisées
bpy.context.view_layer.objects.active=lp
with bpy.context.temp_override(object=lp,active_object=lp):
    bpy.ops.object.vertex_group_limit_total(limit=4); bpy.ops.object.vertex_group_normalize_all(lock_active=False)
# yeux : 100 % tête
import bmesh
head=lp.vertex_groups['head']; idx=[v.index for v in lp.data.vertices if any(lp.data.materials[p.material_index].name.endswith('yeux') for p in [])]
eyev=set()
for p in lp.data.polygons:
    if lp.data.materials[p.material_index].name=='M_loup_dore_yeux': eyev.update(p.vertices)
for g in lp.vertex_groups: g.remove(list(eyev))
head.add(list(eyev),1.0,'REPLACE')
unw=[v.index for v in lp.data.vertices if not v.groups]
print('sommets sans poids',len(unw),'sommets yeux',len(eyev))
bpy.ops.wm.save_as_mainfile(filepath='/home/claude/loup/loup_RIG.blend')
