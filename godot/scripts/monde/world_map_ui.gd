## Carte du monde (P2, minicarte de base) : les 21 régions de jeu3d, passages, porte de la Citadelle, destinations de
## voyage, boss, zones sûres, position du héros. Touche M pour l'ouvrir ou la fermer.
class_name WorldMapUI
extends CanvasLayer

var rm: RegionManager
var hero: Node3D
var panel: Control
var view: Control
var title: Label
var is_open := false
var roads: RoadNetwork
var named: NamedRoutes
const ROUTE_COLORS := [Color(1.0, 0.82, 0.3), Color(1.0, 0.55, 0.25), Color(0.75, 0.75, 0.82), Color(0.95, 0.95, 0.95), Color(0.6, 0.45, 0.85)]

func setup(region_manager: RegionManager, h: Node3D) -> void:
	rm = region_manager; hero = h; layer = 12; name = "CarteDuMonde"
	panel = Control.new(); panel.set_anchors_preset(Control.PRESET_FULL_RECT); panel.visible = false; add_child(panel)
	var bg := ColorRect.new(); bg.color = Color(0, 0, 0, 0.72); bg.set_anchors_preset(Control.PRESET_FULL_RECT); panel.add_child(bg)
	title = Label.new(); title.text = "Carte de Vélorne (M pour fermer)"; title.position = Vector2(24, 12); title.add_theme_font_size_override("font_size", 20); panel.add_child(title)
	view = Control.new(); view.position = Vector2(24, 44); view.size = Vector2(360, 630); panel.add_child(view)
	view.draw.connect(_draw_map)

func toggle() -> void:
	is_open = not is_open; panel.visible = is_open
	if is_open: view.queue_redraw()

func _scale() -> float:
	var vs := view.get_viewport_rect().size
	return minf((vs.x - 48.0) / float(rm.D.map.w), (vs.y - 70.0) / float(rm.D.map.h))

func _draw_map() -> void:
	var k := _scale(); var font := ThemeDB.fallback_font
	for id in rm.regions_database:
		var r: Dictionary = rm.regions_database[id]; var rect: Rect2 = r.rect
		if r.get("hors_carte", false): continue   # Monde des Dragons : au-delà du seuil, pas sur la carte du monde
		var col := Color(0.25, 0.32, 0.25, 0.9) if id != rm.current_region_id else Color(0.35, 0.5, 0.3, 0.95)
		view.draw_rect(Rect2(rect.position * k, rect.size * k), col, true)
		view.draw_rect(Rect2(rect.position * k, rect.size * k), Color(0.1, 0.1, 0.1), false, 1.0)
		view.draw_string(font, rect.position * k + Vector2(4, 14), str(r.name), HORIZONTAL_ALIGNMENT_LEFT, rect.size.x * k - 6, 11, Color(1, 1, 0.9))
	if roads:
		for r in roads.roads:
			var line := PackedVector2Array()
			for q in r.pts: line.append(Vector2(q[0], q[1]) * k)
			view.draw_polyline(line, Color(0.78, 0.66, 0.45), maxf(1.5, float(r.w) * k))
	if named:
		var ci := 0
		for id in named.built:
			var col: Color = ROUTE_COLORS[ci % ROUTE_COLORS.size()]; ci += 1
			for leg in named.built[id].legs:
				var line := PackedVector2Array()
				for q in leg.path: line.append(q * k)
				if leg.road: view.draw_polyline(line, col, 3.0)
				else: view.draw_dashed_line(line[0], line[line.size() - 1], col, 2.0, 6.0)
	for w in rm.D.walls: view.draw_rect(Rect2(Vector2(w[0], w[1]) * k, Vector2(w[2] - w[0], w[3] - w[1]) * k), Color(0.08, 0.06, 0.05), true)
	for p in rm.D.passages:
		var a := Vector2(p.at, p.from) if p.axis == "x" else Vector2(p.from, p.at); var b := Vector2(p.at, p.to) if p.axis == "x" else Vector2(p.to, p.at)
		view.draw_line(a * k, b * k, Color(1, 0.4, 0.3) if p.gate else Color(1, 0.85, 0.4), 3.0)
	for s in rm.D.safe_zones:
		var c := Vector2(s.c[0], s.c[1]) if s.has("c") else Vector2((s.rect[0] + s.rect[2]) / 2.0, (s.rect[1] + s.rect[3]) / 2.0)
		view.draw_circle(c * k, 3.0, Color(0.6, 1.0, 0.65))
	for t in rm.D.travel: view.draw_circle(Vector2(t.x, t.y) * k, 2.5, Color(0.55, 0.8, 1.0))
	for bo in rm.D.bosses: view.draw_circle(Vector2(bo.x, bo.y) * k, 2.5, Color(0.9, 0.2, 0.25))
	if hero: view.draw_circle(Vector2(hero.global_position.x, hero.global_position.z) * k, 4.0, Color(1, 1, 1))
	view.draw_string(font, Vector2(0, float(rm.D.map.h) * k + 18), "● vert : zone sûre   ● bleu : destination de voyage   ● rouge : boss   — jaune : passage   — rouge : porte   — beige : chemin", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.9, 0.9, 0.9))
	view.draw_string(font, Vector2(0, float(rm.D.map.h) * k + 34), "Routes nommées : Royale (or), Caravanes d'Arkhan (orange), Métaux (gris), Sel (blanc), Souterrains (violet) ; pointillés : piste", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.9, 0.9, 0.9))

func _process(_dt: float) -> void:
	if is_open: view.queue_redraw()
