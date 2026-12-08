#include "VelorneHeroHit.h"
#include <algorithm>

namespace velorne {

HeroHitResult ResolveHeroHit(const HeroDefense& h, double dmg, const std::string& color) {
	HeroHitResult o; o.StaminaAfter = h.Stamina; o.ExhaustedAfter = h.Exhausted;
	if (h.Dead) return o;
	if (h.Iframes > 0.0) {
		o.Result = "esquive";
	} else if (h.Guarding && color != "rouge") {
		if (color == "jaune" && h.InParryWindow) {
			o.Result = "parade"; o.AttackerStagger = ParryStagger;
		} else {
			const double taken = dmg * (color == "jaune" ? h.GuardMult : std::max(h.GuardMult, GuardMultBlue));
			const double cost = dmg * GuardStamina;
			if (!h.Exhausted && h.Stamina >= cost) {   // StaminaComponent.spend
				o.StaminaAfter = h.Stamina - cost; if (o.StaminaAfter <= 0.0) o.ExhaustedAfter = true;
				o.Result = "garde"; o.Dmg = taken;
			} else {
				o.Result = "garde_brisee"; o.Dmg = dmg * 0.8; o.StaminaAfter = 0.0; o.ExhaustedAfter = true; o.StunApplied = GuardBreakStun;
			}
		}
	} else {
		o.Dmg = dmg;
	}
	if (o.Dmg > 0.0) o.Dmg *= h.DamageTakenMult;
	return o;
}

} // namespace velorne
