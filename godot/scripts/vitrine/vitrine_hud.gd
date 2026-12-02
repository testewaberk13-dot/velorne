## Interface de la zone vitrine : vie, endurance, objectif, invite d'action, dialogue, voile rouge des coups, écran de fin.
class_name VitrineHud
extends CanvasLayer

var heros: VitrineHeros
var objectif := ""
var invite := ""
var dialogue_nom := ""
var dialogue_texte := ""
var fin := false
var vie_ennemi := -1.0
var nom_ennemi := ""
var _rouge := 0.0
var _toile: Control
var _message := ""
var _message_t := 0.0
var police: Font

func _ready() -> void:
	layer = 10
	_toile = Control.new(); _toile.set_anchors_preset(Control.PRESET_FULL_RECT); _toile.mouse_filter = Control.MOUSE_FILTER_IGNORE; add_child(_toile)
	_toile.draw.connect(_dessiner)
	police = ThemeDB.fallback_font

func coup() -> void: _rouge = 0.6
func message(t: String, d := 3.5) -> void: _message = t; _message_t = d

func _process(dt: float) -> void:
	_rouge = maxf(0.0, _rouge - dt); _message_t = maxf(0.0, _message_t - dt)
	_toile.queue_redraw()

func _barre(p: Vector2, w: float, k: float, c: Color) -> void:
	_toile.draw_rect(Rect2(p - Vector2(2, 2), Vector2(w + 4, 14)), Color(0, 0, 0, 0.6))
	_toile.draw_rect(Rect2(p, Vector2(w * clampf(k, 0, 1), 10)), c)

func _texte(t: String, p: Vector2, taille: int, c := Color(0.92, 0.88, 0.8), centre := false, largeur := 900.0) -> void:
	var x := p.x - (largeur * 0.5 if centre else 0.0)
	_toile.draw_string_outline(police, Vector2(x, p.y), t, HORIZONTAL_ALIGNMENT_CENTER if centre else HORIZONTAL_ALIGNMENT_LEFT, largeur, taille, 6, Color(0, 0, 0, 0.85))
	_toile.draw_string(police, Vector2(x, p.y), t, HORIZONTAL_ALIGNMENT_CENTER if centre else HORIZONTAL_ALIGNMENT_LEFT, largeur, taille, c)

func _dessiner() -> void:
	var s := _toile.size
	if _rouge > 0.0: _toile.draw_rect(Rect2(Vector2.ZERO, s), Color(0.6, 0.0, 0.0, _rouge * 0.4))
	if heros:
		_barre(Vector2(32, s.y - 64), 280, heros.pv / heros.pv_max, Color(0.62, 0.12, 0.1))
		_barre(Vector2(32, s.y - 42), 220, heros.endurance / 100.0, Color(0.55, 0.6, 0.3))
	if objectif != "":
		_texte("Objectif", Vector2(32, 44), 15, Color(0.75, 0.68, 0.5))
		_texte(objectif, Vector2(32, 68), 19)
	if vie_ennemi >= 0.0:
		_texte(nom_ennemi, Vector2(s.x * 0.5, 46), 20, Color(0.9, 0.8, 0.7), true, 600)
		_barre(Vector2(s.x * 0.5 - 250, 58), 500, vie_ennemi, Color(0.55, 0.1, 0.08))
	if invite != "" and dialogue_texte == "": _texte(invite, Vector2(s.x * 0.5, s.y - 140), 20, Color(1, 0.95, 0.8), true)
	if _message_t > 0.0: _texte(_message, Vector2(s.x * 0.5, s.y * 0.28), 26, Color(1, 0.9, 0.75, minf(1.0, _message_t)), true, 1100)
	if dialogue_texte != "":
		var r := Rect2(Vector2(s.x * 0.5 - 520, s.y - 230), Vector2(1040, 170))
		_toile.draw_rect(r, Color(0.03, 0.03, 0.04, 0.82)); _toile.draw_rect(r, Color(0.6, 0.5, 0.3, 0.8), false, 2.0)
		_texte(dialogue_nom, r.position + Vector2(24, 34), 21, Color(0.9, 0.75, 0.45))
		var lignes := _couper(dialogue_texte, 88)
		for i in lignes.size(): _texte(lignes[i], r.position + Vector2(24, 70 + i * 28), 19)
		_texte("[E] / clic : continuer", r.position + Vector2(r.size.x - 260, r.size.y - 14), 14, Color(0.7, 0.65, 0.55))
	if fin:
		_toile.draw_rect(Rect2(Vector2.ZERO, s), Color(0, 0, 0, 0.55))
		_texte("Fin de la zone de démonstration", Vector2(s.x * 0.5, s.y * 0.45), 40, Color(0.95, 0.85, 0.6), true, 1200)
		_texte("Vélorne — forêt de Brumeval (vitrine, non canonique)", Vector2(s.x * 0.5, s.y * 0.45 + 46), 20, Color(0.8, 0.75, 0.65), true, 1200)

func _couper(t: String, n: int) -> PackedStringArray:
	var out := PackedStringArray(); var ligne := ""
	for mot in t.split(" "):
		if (ligne + " " + mot).length() > n: out.append(ligne); ligne = mot
		else: ligne = mot if ligne == "" else ligne + " " + mot
	if ligne != "": out.append(ligne)
	return out
