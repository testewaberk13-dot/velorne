// Phases aériennes des boss (combat aérien V1.0, § 11 ; statut : proposition à valider), indépendantes d'Unreal.
// Couche ajoutée au cerveau des boss (VelorneBoss) sans le modifier : altitude par phase, transitions annoncées,
// plongée télégraphiée, fenêtres d'attaque (le boss redescend pendant sa récupération et après une plongée),
// contre (une parade de la plongée le cloue au sol), riposte anti-aérienne si le héros reste hors d'atteinte.
// Aucun dégât gonflé : les coups utilisent les dégâts de base du boss ; chaque attaque s'annonce au moins 0,9 s.
#pragma once
#include "VelorneBoss.h"
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include <cmath>
#include <map>
#include <string>
#include <vector>

namespace velorne {

struct AirBossDef {
	std::string Id;
	std::vector<int> AirPhases;          // phases du cerveau jouées en vol
	double Altitude = 8, Climb = 4, Descent = 6;   // m, m/s
	double DiveWindup = 1.1, DiveSpeed = 18, DiveReach = 2.6, DiveMult = 1.2, DiveCooldown = 8, DiveLow = 3.0;
	double Grounded = 2.6;               // contre : temps cloué au sol après une plongée parée
	double AntiAirDelay = 3.0, AntiAirWindup = 1.0, AntiAirRadius = 2.6, AntiAirMult = 1.0, AntiAirCooldown = 6;
	double GroundReach = 3.5;            // hauteur au-dessus de laquelle les volumes au sol n'atteignent plus le héros
	bool AirPhase(int Phase) const;
};

struct AirBossRules {
	std::map<std::string, AirBossDef> Bosses;   // fichier du boss (sans .json) -> réglages
	bool LoadJson(const Json& J, std::string* Error = nullptr);
	const AirBossDef* Find(const std::string& BossFile) const;
};

class AirBossLayer {
public:
	enum class Mode { Ground, Rising, Air, DiveWindup, Diving, Low, Landing, Grounded };
	static const char* ModeName(Mode M);
	struct Out {
		double Altitude = 0;             // hauteur du boss au-dessus du sol de l'arène (m)
		bool Telegraph = false;          // annonce en cours (plongée ou riposte)
		Vec2 TelegraphAt; double TelegraphR = 0;
		bool HasPos = false; Vec2 Pos;   // position imposée pendant la plongée
		std::vector<std::pair<double, std::string>> Hits;   // multiplicateur des dégâts de base, nom
		std::vector<std::string> Messages;
	};

	AirBossDef D;
	Mode M = Mode::Ground;
	double Alt = 0, T = 0, DiveCd = 4, AntiAirCd = 0, HighT = 0, AntiT = 0;
	Vec2 DiveFrom, DiveTo, AntiAt; double DiveFromAlt = 0;
	bool AntiPending = false, DiveHitDone = false;
	int Dives = 0, Counters = 0, AntiAirs = 0;

	void Setup(const AirBossDef& Def) { D = Def; M = Mode::Ground; Alt = 0; }
	/** Un pas. Phase et état du cerveau ; Boss : position au sol ; Hero : position et hauteur du héros au-dessus du sol. */
	Out Step(double Dt, int Phase, boss::Etat Etat, const Vec2& Boss, const Vec2& Hero, double HeroAlt);
	/** Le héros a paré (parade parfaite) : une plongée en cours devient une ouverture au sol. Vrai si contré. */
	bool OnParry();
	/** Un volume du cerveau (attaque au sol) atteint-il un héros à cette hauteur ? */
	bool VolumesReach(double HeroAlt) const;
	/** Une attaque de mêlée du héros (hauteur HeroAlt) atteint-elle le boss ? */
	bool MeleeReach(double HeroAlt, double VerticalReach = 2.5) const { return std::fabs(HeroAlt - Alt) <= VerticalReach + 1.5; }
	bool Airborne() const { return Alt > 1.0; }
	bool Vulnerable() const { return M == Mode::Low || M == Mode::Grounded || M == Mode::Landing; }
};

} // namespace velorne
