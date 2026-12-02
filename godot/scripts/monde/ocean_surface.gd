## Surface de l'océan (P11-O O-1) : fonction unique de hauteur utilisée par l'eau, les bateaux et la flottaison.
## Houle = somme de 3 ondes de Gerstner simplifiées (hauteur seule), amplitude selon le vent et la tempête.
## Déterministe : mêmes (position, temps, vent) → même hauteur.
class_name OceanSurface
extends RefCounted

const BASE_Y := -0.35          # niveau de l'eau de jeu3d
const WAVES := [[Vector2(1.0, 0.3), 0.20, 0.55, 1.1], [Vector2(-0.4, 1.0), 0.12, 0.9, 1.7], [Vector2(0.7, -0.7), 0.07, 1.6, 2.3]]   # dir, ampl, k, vitesse
static var wind := 0.5          # 0 calme … 1 tempête
static var storm := false

static func amplitude() -> float: return (0.6 + wind * 1.4) * (2.2 if storm else 1.0)

static func get_height(pos: Vector2, time: float) -> float:
	var h := 0.0; var a := amplitude()
	for wv in WAVES:
		var d: Vector2 = (wv[0] as Vector2).normalized()
		h += float(wv[1]) * a * sin(d.dot(pos) * float(wv[2]) + time * float(wv[3]))
	return BASE_Y + h

static func normal(pos: Vector2, time: float) -> Vector3:
	var e := 0.25
	var hx := get_height(pos + Vector2(e, 0), time) - get_height(pos - Vector2(e, 0), time)
	var hz := get_height(pos + Vector2(0, e), time) - get_height(pos - Vector2(0, e), time)
	return Vector3(-hx, 2.0 * e, -hz).normalized()
