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

bool AuxiliaireDef::Autorise(int phase) const {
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
		p.AngleMin = Num(pj, "angle_min", 0); p.AngleMax = Num(pj, "angle_max", 180);
		p.Reactif = pj.Has("reactif") && pj.Get("reactif").Truthy();
		p.EnregistreOmbre = pj.Has("ombre") && pj.Get("ombre").Truthy();
		for (const auto& r : pj.Get("prerequis").Items()) p.Prerequis.push_back(r.Str());
		for (const auto& r : pj.Get("interdit_apres").Items()) p.InterditApres.push_back(r.Str());
		for (const auto& tj : pj.Get("temps").Items()) {
			TempsDef t;
			t.Nom = tj.Get("nom").Str();
			t.Anticipation = Num(tj, "anticipation", 0); t.Actif = Num(tj, "actif", 0);
			t.Recuperation = Num(tj, "recuperation", 0); t.Suivi = Num(tj, "suivi", 0);
			t.Avance = Num(tj, "avance", 0); t.Interruptible = tj.Has("interruptible") && tj.Get("interruptible").Truthy();
			t.Ombre = !tj.Has("ombre") || tj.Get("ombre").Truthy();
			t.Garde = tj.Has("garde") && tj.Get("garde").Truthy();
			t.SiTouche = tj.Has("si_touche") && tj.Get("si_touche").Truthy();
			t.ArretObstacle = tj.Has("arret_obstacle") && tj.Get("arret_obstacle").Truthy();
			t.RecupObstacle = Num(tj, "recup_obstacle", 0);
			t.Branche = tj.Has("branche") ? tj.Get("branche").Str() : "";
			t.ViserPrediction = tj.Has("viser_prediction") && tj.Get("viser_prediction").Truthy();
			t.Teleport = tj.Has("teleport") ? static_cast<int>(tj.Get("teleport").ToInt()) : -1;
			t.Degats = Num(tj, "degats", 1.0);
			t.Couleur = tj.Has("couleur") ? tj.Get("couleur").Str() : "";
			if (!t.Couleur.empty() && t.Couleur != "rouge" && t.Couleur != "jaune" && t.Couleur != "bleu") return echec(p.Id + " : couleur inconnue " + t.Couleur);
			for (const auto& vj : tj.Get("volumes").Items()) {
				VolumeDef v;
				if (!LireForme(vj.Get("forme").Str(), v.Type)) return echec(p.Id + " : forme inconnue " + vj.Get("forme").Str());
				v.Longueur = Num(vj, "longueur", 0); v.Largeur = Num(vj, "largeur", 0); v.Angle = Num(vj, "angle", 0);
				v.Rayon = Num(vj, "rayon", 0); v.RayonInt = Num(vj, "rayon_int", 0); v.Decalage = Num(vj, "decalage", 0);
				v.Debut = Num(vj, "debut", 0); v.Fin = Num(vj, "fin", t.Actif);
				v.SuitBoss = vj.Has("suit_boss") && vj.Get("suit_boss").Truthy();
				if (vj.Has("ancre")) v.Ancre = vj.Get("ancre").Str();
				if (v.Ancre != "boss" && v.Ancre != "joueur" && v.Ancre != "prediction" && v.Ancre != "point") return echec(p.Id + " : ancre inconnue " + v.Ancre);
				if (vj.Has("point")) v.Point = Vec2{vj.Get("point")[0].ToFloat(), vj.Get("point")[1].ToFloat()};
				v.Dx = Num(vj, "dx", 0); v.Dy = Num(vj, "dy", 0); v.Rotation = Num(vj, "rotation", 0);
				v.Mensonge = vj.Has("mensonge") && vj.Get("mensonge").Truthy();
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
		for (const auto& r : p.InterditApres) if (!Trouver(r)) return echec(p.Id + " : interdit_apres inconnu " + r);
		if (p.EnregistreOmbre) {
			// L'écho ne doit jamais être actif en même temps que l'original : le retard dépasse la durée de chaque volume.
			for (const auto& t : p.Temps)
				for (const auto& v : t.Volumes)
					if (RetardOmbre + 1e-9 < v.Fin - v.Debut)
						return echec(p.Id + " : retard de l'ombre plus court qu'un volume (original et écho simultanés)");
		}
	}
	RayonBorne = Num(j, "rayon_borne", RayonBorne);
	HorizonPrediction = Num(j, "horizon_prediction", HorizonPrediction); DistancePredictionMax = Num(j, "distance_prediction_max", DistancePredictionMax);
	PointsArene.clear();
	for (const auto& pt : j.Get("points_arene").Items()) PointsArene.push_back(Vec2{pt[0].ToFloat(), pt[1].ToFloat()});
	if (j.Has("garde_frontale")) {
		const Json& g = j.Get("garde_frontale");
		Garde.Active = true; Garde.Angle = Num(g, "angle", Garde.Angle); Garde.Seuil = Num(g, "seuil_contre", Garde.Seuil);
		Garde.Decroissance = Num(g, "decroissance", Garde.Decroissance); Garde.PatternContre = g.Get("pattern_contre").Str();
		for (const auto& ph : g.Get("phases_contre").Items()) Garde.PhasesContre.push_back(static_cast<int>(ph.ToInt()));
	}
	Auxiliaires.clear();
	for (const auto& aj : j.Get("auxiliaires").Items()) {
		AuxiliaireDef a;
		a.Id = aj.Get("id").Str(); a.Nom = aj.Get("nom").Str();
		for (const auto& ph : aj.Get("phases").Items()) a.Phases.push_back(static_cast<int>(ph.ToInt()));
		for (const auto& pt : aj.Get("points").Items()) a.Points.push_back(Vec2{pt[0].ToFloat(), pt[1].ToFloat()});
		a.Anticipation = Num(aj, "anticipation", a.Anticipation); a.Actif = Num(aj, "actif", a.Actif);
		a.Cooldown = Num(aj, "cooldown", a.Cooldown); a.Longueur = Num(aj, "longueur", a.Longueur); a.Largeur = Num(aj, "largeur", a.Largeur);
		a.BloqueParBornes = !aj.Has("bloque_par_bornes") || aj.Get("bloque_par_bornes").Truthy();
		if (a.Points.empty()) return echec(a.Id + " : aucun point d'apparition");
		if (a.Anticipation + 1e-9 < MinLecture) return echec(a.Id + " : anticipation sous le minimum de lecture");
		Auxiliaires.push_back(a);
	}
	if (Patterns.empty()) return echec("aucun pattern");
	for (const auto& p : Patterns) for (const auto& t : p.Temps)
		if (t.Teleport >= static_cast<int>(PointsArene.size())) return echec(p.Id + " : point de téléportation absent");
	if (Garde.Active && !Garde.PatternContre.empty() && !Trouver(Garde.PatternContre)) return echec("pattern de contre inconnu " + Garde.PatternContre);
	return true;
}

std::string CouleurParDefaut(Forme f) {
	return (f == Forme::Arc || f == Forme::Cone) ? "jaune" : "bleu";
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

bool Cerveau::GardeFermee() const {
	return Def.Garde.Active && (E == Etat::Respiration || E == Etat::Anticipation);
}

bool Cerveau::InfligerAuBossDepuis(double degats, const Vec2& depuis) {
	if (GardeFermee() && AngleEntre(Dir, depuis - Pos) <= Def.Garde.Angle * 0.5) {
		CompteurGarde += 1.0;
		Noter("bloque_garde");
		return true;
	}
	InfligerAuBoss(degats);
	return false;
}

void Cerveau::InfligerAuBoss(double degats) {
	if (E == Etat::Mort || E == Etat::Transition) return;
	if (E == Etat::Actif && Courant && Courant->Temps[IndexTemps].Garde) {
		FrappeEnGarde = true; Noter("garde_frappee", Courant->Id); return;   // coup bloqué par la garde
	}
	PvCourants = std::max(0.0, PvCourants - degats);
	if (PvCourants <= 0) { E = Etat::Mort; Actifs.clear(); Echos.clear(); AuxPrevus.clear(); Noter("mort"); return; }
	if (E == Etat::Anticipation && Courant && Courant->Temps[IndexTemps].Interruptible) {
		CumulInterruption += degats;
		if (CumulInterruption >= Def.SeuilInterruption) {
			Noter("interrompu", Courant->Id);
			AnnulerAuxiliaires();
			E = Etat::Chancelle; FinEtat = T + Def.DureeChancelle; Courant = nullptr;
		}
	}
}

Vec2 Cerveau::Prediction(const VueJoueur& j) const {
	// Lecture de fuite (dossier PvE v1.2, A3.2) : dernière vitesse observable, horizon court, distance plafonnée.
	Vec2 d = j.Vel * Def.HorizonPrediction;
	if (d.Length() > Def.DistancePredictionMax) d = d.Normalized() * Def.DistancePredictionMax;
	return j.Pos + d;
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
		if (p.Reactif) continue;
		if (!Derniers.empty() && std::find(p.InterditApres.begin(), p.InterditApres.end(), Derniers.back()) != p.InterditApres.end()) continue;
		if (dist < p.DistMin || dist > p.DistMax) continue;
		{ const double ang = AngleEntre(Dir, j.Pos - Pos); if (ang < p.AngleMin || ang > p.AngleMax) continue; }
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
	Lancer(choix, j);
}

void Cerveau::Lancer(const PatternDef* choix, const VueJoueur& j) {
	Courant = choix;
	PosJoueurAuChoix = j.Pos;
	BrancheChoisie.clear();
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
		v.Degats = t.Degats; v.Couleur = t.Couleur.empty() ? CouleurParDefaut(vd.Type) : t.Couleur;
		v.Direction = Tourne(Dir, Rad(vd.Rotation)).Normalized();
		if (vd.Ancre == "joueur") v.Origine = PosJoueurAnticipation;
		else if (vd.Ancre == "prediction") v.Origine = Prediction(j);
		else if (vd.Ancre == "point") v.Origine = vd.Point;
		else v.Origine = Pos;
		v.Origine = v.Origine + Dir * vd.Dx + Vec2{-Dir.Y, Dir.X} * vd.Dy;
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

void Cerveau::AnnulerAuxiliaires() {
	AuxPrevus.clear();
	Actifs.erase(std::remove_if(Actifs.begin(), Actifs.end(), [](const VolumeActif& v) { return v.Source == "auxiliaire"; }), Actifs.end());
}

void Cerveau::LancerAuxiliaire(const VueJoueur& j) {
	for (const auto& a : Def.Auxiliaires) {
		if (!a.Autorise(PhaseCourante)) continue;
		if (FinEtat - T < a.Anticipation + a.Actif + 2 * Pas) continue;   // il doit finir avant la fin de la récupération
		bool pret = true;
		for (const auto& r : RechargesAux) if (r.first == a.Id && r.second > T) pret = false;
		if (!pret) continue;
		// point d'apparition fixe le plus éloigné du joueur (visible de loin, jamais collé à lui)
		const Vec2* p = &a.Points[0];
		for (const auto& q : a.Points) if (q.DistanceTo(j.Pos) > p->DistanceTo(j.Pos)) p = &q;
		VolumeActif v;
		v.Def.Type = Forme::Ligne; v.Def.Largeur = a.Largeur; v.Def.Fin = a.Actif;
		v.Pattern = a.Id; v.Source = "auxiliaire"; v.Origine = *p;
		v.Direction = (j.Pos - *p).Normalized();      // visée figée au début du balayage
		double longueur = a.Longueur;
		if (a.BloqueParBornes)
			for (const auto& b : Bornes) {             // la ligne s'arrête sur la première borne rencontrée
				const Vec2 rel = b - *p;
				const double along = rel.Dot(v.Direction);
				if (along > 0 && std::fabs(rel.Cross(v.Direction)) <= Def.RayonBorne && along - Def.RayonBorne < longueur)
					longueur = std::max(0.0, along - Def.RayonBorne);
			}
		v.Def.Longueur = longueur;
		v.Debut = T + a.Anticipation; v.Fin = v.Debut + a.Actif;
		AuxPrevus.push_back({v, v.Debut});
		RechargesAux.erase(std::remove_if(RechargesAux.begin(), RechargesAux.end(), [&](const auto& r) { return r.first == a.Id; }), RechargesAux.end());
		RechargesAux.push_back({a.Id, T + a.Cooldown});
		Noter("aux_anticipation", a.Id);
		return;
	}
}

void Cerveau::PasFixe(const VueJoueur& j) {
	T += Pas;
	if (E == Etat::Mort) return;
	if (CompteurGarde > 0) CompteurGarde = std::max(0.0, CompteurGarde - Def.Garde.Decroissance * Pas);

	// Échos de l'ombre : ils deviennent des volumes actifs à leur heure
	for (size_t i = 0; i < Echos.size();) {
		if (Echos[i].A <= T + 1e-9) {
			if (Echos[i].V.ViseJoueur) { const Vec2 d = (j.Pos - Echos[i].V.Origine).Normalized(); if (d.Length() > 0) Echos[i].V.Direction = d; }
			Actifs.push_back(Echos[i].V); Noter("echo", Echos[i].V.Pattern); Echos.erase(Echos.begin() + i); }
		else ++i;
	}
	for (size_t i = 0; i < AuxPrevus.size();) {
		if (AuxPrevus[i].A <= T + 1e-9) { Actifs.push_back(AuxPrevus[i].V); Noter("aux_actif", AuxPrevus[i].V.Pattern); AuxPrevus.erase(AuxPrevus.begin() + i); }
		else ++i;
	}
	for (auto& v : Actifs) if (v.Def.SuitBoss && v.Source == "boss" && T <= v.Fin) v.Origine = Pos;
	// Collisions (une touche par volume et par cible) puis retrait des volumes expirés
	for (auto& v : Actifs) {
		if (T + 1e-9 < v.Debut || T > v.Fin + 1e-9) continue;
		if (v.Def.Mensonge) continue;   // télégraphe mensonger : rien ne touche
		if (!v.ToucheJoueur && Contient(v, j.Pos, j.Rayon)) {
			v.ToucheJoueur = true; Noter("touche_joueur", v.Pattern);
			if (SurToucheJoueur) SurToucheJoueur(v);
		}
		if (v.PeutToucherBoss && !v.ToucheBoss && Contient(v, Pos, 0.6)) {
			v.ToucheBoss = true; Noter("touche_boss", v.Pattern);
			if (SurToucheBoss) SurToucheBoss(v);
			if (E != Etat::Mort) { AnnulerAuxiliaires(); E = Etat::Chancelle; FinEtat = T + Def.DureeChancelle; Courant = nullptr; }
		}
	}
	Actifs.erase(std::remove_if(Actifs.begin(), Actifs.end(), [&](const VolumeActif& v) { return T > v.Fin + 1e-9; }), Actifs.end());

	// Changement de phase (pendant une fenêtre sûre : jamais au milieu d'un actif)
	if (E != Etat::Actif && E != Etat::Transition && PhaseCourante - 1 < static_cast<int>(Def.Seuils.size())
		&& PvCourants / Def.PvMax <= Def.Seuils[PhaseCourante - 1]) {
		AnnulerAuxiliaires();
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
		if (Def.Garde.Active && !Def.Garde.PatternContre.empty() && CompteurGarde >= Def.Garde.Seuil
			&& std::find(Def.Garde.PhasesContre.begin(), Def.Garde.PhasesContre.end(), PhaseCourante) != Def.Garde.PhasesContre.end()) {
			CompteurGarde = 0;
			Lancer(Def.Trouver(Def.Garde.PatternContre), j);   // le contre du rempart passe avant la respiration
			break;
		}
		if (PressionRestante <= 0) { PressionRestante = Def.BudgetPression; FinEtat = T + Def.Respiration; Noter("respiration"); break; }
		Choisir(j);
		break;
	}
	case Etat::Anticipation: {
		const TempsDef& t = Courant->Temps[IndexTemps];
		if (std::fabs(T - (FinEtat - t.Anticipation) - Pas) < 1e-9) PosJoueurAnticipation = j.Pos;   // premier pas : position marquée au sol
		Tourner(t.ViserPrediction ? Prediction(j) : j.Pos, t.Suivi);
		if (T >= FinEtat) {
			E = Etat::Actif; DebutActif = T; FinEtat = T + t.Actif;
			if (t.Teleport >= 0) { Pos = Def.PointsArene[static_cast<size_t>(t.Teleport)]; Dir = (j.Pos - Pos).Normalized(); Noter("teleport", Courant->Id); }
			OuvrirVolumes(j);
		}
		break;
	}
	case Etat::Actif: {
		const TempsDef& t = Courant->Temps[IndexTemps];
		if (t.Actif > 0 && t.Avance != 0) {
			const Vec2 suivante = Pos + Dir * (t.Avance * Pas / t.Actif);   // direction figée pendant l'actif
			bool heurte = false;
			if (t.ArretObstacle) for (const auto& o : Obstacles) if (suivante.DistanceTo(o) <= RayonObstacle + 0.5) heurte = true;
			if (heurte) {
				Noter("obstacle", Courant->Id);
				E = Etat::Recuperation; FinEtat = T + t.Recuperation + t.RecupObstacle;
				for (auto& v : Actifs) if (v.Source == "boss" && v.Pattern == Courant->Id) v.Fin = std::min(v.Fin, T);
				break;
			}
			Pos = suivante;
		}
		if (T >= FinEtat) {
			E = Etat::Recuperation; FinEtat = T + t.Recuperation; Noter("recuperation:" + t.Nom, Courant->Id);
			bool finale = true;   // jamais au milieu d'un enchaînement : seulement la récupération du dernier temps joué
			for (size_t k = IndexTemps + 1; k < Courant->Temps.size(); ++k) if (!Courant->Temps[k].SiTouche || FrappeEnGarde) finale = false;
			if (finale) LancerAuxiliaire(j);
		}
		break;
	}
	case Etat::Recuperation:
		if (T >= FinEtat) {
			size_t suivant = IndexTemps + 1;
			for (;;) {
				if (suivant >= Courant->Temps.size()) break;
				const TempsDef& ts = Courant->Temps[suivant];
				if (ts.SiTouche && !FrappeEnGarde) { Noter("riposte_ignoree", Courant->Id); ++suivant; continue; }   // pas d'attaque reçue : pas de riposte
				if (!ts.Branche.empty()) {
					if (BrancheChoisie.empty()) {
						std::vector<std::string> br;
						for (size_t k = suivant; k < Courant->Temps.size(); ++k)
							if (!Courant->Temps[k].Branche.empty() && std::find(br.begin(), br.end(), Courant->Temps[k].Branche) == br.end()) br.push_back(Courant->Temps[k].Branche);
						BrancheChoisie = br[std::min(br.size() - 1, static_cast<size_t>(Hasard.Next01() * br.size()))];
						Noter("branche:" + BrancheChoisie, Courant->Id);   // l'indice (épaule du bouclier) est joué pendant l'anticipation qui suit
					}
					if (ts.Branche != BrancheChoisie) { ++suivant; continue; }
				}
				break;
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
