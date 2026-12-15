# Import du loup des plaines dans l'éditeur Unreal 5.0.3.
# Lancer depuis l'éditeur : Fenêtre > Journal de sortie > Python, ou Fichier > Exécuter un script Python.
# Nécessite le plugin « Python Editor Script Plugin » (activé par défaut dans les projets C++ récents ; sinon Édition > Plugins).
# STATUT : écrit par Claude, NON testé dans Unreal.
import unreal, os
SRC = os.path.join(unreal.Paths.project_dir(), 'Sources_3D', 'Creatures', 'loup_dore')
DST = '/Game/Creatures/BETE_LOUP/loup_dore'
tools = unreal.AssetToolsHelpers.get_asset_tools()
def task(fname, ui=None, dest=DST):
    t = unreal.AssetImportTask(); t.filename = os.path.join(SRC, fname); t.destination_path = dest
    t.automated = True; t.save = True; t.replace_existing = True
    if ui: t.options = ui
    return t
# 1. textures
texs = [task(f) for f in ('T_loup_dore_BC.png', 'T_loup_dore_N.png', 'T_loup_dore_ORM.png')]
tools.import_asset_tasks(texs)
# 2. maillage squelettique + squelette
ui = unreal.FbxImportUI(); ui.import_mesh = True; ui.import_as_skeletal = True; ui.import_animations = False
ui.import_materials = True; ui.import_textures = False; ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
ui.skeletal_mesh_import_data.set_editor_property('import_morph_targets', False)
ui.skeletal_mesh_import_data.set_editor_property('normal_import_method', unreal.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS_AND_TANGENTS)
tools.import_asset_tasks([task('SK_BETE_LOUP_loup_dore.fbx', ui)])
mesh = unreal.load_asset(DST + '/SK_BETE_LOUP_loup_dore')
skel = mesh.get_editor_property('skeleton')
# 3. animations sur le même squelette
for a in ('idle', 'marche', 'course'):
    ua = unreal.FbxImportUI(); ua.import_mesh = False; ua.import_animations = True; ua.skeleton = skel
    ua.mesh_type_to_import = unreal.FBXImportType.FBXIT_ANIMATION
    tools.import_asset_tasks([task(f'A_loup_dore_{a}.fbx', ua)])
# 4. LOD 1 à 3
sub = unreal.get_editor_subsystem(unreal.EditorSkeletalMeshLibrary) if hasattr(unreal, 'EditorSkeletalMeshLibrary') else None
for i in (1, 2, 3):
    try:
        unreal.EditorSkeletalMeshLibrary.import_lod(mesh, i, os.path.join(SRC, f'SK_BETE_LOUP_loup_dore_LOD{i}.fbx'))
    except Exception as e:
        unreal.log_warning(f'LOD{i} non importé : {e} (à importer à la main dans Persona > LOD Settings > LOD Import)')
unreal.log('Loup des plaines importé dans ' + DST)
