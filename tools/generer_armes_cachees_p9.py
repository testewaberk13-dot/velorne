# P9 : armes cachées (prompt V2 §9). Noms, types et lieux : prompt V2 ; rangs, statistiques, textes, positions : CHOIX.
import os, json
OUT = 'godot/data/monde/armes_cachees'
os.makedirs(OUT, exist_ok=True)
A = [
 dict(id='hid_pioche_eclat', n='Pioche-Éclat de Mithral', style='masse', rank='S', dmg=36.0, spd=0.85, rng=32.0, region='mines', loc='filon_scelle', access='WALL_BREAK', ability='brise_paroi',
      hints=['Brann, contremaître des mines', 'inscription : « Ici dort le filon que nul ne doit rouvrir »'], hint="Brann parle d'un filon scellé derrière une paroi fissurée, au fond de la mine.", pos=(30, 490),
      d='Brise les parois et les cristaux ; les coups chargés libèrent des éclats de mithral.', l='La pioche du premier contremaître, scellée avec le filon le jour où la mine a chanté trop fort.'),
 dict(id='hid_lame_maree', n='Lame de Marée Noire', style='sabre', rank='S', dmg=30.0, spd=1.2, rng=34.0, region='cote', loc='la_breche', access='DIVE', ability='plongee',
      hints=['Corven le marin', 'épave visible depuis la surface'], hint="Corven jure avoir vu briller une lame au fond de la Brèche, là où le courant tire vers le large.", pos=(30, 206),
      d='Les coups laissent un sillage d\'eau noire qui ralentit ; plus forte sous l\'eau.', l='Forgée pour un capitaine qui refusa de quitter son navire. La Brèche l\'a gardée.'),
 dict(id='hid_faux_marais', n='Faux du Marais Oublié', style='faux', rank='A', dmg=28.0, spd=1.0, rng=40.0, region='marais', loc='ile_engloutie', access='NIGHT_TIDE', ability='',
      hints=["Brin l'alchimiste", 'quête « Ce que garde l\'île engloutie »'], hint="Brin : une île sort des eaux à marée basse, la nuit ; une faux y dort.", pos=(0, 0),
      d='Fauche en arc large ; les ennemis touchés s\'enlisent un instant.', l='La faux du dernier passeur de Grisebrume, engloutie avec son île.'),
 dict(id='hid_arc_vent_mort', n='Arc du Vent Mort', style='arc', rank='S', dmg=26.0, spd=1.1, rng=280.0, region='hurlevents', loc='sommet', access='STORM', ability='',
      hints=['Eirik le colporteur', 'inscription au refuge'], hint="Eirik : au sommet de Hurlevents, quand la tempête hurle, un arc se montre entre les rafales.", pos=(0, 0),
      d='Les flèches portent le vent : elles traversent et repoussent.', l='Le vent qui tua son archer ne l\'a jamais lâché.'),
 dict(id='hid_dague_sceaux', n='Dague des Sceaux Brisés', style='dagues', rank='A', dmg=20.0, spd=1.6, rng=26.0, region='lave', loc='salle_secrete', access='PUZZLE', ability='',
      hints=['Iska, gardienne des cavernes', 'inscription : trois leviers'], hint="Iska : une salle secrète s'ouvre quand on abaisse les trois leviers dans l'ordre des sceaux brisés.", pos=(120, 480),
      d='Frappes rapides ; chaque cinquième coup brise une résistance élémentaire.', l='Taillée dans l\'éclat d\'un des sceaux noirs.'),
 dict(id='hid_egide_palais', n='Égide du Palais Englouti', style='bouclier', rank='S', dmg=16.0, spd=1.0, rng=30.0, region='archipel', loc='palais_englouti', access='LIGHT_PUZZLE', ability='plongee',
      hints=['Neroth le pêcheur de perles', 'reflets sous la surface'], hint="Neroth : au Palais Englouti, il faut renvoyer la lumière de miroir en miroir pour ouvrir la salle du trône.", pos=(60, 400),
      d='Parade qui renvoie les projectiles ; sous l\'eau, crée une bulle d\'air brève.', l='Le bouclier de la garde des sirènes, qui reflétait le soleil jusqu\'au fond.'),
 dict(id='hid_lance_gardienne', n='Lance-Gardienne', style='lance', rank='S', dmg=32.0, spd=1.0, rng=60.0, region='monts', loc='taniere_alpha', access='BOSS_GUARD', ability='',
      hints=['Dorgan le forgeron', 'rumeur des mineurs'], hint="Dorgan : Gorrak le Hurle-Pierre dort sur une lance qu'il n'a jamais su utiliser.", pos=(0, 0),
      d='Allonge et garde : repousse les charges ; les loups la craignent.', l='Elle gardait un col avant que la meute ne l\'arrache à son porteur.'),
]
ITEM = '''[gd_resource type="Resource" script_class="ItemData" load_steps=2 format=3]

[ext_resource type="Script" path="res://scripts/data/item_data.gd" id="ext_1"]

[resource]
script = ExtResource("ext_1")
id = "{id}"
display_name = "{n}"
kind = "weapon"
slot = "weapon"
style = "{style}"
rarity = 6
rank = "{rank}"
price = 0
base_damage = {dmg}
attack_speed = {spd}
attack_range = {rng}
critical_chance = 0.1
critical_damage = 1.7
stackable = false
unique = true
description = "{d}"
lore = "{l}"
extra = {{
"acquisition": "Arme cachée : {loc} ({region})",
"hidden": true,
"tradeRules": "bound",
"combatStyle": "{style}"
}}
'''
SRC = '''[gd_resource type="Resource" script_class="HiddenWeaponSource" load_steps=2 format=3]

[ext_resource type="Script" path="res://scripts/monde/hidden_weapon_source.gd" id="ext_1"]

[resource]
script = ExtResource("ext_1")
weapon_id = "{id}"
region_id = "{region}"
location_id = "{loc}"
access_type = "{access}"
required_ability = "{ability}"
hint_sources = Array[String]({hints})
hint_text = "{hint}"
exclude_from_loot = true
one_per_world = true
position = Vector2({px}, {py})
'''
esc = lambda s: s.replace('"', '\\"')
for a in A:
    q = {k: (esc(v) if isinstance(v, str) else v) for k, v in a.items()}
    open(f"{OUT}/{a['id']}.tres", 'w').write(ITEM.format(**q))
    open(f"{OUT}/src_{a['id']}.tres", 'w').write(SRC.format(**{**q, 'hints': json.dumps(a['hints'], ensure_ascii=False), 'px': a['pos'][0], 'py': a['pos'][1]}))
print(len(A), 'armes cachées')
