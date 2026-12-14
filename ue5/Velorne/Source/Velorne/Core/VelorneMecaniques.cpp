#include "VelorneMecaniques.h"
#include <algorithm>
#include <cmath>

namespace velorne {

static MecAbri LireAbri(const Json& j) { MecAbri a; a.X = j[0].ToFloat(); a.Y = j[1].ToFloat(); a.R = j[2].ToFloat(); return a; }

bool Mecaniques::LoadFile(const std::string& path) { Json d; return Json::ParseFile(path, d) && Load(d); }

bool Mecaniques::Load(const Json& d) {
	if (!d.IsObject()) return false;
	const Json& alt = d.Get("alternance");
	AltPeriode = alt.GetOr("periode", Json(480.0)).ToFloat(); AltLumiere = alt.GetOr("part_lumiere", Json(0.5)).ToFloat();
	AltRegions.clear(); for (const Json& r : alt.Get("regions").Items()) AltRegions.push_back(r.Str());
	auto ph = [](const Json& j, Phase& p) { p.SubisMult = j.GetOr("degats_subis", Json(1.0)).ToFloat(); p.InfligesMult = j.GetOr("degats_infliges", Json(1.0)).ToFloat(); p.RegenPv = j.GetOr("regen_pv", Json(0.0)).ToFloat(); };
	ph(alt.Get("lumiere"), PLumiere); ph(alt.Get("ombre"), POmbre);
	MareePeriode = d.Get("maree").GetOr("periode", Json(720.0)).ToFloat(); SeuilBasse = d.Get("maree").GetOr("seuil_bas", Json(0.25)).ToFloat();
	MirageDe = d.Get("mirage").GetOr("de", Json(11.0)).ToFloat(); MirageA = d.Get("mirage").GetOr("a", Json(16.0)).ToFloat(); RevelationDist = d.Get("mirage").GetOr("revelation", Json(4.0)).ToFloat();
	MontureMult = d.Get("monture").GetOr("vitesse", Json(1.6)).ToFloat();
	Zones.clear(); Abris.clear();
	for (const Json& z : d.Get("zones").Items()) {
		MecZone m; m.Id = z.Get("id").Str(); m.Type = z.Get("type").Str();
		const Json& r = z.Get("rect"); m.X0 = r[0].ToFloat(); m.Y0 = r[1].ToFloat(); m.X1 = r[2].ToFloat(); m.Y1 = r[3].ToFloat();
		m.Valeur = z.GetOr("valeur", Json(0.0)).ToFloat();
		if (z.Has("pousse")) { m.Px = z.Get("pousse")[0].ToFloat(); m.Py = z.Get("pousse")[1].ToFloat(); }
		Zones.push_back(m);
	}
	for (const Json& a : d.Get("abris").Items()) Abris.push_back(LireAbri(a));
	Mirages.clear();
	for (const Json& m : d.Get("mirages_sites").Items()) {
		MirageSite s; s.Id = m.Get("id").Str(); s.X = m.Get("x").ToFloat(); s.Y = m.Get("y").ToFloat();
		s.Lx = m.Get("taille")[0].ToFloat(); s.Ly = m.Get("taille")[1].ToFloat(); s.Lz = m.Get("taille")[2].ToFloat();
		s.R = static_cast<float>(m.Get("couleur")[0].ToFloat()); s.G = static_cast<float>(m.Get("couleur")[1].ToFloat()); s.B = static_cast<float>(m.Get("couleur")[2].ToFloat());
		Mirages.push_back(s);
	}
	return AltPeriode > 0 && MareePeriode > 0;
}

bool Mecaniques::Lumiere(double t) const { const double u = std::fmod(t, AltPeriode) / AltPeriode; return (u < 0 ? u + 1 : u) < AltLumiere; }
double Mecaniques::MareeDe(double t, double periode) { return 0.5 + 0.5 * std::sin(2.0 * 3.14159265358979 * t / periode); }
double Mecaniques::Maree(double t) const { return MareeDe(t, MareePeriode); }

MecEffets Mecaniques::Evaluer(double x, double y, double t, bool monte, const std::string& region) const {
	MecEffets e;
	for (const MecAbri& a : Abris) if (std::hypot(x - a.X, y - a.Y) <= a.R) { e.Abrite = true; break; }
	for (const MecZone& z : Zones) {
		if (!z.Contient(x, y)) continue;
		if (z.Type == "froid" && !e.Abrite) { e.Froid = true; e.EnduranceDrainPs += z.Valeur; }
		else if (z.Type == "chaleur" && !e.Abrite) { e.Chaleur = true; e.PvPertePs += z.Valeur; }
		else if (z.Type == "courant") { e.Courant = true; e.PousseX += z.Px; e.PousseY += z.Py; }
	}
	e.Maree = Maree(t);
	if (monte && MontureAutorisee(x, y)) e.VitesseMult *= MontureMult;
	if (std::find(AltRegions.begin(), AltRegions.end(), region) != AltRegions.end()) {
		e.Lumiere = Lumiere(t); const Phase& p = e.Lumiere ? PLumiere : POmbre;
		e.DegatsSubis = p.SubisMult; e.DegatsInfliges = p.InfligesMult; e.RegenPvPs = p.RegenPv;
	}
	return e;
}

bool Mecaniques::MontureAutorisee(double x, double y) const {
	for (const MecZone& z : Zones) if (z.Type == "sans_monture" && z.Contient(x, y)) return false;
	return true;
}

} // namespace velorne
