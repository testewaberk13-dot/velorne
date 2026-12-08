// Règles du Magic Spin (canon, intouchables) : taux 5/25/35/25/10, garantie Épique au 5e tirage, double magie 0,5 %.
// Équivalent exact de godot/scripts/data/spin_rules.gd (lui-même repris de js/magic.js).
#pragma once
#include "VelorneRandom.h"

namespace velorne {

struct SpinResult { int Tier = 1; bool Forced = false; bool Double = false; int Tier2 = 0; int Since = 0; };

struct SpinRules {
	int Rates[6] = {0, 5, 25, 35, 25, 10};   // indice = rareté 1..5
	int PityAt = 5;
	int PityMinTier = 4;
	double DoubleMagicRate = 0.005;

	static const char* TierName(int tier);
	bool IsCanon() const;
	int RollTier(IRandom& rng, int minTier = 1) const;
	SpinResult Spin(IRandom& rng, int since) const;
};

} // namespace velorne
