#include "VelornePack.h"
#include <algorithm>

namespace velorne {

const std::vector<AlphaDef>& AlphaDefs()
{
	static const std::vector<AlphaDef> T = {
		{"gorrak", "Gorrak le Hurle-Pierre", "monts", "loup_vent", "ogre_fer", "hurlement", "trophee_gorrak", "hid_lance_gardienne", "Briseur de meute", 5, false,
			{"morsure", "bond", "hurlement", "coup_de_roche", "charge"}, 220, 270},
		{"mere_grisebrume", "Mère Grisebrume", "marais", "lezard_marais", "gelee_toxique", "cri", "glande_grisebrume", "", "Fléau des marais", 6, false,
			{"langue", "crachat", "saut", "appel", "ecrasement"}, 30, 125},
		{"taupe_fer", "Chef Taupe-Fer", "mines", "chauve_mithral", "golem_mithral", "vibration", "griffe_taupe_fer", "", "Maître des galeries", 5, false,
			{"fouissement", "griffes", "eboulement", "appel", "charge"}, 0, 0},
		{"cerf_cendre", "Grand Cerf Cendré", "brumeval", "loup_corrompu", "wolf_brute", "brame", "bois_cendre", "", "Chasseur du cerf", 4, false,
			{"cornes", "piétinement", "brame", "charge", "ruade"}, 14, 40},
		{"roi_recifs", "Roi des Récifs", "cote", "serpent_mer", "crabe_geant", "vibration", "dent_roi_recifs", "", "Roi déchu des récifs", 5, true,
			{"encerclement", "charge_du_fond", "morsure", "vibration", "coup_de_queue"}, 0, 0},
	};
	return T;
}

const AlphaDef* FindAlpha(const std::string& Id)
{
	for (const AlphaDef& A : AlphaDefs()) if (A.Id == Id) return &A;
	return nullptr;
}

std::string PackState::NextAttack(IRandom& R)
{
	std::vector<std::string> Pool = D->Attacks;
	if (Phase == 1 && Pool.size() > 4) Pool.resize(4);
	if (Last.size() >= 2 && Last[Last.size() - 1] == Last[Last.size() - 2])
		Pool.erase(std::remove(Pool.begin(), Pool.end(), Last.back()), Pool.end());
	size_t I = static_cast<size_t>(R.Next01() * static_cast<double>(Pool.size()));
	if (I >= Pool.size()) I = Pool.size() - 1;
	const std::string A = Pool[I];
	Last.push_back(A);
	if (Last.size() > 6) Last.erase(Last.begin());
	return A;
}

double PackState::AuraBonus(double Dist) const
{
	if (!Alive) return 0.0;
	return std::clamp(1.0 - Dist / AuraR, 0.0, 1.0) * 0.3;
}

PackState::Out PackState::Step(double Dt, double HeroDist, bool HeroSafe, int AliveMembers, int Lost, bool TargetBelowHalf)
{
	Out O;
	if (!Alive) return O;
	if (TargetBelowHalf && Phase == 1) { Phase = 2; O.Phase2 = true; }
	if (SignalT > 0.0)
	{
		SignalT -= Dt;
		if (SignalT <= 0.0 && Reinforcements > 0)
		{
			O.Spawn = std::min(2, std::max(0, Lost)); --Reinforcements;
			Order = O.Order = "RENFORTS"; return O;
		}
	}
	if (HeroSafe) Order = "RETRAITE";
	else if (AliveMembers >= 3 && HeroDist < 12.0) Order = "ENCERCLER";
	else if (AliveMembers > 0 && HeroDist < 6.0) Order = "CHARGER";
	O.Order = Order;
	return O;
}

} // namespace velorne
