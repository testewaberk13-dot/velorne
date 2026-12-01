## Sauvegarde de la Phase 1 (P1-12) : fichier JSON dans user://, structure alignée sur vel_td_save_v1 du jeu
## web (mêmes noms de champs ; positions x / y en pixels du jeu web, 32 px = 1 m), plus les données propres à Godot.
## Continuer / Nouvelle partie, sauvegarde automatique toutes les 15 s et à la fermeture.
class_name SaveSystem
extends Node

const SAVE_KEY := "vel_td_save_v1"
const VERSION := 1
var path := "user://velorne_phase1_save.json"
var world: Phase1World
var autosave_s := 15.0
var title := "Vélorne — Phase 1"   # titre du menu Continuer / Nouvelle partie (Brumeval le remplace)
var _t := 0.0

func has_save() -> bool:
	return FileAccess.file_exists(path)

func snapshot() -> Dictionary:
	var h := world.hero; var c := world.bridge.caster
	var p := h.global_position
	var snap := {
		"key": SAVE_KEY, "v": VERSION, "godot_phase": "P1",
		# champs du format web (vel_td_save_v1)
		"x": p.x * 32.0, "y": p.z * 32.0, "lvl": 1 + int(h.xp / 100), "xp": h.xp, "gold": h.gold, "kills": h.kills,
		"hp": h.hp, "mp": c.mp, "sta": h.stamina, "ult": c.ult, "style": h.weapons.current if h.weapons else "epee",
		"magic": "feu", "spells": world.bridge.fire_skills.map(func(s): return s.id),
		# données propres à Godot
		"pos3": [p.x, p.y, p.z], "cam": [world.cam.yaw, world.cam.pitch], "selected_spell": h.selected_spell,
		"settings": {"sensibilite": world.cam.sensitivity, "qualite": world.quality if "quality" in world else "standard"},
		"date": Time.get_datetime_string_from_system(),
	}
	if world.has_method("save_extra"): snap.merge(world.save_extra(), true)   # P2-07 : données de la Phase 2
	return snap

func save() -> bool:
	var f := FileAccess.open(path, FileAccess.WRITE)
	if f == null: return false
	f.store_string(JSON.stringify(snapshot(), " ")); f.close()
	return true

func load_save() -> bool:
	if not has_save(): return false
	var d = JSON.parse_string(FileAccess.get_file_as_string(path))
	if not (d is Dictionary) or d.get("key") != SAVE_KEY: return false
	var h := world.hero; var c := world.bridge.caster
	var p: Array = d.get("pos3", [float(d.x) / 32.0, 0.1, float(d.y) / 32.0])
	h.global_position = Vector3(p[0], p[1], p[2]); h.velocity = Vector3.ZERO
	h.health.value = float(d.hp); c.mp = float(d.mp); h.stamina = float(d.get("sta", h.max_stamina)); c.ult = float(d.get("ult", 0))
	h.xp = int(d.xp); h.gold = int(d.gold); h.kills = int(d.get("kills", 0))
	if h.weapons and d.has("style"): h.weapons.equip(str(d.style))
	h.selected_spell = int(d.get("selected_spell", 0))
	if d.has("cam"): world.cam.yaw = float(d.cam[0]); world.cam.pitch = float(d.cam[1])
	if d.has("settings"): world.cam.sensitivity = float(d.settings.get("sensibilite", world.cam.sensitivity))
	if world.has_method("load_extra"): world.load_extra(d)
	h.message.emit("Partie chargée (%s)" % d.get("date", ""))
	return true

func delete_save() -> void:
	if has_save(): DirAccess.remove_absolute(ProjectSettings.globalize_path(path))

func _process(dt: float) -> void:
	_t += dt
	if autosave_s > 0.0 and _t >= autosave_s: _t = 0.0; save()

func _notification(what: int) -> void:
	if what == NOTIFICATION_WM_CLOSE_REQUEST and world: save()

## Menu de départ : Continuer / Nouvelle partie (affiché s'il existe une sauvegarde ; jamais en mode sans rendu).
class StartMenu extends CanvasLayer:
	var sys: SaveSystem
	func _init(s: SaveSystem) -> void:
		sys = s; layer = 20; process_mode = Node.PROCESS_MODE_ALWAYS
	func _ready() -> void:
		var bg := ColorRect.new(); bg.color = Color(0, 0, 0, 0.6); bg.set_anchors_preset(Control.PRESET_FULL_RECT); add_child(bg)
		var box := VBoxContainer.new(); box.set_anchors_preset(Control.PRESET_CENTER); box.position = Vector2(-120, -60); add_child(box)
		var t := Label.new(); t.text = sys.title; t.add_theme_font_size_override("font_size", 28); box.add_child(t)
		for spec in [["Continuer", true], ["Nouvelle partie", false]]:
			var b := Button.new(); b.text = spec[0]; b.custom_minimum_size = Vector2(240, 44)
			var cont: bool = spec[1]
			b.pressed.connect(func(): _choose(cont)); box.add_child(b)
		get_tree().paused = true
	func _choose(cont: bool) -> void:
		get_tree().paused = false
		if cont: sys.load_save()
		else: sys.delete_save()
		queue_free()
