"""Convertit le monde de Vélorne (GLB des régions, exportés de jeu3d pour Godot) en FBX pour Unreal Engine 5.0.
Nécessite le module Python de Blender : pip install bpy.

Entrée : godot/data/regions (kits.glb partagé, <région>/sol.glb et <région>/objets.glb).
Sorties (dossier donné) :
  Kits/Kits.fbx                       les 424 objets partagés (kit_N), un maillage par objet, textures à côté
  Regions/<région>/Sol_<région>.fbx   le sol sculpté de la région
  Regions/<région>/Objets_<région>.fbx décors propres à la région (deco_N)
Axes : glTF (Y en haut) → Blender (Z en haut) → FBX → Unreal : X Unreal = x Godot, Y Unreal = z Godot, Z Unreal = y Godot.

Usage : python convertir_monde.py <godot/data/regions> <dossier_sortie> [région …]"""
import os, sys, glob
import bpy

COMMUN = dict(apply_scale_options="FBX_SCALE_ALL", mesh_smooth_type="FACE", path_mode="STRIP", embed_textures=False,
              object_types={"MESH"}, use_mesh_modifiers=True, add_leaf_bones=False, bake_anim=False)

def vider():
    bpy.ops.wm.read_factory_settings(use_empty=True)

def importer(chemin):
    bpy.ops.import_scene.gltf(filepath=chemin)
    for o in bpy.data.objects:   # chaque maillage à l'origine de son propre repère (les placements viennent des données)
        if o.type == "MESH": o.parent = None
    return [o for o in bpy.data.objects if o.type == "MESH"]

def sortir_textures(dossier, prefixe):
    """Les images du GLB sont embarquées : on les écrit en PNG à côté du FBX pour que l'import Unreal les trouve."""
    os.makedirs(dossier, exist_ok=True)
    for i, img in enumerate(bpy.data.images):
        if img.type != "IMAGE" or not img.has_data and not img.packed_file: continue
        nom = "%s_%d.png" % (prefixe, i)
        img.filepath_raw = os.path.join(dossier, nom); img.file_format = "PNG"
        try: img.save()
        except Exception as e: print("texture non écrite", img.name, e)
        if img.packed_file: img.unpack(method="REMOVE")
        img.filepath = os.path.join(dossier, nom)

def decrire_materiaux(objets):
    """Matériaux utilisés (nom de l'emplacement → texture, couleur, transparence) pour l'import Unreal (importer_monde.py)."""
    mats = {}
    for o in objets:
        for slot in o.material_slots:
            m = slot.material
            if not m or m.name in mats: continue
            d = {"texture": None, "couleur": [1, 1, 1, 1], "masque": m.blend_method in ("CLIP", "HASHED", "BLEND"), "deux_faces": not m.use_backface_culling}
            if m.use_nodes:
                bsdf = next((n for n in m.node_tree.nodes if n.type == "BSDF_PRINCIPLED"), None)
                if bsdf:
                    entree = bsdf.inputs["Base Color"]
                    d["couleur"] = [1, 1, 1, 1] if entree.links else list(entree.default_value)
                tex = next((n for n in m.node_tree.nodes if n.type == "TEX_IMAGE" and n.image), None)
                if tex: d["texture"] = os.path.basename(tex.image.filepath)
                d["couleurs_sommets"] = any(n.type in ("ATTRIBUTE", "VERTEX_COLOR") for n in m.node_tree.nodes)
            mats[m.name] = d
    return mats

def exporter(objets, chemin, reset=False):
    import json
    os.makedirs(os.path.dirname(chemin), exist_ok=True)
    sortir_textures(os.path.dirname(chemin), os.path.splitext(os.path.basename(chemin))[0])
    with open(os.path.splitext(chemin)[0] + "_materiaux.json", "w", encoding="utf-8") as f:
        json.dump(decrire_materiaux(objets), f, ensure_ascii=False, indent=1)
    with open(os.path.splitext(chemin)[0] + "_maillages.json", "w", encoding="utf-8") as f:
        json.dump(sorted(o.name for o in objets), f, ensure_ascii=False)
    bpy.ops.object.select_all(action="DESELECT")
    for o in objets:
        if reset: o.location = (0, 0, 0); o.rotation_euler = (0, 0, 0); o.rotation_mode = "XYZ"; o.scale = (1, 1, 1)
        o.select_set(True)
    bpy.ops.export_scene.fbx(filepath=chemin, use_selection=True, **COMMUN)

def main(src, out, regions):
    vider()
    kits = importer(os.path.join(src, "kits.glb"))
    for o in kits: o.name = o.name.split(".")[0]
    exporter(kits, os.path.join(out, "Kits", "Kits.fbx"), reset=True)   # les transformations des instances portent le placement
    print("kits :", len(kits))
    for r in regions:
        d = os.path.join(src, r)
        for f, nom in (("sol.glb", "Sol"), ("objets.glb", "Objets")):
            p = os.path.join(d, f)
            if not os.path.exists(p): continue
            vider(); objs = importer(p)
            exporter(objs, os.path.join(out, "Regions", r, "%s_%s.fbx" % (nom, r)))   # sol et décors : déjà à leur place dans le monde
        print(r, "ok")

def brumeval(src_v4, out):
    """Village pilote v4 et monde du jeu autour : objets répétés (bru_kit_N, v4_inst_N), sol, décors (village déplacé de 48, 58)."""
    for f, pre, nom in (("monde/monde_decors.glb", "bru_", "Kits_brumeval"), ("brumeval_v4_instances.glb", "v4_", "Kits_v4")):
        vider(); objs = importer(os.path.join(src_v4, f))
        for o in objs: o.name = pre + o.name.split(".")[0]
        exporter(objs, os.path.join(out, "Kits", nom + ".fbx"), reset=True)
    vider(); exporter(importer(os.path.join(src_v4, "monde", "monde_sol.glb")), os.path.join(out, "Regions", "brumeval", "Sol_brumeval.fbx"))
    vider(); objs = importer(os.path.join(src_v4, "monde", "monde_objets.glb"))
    for f in ("terrain", "village", "toits", "eau"):
        avant = set(bpy.data.objects)
        bpy.ops.import_scene.gltf(filepath=os.path.join(src_v4, "brumeval_v4_%s.glb" % f))
        for o in set(bpy.data.objects) - avant:
            if o.type != "MESH": continue
            o.parent = None
            o.location = (o.location[0] + 48.0, o.location[1] - 58.0, o.location[2])   # local village → monde (glTF z → −y Blender)
            objs.append(o)
    exporter(objs, os.path.join(out, "Regions", "brumeval", "Objets_brumeval.fbx"))
    print("brumeval ok")

if __name__ == "__main__":
    if len(sys.argv) > 3 and sys.argv[3] == "brumeval":
        brumeval(sys.argv[1], sys.argv[2]); sys.exit(0)
    src, out = sys.argv[1], sys.argv[2]
    regions = sys.argv[3:] or sorted(os.path.basename(os.path.dirname(p)) for p in glob.glob(os.path.join(src, "*", "region.json")))
    main(src, out, regions)
