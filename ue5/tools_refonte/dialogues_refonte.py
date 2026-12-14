# -*- coding: utf-8 -*-
from _outils import *
def D(i, repliques, fonction):
    n = {}
    for k, (qui, texte) in enumerate(repliques):
        n['debut' if k == 0 else 'n%d' % k] = {"qui": qui, "texte": texte}
        if k + 1 < len(repliques): n['debut' if k == 0 else 'n%d' % k]["suite"] = 'n%d' % (k + 1)
    return {"id": i, "auteur": "claude", "pnj": [], "unique": True, "priorite": 0, "noeuds": n, "fonction": fonction}
F = "Refonte missions 12/12/2026"
AJOUTS = {
 15: [
  D("a15_odran_e1", [("Maître Odran", "La meute ne pense pas : elle pousse. Apprends à la laisser venir, et à sortir de son chemin avant qu'elle ne te le demande."), ("Maître Odran", "Reviens quand tu veux. Je ne compte pas tes échecs.")], F + " (entraînement 1)"),
  D("a15_odran_e2", [("Maître Odran", "Une ombre ne frappe que là où tu regardes mal. Regarde partout, sans te précipiter."), ("Maître Odran", "Respire. Tu peux recommencer autant de fois que tu veux.")], F + " (entraînement 2)"),
  D("a15_odran_e3", [("Maître Odran", "Le souffle est la dernière leçon : savoir quand tenir, quand rendre. Les horreurs n'en ont aucun."), ("Maître Odran", "Quand tu tiendras sans trembler, tu seras prêt pour la suite.")], F + " (entraînement 3)")],
 17: [
  D("a17_breche_seuil", [("Narration", "Au sud du Temple enfoui, la pierre s'ouvre sur une faille de cendres blanches. Aucun vent n'y souffle."), ("Maître Odran", "Cette faille n'est sur aucune carte. Si elle mène où je le crains, ce que tu y trouveras ne ressemble à rien de connu."), ("Narration", "Le Seuil des Cendres blanches s'étend devant toi, immobile.")], F + " (a17_breche)"),
  D("a17_reflets", [("Narration", "L'eau de la mer des reflets ne montre pas le ciel : elle montre ce que tu as affronté."), ("Narration", "Des silhouettes se lèvent de la surface. Ce ne sont pas des morts. Ce sont des souvenirs qui ont appris à frapper.")], F + " (a17_confins)"),
  D("a17_escalier_porte", [("Narration", "Quatre pierres gravées entourent la porte du troisième palier. Chacune porte un signe, et l'écho de la porte répond quand l'ordre est juste."), ("Narration", "La porte s'ouvre sans bruit. Au-delà, l'air est chaud comme un souffle.")], F + " (a17_escalier, porte à quatre notes)"),
  D("a17_foyer", [("Narration", "Le Foyer. Des sceaux noirs fendus entourent une cuvette de cendres encore tièdes."), ("Narration", "Ce que les sceaux retenaient s'est levé. Il n'a pas de visage, seulement ceux qu'il emprunte."), ("Maître Odran", "Si tu tombes, le monde ne tombe pas avec toi. Mais tu dois savoir ce que tu laisses derrière.")], F + " (a17_combat : le Foyer, Nyrathos)"),
  D("a17_oracle", [("L'Oracle enfoui", "Tu as vu ce que personne ne devait voir. Je l'ai vu avant toi, et je me suis tu."), ("L'Oracle enfoui", "Prends ce que j'ai gardé. Dans la Salle des Absents, il y a des mains gravées : ce sont celles qui ont donné les dons.")], F + " (a17_oracle)"),
  D("a17_absents", [("Narration", "La Salle des Absents. Des mains de pierre, ouvertes, alignées sur les murs. Chacune a donné quelque chose, et chacune manque."), ("Narration", "Tu en reconnais certaines. Tu ne dis pas lesquelles.")], F + " (a17_oracle, salle secrète)")]}
def appliquer():
    import shutil
    src = os.path.join(RACINE, 'tests_core', 'reference_godot_narratif', 'dialogues'); dst = os.path.join(RACINE, 'Velorne', 'Content', 'Data', 'narratif', 'dialogues')
    for n in range(1, 18): shutil.copyfile(os.path.join(src, 'arc%02d.json' % n), os.path.join(dst, 'arc%02d.json' % n))
    for n, L in AJOUTS.items():
        p = os.path.join(dst, 'arc%02d.json' % n); d = json.load(open(p, encoding='utf-8-sig')); d['dialogues'].extend(L)
        json.dump(d, open(p, 'w', encoding='utf-8-sig', newline='\n'), ensure_ascii=False, indent=1)
    p = os.path.join(dst, 'arc09.json'); d = json.load(open(p, encoding='utf-8-sig'))
    for x in d['dialogues']:
        if x['id'] == 'a9_envol':
            x['noeuds']['debut']['texte'] = "Les sylphes célestes t'ont laissé passer. Le vent ne te portera pas pour toujours : il tient quelques instants, puis il te rend au sol. Garde ton souffle, et ne monte jamais plus haut que ce que ton retour peut payer."
    json.dump(d, open(p, 'w', encoding='utf-8-sig', newline='\n'), ensure_ascii=False, indent=1)
