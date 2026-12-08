"""Vélorne — importe le personnage humain dans Unreal Engine 5.0 (à lancer par Outils/importer_personnage.bat).

Entrées (dossier Ressources/Personnage du projet) :
  Velorne_Corps.fbx, Velorne_Cheveux_<style>.fbx, Velorne_Animations.fbx  (produits par tools/humain/convertir_fbx.py)
  Textures/*.png|jpg                                                       (peau, cheveux, sourcils, cils — CC0)
Sorties (/Game/Personnages/Humain) : maillages squelettiques avec formes de réglage, squelette commun, animations
renommées A_repos, A_marche, A_course, A_garde, A_attaque, A_attaque2, matériaux M_Peau, M_Cheveux, M_Tissu."""
import os
import unreal

PROJET = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
SRC = os.path.join(PROJET, "Ressources", "Personnage")
DEST = "/Game/Personnages/Humain"
outils = unreal.AssetToolsHelpers.get_asset_tools()
EAL = unreal.EditorAssetLibrary
MEL = unreal.MaterialEditingLibrary


def journal(msg):
    unreal.log("[Velorne] " + msg)


def importer_fbx(chemin, dest, squelette=None, animations=False):
    t = unreal.AssetImportTask()
    t.filename = chemin; t.destination_path = dest; t.automated = True; t.save = True; t.replace_existing = True
    ui = unreal.FbxImportUI()
    ui.import_materials = not animations and squelette is None
    ui.import_textures = False
    ui.import_as_skeletal = True
    if animations:
        ui.import_mesh = False; ui.import_animations = True
        ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_ANIMATION
        ui.anim_sequence_import_data.set_editor_property("import_bone_tracks", True)
    else:
        ui.import_mesh = True; ui.import_animations = False
        ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
        ui.skeletal_mesh_import_data.set_editor_property("import_morph_targets", True)
        ui.skeletal_mesh_import_data.set_editor_property("import_meshes_in_bone_hierarchy", True)
    if squelette is not None:
        ui.skeleton = squelette
    t.options = ui
    outils.import_asset_tasks([t])
    journal("importé : %s -> %s" % (os.path.basename(chemin), list(t.get_editor_property("imported_object_paths"))))
    return list(t.get_editor_property("imported_object_paths"))


def importer_textures():
    taches = []
    for f in sorted(os.listdir(os.path.join(SRC, "Textures"))):
        t = unreal.AssetImportTask()
        t.filename = os.path.join(SRC, "Textures", f); t.destination_path = DEST + "/Textures"
        t.automated = True; t.save = True; t.replace_existing = True
        taches.append(t)
    outils.import_asset_tasks(taches)
    for t in taches:
        for p in t.get_editor_property("imported_object_paths"):
            tex = EAL.load_asset(p)
            if tex and "normale" in p:
                tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
                tex.set_editor_property("srgb", False); EAL.save_loaded_asset(tex)
    journal("%d textures" % len(taches))


def materiau_invisible():
    nom = "M_Invisible"; chemin = DEST + "/Materiaux/" + nom
    if EAL.does_asset_exist(chemin): EAL.delete_asset(chemin)
    m = outils.create_asset(nom, DEST + "/Materiaux", unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
    zero = MEL.create_material_expression(m, unreal.MaterialExpressionConstant, -250, 0)
    MEL.connect_material_property(zero, "", unreal.MaterialProperty.MP_OPACITY_MASK)
    MEL.recompile_material(m); EAL.save_loaded_asset(m)
    return m


def materiau(nom, texture=None, masque=False, normale=None):
    chemin = DEST + "/Materiaux/" + nom
    if EAL.does_asset_exist(chemin): EAL.delete_asset(chemin)
    m = outils.create_asset(nom, DEST + "/Materiaux", unreal.Material, unreal.MaterialFactoryNew())
    teinte = MEL.create_material_expression(m, unreal.MaterialExpressionVectorParameter, -500, 0)
    teinte.set_editor_property("parameter_name", "Teinte"); teinte.set_editor_property("default_value", unreal.LinearColor(1, 1, 1, 1))
    if texture:
        tex = MEL.create_material_expression(m, unreal.MaterialExpressionTextureSampleParameter2D, -800, 0)
        tex.set_editor_property("parameter_name", "Couleur"); tex.set_editor_property("texture", EAL.load_asset(DEST + "/Textures/" + texture))
        mul = MEL.create_material_expression(m, unreal.MaterialExpressionMultiply, -250, 0)
        MEL.connect_material_expressions(tex, "RGB", mul, "A"); MEL.connect_material_expressions(teinte, "", mul, "B")
        MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_BASE_COLOR)
        if masque:
            m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
            m.set_editor_property("two_sided", True)
            MEL.connect_material_property(tex, "A", unreal.MaterialProperty.MP_OPACITY_MASK)
    else:
        MEL.connect_material_property(teinte, "", unreal.MaterialProperty.MP_BASE_COLOR)
    if normale:
        n = MEL.create_material_expression(m, unreal.MaterialExpressionTextureSample, -800, 300)
        n.set_editor_property("texture", EAL.load_asset(DEST + "/Textures/" + normale))
        n.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        MEL.connect_material_property(n, "RGB", unreal.MaterialProperty.MP_NORMAL)
    rug = MEL.create_material_expression(m, unreal.MaterialExpressionConstant, -250, 200)
    rug.set_editor_property("r", 0.55 if nom == "M_Peau" else 0.85)
    MEL.connect_material_property(rug, "", unreal.MaterialProperty.MP_ROUGHNESS)
    if nom == "M_Peau":
        m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_SUBSURFACE_PROFILE)
    MEL.recompile_material(m); EAL.save_loaded_asset(m)
    return m


def assigner(maillage_chemin, regles):
    sk = EAL.load_asset(maillage_chemin)
    if not sk: return
    mats = sk.get_editor_property("materials")
    for i, sm in enumerate(mats):
        nom = str(sm.get_editor_property("material_slot_name")).lower()
        for cle, mat in regles:
            if cle in nom:
                sm.set_editor_property("material_interface", mat); mats[i] = sm; break
    sk.set_editor_property("materials", mats); EAL.save_loaded_asset(sk)


def renommer_animations():
    for chemin in EAL.list_assets(DEST + "/Animations", recursive=False):
        a = EAL.load_asset(chemin)
        if not isinstance(a, unreal.AnimSequence): continue
        base = chemin.split(".")[0].split("/")[-1]
        for mvt in ["attaque2", "attaque", "course", "garde", "marche", "repos"]:
            if base.lower().endswith(mvt):
                cible = DEST + "/Animations/A_" + mvt
                if base != "A_" + mvt:
                    if EAL.does_asset_exist(cible): EAL.delete_asset(cible)
                    EAL.rename_asset(chemin.split(".")[0], cible)
                break


def main():
    corps = os.path.join(SRC, "Velorne_Corps.fbx")
    if not os.path.exists(corps):
        unreal.log_error("[Velorne] Ressources/Personnage/Velorne_Corps.fbx introuvable"); return
    importer_textures()
    importer_fbx(corps, DEST)
    sq = EAL.load_asset(DEST + "/Velorne_Corps_Skeleton")
    if sq is None:
        unreal.log_error("[Velorne] squelette non créé"); return
    for f in sorted(os.listdir(SRC)):
        if f.startswith("Velorne_Cheveux_") and f.endswith(".fbx"): importer_fbx(os.path.join(SRC, f), DEST + "/Cheveux", sq)
    importer_fbx(os.path.join(SRC, "Velorne_Animations.fbx"), DEST + "/Animations", sq, animations=True)
    renommer_animations()
    peau = materiau("M_Peau", "peau_couleur", normale="peau_normale")
    tissu = materiau("M_Tissu")
    yeux = materiau("M_Yeux")
    sourcils = materiau("M_Sourcils", "sourcils_couleur", masque=True)
    cils = materiau("M_Cils", "cils_couleur", masque=True)
    invisible = materiau_invisible()
    assigner(DEST + "/Velorne_Corps", [("masque_", invisible), ("peau", peau), ("sourcils", sourcils), ("cils", cils), ("yeux", yeux), ("oeil", yeux)] +
             [(k, tissu) for k in ["tunique", "manches", "pantalon", "bottes", "gants", "bouche"]])
    for f in sorted(os.listdir(os.path.join(SRC, "Textures"))):
        if f.startswith("cheveux_"):
            style = f[len("cheveux_"):].rsplit("_couleur", 1)[0]
            m = materiau("M_Cheveux_" + style, "cheveux_%s_couleur" % style, masque=True)
            assigner(DEST + "/Cheveux/Velorne_Cheveux_" + style, [("", m)])
    journal("personnage importé")


main()
