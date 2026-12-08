#include "VelorneSpin.h"

namespace velorne {

const char* SpinRules::TierName(int tier) {
	switch (tier) { case 1: return "Commune"; case 2: return "Inhabituelle"; case 3: return "Rare"; case 4: return "\xC3\x89pique"; case 5: return "L\xC3\xA9gendaire"; default: return "?"; }   // UTF-8 explicite
}

bool SpinRules::IsCanon() const {
	static const int Canon[6] = {0, 5, 25, 35, 25, 10};
	for (int k = 1; k <= 5; ++k) if (Rates[k] != Canon[k]) return false;
	return PityAt == 5 && PityMinTier == 4 && DoubleMagicRate > 0.004999 && DoubleMagicRate < 0.005001;
}

int SpinRules::RollTier(IRandom& rng, int minTier) const {
	int tot = 0;
	for (int k = minTier; k <= 5; ++k) tot += Rates[k];
	double x = rng.Next01() * tot;
	for (int k = minTier; k <= 5; ++k) { x -= Rates[k]; if (x < 0.0) return k; }
	return 5;
}

SpinResult SpinRules::Spin(IRandom& rng, int since) const {
	SpinResult r;
	r.Tier = RollTier(rng);
	if (r.Tier < PityMinTier && since + 1 >= PityAt) { r.Tier = RollTier(rng, PityMinTier); r.Forced = true; }
	r.Double = rng.Next01() < DoubleMagicRate;
	r.Tier2 = r.Double ? RollTier(rng) : 0;
	const bool good = r.Tier >= PityMinTier || r.Tier2 >= PityMinTier;
	r.Since = good ? 0 : since + 1;
	return r;
}

} // namespace velorne
