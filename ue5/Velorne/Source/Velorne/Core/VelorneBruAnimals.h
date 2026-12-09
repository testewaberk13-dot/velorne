// Animaux du village pilote de Brumeval (setupAnimals / updateCritters de js3d/brumevalLife.js ; P2BruLife + P2Critter de Godot),
// indépendants d'Unreal : 6 poules, 5 moutons, 1 cheval, 3 canards, 7 oiseaux, le chat Mousse, le chien Pataud, le renard blanc de nuit.
// Coordonnées locales du village (m). Données : Content/Data/monde/brumeval_vie.json (coop, pen, ecurie, pond, animaux, buildings).
#pragma once
#include <functional>
#include <string>
#include <utility>
#include <vector>
#include "VelorneJson.h"
#include "VelorneRandom.h"

namespace velorne {

struct Critter {
	std::string Kind, Id, Beh, State = "idle";
	double Lx = 0, Lz = 0, Vx = 0, Vz = 0, T = 0, St = 0, Fly = 0, Speed = 1, Scale = 1;
	int Frame = 0; bool Visible = true, Swim = false, Tinted = false;
	bool HasTarget = false; double Tx = 0, Tz = 0;
	double Ax0 = 0, Ax1 = 0, Az0 = 0, Az1 = 0;       // enclos (poules, moutons)
	double HomeX = 0, HomeZ = 0;                      // cheval, chat
	double Ang = 0, Rad = 0;                          // canards
	double Hx = 0, Hz = 0, Fx = 0, Fz = 0; bool Hop = false;   // oiseaux
	double Follow = 0;                                // chat : secondes restantes à suivre le héros
	int Wi = 0; std::vector<std::pair<double, double>> Wp;     // renard : points de passage
	std::string Bubble; double BubbleT = 0;           // « Cot ! », « Bêê… », « Waf ! »
};

struct BruView {
	double Px = 0, Pz = 0, HeroFace = 0, Hour = 12;
	bool FoxFound = false;                            // secret du renard déjà découvert
	bool HasGuard = false, GuardShown = true; double Gx = 0, Gz = 0, Gf = 0;   // Hugues, le maître du chien
	std::function<bool(double, double)> Walkable;     // case praticable (le chat ne se promène pas dans les murs)
};

class BruAnimals {
public:
	std::vector<Critter> C;
	bool FoxVanished = false;                         // évènement : le renard a disparu près de la souche (une fois)
	explicit BruAnimals(uint64_t Seed = 20261124) : Rng(Seed) {}
	void Setup(const Json& Data);
	void Update(double Dt, const BruView& V);
	Critter* Find(const std::string& Id);
	const Critter* Find(const std::string& Id) const;
	/** Caresser le chat : il suit le héros 45 s. Vrai si le chat est visible à moins de 1,3 m. */
	bool PetCat(double Px, double Pz);
	static bool InWinterFoxHours(double Hour) { return Hour >= 21.0 || Hour < 5.0; }
private:
	XorShiftRandom Rng;
	double Pond[3] = {0, 0, 1};
	bool Step(Critter& A, double Tx, double Tz, double Sp, double Dt);
	double R() { return Rng.Next01(); }
	Critter& Add(const std::string& Kind, const std::string& Beh, double X, double Z, double Speed);
};

} // namespace velorne
