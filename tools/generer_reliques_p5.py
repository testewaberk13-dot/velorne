# P5 : reliques des quêtes de traque (prompt V2 §8). Noms et rangs : prompt V2 ; statistiques, textes : CHOIX_A_VALIDER.md.
# Écrit godot/data/monde/reliques/*.tres (ItemData). Hors des 156 objets convertis de jeu3d.
import os
OUT = 'godot/data/monde/reliques'
R = [
 dict(id='rel_egide_sergent', n='Égide du Sergent Déchu', kind='weapon', slot='weapon', style='bouclier', rank='A', rarity=5, dmg=18.0, spd=1.0, rng=30.0, extra='"block": 0.92, "category": "Bouclier lourd", "combatStyle": "bouclier", "passiveEffects": ["bulwark", "riposte"]',
      d='Parade élargie ; après une parade réussie, la riposte suivante frappe plus fort.', l="Le bouclier de l'ancien sergent de la garde royale, passé chez les Frères du Chêne Rouge. L'écu de la garde est encore visible sous la peinture rouge.", src='Q-CRIM-01'),
 dict(id='rel_cimeterre_crochet', n="Cimeterre Crochet d'Arkhan", kind='weapon', slot='weapon', style='sabre', rank='A', rarity=5, dmg=24.0, spd=1.15, rng=34.0, extra='"category": "Sabre courbe", "combatStyle": "sabre", "passiveEffects": ["hook_pull"]',
      d='Le crochet de la lame attire les cibles légères au corps à corps.', l='La lame du chef de la Guilde du Crochet Rouge. Son crochet a arraché plus de bourses que de vies, dit-on au camp d\'Arkhan.', src='Q-CRIM-02'),
 dict(id='rel_compas_solaire', n='Compas Solaire', kind='accessory', slot='accessory', style='', rank='', rarity=4, dmg=0.0, spd=0.0, rng=0.0, extra='"category": "Relique d\'exploration", "passiveEffects": ["sun_compass"]',
      d='Indique la direction du lieu non découvert le plus proche de la région, comme une rumeur de voyageur.', l='Un compas de cuivre dont l\'aiguille suit le soleil, même la nuit. Les caravaniers l\'échangent contre des Écus Noirs.', src='Échange : 2 Écus Noirs'),
 dict(id='rel_broyeroche', n='Broyeroche du Scorie Noir', kind='weapon', slot='weapon', style='masse', rank='S', rarity=6, dmg=38.0, spd=0.8, rng=32.0, extra='"category": "Masse de mineur", "combatStyle": "masse", "passiveEffects": ["wall_break", "quake"]',
      d='Brise les parois fissurées ; les coups chargés font trembler le sol autour de l\'impact.', l='Forgée dans un essieu de wagon par Dorgan Bras-d\'Enclume. La Bande du Scorie Noir s\'en servait pour ouvrir les filons… et les coffres.', src='Q-CRIM-03'),
 dict(id='rel_fiole_poix', n='Fiole de Poix', kind='consumable', slot='', style='', rank='', rarity=3, dmg=0.0, spd=0.0, rng=0.0, extra='"category": "Relique de plongée", "passiveEffects": ["air_bubble"], "charges": 3',
      d='Trois charges : chaque charge rend une bulle d\'air sous l\'eau (jauge d\'air, P11-O).', l='Les Maraudeurs de l\'Écume scellent l\'air dans la poix pour fouiller les épaves. Les receleurs en vendent contre un Écu Noir.', src='Échange : 1 Écu Noir'),
 dict(id='rel_harpon_abysses', n='Harpon des Abysses Côtières', kind='weapon', slot='weapon', style='lance', rank='S', rarity=6, dmg=32.0, spd=1.0, rng=60.0, extra='"category": "Harpon", "combatStyle": "lance", "passiveEffects": ["grapple", "underwater_main"]',
      d='Lance de jet à grappin ; arme principale sous l\'eau (P11-O).', l='Le harpon du capitaine des Maraudeurs de l\'Écume, taillé dans l\'os d\'un monstre des récifs.', src='Q-CRIM-04'),
 dict(id='rel_pelisse_haldor', n="Pelisse Boréale d'Haldor", kind='armor', slot='chest', style='', rank='S', rarity=6, dmg=0.0, spd=0.0, rng=0.0, extra='"cat": "medium", "def": 22.0, "category": "Armure de fourrure", "passiveEffects": ["cold_res", "blizzard_sight"]',
      d='Résistance au froid ; on voit plus loin dans le blizzard.', l='Une pelisse offerte par Haldor à ses éclaireurs, volée par les Coupeurs de Banquise. La forteresse la réclame.', src='Q-CRIM-05'),
]
TPL = '''[gd_resource type="Resource" script_class="ItemData" load_steps=2 format=3]

[ext_resource type="Script" path="res://scripts/data/item_data.gd" id="ext_1"]

[resource]
script = ExtResource("ext_1")
id = "{id}"
display_name = "{n}"
kind = "{kind}"
slot = "{slot}"
style = "{style}"
rarity = {rarity}
rank = "{rank}"
price = 0
base_damage = {dmg}
attack_speed = {spd}
attack_range = {rng}
critical_chance = 0.08
critical_damage = 1.6
stackable = false
unique = true
description = "{d}"
lore = "{l}"
extra = {{
"acquisition": "{src}",
"relic": true,
"tradeRules": "bound",
{extra}
}}
'''
os.makedirs(OUT, exist_ok=True)
for r in R:
    q = {k: (v.replace('"', '\\"') if isinstance(v, str) and k in ('n', 'd', 'l', 'src') else v) for k, v in r.items()}
    open(f"{OUT}/{r['id']}.tres", 'w').write(TPL.format(**q))
print(len(R), 'reliques')
