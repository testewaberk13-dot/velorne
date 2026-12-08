"""Convertit le personnage humain (godot/assets/humain/humain.glb : MakeHuman CC0 + capture de mouvement CMU)
en fichiers FBX pour Unreal Engine 5.0. Nécessite le module Python de Blender : pip install bpy (Python 3.13).

Sorties (dossier donné) :
  Velorne_Corps.fbx            corps + sourcils + cils, squelette, formes de réglage (morph targets)
  Velorne_Cheveux_<style>.fbx  une coiffure par fichier (même squelette), pour en changer en jeu
  Velorne_Animations.fbx       squelette seul, une prise par mouvement (repos, marche, course, garde, attaque, attaque2)

Usage : python convertir_fbx.py <humain.glb> <dossier_sortie>"""
import os, sys
import bpy

def main(src, out):
    os.makedirs(out, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=src)
    arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
    meshes = [o for o in bpy.data.objects if o.type == "MESH"]
    for m in meshes:   # aucune animation sur les maillages (sinon le FBX ajoute des courbes de formes vides)
        m.animation_data_clear()
        if m.data.shape_keys: m.data.shape_keys.animation_data_clear()
    # surfaces de la v1 remplacées (calotte de cheveux, cils, collant) : renommées « masque_… » pour être cachées dans Unreal
    for m in meshes:
        if m.name != "Corps": continue
        for slot in m.material_slots:
            if slot.material and slot.material.name.split(".")[0] in ("collant", "cheveux", "cils"):
                slot.material = slot.material.copy(); slot.material.name = "masque_" + slot.material.name.split(".")[0]
    commun = dict(add_leaf_bones=False, apply_scale_options="FBX_SCALE_ALL", mesh_smooth_type="FACE", path_mode="COPY", embed_textures=False)

    def exporter(nom, objets, anim):
        bpy.ops.object.select_all(action="DESELECT")
        arm.select_set(True)
        for o in objets: o.select_set(True)
        bpy.context.view_layer.objects.active = arm
        chemin = os.path.join(out, nom + ".fbx")
        types = {"ARMATURE", "MESH"} if objets else {"ARMATURE"}
        bpy.ops.export_scene.fbx(filepath=chemin, use_selection=True, object_types=types, bake_anim=anim,
                                 bake_anim_use_all_actions=False, bake_anim_use_nla_strips=anim, bake_anim_force_startend_keying=anim, **commun)
        print("écrit", chemin, os.path.getsize(chemin) // 1024, "Ko")

    cheveux = [m for m in meshes if m.name.startswith("cheveux_")]
    corps = [m for m in meshes if m not in cheveux]
    arm.animation_data_clear()
    exporter("Velorne_Corps", corps, False)
    for c in cheveux: exporter("Velorne_Cheveux_" + c.name.replace("cheveux_", ""), [c], False)
    # animations : une piste NLA par mouvement → une prise FBX par mouvement
    arm.animation_data_create()
    for act in bpy.data.actions:
        if not any(g.name for g in getattr(act, "groups", [])) and act.name.startswith("Key"): continue
        tr = arm.animation_data.nla_tracks.new(); tr.name = act.name
        st = tr.strips.new(act.name, int(act.frame_range[0]), act); st.name = act.name
    arm.animation_data.action = None
    exporter("Velorne_Animations", [], True)

if __name__ == "__main__":
    args = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else sys.argv[1:]
    main(args[0], args[1])
