#!/usr/bin/env python3
"""Arc 1 « Les jours de Brumeval » : écrit godot/data/narratif/quetes/arc01.json.
- Textes de quêtes repris MOT POUR MOT des données de jeu3d (godot/data/brut/quetes.json, lecture seule).
- Structure et scènes ajoutées : Bible scénaristique (référence principale, décision du créateur du 02/12/2026).
- Q001 à Q008 restent jouées par l'ancien moteur P2Narr (runtime "p2_narr") : elles sont décrites ici pour la
  structure de l'arc et leur migration ; Q057, Q058, Q061, Q059, Q060, Q064 et A1-FIN sont jouées par le nouveau moteur."""
import json, os, re

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
Q = json.load(open(os.path.join(R, "godot/data/brut/quetes.json"), encoding="utf-8"))["MISSIONS"]
OUT = os.path.join(R, "godot/data/narratif/quetes/arc01.json")


def req_ids(m):
    r = m.get("req", {})
    r = r.get("__fn__", "") if isinstance(r, dict) else str(r)
    return re.findall(r"narrDone\('(\w+)'\)", r)


def conv_step(s):
    t = s["t"]
    base = {"texte": s.get("hint", "")}
    if t == "talk":
        return {**base, "type": "talk", "cible": s["who"], "dit": s.get("say", "")}
    if t == "visit":
        return {**base, "type": "visit", "cible": s["place"], "trouve": s.get("found", "")}
    if t == "read":
        return {**base, "type": "inspect", "cible": s["place"], "trouve": s.get("found", "")}
    if t == "kill":
        return {**base, "type": "kill", "cible": s["kinds"], "n": int(s.get("c", 1))}
    if t == "item":
        return {**base, "type": "collect", "cible": s["id"], "n": int(s.get("c", 1))}
    if t == "choice":
        return {**base, "type": "choice", "cible": s["who"], "cle": s["key"], "question": s["q"], "options": s["opts"]}
    if t == "wait":
        w = s.get("when", {}).get("__fn__", "")
        m = re.search(r"length >= (\d+)", w)
        return {**base, "type": "wait", "quand": {"fact": "places_count_gte", "arg": int(m.group(1))} if m else {"fact": "jamais"}}
    raise ValueError(t)


def quest(qid, donneur, runtime="narr", extra_steps_before=None, dialogue_offre="", note=""):
    m = Q[qid]
    deps = req_ids(m)
    q = {
        "id": qid, "arc": 1, "titre": m["n"], "type": m.get("type", ""), "niveau": m.get("lvl"),
        "donneur": donneur, "runtime": runtime,
        "dispo": {"all": [{"any": [{"fact": "narr_done", "arg": d}, {"quest": d, "st": "done"}]} for d in deps]},
        "declencheur": m.get("trig", ""), "contexte": m.get("ctx", ""), "offre": m.get("intro", ""), "but": m.get("goal", ""),
        "etapes": (extra_steps_before or []) + [conv_step(s) for s in m.get("steps", [])],
        "fin_effets": [{"do": "reward", "arg": m.get("reward", {})},
                       {"log": m.get("outro", ""), "kind": "histoire"}],
        "consequence": m.get("cons", ""), "source": "jeu3d MISSIONS.%s (texte repris mot pour mot)" % qid,
    }
    if dialogue_offre:
        q["dialogue_offre"] = dialogue_offre
    if note:
        q["adaptation"] = note
    return q


quetes = []
# Q001-Q008 : décrites, jouées par P2Narr (données godot/data/brumeval_v4/aventure/arc_a1.json)
for qid in ["q001", "q002", "q003", "q004", "q005", "q006", "q007", "q008"]:
    m = Q[qid]
    quetes.append({
        "id": qid, "arc": 1, "titre": m["n"], "niveau": m.get("lvl"), "donneur": m["giver"], "runtime": "p2_narr",
        "dispo": {"all": [{"fact": "narr_done", "arg": d} for d in req_ids(m)]},
        "contexte": m.get("ctx", ""), "but": m.get("goal", ""),
        "etapes": [conv_step(s) for s in m.get("steps", [])],
        "source": "jeu3d MISSIONS.%s ; jouée par P2Narr (migration prévue)" % qid,
    })

quetes.append(quest("q057", ["liora"], note="Bible scène F : la cérémonie est jouée en cinématique (evenements/arc01.json, a1_ev_mariage) à la fin de la quête."))
quetes.append(quest("q058", ["berick2", "Bérick, marchand ambulant"],
    extra_steps_before=[{"type": "talk", "cible": ["neria", "Néria, fille du fossoyeur"], "dialogue": "a1_scene_g",
                         "texte": "Montrer le médaillon à Néria"}],
    note="Bible scène G ajoutée en première étape : Néria compare de mémoire (« pas exactement ») avant l'épreuve de la tombe (« s'emboîte exactement »)."))
quetes.append(quest("q061", ["neria"], dialogue_offre="a1_scene_h",
    note="Bible scène H jouée comme dialogue d'offre ; étapes et apparition du fossoyeur reprises de jeu3d."))
quetes.append(quest("q064", ["kael"], note="Kaël est placé par la saga après Q008 (saga.json, pnj_a_placer)."))
quetes.append(quest("q059", ["orlan"]))
quetes.append(quest("q060", ["edran"], note="Les quatre témoignages confirment dans le jeu le motif du « don » (Bible et dossier structure_monde, P3)."))

# A1-FIN : clôture de l'arc 1 (Bible, 1.17 « Sortie de l'Arc 1 » et scène de clôture « La route d'Arkhan »)
quetes.append({
    "id": "a1_fin", "arc": 1, "titre": "La route d'Arkhan", "type": "Principale", "niveau": 8,
    "donneur": ["theobald"], "runtime": "narr",
    "dispo": {"fact": "narr_done", "arg": "q008"},
    "offre": "", "dialogue_offre": "a1_fin_offre",
    "but": "Quitter Brumeval par la route de l'est.",
    "etapes": [
        {"type": "visit", "cible": "p_borne", "texte": "Rejoindre Orlan à la borne de la route de l'est", "dialogue": "a1_cloture"}
    ],
    "fin_effets": [{"set": "arc01_termine"}, {"log": "Arc 1 terminé : Les jours de Brumeval. La route d'Arkhan s'ouvre.", "kind": "histoire"},
                   {"do": "message", "arg": "Arc 1 terminé — Les jours de Brumeval"}],
    "source": "Bible scénaristique, arc 1, 1.17 et scène de clôture (référence principale).",
})

os.makedirs(os.path.dirname(OUT), exist_ok=True)
json.dump({"arc": 1, "titre": "Les jours de Brumeval", "quetes": quetes}, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print("écrit", OUT, len(quetes), "quêtes")
