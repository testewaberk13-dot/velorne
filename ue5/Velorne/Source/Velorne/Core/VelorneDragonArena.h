// Mécaniques d'arène des trois dragons légendaires (DragonAI de Godot ; dossier PvE v1.2 D1-D3, « à brancher côté
// Unreal »), indépendantes d'Unreal. Les patterns viennent du cadre des boss ; ce module ajoute ce qu'ils ne décrivent pas :
//   Varkharys : ombres qui protègent du Zénith, sol brûlant laissé par les rayons (phase 2+).
//   Néragor   : plongée (30 % des dégâts encaissés, jamais invincible), courants qui repoussent, tourbillon qui attire.
//   Tharz'ul  : paratonnerres laissés par la foudre (phase 2+), Jugement (seuls les paratonnerres protègent),
//               charge statique si le héros reste immobile, vent tournant en phase 3.
// Équité : annonce d'au moins 0,9 s, abri toujours atteignable à pied, forces plus faibles que la marche (≤ 2,2 m/s).
#pragma once
#include "VelorneCombat.h"
#include <string>
#include <vector>

namespace velorne {

class DragonArena {
public:
	static constexpr double TelegraphMin = 0.9, MaxPush = 2.2, SafeR = 2.6, HeroWalk = 4.5;
	enum class Kind { None, Varkharys, Neragor, Tharzul };
	static Kind KindOf(const std::string& BossFile);
	struct Marker { Vec2 At; double R = 0, T = 0; bool Safe = false; std::string Name; };   // T : temps avant la frappe (zones) ou restant (abris)
	struct Pending { Vec2 At; double R = 0, T = 0, K = 0; bool Everywhere = false; std::string Name; };
	struct Out { Vec2 Push; std::vector<std::pair<double, std::string>> Hits; std::vector<std::string> Messages; };

	Kind K = Kind::None;
	std::vector<Marker> Safe;      // ombres ou paratonnerres
	std::vector<Pending> Zones;    // frappes annoncées
	std::vector<Marker> Fire;      // sol brûlant (Varkharys)
	bool Submerged = false;
	double PullT = 0; Vec2 PullAt; double WindA = 0, StillT = 0; Vec2 LastHero; bool HasLast = false;
	unsigned Seed = 99u;

	/** Multiplicateur des dégâts reçus par le dragon (plongée de Néragor : 0,3). */
	double DamageTakenMult() const { return Submerged ? 0.3 : 1.0; }
	/** Début d'un pattern du cadre des boss (nom affiché) : déclenche la mécanique d'arène correspondante. */
	void OnPattern(const std::string& Name, int Phase, const Vec2& Hero, const Vec2& Boss, const Vec2& BossDir);
	void OnPatternEnd() { Submerged = false; }
	/** Un pas : forces sur le héros, frappes arrivées à échéance (multiplicateur des dégâts de base, nom). */
	Out Step(double Dt, int Phase, const Vec2& Hero);
	bool IsSafe(const Vec2& P) const;
private:
	double Rnd();
	void AddSafeNear(const Vec2& Hero, int N);
};

} // namespace velorne
