#include "VelorneHeroHit.h"
#include <algorithm>

namespace velorne {

HeroHitResult ResolveHeroHit(const HeroDefense& h, double dmg, const std::string& color) {
	HeroHitResult o; o.StaminaAfter = h.Stamina; o.ExhaustedAfter = h.Exhausted;
	if (h.Dead) return o;
	if (h.Iframes > 0.0) {
		o.Result = "esquive";
	} else if (h.Guarding && color != "rouge") {
		o.StabilityAfter = h.Stability;
		const bool CanPayPerfect = !h.Exhausted && h.Stamina >= h.ParryCostPerfect;
		const bool CanPayNormal = !h.Exhausted && h.Stamina >= h.ParryCostNormal;
		if (color == "jaune" && h.InParryWindow && CanPayPerfect) {
			o.Result = "parade"; o.AttackerStagger = ParryStagger;
			if (h.ParryCostPerfect > 0.0) { o.StaminaAfter = h.Stamina - h.ParryCostPerfect; if (o.StaminaAfter <= 0.0) o.ExhaustedAfter = true; }
		} else if (color == "jaune" && h.InNormalParryWindow && CanPayNormal && (!h.ShieldMode || h.Stability > dmg * DeviationPressure)) {
			if (h.ShieldMode) { o.Result = "deviation"; o.AttackerStagger = DeviationStagger; o.StabilityAfter = h.Stability - dmg * DeviationPressure; }
			else { o.Result = "parade_normale"; o.AttackerStagger = NormalParryStagger; o.Dmg = dmg * h.GuardMult * 0.5; }
			o.StaminaAfter = h.Stamina - h.ParryCostNormal; if (o.StaminaAfter <= 0.0) o.ExhaustedAfter = true;
		} else if (h.ShieldMode) {
			// défense active : le bouclier absorbe selon sa catégorie, la stabilité encaisse la pression
			const double taken = dmg * (color == "jaune" ? h.GuardMult : std::max(h.GuardMult, ShieldBlueMin));
			const double pressure = dmg * (color == "jaune" ? 1.0 : ShieldBluePressure);
			if (h.Stability > pressure) { o.Result = "garde"; o.Dmg = taken; o.StabilityAfter = h.Stability - pressure; }
			else { o.Result = "garde_brisee"; o.Dmg = dmg * 0.5; o.StabilityAfter = 0.0; o.StunApplied = GuardBreakStun; }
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
