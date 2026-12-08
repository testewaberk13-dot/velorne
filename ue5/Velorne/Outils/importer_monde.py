"""Vélorne — importe le monde (objets des régions, sols, décors) dans Unreal Engine 5.0.
À lancer par Outils/importer_monde.bat (sans ouvrir l'éditeur).

Entrées (dossier Ressources/Monde du projet, produites par tools/ue5/convertir_monde.py) :
  Kits/Kits.fbx + Kits_*.png + Kits_materiaux.json             424 objets partagés (arbres, rochers, maisons…)
  Regions/<région>/Sol_<région>.fbx, Objets_<région>.fbx (+ textures et _materiaux.json)
Sorties : /Game/Monde/Kits/<kit_N>, /Game/Monde/Regions/<région>/…, matériaux M_Monde et M_Eau,
et le manifeste Content/Data/monde/maillages.json (nom d'origine → chemin de l'objet Unreal) lu par le jeu."""
import json, os
import unreal

PROJET = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
SRC = os.path.join(PROJET, "Ressources", "Monde")
DEST = "/Game/Monde"
outils = unreal.AssetToolsHelpers.get_asset_tools()
EAL = unreal.EditorAssetLibrary
MEL = unreal.MaterialEditingLibrary
BLANC = "/Engine/EngineResources/WhiteSquareTexture"


def journal(msg):
    unreal.log("[Velorne] " + msg)


def nouveau_materiau(nom, deux_faces):
    chemin = DEST + "/Materiaux/" + nom
    if EAL.does_asset_exist(chemin): return EAL.load_asset(chemin)
    m = outils.create_asset(nom, DEST + "/Materiaux", unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
    m.set_editor_property("two_sided", deux_faces)
    tex = MEL.create_material_expression(m, unreal.MaterialExpressionTextureSampleParameter2D, -900, 0)
    tex.set_editor_property("parameter_name", "Texture"); tex.set_editor_property("texture", EAL.load_asset(BLANC))
    coul = MEL.create_material_expression(m, unreal.MaterialExpressionVectorParameter, -900, 250)
    coul.set_editor_property("parameter_name", "Couleur"); coul.set_editor_property("default_value", unreal.LinearColor(1, 1, 1, 1))
    vc = MEL.create_material_expression(m, unreal.MaterialExpressionVertexColor, -900, 450)
    m1 = MEL.create_material_expression(m, unreal.MaterialExpressionMultiply, -600, 100)
    MEL.connect_material_expressions(tex, "RGB", m1, "A"); MEL.connect_material_expressions(coul, "", m1, "B")
    m2 = MEL.create_material_expression(m, unreal.MaterialExpressionMultiply, -350, 200)
    MEL.connect_material_expressions(m1, "", m2, "A"); MEL.connect_material_expressions(vc, "", m2, "B")
    MEL.connect_material_property(m2, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(tex, "A", unreal.MaterialProperty.MP_OPACITY_MASK)
    rug = MEL.create_material_expression(m, unreal.MaterialExpressionConstant, -350, 400); rug.set_editor_property("r", 0.95)
    MEL.connect_material_property(rug, "", unreal.MaterialProperty.MP_ROUGHNESS)
    MEL.recompile_material(m); EAL.save_loaded_asset(m)
    return m


def materiau_eau():
    chemin = DEST + "/Materiaux/M_Eau"
    if EAL.does_asset_exist(chemin): return
    m = outils.create_asset("M_Eau", DEST + "/Materiaux", unreal.Material, unreal.MaterialFactoryNew())
    coul = MEL.create_material_expression(m, unreal.MaterialExpressionVectorParameter, -600, 0)
    coul.set_editor_property("parameter_name", "Couleur"); coul.set_editor_property("default_value", unreal.LinearColor(0.1, 0.3, 0.5, 1))
    lum = MEL.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -600, 250)
    lum.set_editor_property("parameter_name", "Lumiere"); lum.set_editor_property("default_value", 0.0)
    em = MEL.create_material_expression(m, unreal.MaterialExpressionMultiply, -300, 200)
    MEL.connect_material_expressions(coul, "", em, "A"); MEL.connect_material_expressions(lum, "", em, "B")
    MEL.connect_material_property(coul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(em, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    rug = MEL.create_material_expression(m, unreal.MaterialExpressionConstant, -300, 400); rug.set_editor_property("r", 0.15)
    MEL.connect_material_property(rug, "", unreal.MaterialProperty.MP_ROUGHNESS)
    MEL.recompile_material(m); EAL.save_loaded_asset(m)


def importer_textures(dossier, dest):
    taches = []
    for f in sorted(os.listdir(dossier)):
        if f.lower().endswith((".png", ".jpg")):
            t = unreal.AssetImportTask(); t.filename = os.path.join(dossier, f); t.destination_path = dest
            t.automated = True; t.save = True; t.replace_existing = True; taches.append(t)
    if taches: outils.import_asset_tasks(taches)
    return {os.path.splitext(os.path.basename(t.filename))[0]: list(t.get_editor_property("imported_object_paths")) for t in taches}


def importer_fbx(chemin, dest, separer):
    t = unreal.AssetImportTask(); t.filename = chemin; t.destination_path = dest
    t.automated = True; t.save = True; t.replace_existing = True
    ui = unreal.FbxImportUI()
    ui.import_mesh = True; ui.import_as_skeletal = False; ui.import_animations = False
    ui.import_materials = False; ui.import_textures = False
    ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_STATIC_MESH
    d = ui.static_mesh_import_data
    d.set_editor_property("combine_meshes", not separer)
    d.set_editor_property("auto_generate_collision", False)
    d.set_editor_property("generate_lightmap_u_vs", False)
    d.set_editor_property("vertex_color_import_option", unreal.VertexColorImportOption.REPLACE)
    t.options = ui
    outils.import_asset_tasks([t])
    return list(t.get_editor_property("imported_object_paths"))


def habiller(chemins, mats, dest_mat, prefixe):
    """Un matériau-instance par matériau d'origine (texture, couleur), assigné par nom d'emplacement."""
    simple, double = nouveau_materiau("M_Monde", False), nouveau_materiau("M_Monde_DeuxFaces", True)
    cache = {}
    for p in chemins:
        sm = EAL.load_asset(p)
        if not isinstance(sm, unreal.StaticMesh): continue
        slots = sm.get_editor_property("static_materials")
        for i, s in enumerate(slots):
            nom = str(s.get_editor_property("material_slot_name"))
            d = mats.get(nom) or mats.get(nom.split(".")[0]) or {}
            if nom not in cache:
                mi_nom = "MI_%s_%s" % (prefixe, nom.replace(".", "_"))
                mi_chemin = dest_mat + "/" + mi_nom
                mi = EAL.load_asset(mi_chemin) if EAL.does_asset_exist(mi_chemin) else outils.create_asset(mi_nom, dest_mat, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
                MEL.set_material_instance_parent(mi, double if d.get("deux_faces") else simple)
                c = d.get("couleur", [1, 1, 1, 1])
                MEL.set_material_instance_vector_parameter_value(mi, "Couleur", unreal.LinearColor(c[0], c[1], c[2], c[3] if len(c) > 3 else 1))
                if d.get("texture"):
                    tex = EAL.load_asset(dest_mat.rsplit("/", 1)[0] + "/Textures/" + os.path.splitext(d["texture"])[0])
                    if tex: MEL.set_material_instance_texture_parameter_value(mi, "Texture", tex)
                EAL.save_loaded_asset(mi); cache[nom] = mi
            s.set_editor_property("material_interface", cache[nom]); slots[i] = s
        sm.set_editor_property("static_materials", slots)
        EAL.save_loaded_asset(sm)


def lire(chemin):
    if not os.path.exists(chemin): return None
    with open(chemin, encoding="utf-8") as f: return json.load(f)


def nom_court(chemin_objet):
    return chemin_objet.split(".")[0].split("/")[-1]


def main():
    if not os.path.isdir(SRC):
        unreal.log_error("[Velorne] dossier Ressources/Monde introuvable"); return
    materiau_eau()
    manifeste = {}
    kits = os.path.join(SRC, "Kits")
    if os.path.isdir(kits):
        importer_textures(kits, DEST + "/Kits/Textures")
        for f in sorted(os.listdir(kits)):
            if not f.endswith(".fbx"): continue
            base = f[:-4]
            chemins = importer_fbx(os.path.join(kits, f), DEST + "/Kits", separer=True)
            habiller(chemins, lire(os.path.join(kits, base + "_materiaux.json")) or {}, DEST + "/Kits/Materiaux", base)
            attendus = sorted(lire(os.path.join(kits, base + "_maillages.json")) or [], key=len, reverse=True)
            for p in chemins:
                n = nom_court(p)
                cle = next((a for a in attendus if n == a or n.endswith("_" + a)), n)   # nom d'origine, même si Unreal ajoute un préfixe
                manifeste[cle] = p
            journal("%s : %d objets" % (base, len(chemins)))
    racine = os.path.join(SRC, "Regions")
    for r in sorted(os.listdir(racine)) if os.path.isdir(racine) else []:
        d = os.path.join(racine, r); dest = DEST + "/Regions/" + r
        importer_textures(d, dest + "/Textures")
        for base, separer in (("Sol_" + r, False), ("Objets_" + r, False)):
            f = os.path.join(d, base + ".fbx")
            if not os.path.exists(f): continue
            chemins = importer_fbx(f, dest, separer)
            habiller(chemins, lire(os.path.join(d, base + "_materiaux.json")) or {}, dest + "/Materiaux", base)
            if chemins: manifeste[base] = chemins[0]
        journal("région importée : " + r)
    sortie = os.path.join(PROJET, "Content", "Data", "monde", "maillages.json")
    os.makedirs(os.path.dirname(sortie), exist_ok=True)
    with open(sortie, "w", encoding="utf-8") as f: json.dump(manifeste, f, ensure_ascii=False, indent=1)
    journal("monde importé : %d objets dans le manifeste" % len(manifeste))


main()
