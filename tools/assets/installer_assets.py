#!/usr/bin/env python3
"""Installe les ressources externes libres (CC0 / MIT / CC-BY) trouvées par le créateur (02/12/2026).

Deux niveaux :
  - « projet » : sélection copiée dans godot/assets/externes/ (versionnée dans le dépôt) ;
  - « bibliotheque » : tout le reste, dans godot/assets/bibliotheque/ (non versionné, .gitignore) ;
    on le retélécharge à tout moment avec : python3 tools/assets/installer_assets.py --bibliotheque
Chaque source est figée sur un commit. Écrit CATALOGUE.json (index de tous les fichiers) et LICENCES.md.
Sources exclues (licence incompatible ou incertaine) : voir EXCLUS.
"""
import fnmatch, json, os, re, shutil, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
G = os.path.join(ROOT, "godot")
CACHE = os.environ.get("VELORNE_CACHE_ASSETS", "/tmp/ext2")
MODEL = (".glb", ".gltf", ".bin", ".fbx", ".obj", ".mtl")
IMG = (".png", ".jpg", ".jpeg", ".webp", ".hdr", ".exr")
SND = (".wav", ".ogg", ".mp3")
GODOT_TXT = (".tscn", ".tres", ".gdshader", ".gd", ".gdshaderinc", ".cfg")

# (dépôt, commit, licence, auteur, catégorie, nom, motifs inclus, niveau, réécriture res://)
SOURCES = [
    ("Tiddybub/3d-assets", "11ff7082e566", "CC0-1.0", "Tiddybub (compilation : ambientCG, Poly Haven, Kenney)", "materiaux_pbr", "ambientcg",
     ["materials/Rock0*/*", "materials/Ground*/*", "materials/Grass*/*", "materials/Wood0*/*", "materials/Bricks*/*", "materials/PavingStones*/*",
      "materials/Metal0*/*", "materials/Leather0*/*", "materials/Fabric0*/*", "materials/Plaster00*/*"], "projet", None),
    ("Tiddybub/3d-assets", "11ff7082e566", "CC0-1.0", "Poly Haven (via Tiddybub)", "nature_realiste", "polyhaven",
     ["nature/boulder_01/*", "nature/bark_debris_01/*", "nature/coast_rocks_01/*", "nature/coast_rocks_03/*", "nature/celandine_01/*",
      "nature/calathea_orbifolia_01/*", "nature/anthurium_botany_01/*", "props/Lantern_01/*", "props/antique_katana_01/*", "props/antique_estoc/*",
      "hdri/abandoned_church/*"], "projet", None),
    ("Tiddybub/3d-assets", "11ff7082e566", "CC0-1.0", "Kenney / Poly Haven (via Tiddybub)", "kits_kenney", "tiddybub_tout", ["*"], "bibliotheque", None),
    ("oosawak/cc0-monsters", "2e7d7170f869", "CC0-1.0", "Grab3D (assisté par IA, Meshy) — voir LICENSE de chaque modèle", "creatures", "grab3d",
     ["files/grab3d/*/preview.glb", "files/grab3d/*/LICENSE.txt", "files/grab3d/*/manifest.json"], "projet", None),
    ("oosawak/cc0-monsters", "2e7d7170f869", "CC0-1.0", "Auteurs OpenGameArt (CC0), conversions GLB par oosawak", "creatures", "opengameart",
     ["files/converted/*"], "projet", None),
    ("oosawak/cc0-monsters", "2e7d7170f869", "CC0-1.0", "Grab3D / OpenGameArt", "creatures", "oosawak_tout", ["*"], "bibliotheque", None),
    ("SkywolfGameStudios/CC0Tree", "446643665601", "CC0-1.0", "Skywolf Game Studios", "objets", "cc0tree",
     ["All Models/*", "New Models/*", "Updated Models/*", "Assets/*", "LICENSE"], "projet", None),
    ("KayKit-Game-Assets/KayKit-Dungeon-Remastered-1.0", "b0ca9bd96a80", "CC0-1.0", "Kay Lousberg", "donjon", "kaykit_dungeon", ["*"], "bibliotheque", None),
    ("shorepine/kenney", "3694c6879e48", "CC0-1.0", "Kenney", "kits_kenney", "kenney", ["3d/*"], "bibliotheque", None),
    ("haowg/GODOT-VFX-LIBRARY", "6e8fc84ef426", "MIT", "Godot VFX Library", "vfx", "vfx_library", ["addons/*"], "projet", "addons"),
    ("seloc0des/godot-magic-cast-vfx-lite", "b7ebf91d0560", "MIT", "Sean Elovirta", "vfx", "magic_cast_lite", ["addons/*"], "projet", "addons"),
    # écrit pour Godot 4.4-4.6 (dictionnaires typés, AgX, préprocesseur) : incompatible avec Godot 4.3 → réserve
    ("kai777123/godot-4-free-vfx", "15b8e2192584", "MIT", "gennai", "vfx", "free_vfx", ["*"], "bibliotheque", "rewrite"),
    ("Brackeys/vfx-in-godot", "23b58f272b82", "CC0-1.0", "Brackeys", "vfx", "brackeys", ["vfx/*", "README.md"], "projet", "rewrite"),
    ("spicyhaydenc/Godot-4-Realistic-Water", "319662844448", "MIT", "UnionBytes, Achim Menzel et contributeurs", "eau", "realistic_water",
     ["asset/*", "sample_scene.tscn", "LICENSE.md", "AUTHORS.md"], "projet", "rewrite"),
    ("gdquest-demos/godot-shaders", "158a4905165a", "MIT (code uniquement ; art CC-BY-NC-SA exclu)", "GDQuest", "shaders", "gdquest_shaders",
     ["*.gdshader", "*.gdshaderinc", "LICENSE"], "projet", None),
    ("gdquest-demos/godot-4-VFX-assets", "f6034a88877f", "MIT (code uniquement ; art CC-BY-NC-SA exclu)", "GDQuest", "shaders", "gdquest_vfx",
     ["*.gdshader", "*.gdshaderinc", "LICENSE"], "projet", None),
]
EXCLUS = [
    ("ithappystudios/Fantasy-Free-Godot", "Licence AGPL-3.0 : l'intégrer obligerait à publier tout le jeu sous AGPL."),
    ("JimLynchCodes/Game-Sound-Effects", "Pas de licence : l'auteur écrit seulement « à ma connaissance libres de droits »."),
    ("boss-loot/boss-loot-assets-free", "Licence prévue pour Foundry VTT, avec obligation de partage à l'identique : usage dans un jeu Godot incertain."),
    ("gdquest-demos (textures et modèles)", "Art sous CC-BY-NC-SA 4.0 : utilisation commerciale interdite. Seuls les shaders (MIT) sont repris."),
    ("Jpalmer95/cc0-asset-index, madjin/awesome-cc0, TMHSDigital/Free-Game-Dev-Assets, 3dassets-dev/3dassets", "Index et listes de liens, sans fichiers 3D à installer."),
]

def clone(repo, commit):
    d = os.path.join(CACHE, repo.replace("/", "_"))
    if not os.path.isdir(os.path.join(d, ".git")):
        subprocess.run(["git", "clone", "-q", "--depth", "1", "https://github.com/%s.git" % repo, d], check=True)
    return d

def files_of(src):
    out = subprocess.run(["git", "-C", src, "ls-files"], capture_output=True, text=True).stdout.split("\n")
    return [f for f in out if f]

def wanted(f, pats):
    if f.endswith((".blend", ".blend1", ".usdc", ".usdz", ".mtlx", ".psd", ".zip")): return False
    if "_Displacement" in f: return False   # cartes de déplacement inutiles ici (poids)
    # fichiers propres à un autre projet Godot : ils font planter Godot 4.3 à l'import (UID étrangers)
    if f.endswith((".import", ".uid", ".DS_Store")) or os.path.basename(f) in (".gitignore", ".gitattributes", ".editorconfig"): return False
    if "materials/" in f and f.endswith(".tres"): return False   # matériaux ambientCG au format non lisible par Godot 4.3
    if "_NormalDX" in f or "_Metalness" in f and "Metal" not in f: return False
    return any(fnmatch.fnmatch(f, p) for p in pats)

GLTF_TRANSFORM = os.environ.get("GLTF_TRANSFORM", "/tmp/gt/node_modules/.bin/gltf-transform")
def godot_compatible_glb(path):
    """Godot 4.3 ne lit ni Draco ni la quantification : on décompresse (et on allège) avec gltf-transform (npm @gltf-transform/cli)."""
    data = open(path, "rb").read(200000)
    if b"KHR_draco_mesh_compression" not in data and b"KHR_mesh_quantization" not in data: return False
    tmp = path + ".tmp.glb"
    r = subprocess.run([GLTF_TRANSFORM, "optimize", path, tmp, "--compress", "false", "--texture-compress", "false", "--texture-size", "2048",
                        "--simplify-ratio", "0.35", "--simplify-error", "0.001"], capture_output=True)
    if r.returncode == 0 and os.path.exists(tmp): os.replace(tmp, path); return True
    print("  gltf-transform indisponible : %s reste compressé (illisible par Godot 4.3)" % path); return False

def main(levels):
    cat = {"genere_par": "tools/assets/installer_assets.py", "sources": [], "exclus": [{"source": a, "raison": b} for a, b in EXCLUS], "fichiers": []}
    lic = ["# Ressources externes — licences et crédits", "",
           "Installées par `tools/assets/installer_assets.py` à partir des listes du créateur (02/12/2026). Chaque source est figée sur un commit.", "",
           "| Source | Commit | Licence | Auteur | Dossier | Niveau |", "|---|---|---|---|---|---|"]
    for repo, commit, licence, auteur, categorie, nom, pats, niveau, mode in SOURCES:
        base = os.path.join(G, "assets", "externes" if niveau == "projet" else "bibliotheque")
        dest = os.path.join(base, categorie, nom) if mode != "addons" else G   # les greffons gardent leur chemin res://addons/...
        rel_dest = os.path.relpath(dest, G) if mode != "addons" else "addons"
        lic.append("| [%s](https://github.com/%s) | `%s` | %s | %s | `%s` | %s |" % (repo, repo, commit, licence, auteur, rel_dest, niveau))
        if niveau not in levels: cat["sources"].append({"depot": repo, "niveau": niveau, "installe": False}); continue
        src = clone(repo, commit)
        n = 0; size = 0
        for f in files_of(src):
            if not wanted(f, pats): continue
            out = os.path.join(dest, f if os.path.basename(f) != "project.godot" else f + ".source")   # pas de projet imbriqué
            os.makedirs(os.path.dirname(out), exist_ok=True)
            shutil.copy2(os.path.join(src, f), out)
            if niveau == "projet" and out.endswith(".glb"): godot_compatible_glb(out)
            n += 1; size += os.path.getsize(out)
            if mode == "rewrite" and f.endswith(GODOT_TXT):
                # res:// pointe vers la racine du sous-projet d'origine (dossier qui contenait project.godot)
                sub = os.path.dirname(f)
                while sub and not os.path.exists(os.path.join(src, sub, "project.godot")): sub = os.path.dirname(sub)
                prefix = "/".join(x for x in [rel_dest.replace(os.sep, "/"), sub] if x)
                t = open(out, encoding="utf-8", errors="ignore").read()
                t = re.sub(r'res://(?!addons/)', "res://%s/" % prefix, t)
                open(out, "w", encoding="utf-8").write(t)
            low = f.lower()
            kind = "modele" if low.endswith(MODEL) else "image" if low.endswith(IMG) else "son" if low.endswith(SND) else "godot" if low.endswith(GODOT_TXT) else "autre"
            if kind in ("modele", "son") or (kind == "godot" and low.endswith((".tscn", ".gdshader"))):
                cat["fichiers"].append({"chemin": "res://" + os.path.relpath(out, G).replace(os.sep, "/"), "type": kind, "categorie": categorie,
                                        "source": repo, "licence": licence, "niveau": niveau})
        cat["sources"].append({"depot": repo, "commit": commit, "licence": licence, "auteur": auteur, "dossier": rel_dest, "niveau": niveau, "fichiers": n, "mo": round(size / 1048576, 1), "installe": True})
        print("%-55s %-12s %5d fichiers %7.1f Mo" % (repo + " → " + nom, niveau, n, size / 1048576))
    lic += ["", "## Sources exclues", ""] + ["- **%s** : %s" % e for e in EXCLUS]
    lic += ["", "## Non accessibles depuis l'environnement de Claude (à télécharger par le créateur)", "",
            "quaternius.com, opengameart.org (hors copies GitHub), polyhaven.com, ambientcg.com, itch.io, gobkit.com, spritepilot.com, meshy.ai, anipixels.github.io.",
            "", "Note : les créatures Grab3D sont « assistées par IA » (Meshy). Steam demande de le déclarer."]
    os.makedirs(os.path.join(G, "assets", "externes"), exist_ok=True)
    os.makedirs(os.path.join(G, "assets", "bibliotheque"), exist_ok=True)
    open(os.path.join(G, "assets", "bibliotheque", ".gdignore"), "w").write("")   # réserve : Godot ne l'importe pas
    json.dump(cat, open(os.path.join(G, "assets", "externes", "CATALOGUE.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    open(os.path.join(G, "assets", "externes", "LICENCES.md"), "w", encoding="utf-8").write("\n".join(lic) + "\n")

if __name__ == "__main__":
    lv = {"projet"}
    if "--bibliotheque" in sys.argv or "--tout" in sys.argv: lv.add("bibliotheque")
    if "--bibliotheque" in sys.argv and "--tout" not in sys.argv: lv = {"bibliotheque", "projet"}
    main(lv)
