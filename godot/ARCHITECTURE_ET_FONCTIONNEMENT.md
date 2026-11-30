# Architecture et fonctionnement (M-01 et M-02)

## M-01 — `scripts/summon/summon_slot_manager.gd`
Classe `SummonSlotManager` (RefCounted, sans nœud). Deux slots, chacun avec un identifiant d'invocation et un délai restant. Le temps est injecté par `tick(delta)`. `summon(id)` prend le premier slot vide dont le délai est 0 (renvoie l'index ou -1). `kill(slot)` vide le slot et fixe son délai à 60,0 s. `tick` décrémente les délais positifs ; à ≤ 0,000001 le délai passe à 0 et `slot_ready` est émis une fois. Signaux : `summoned`, `slot_freed`, `slot_ready`. Cas gérés : identifiant vide refusé, troisième invocation refusée, kill sur slot vide ou invalide, slots indépendants.

## M-02
- `scripts/m02/slot_presenter.gd` : `SlotPresenter.slot_text(manager, slot)` renvoie « Slot N : libre », « Slot N : nom » ou « Slot N : indisponible (N s) » (arrondi au supérieur).
- `scripts/m02/summon_demo.gd` : script de la scène (Control). Construit l'interface par code (labels, barres de 0 à 60 s, boutons Invoquer / Perdre / vitesse x1-x10 réservée aux tests), possède un `SummonSlotManager` et l'avance dans `_process`. Les dix noms d'invocations sont des propositions non validées, utilisées comme libellés de démo.
- `scenes/m02/summon_demo.tscn` : un nœud `Control` + script ; écrit à la main.

## Relations
`project.godot` → scène principale `summon_demo.tscn` → script `summon_demo.gd` → utilise `SummonSlotManager` et `SlotPresenter`. Les tests utilisent ces deux classes par leur `class_name` (importer le projet avant de tester).
