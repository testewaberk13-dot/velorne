// Héros : jauges, esquive, garde, parade, mort et reprise, sauvegarde (équivalent de la Phase 1 Godot).
#include "../Velorne/Source/Velorne/Core/VelorneHero.h"
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
static bool near(double a, double b, double e = 1e-6) { return std::fabs(a - b) < e; }
static void run(HeroState& h, double s) { for (int i = 0; i < int(s * 60 + 0.5); ++i) h.Step(1.0 / 60.0); }

int main() {
	{ HeroState h; auto r = h.ReceiveHit(30, "rouge"); CHECK(r.Result == "touche" && near(h.Health.Value, 70), "touché : 30 dégâts");
	  run(h, 4.9); CHECK(near(h.Health.Value, 70, 0.05), "pas de régénération avant 5 s");
	  run(h, 2.0); CHECK(h.Health.Value > 73 && h.Health.Value < 75, "régénération 2 PV/s après 5 s"); }
	{ HeroState h; CHECK(h.Dodge(), "esquive possible"); CHECK(near(h.Stamina.Value, 75), "esquive : 25 d'endurance (Partie 3 § 13)");
	  auto r = h.ReceiveHit(50, "rouge"); CHECK(r.Result == "esquive" && near(h.Health.Value, 100), "invulnérable pendant l'esquive (même rouge)");
	  CHECK(!h.Dodge(), "recharge de l'esquive"); run(h, 0.4); auto r2 = h.ReceiveHit(10, "bleu"); CHECK(r2.Result == "touche", "invulnérabilité finie après 0,35 s"); }
	{ HeroState h; h.SetGuard(true); auto r = h.ReceiveHit(40, "jaune"); CHECK(r.Result == "parade" && near(h.Health.Value, 100) && r.AttackerStagger > 1.0, "parade dans la fenêtre");
	  run(h, 0.5); auto g = h.ReceiveHit(40, "jaune"); CHECK(g.Result == "garde" && near(h.Health.Value, 88), "garde : 30 % des dégâts");
	  CHECK(near(h.Stamina.Value, 60, 0.5), "parade parfaite −8 puis garde : 0,8 × dégâts d'endurance");
	  auto b = h.ReceiveHit(40, "bleu"); CHECK(b.Result == "garde" && near(h.Health.Value, 88 - 24), "garde contre bleu : 60 %");
	  auto rr = h.ReceiveHit(20, "rouge"); CHECK(rr.Result == "touche", "le rouge ne se garde pas");
	  h.Stamina.Value = 5; auto br = h.ReceiveHit(30, "jaune"); CHECK(br.Result == "garde_brisee" && h.Status.Has("stun") && !h.Guarding, "garde brisée : étourdi");
	  CHECK(!h.CanAct() && !h.Dodge(), "étourdi : ne peut pas esquiver"); }
	{ HeroState h; h.ReceiveHit(150, "rouge"); CHECK(h.Dead() && h.Deaths == 1, "mort");
	  CHECK(h.ReceiveHit(10, "rouge").Dmg == 0 || h.Dead(), "mort : plus de coups");
	  bool back = false; for (int i = 0; i < 179; ++i) back |= h.Step(1.0 / 60.0); CHECK(!back && h.Dead(), "toujours mort avant 3 s");
	  for (int i = 0; i < 3; ++i) { back |= h.Step(1.0 / 60.0); }
	  CHECK(back && near(h.Health.Value, 100) && near(h.Stamina.Value, 100), "reprise après 3 s, jauges pleines"); }
	{ HeroState h; for (int i = 0; i < 60; ++i) h.Stamina.Drain(HeroStamina::CostSprint, 1.0 / 60.0); CHECK(near(h.Stamina.Value, 94, 0.01), "sprint : 6 par seconde (Partie 3 § 13)");
	  h.Stamina.Value = 0.1; h.Stamina.Drain(12, 0.1); CHECK(h.Stamina.Exhausted, "épuisé à 0"); CHECK(!h.Jump(), "épuisé : pas de saut");
	  run(h, 0.8 + 25.0 / 18.0 + 0.1); CHECK(!h.Stamina.Exhausted, "récupéré à 25 %"); }
	{ HeroState h; h.Status.Apply("burn", 2.0); run(h, 2.0); CHECK(near(h.Health.Value, 92, 0.2), "brûlure 4 PV/s pendant 2 s");
	  h.Status.Apply("slow", 1); CHECK(near(h.Status.SpeedMult(), 0.5), "ralenti : moitié"); h.Status.Apply("root", 1); CHECK(near(h.Status.SpeedMult(), 0), "enraciné : immobile"); }
	{ HeroState h; h.Reward(250, 40); h.ReceiveHit(30, "rouge"); h.Stamina.Value = 55;
	  HeroSave s; s.X = 12.5; s.Y = -3; s.Z = 1.2; s.Style = "lance"; s.SelectedSpell = 4; s.Mp = 61; s.Extra.Set("village", Json::MakeObject());
	  Json j = SaveHero(h, s); CHECK(j.Get("key").Str() == "vel_td_save_v1" && near(j.Get("x").ToFloat(), 400) && j.Get("lvl").ToInt() == 2, "format web (courbe V1.0 : 250 XP = niveau 2)");
	  Json back; CHECK(Json::Parse(j.Dump(), back), "relecture JSON");
	  HeroState h2; HeroSave s2; CHECK(LoadHero(back, h2, s2), "chargement");
	  CHECK(near(h2.Health.Value, 70) && near(h2.Stamina.Value, 55) && h2.TotalXp() == 250 && h2.Level() == 2 && h2.Prog.AttrPoints == 1 && near(h2.Health.Max, 600) && h2.Gold == 40 && h2.Kills == 1, "jauges et progression rechargées");
	  CHECK(near(s2.X, 12.5) && near(s2.Y, -3) && near(s2.Z, 1.2) && s2.Style == "lance" && s2.SelectedSpell == 4 && near(s2.Mp, 61), "position, arme, sort, mana");
	  CHECK(s2.Extra.Has("village"), "données des autres systèmes conservées");
	  Json bad = Json::MakeObject(); bad.Set("key", "autre"); CHECK(!LoadHero(bad, h2, s2), "autre clé refusée"); }
	{ HeroState h; HeroLevitation L; L.Toggle(false, 0, h.Stamina); CHECK(!L.Active() && !L.Message.empty(), "vol : il faut partir du sol");
	  h.Stamina.Value = 20; L.Toggle(true, 0, h.Stamina); CHECK(!L.Active(), "vol : endurance sous 25 % refusée");
	  h.Stamina.Value = 100; L.Toggle(true, 0, h.Stamina); CHECK(L.St == HeroLevitation::State::Takeoff, "décollage");
	  double z = 0; for (int i = 0; i < 60; ++i) { z += L.VerticalVelocity(1.0 / 60.0, z, z, false, false, false, h.Stamina) / 60.0; }
	  CHECK(L.St == HeroLevitation::State::Hover && z > 1.5 && z < 2.3, "vol stationnaire vers 2 m");
	  for (int i = 0; i < 300; ++i) { z += L.VerticalVelocity(1.0 / 60.0, z, z, false, true, false, h.Stamina) / 60.0; }
	  CHECK(z <= 7.2 && z > 6.5, "plafond à 7 m");
	  for (int i = 0; i < 600 && L.St == HeroLevitation::State::Hover; ++i) L.VerticalVelocity(1.0 / 60.0, z, z, false, false, false, h.Stamina);
	  CHECK(L.St == HeroLevitation::State::Glide && h.Stamina.Value <= 0.01, "jauge vide : descente planée");
	  CHECK(L.VerticalVelocity(1.0 / 60.0, z, z, false, false, false, h.Stamina) < 0, "descente planée : chute lente");
	  L.VerticalVelocity(1.0 / 60.0, 0, 0, true, false, false, h.Stamina); CHECK(!L.Active(), "atterrissage");
	  HeroState h2; HeroLevitation L2; L2.Forbidden = true; L2.Toggle(true, 0, h2.Stamina); CHECK(!L2.Active(), "zone interdite au vol"); }
	{ Json old = Json::MakeObject(); old.Set("key", SaveKey); old.Set("xp", 1050); old.Set("hp", 50); old.Set("sta", 100);
	  HeroState h3; HeroSave s3; CHECK(LoadHero(old, h3, s3), "ancienne sauvegarde lisible");
	  CHECK(h3.Level() == 11 && h3.Prog.AttrPoints == 10 && near(h3.Health.Max, 600) && near(h3.Health.Value, 300), "ancienne sauvegarde : niveau 11 gardé, 10 points, PV à la même proportion"); }
	{ HeroState h4; h4.Prog.AttrPoints = 199; for (int i = 0; i < 199; ++i) h4.Prog.Invest(Attr::Agilite); h4.ApplyProgression(true);
	  const double before = h4.Stamina.Value; CHECK(h4.Dodge(1.0) && near(before - h4.Stamina.Value, 25 * (1 - 0.16845)), "Agilité : esquive moins chère"); }
	{ HeroState h5; h5.Prog.AttrPoints = 10; for (int i = 0; i < 10; ++i) h5.Prog.Invest(Attr::Vitalite); h5.ApplyProgression(true);
	  CHECK(near(h5.Health.Max, 680) && near(h5.Health.Value, 680) && near(h5.Stamina.Max, 115) && near(h5.Lev.Max, 100), "Vitalité : PV et endurance recalculés"); }
	// Arsenal V1 : parade de précision à trois résultats, parade ratée, bouclier et stabilité
	{ HeroState h; h.ParryWindow = 0.12; h.ParryNormalWindow = 0.25; h.SetGuard(true); run(h, 0.18);
	  auto n = h.ReceiveHit(40, "jaune"); CHECK(n.Result == "parade_normale" && near(h.Health.Value, 100 - 40 * 0.3 * 0.5) && near(h.Stamina.Value, 88), "parade normale : demi-garde, 12 d'endurance");
	  CHECK(n.AttackerStagger > 0.0 && n.AttackerStagger < 1.0, "parade normale : petit déséquilibre"); }
	{ HeroState h; h.ParryWindow = 0.12; h.ParryNormalWindow = 0.25; h.ParryRecovery = 0.45; h.SetGuard(true); run(h, 0.05); h.SetGuard(false);
	  CHECK(h.ParryLockT > 0.4, "parade dans le vide : récupération 0,45 s"); h.SetGuard(true); CHECK(!h.Guarding, "pas de nouvelle garde pendant la récupération");
	  run(h, 0.5); h.SetGuard(true); CHECK(h.Guarding, "garde à nouveau possible"); }
	{ HeroState h; h.ShieldMode = true; h.StabilityMax = h.Stability = 90; h.GuardMult = 0.3; h.ParryWindow = 0.13; h.ParryNormalWindow = 0.26;
	  h.SetGuard(true); run(h, 0.5); auto g = h.ReceiveHit(40, "jaune");
	  CHECK(g.Result == "garde" && near(h.Health.Value, 88) && near(h.Stamina.Value, 100) && near(h.Stability, 50), "bouclier : bloque 70 %, la stabilité encaisse, pas l'endurance");
	  auto b = h.ReceiveHit(60, "jaune"); CHECK(b.Result == "garde_brisee" && h.Status.Has("stun") && near(h.Stability, 0), "bouclier : stabilité épuisée, garde brisée");
	  HeroState h2; h2.ShieldMode = true; h2.StabilityMax = h2.Stability = 90; h2.ParryWindow = 0.13; h2.ParryNormalWindow = 0.26; h2.SetGuard(true); run(h2, 0.2);
	  auto d = h2.ReceiveHit(40, "jaune"); CHECK(d.Result == "deviation" && d.Dmg == 0 && near(h2.Stability, 78), "bouclier : déviation sans dégâts");
	  h2.Stability = 10; h2.SetGuard(false); run(h2, 2.5); CHECK(h2.Stability > 30, "stabilité récupérée hors impact"); }
	std::printf("test_heros : %d vérifications réussies, %d échecs\n", ok, ko);
	return ko ? 1 : 0;
}
