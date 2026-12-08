// Vélorne — cadre commun des boss. Voir VelorneBoss.h.
#include "VelorneBoss.h"
#include <algorithm>
#include <cmath>

namespace velorne {
namespace boss {

namespace {
constexpr double kPi = 3.14159265358979323846;
double Deg(double rad) { return rad * 180.0 / kPi; }
double Rad(double deg) { return deg * kPi / 180.0; }
double AngleEntre(const Vec2& a, const Vec2& b) {
	const double la = a.Length(), lb = b.Length();
	if (la <= 0 || lb <= 0) return 0;
	return Deg(std::acos(std::clamp(a.Dot(b) / (la * lb), -1.0, 1.0)));
}
Vec2 Tourne(const Vec2& v, double rad) {
	const double c = std::cos(rad), s = std::sin(rad);
	return {v.X * c - v.Y * s, v.X * s + v.Y * c};
}
double Num(const Json& j, const char* k, double def) { return j.Has(k) ? j.Get(k).ToFloat() : def; }

bool LireForme(const std::string& s, Forme& f) {
	if (s == "arc") f = Forme::Arc;
	else if (s == "cone") f = Forme::Cone;
	else if (s == "ligne") f = Forme::Ligne;
	else if (s == "cercle") f = Forme::Cercle;
	else if (s == "anneau") f = Forme::Anneau;
	else return false;
	return true;
}
} // namespace

const char* NomEtat(Etat e) {
	switch (e) {
	case Etat::Respiration: return "Respiration";
	case Etat::Anticipation: return "Anticipation";
	case Etat::Actif: return "Actif";
	case Etat::Recuperation: return "Recuperation";
	case Etat::Chancelle: return "Chancelle";
	case Etat::Transition: return "Transition";
	case Etat::Mort: return "Mort";
	}
	return "?";
}

bool PatternDef::Autorise(int phase) const {
	return std::find(Phases.begin(), Phases.end(), phase) != Phases.end();
}

const PatternDef* BossDef::Trouver(const std::string& id) const {
	for (const auto& p : Patterns) if (p.Id == id) return &p;
	return nullptr;
}

bool BossDef::Load(const Json& j, std::string* erreur) {
	auto echec = [&](const std::string& m) { if (erreur) *erreur = m; return false; };
	Id = j.Get("id").Str(); Nom = j.Get("nom").Str();
	PvMax = Num(j, "pv_max", PvMax); MinLecture = Num(j, "min_lecture", MinLecture);
	Grace = Num(j, "grace", Grace); BudgetPression = Num(j, "budget_pression", BudgetPression);
	Respiration = Num(j, "respiration", Respiration); RetardOmbre = Num(j, "retard_ombre", RetardOmbre);
	DistanceIdeale = Num(j, "distance_ideale", DistanceIdeale); Vitesse = Num(j, "vitesse", Vitesse);
	Rotation = Num(j, "rotation", Rotation); SeuilInterruption = Num(j, "seuil_interruption", SeuilInterruption);
	DureeChancelle = Num(j, "duree_chancelle", DureeChancelle); DureeTransition = Num(j, "duree_transition", DureeTransition);
	PhaseOmbre = static_cast<int>(Num(j, "phase_ombre", PhaseOmbre));
	Seuils.clear();
	for (const auto& s : j.Get("seuils").Items()) Seuils.push_back(s.ToFloat());
	Patterns.clear();
	for (const auto& pj : j.Get("patterns").Items()) {
		PatternDef p;
		p.Id = pj.Get("id").Str(); p.Nom = pj.Get("nom").Str();
		p.Mode = pj.Has("mode") ? pj.Get("mode").Str() : "normal";
		for (const auto& ph : pj.Get("phases").Items()) p.Phases.push_back(static_cast<int>(ph.ToInt()));
		p.Poids = Num(pj, "poids", 1); p.Cooldown = Num(pj, "cooldown", 0); p.Pression = Num(pj, "pression", 1);
		p.DistMin = Num(pj, "dist_min", 0); p.DistMax = Num(pj, "dist_max", 1e9);
		p.EnregistreOmbre = pj.Has("ombre") && pj.Get("ombre").Truthy();
		for (const auto& r : pj.Get("prerequis").Items()) p.Prerequis.push_back(r.Str());
		for (const auto& tj : pj.Get("temps").Items()) {
			TempsDef t;
			t.Nom = tj.Get("nom").Str();
			t.Anticipation = Num(tj, "anticipation", 0); t.Actif = Num(tj, "actif", 0);
			t.Recuperation = Num(tj, "recuperation", 0); t.Suivi = Num(tj, "suivi", 0);
			t.Avance = Num(tj, "avance", 0); t.Interruptible = tj.Has("interruptible") && tj.Get("interruptible").Truthy();
			t.Ombre = !tj.Has("ombre") || tj.Get("ombre").Truthy();
			t.Garde = tj.Has("garde") && tj.Get("garde").Truthy();
			t.SiTouche = tj.Has("si_touche") && tj.Get("si_touche").Truthy();
			for (const auto& vj : tj.Get("volumes").Items()) {
				VolumeDef v;
				if (!LireForme(vj.Get("forme").Str(), v.Type)) return echec(p.Id + " : forme inconnue " + vj.Get("forme").Str());
				v.Longueur = Num(vj, "longueur", 0); v.Largeur = Num(vj, "largeur", 0); v.Angle = Num(vj, "angle", 0);
				v.Rayon = Num(vj, "rayon", 0); v.RayonInt = Num(vj, "rayon_int", 0); v.Decalage = Num(vj, "decalage", 0);
				v.Debut = Num(vj, "debut", 0); v.Fin = Num(vj, "fin", t.Actif);
				t.Volumes.push_back(v);
			}
			p.Temps.push_back(t);
		}
		if (p.Temps.empty()) return echec(p.Id + " : aucun temps");
		if (p.Phases.empty()) return echec(p.Id + " : aucune phase");
		Patterns.push_back(p);
	}
	// Règles d'équité vérifiées au chargement (dossier PvE v1.2, IV.1.4)
	for (const auto& p : Patterns) {
		bool aVolume = false;
		for (const auto& t : p.Temps) {
			if (!t.Volumes.empty()) {
				aVolume = true;
				if (t.Anticipation + 1e-9 < MinLecture)
					return echec(p.Id + " / " + t.Nom + " : anticipation sous le minimum de lecture");
			}
		}
		(void)aVolume;
		for (const auto& r : p.Prerequis) if (!Trouver(r)) return echec(p.Id + " : prérequis inconnu " + r);
		if (p.EnregistreOmbre) {
			// L'écho ne doit jamais être actif en même temps que l'original : le retard dépasse la durée de chaque volume.
			for (const auto& t : p.Temps)
				for (const auto& v : t.Volumes)
					if (RetardOmbre + 1e-9 < v.Fin - v.Debut)
						return echec(p.Id + " : retard de l'ombre plus court qu'un volume (original et écho simultanés)");
		}
	}
	if (Patterns.empty()) return echec("aucun pattern");
	return true;
}

bool Contient(const VolumeActif& v, const Vec2& p, double rayon) {
	const VolumeDef& d = v.Def;
	const Vec2 dir = v.Direction.Normalized();
	const Vec2 centre = v.Origine + dir * d.Decalage;
	const Vec2 rel = p - centre;
	switch (d.Type) {
	case Forme::Arc:
	case Forme::Cone: {
		const double dist = rel.Length();
		if (dist > d.Longueur + rayon) return false;
		if (dist <= rayon) return true;
		return AngleEntre(dir, rel) <= d.Angle * 0.5 + Deg(std::asin(std::min(1.0, rayon / dist)));
	}
	case Forme::Ligne: {
		const double along = rel.Dot(dir);
		const double side = std::fabs(rel.Cross(dir));
		return along >= -rayon && along <= d.Longueur + rayon && side <= d.Largeur * 0.5 + rayon;
	}
	case Forme::Cercle: return rel.Length() <= d.Rayon + rayon;
	case Forme::Anneau: {
		const double dist = rel.Length();
		return dist <= d.Rayon + rayon && dist >= d.RayonInt - rayon;
	}
	}
	return false;
}

Cerveau::Cerveau(const BossDef& def, IRandom& hasard) : Def(def), Hasard(hasard) {
	PvCourants = Def.PvMax;
	PressionRestante = Def.BudgetPression;
	GraceJusqua = Def.Grace;
	FinEtat = Def.Grace;
}

void Cerveau::PlacerArene(Vec2 posBoss, std::vector<Vec2> pointsOmbre, std::vector<Vec2> bornes) {
	Pos = posBoss; PointsOmbre = std::move(pointsOmbre); Bornes = std::move(bornes);
}

void Cerveau::Noter(const std::string& type, const std::string& pattern) {
	Journal.push_back({T, type, pattern});
}

void Cerveau::Avancer(double dt, const VueJoueur& joueur) {
	Accu += dt;
	while (Accu >= Pas - 1e-12) { Accu -= Pas; PasFixe(joueur); }
}

void Cerveau::InfligerAuBoss(double degats) {
	if (E == Etat::Mort || E == Etat::Transition) return;
	if (E == Etat::Actif && Courant && Courant->Temps[IndexTemps].Garde) {
		FrappeEnGarde = true; Noter("garde_frappee", Courant->Id); return;   // coup bloqué par la garde
	}
	PvCourants = std::max(0.0, PvCourants - degats);
	if (PvCourants <= 0) { E = Etat::Mort; Actifs.clear(); Echos.clear(); Noter("mort"); return; }
	if (E == Etat::Anticipation && Courant && Courant->Temps[IndexTemps].Interruptible) {
		CumulInterruption += degats;
		if (CumulInterruption >= Def.SeuilInterruption) {
			Noter("interrompu", Courant->Id);
			E = Etat::Chancelle; FinEtat = T + Def.DureeChancelle; Courant = nullptr;
		}
	}
}

void Cerveau::Tourner(const Vec2& cible, double degParS) {
	const Vec2 voulu = (cible - Pos).Normalized();
	if (voulu.Length() <= 0) return;
	const double ecart = AngleEntre(Dir, voulu);
	const double maxi = degParS * Pas;
	if (ecart <= maxi) { Dir = voulu; return; }
	const double signe = Dir.Cross(voulu) >= 0 ? 1.0 : -1.0;
	Dir = Tourne(Dir, Rad(maxi) * signe).Normalized();
}

void Cerveau::EntrerTemps(size_t i) {
	IndexTemps = i;
	const TempsDef& t = Courant->Temps[i];
	E = Etat::Anticipation; FinEtat = T + t.Anticipation; CumulInterruption = 0; VolumesOuverts = false;
	if (!t.Garde && !t.SiTouche) FrappeEnGarde = false;
	Noter("anticipation:" + t.Nom, Courant->Id);
}

void Cerveau::Choisir(const VueJoueur& j) {
	const double dist = Pos.DistanceTo(j.Pos);
	std::vector<std::pair<const PatternDef*, double>> candidats;
	double total = 0;
	for (const auto& p : Def.Patterns) {
		if (!p.Autorise(PhaseCourante)) continue;
		if (!Derniers.empty() && Derniers.back() == p.Id) continue;                  // jamais deux fois de suite
		if (dist < p.DistMin || dist > p.DistMax) continue;
		bool pret = true;
		for (const auto& r : Recharges) if (r.first == p.Id && r.second > T) pret = false;
		if (!pret) continue;
		bool prerequis = true;
		for (const auto& r : p.Prerequis) if (std::find(Vus.begin(), Vus.end(), r) == Vus.end()) prerequis = false;
		if (!prerequis) continue;
		if (p.Mode == "duel_volonte" && (PhaseCourante < Def.PhaseOmbre || Bornes.empty())) continue;
		double w = p.Poids;
		if (std::find(Derniers.begin(), Derniers.end(), p.Id) != Derniers.end()) w *= 0.5;
		candidats.push_back({&p, w}); total += w;
	}
	if (candidats.empty()) return;
	double r = Hasard.Next01() * total;
	const PatternDef* choix = candidats.back().first;
	for (const auto& c : candidats) { if (r < c.second) { choix = c.first; break; } r -= c.second; }
	Courant = choix;
	PosJoueurAuChoix = j.Pos;
	Derniers.push_back(choix->Id); if (Derniers.size() > 3) Derniers.erase(Derniers.begin());
	if (std::find(Vus.begin(), Vus.end(), choix->Id) == Vus.end()) Vus.push_back(choix->Id);
	PressionRestante -= choix->Pression;
	Noter("choix", choix->Id);
	EntrerTemps(0);
}

void Cerveau::OuvrirVolumes(const VueJoueur& j) {
	const TempsDef& t = Courant->Temps[IndexTemps];
	const bool ombreActive = Courant->EnregistreOmbre && t.Ombre && PhaseCourante >= Def.PhaseOmbre && !PointsOmbre.empty();
	for (const auto& vd : t.Volumes) {
		VolumeActif v;
		v.Def = vd; v.Pattern = Courant->Id; v.Source = "boss";
		v.Origine = Pos; v.Direction = Dir;
		v.Debut = DebutActif + vd.Debut; v.Fin = DebutActif + vd.Fin;
		Actifs.push_back(v);
		if (ombreActive || Courant->Mode == "duel_volonte") {
			VolumeActif e = v;
			e.Source = "ombre";
			e.Debut = v.Debut + Def.RetardOmbre; e.Fin = v.Fin + Def.RetardOmbre;
			if (Courant->Mode == "duel_volonte") {
				// VAE-10 : l'ombre se place sur la borne derrière le joueur et frappe vers Vaelor ; l'écho peut toucher son maître.
				const Vec2 axe = (j.Pos - Pos).Normalized();
				const Vec2* meilleure = nullptr; double score = -1e18;
				for (const auto& b : Bornes) {
					const double s = (b - j.Pos).Dot(axe);
					if (s > score) { score = s; meilleure = &b; }
				}
				// Elle frappe vers le joueur au moment où l'écho part : si Vaelor est entre l'ombre et le joueur, c'est lui qui est touché.
				e.Origine = *meilleure;
				e.Direction = (Pos - *meilleure).Normalized();
				e.Def.Longueur = std::max(e.Def.Longueur, e.Origine.DistanceTo(Pos) + 1.0);
				e.PeutToucherBoss = true;
				e.ViseJoueur = true;
			} else {
				const size_t idx = std::min<size_t>(static_cast<size_t>(PhaseCourante - Def.PhaseOmbre), PointsOmbre.size() - 1);
				e.Origine = PointsOmbre[idx];
			}
			Echos.push_back({e, e.Debut});
		}
	}
	Noter("actif:" + t.Nom, Courant->Id);
}

void Cerveau::PasFixe(const VueJoueur& j) {
	T += Pas;
	if (E == Etat::Mort) return;

	// Échos de l'ombre : ils deviennent des volumes actifs à leur heure
	for (size_t i = 0; i < Echos.size();) {
		if (Echos[i].A <= T + 1e-9) {
			if (Echos[i].V.ViseJoueur) { const Vec2 d = (j.Pos - Echos[i].V.Origine).Normalized(); if (d.Length() > 0) Echos[i].V.Direction = d; }
			Actifs.push_back(Echos[i].V); Noter("echo", Echos[i].V.Pattern); Echos.erase(Echos.begin() + i); }
		else ++i;
	}
	// Collisions (une touche par volume et par cible) puis retrait des volumes expirés
	for (auto& v : Actifs) {
		if (T + 1e-9 < v.Debut || T > v.Fin + 1e-9) continue;
		if (!v.ToucheJoueur && Contient(v, j.Pos, j.Rayon)) {
			v.ToucheJoueur = true; Noter("touche_joueur", v.Pattern);
			if (SurToucheJoueur) SurToucheJoueur(v);
		}
		if (v.PeutToucherBoss && !v.ToucheBoss && Contient(v, Pos, 0.6)) {
			v.ToucheBoss = true; Noter("touche_boss", v.Pattern);
			if (SurToucheBoss) SurToucheBoss(v);
			if (E != Etat::Mort) { E = Etat::Chancelle; FinEtat = T + Def.DureeChancelle; Courant = nullptr; }
		}
	}
	Actifs.erase(std::remove_if(Actifs.begin(), Actifs.end(), [&](const VolumeActif& v) { return T > v.Fin + 1e-9; }), Actifs.end());

	// Changement de phase (pendant une fenêtre sûre : jamais au milieu d'un actif)
	if (E != Etat::Actif && E != Etat::Transition && PhaseCourante - 1 < static_cast<int>(Def.Seuils.size())
		&& PvCourants / Def.PvMax <= Def.Seuils[PhaseCourante - 1]) {
		++PhaseCourante; E = Etat::Transition; FinEtat = T + Def.DureeTransition; Courant = nullptr;
		Noter("phase:" + std::to_string(PhaseCourante));
		return;
	}

	switch (E) {
	case Etat::Transition:
	case Etat::Chancelle:
		if (T >= FinEtat) { E = Etat::Respiration; GraceJusqua = T + Def.Grace; FinEtat = GraceJusqua; Noter("respiration"); }
		break;
	case Etat::Respiration: {
		Tourner(j.Pos, Def.Rotation);
		const double dist = Pos.DistanceTo(j.Pos);
		if (std::fabs(dist - Def.DistanceIdeale) > 0.2) {
			const Vec2 vers = (j.Pos - Pos).Normalized();
			Pos = Pos + vers * (Def.Vitesse * Pas * (dist > Def.DistanceIdeale ? 1.0 : -0.5));
		}
		if (T < FinEtat || T < GraceJusqua || j.SeReleve) break;
		if (PressionRestante <= 0) { PressionRestante = Def.BudgetPression; FinEtat = T + Def.Respiration; Noter("respiration"); break; }
		Choisir(j);
		break;
	}
	case Etat::Anticipation: {
		const TempsDef& t = Courant->Temps[IndexTemps];
		Tourner(j.Pos, t.Suivi);
		if (T >= FinEtat) {
			E = Etat::Actif; DebutActif = T; FinEtat = T + t.Actif;
			OuvrirVolumes(j);
		}
		break;
	}
	case Etat::Actif: {
		const TempsDef& t = Courant->Temps[IndexTemps];
		if (t.Actif > 0) Pos = Pos + Dir * (t.Avance * Pas / t.Actif);   // direction figée pendant l'actif
		if (T >= FinEtat) { E = Etat::Recuperation; FinEtat = T + t.Recuperation; Noter("recuperation:" + t.Nom, Courant->Id); }
		break;
	}
	case Etat::Recuperation:
		if (T >= FinEtat) {
			size_t suivant = IndexTemps + 1;
			while (suivant < Courant->Temps.size() && Courant->Temps[suivant].SiTouche && !FrappeEnGarde) {
				Noter("riposte_ignoree", Courant->Id); ++suivant;   // pas d'attaque reçue : pas de riposte
			}
			if (suivant < Courant->Temps.size()) { EntrerTemps(suivant); break; }
			Recharges.erase(std::remove_if(Recharges.begin(), Recharges.end(), [&](const auto& r) { return r.first == Courant->Id; }), Recharges.end());
			Recharges.push_back({Courant->Id, T + Courant->Cooldown});
			Noter("fin", Courant->Id);
			Courant = nullptr; E = Etat::Respiration; FinEtat = T;
		}
		break;
	case Etat::Mort: break;
	}
}

} // namespace boss
} // namespace velorne
