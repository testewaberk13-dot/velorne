// Tests de propriétés du combat aérien V1.0 (proposition) : états, ressources, esquives, chutes, profils par magie.
#include "../Velorne/Source/Velorne/Core/VelorneAerial.h"
#include "../Velorne/Source/Velorne/Core/VelorneHero.h"
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s (l.%d)\n", m, __LINE__); } } while (0)

struct Sim {   // simulation verticale simple : gravité 9,8 m/s² hors vol, sol à z = 0
	AerialMotion A; HeroStamina E{100, 100, 5, 0.5, 0.25}; double Z = 0, Vz = 0, Stun = 0; AerialRules* Ru;
	Sim(AerialRules& R, const AerialProfile& P) : Ru(&R) { A.P = P; A.TakeoffRatio = R.TakeoffRatio; }
	void Run(double S, bool Up, bool Down = false, bool Boost = false, bool Moving = false, bool Att = false) {
		for (int i = 0; i < static_cast<int>(S * 60); ++i) {
			const double Dt = 1.0 / 60.0;
			AirInput In; In.OnFloor = Z <= 0.0001 && Vz <= 0.0; In.Z = Z; In.Altitude = Z; In.Up = Up; In.Down = Down; In.Boost = Boost; In.Moving = Moving; In.Attacking = Att; In.Falling = Vz <= 0.0;
			double L = 0; const double V = A.Step(Dt, In, E, Ru->FallStunHeight, Ru->FallStun, L);
			if (L > 0) Stun = L;
			if (V <= -98.0) Vz -= 9.8 * Dt; else Vz = V;
			Z = std::max(0.0, Z + Vz * Dt); if (Z <= 0.0 && Vz < 0) Vz = 0;
			if (!A.Flying() && A.St != AirState::Glide && A.St != AirState::Fall) E.Step(Dt);
		}
	}
};

int main() {
	AerialRules R; Json J; std::string Err;
	CHECK(Json::ParseFile("../Velorne/Content/Data/fiches/aerien.json", J, &Err) && R.LoadJson(J, &Err), "chargement d'aerien.json");
	CHECK(!R.Universal, "pas de vol universel (décision du créateur du 12/12)");
	CHECK(!R.LearnQuest.empty(), "le vol s'apprend par une mission spéciale");
	// profils : magie qui vole, magie sans vol, vol appris
	R.Universal = false;
	CHECK(R.ProfileFor("vent", 1).Flight && R.ProfileFor("vent", 1).Id == "vent", "Vent : vol propre dès le niveau 1");
	CHECK(!R.ProfileFor("feu", 1).Flight, "Feu au niveau 1 sans vol universel : pas de vol");
	CHECK(!R.ProfileFor("feu", 50).Flight, "Feu, niveau 50 mais mission de vol non faite : pas de vol");
	R.Learned = true;
	CHECK(R.ProfileFor("feu", 1).Flight && R.ProfileFor("feu", 1).Id == "appris", "Feu après la mission de vol : vol appris");
	R.Learned = false;
	CHECK(!R.ProfileFor("", 50).Flight, "sans magie éveillée : pas de vol");
	R.Learned = true;
	{ AerialProfile G = R.ProfileFor("gravite", 20); CHECK(G.Flight && G.GlideFall <= 0.8 + 1e-9 && G.Recovery, "Gravité + vol appris : garde sa chute lente et son rattrapage"); }
	R.Learned = false;
	CHECK(!R.ProfileFor("leviathan", 1).Flight && !R.ProfileFor("dixombres", 1).Flight && !R.ProfileFor("foudre", 1).Flight, "Léviathan, Dix Ombres, Foudre : aucun vol inventé");
	R.Universal = true;
	CHECK(R.ProfileFor("feu", 1).Id == "universel" && R.ProfileFor("feu", 1).StableHover, "vol universel : lévitation d'avant pour Feu");
	R.Universal = false;
	// décollage, ascension, plafond, maintien
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(5, true);
	  CHECK(S.Z <= S.A.P.Ceiling + 0.05 && S.Z > S.A.P.Ceiling - 0.3, "ascension jusqu'au plafond, pas au-delà");
	  CHECK(S.A.St == AirState::Hover, "plafond atteint : maintien");
	  const double Ez = S.Z; S.Run(3, false); CHECK(std::fabs(S.Z - Ez) < 0.3, "Vent : maintien stable"); }
	{ Sim S(R, R.ProfileFor("dragon", 1)); S.A.Takeoff(true, 0, S.E); S.Run(1.5, true); const double Ez = S.Z; S.Run(5.5, false);
	  CHECK(S.Z < Ez - 0.3, "Dragon divin : maintien temporaire puis perte d'altitude (planer, sans vol libre illimité)"); }
	{ Sim S(R, R.ProfileFor("feu", 1)); CHECK(!S.A.Takeoff(true, 0, S.E) && !S.A.Message.empty(), "sans vol : décollage refusé avec un message"); }
	{ Sim S(R, R.ProfileFor("vent", 1)); S.E.Value = 20; CHECK(!S.A.Takeoff(true, 0, S.E), "réserve < 25 % : décollage refusé"); }
	// consommation prévisible
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(1, true); S.A.St = AirState::Hover;
	  AirInput In; In.Moving = true; const double Left = S.A.SecondsLeft(S.E, In); const double E0 = S.E.Value; S.Run(2, false, false, false, true);
	  CHECK(std::fabs((E0 - S.E.Value) - 2 * S.A.P.DrainMove) < 0.2, "déplacement aérien : consommation au taux affiché");
	  CHECK(std::fabs(Left - E0 / S.A.P.DrainMove) < 1e-9, "temps de vol restant = réserve / consommation"); }
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(1, true); const double E0 = S.E.Value; S.Run(1, false, false, true, true);
	  CHECK(E0 - S.E.Value > S.A.P.DrainMove * 1.2, "accélération : consommation plus forte"); }
	// énergie épuisée : chute subie, étourdissement si haut
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(3, true); S.E.Value = 0.5; S.Run(4, false);
	  CHECK(S.A.St == AirState::Ground && S.Z == 0, "énergie épuisée : chute jusqu'au sol");
	  CHECK(S.Stun > 0, "chute subie de plus de 4 m : réception difficile"); }
	// chute contrôlée (Espace maintenu) : pas d'étourdissement
	{ Sim S(R, R.ProfileFor("feu", 1)); S.Z = 8; S.A.LeaveGround(8); S.Run(0.3, false); S.Run(6, true);
	  CHECK(S.A.St == AirState::Ground && S.Stun == 0, "chute contrôlée : réception sans étourdissement"); }
	// saut puis Espace maintenu : les magies qui volent prennent leur envol au sommet
	{ Sim S(R, R.ProfileFor("vent", 1)); S.Vz = 4.5; S.A.LeaveGround(0); S.Run(1.2, true); CHECK(S.A.Flying() && S.Z > 1.5, "saut suivi d'une ascension (Vent)"); }
	{ Sim S(R, R.ProfileFor("feu", 1)); S.Vz = 4.5; S.A.LeaveGround(0); S.Run(0.2, true); CHECK(S.A.St == AirState::Fall, "saut sans vol : Espace ne casse pas la montée du saut"); }
	// rattrapage d'une chute subie (Gravité)
	{ Sim S(R, R.ProfileFor("gravite", 1)); S.Z = 12; S.A.LeaveGround(12); S.Run(0.8, false); const double E0 = S.E.Value; S.Run(0.1, true);
	  CHECK(S.A.St == AirState::Glide && E0 - S.E.Value >= S.A.P.RecoveryCost - 1e-6, "Gravité : chute rattrapée contre son coût fixe"); }
	// esquives aériennes
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(1, true); const double E0 = S.E.Value;
	  const double V = S.A.Dodge(0, S.E); CHECK(V > 0 && S.A.St == AirState::Dodge, "esquive aérienne horizontale");
	  CHECK(std::fabs(E0 - S.E.Value - S.A.P.DodgeCost) < 1e-9, "esquive : coût de ressource");
	  CHECK(S.A.Iframes > 0 && S.A.Iframes < S.A.P.DodgeTime + 1e-9, "fenêtre de protection plus courte que l'esquive : pas d'invulnérabilité permanente");
	  CHECK(S.A.Dodge(0, S.E) < 0, "pas de seconde esquive pendant la première");
	  S.Run(0.4, false); CHECK(S.A.St == AirState::Hover && S.A.Dodge(0, S.E) < 0, "temps de récupération après l'esquive");
	  S.Run(1, false); CHECK(S.A.Dodge(1, S.E) > 0 && S.A.DodgeVz > 0, "Vent : esquive ascendante"); }
	{ Sim S(R, R.ProfileFor("dragon", 1)); S.A.Takeoff(true, 0, S.E); S.Run(1, true); S.A.Dodge(1, S.E); CHECK(S.A.DodgeVz == 0, "Dragon : pas d'esquive ascendante, esquive horizontale à la place"); }
	{ Sim S(R, R.ProfileFor("feu", 1)); CHECK(S.A.Dodge(0, S.E) < 0, "au sol ou sans vol : pas d'esquive aérienne"); }
	// suspension pendant une attaque, plongée, descente
	{ Sim S(R, R.ProfileFor("dragon", 1)); S.A.Takeoff(true, 0, S.E); S.Run(1.5, true); S.Run(5.5, false); const double Ez = S.Z; S.Run(0.5, false, false, false, false, true);
	  CHECK(std::fabs(S.Z - Ez) < 0.01, "suspension pendant une attaque aérienne"); }
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(3, true); S.Run(0.2, false, true, true); CHECK(S.A.St == AirState::Dive, "C + Maj : plongée rapide");
	  S.Run(2, false, true, true); CHECK(S.A.St == AirState::Ground && S.Stun == 0, "plongée : réception contrôlée"); }
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(2, true); const double Z0 = S.Z; S.Run(0.5, false, true); CHECK(S.Z < Z0 - 1.0 && S.A.Flying(), "C : descente contrôlée"); }
	// zone interdite, changement de magie en vol
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(2, true); S.A.Forbidden = true; S.Run(0.1, false); CHECK(S.A.St == AirState::Glide, "zone interdite : descente contrôlée"); }
	{ Sim S(R, R.ProfileFor("vent", 1)); S.A.Takeoff(true, 0, S.E); S.Run(2, true); S.A.SetProfile(R.ProfileFor("feu", 1)); CHECK(S.A.St == AirState::Glide, "magie remplacée en vol par une magie sans vol : chute contrôlée"); }
	// JSON abîmé
	{ AerialRules B; Json X; Json::Parse("{\"profils\":{}}", X); CHECK(!B.LoadJson(X) && !B.LoadJson(Json()), "aerien.json incomplet : refusé sans planter"); }
	std::printf("aérien : %d ok, %d échec\n", ok, ko);
	return ko ? 1 : 0;
}
