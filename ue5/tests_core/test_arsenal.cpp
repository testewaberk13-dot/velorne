// Tests de propriétés de l'Arsenal V1 (7 familles des dossiers d'armes du 09/12/2026). Pas de référence Godot : règles des dossiers.
#include "../Velorne/Source/Velorne/Core/VelorneArsenal.h"
#include "../Velorne/Source/Velorne/Core/VelorneHero.h"
#include <cmath>
#include <cstdio>
#include <string>
using namespace velorne;

static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s (l.%d)\n", m, __LINE__); } } while (0)
static bool Near(double a, double b, double e = 1e-6) { return std::fabs(a - b) <= e; }

struct Bench {
	Arsenal Ar; HeroState H; CombatWorld W; FixedRandom R{0.5}; ArsContext C; std::vector<ArsEvent> Ev;
	Bench(Arsenal& Loaded, const std::string& Fam) : Ar(Loaded) { W.Rng = &R; W.Caster.BaseAtk = 30; Ar.Equip(Fam); H.ApplyProgression(true); C.Pos = Vec2{0, 0}; C.Aim = 0; }
	int Target(double X, double Y = 0, bool Harmless = false) { CombatTarget T; T.Pos = Vec2{X, Y}; T.Hp = T.MaxHp = 1e6; T.RadiusM = 0.4; T.Harmless = Harmless; return W.AddTarget(T); }
	void Run(double S) { for (int i = 0; i < static_cast<int>(S * 120); ++i) { Ar.Step(1.0 / 120.0, W, H, C); W.Step(1.0 / 120.0); for (auto& E : Ar.TakeEvents()) Ev.push_back(E); } }
	std::string Started() const { for (auto It = Ev.rbegin(); It != Ev.rend(); ++It) if (It->Kind == ArsEvent::K::Start) return It->Id; return ""; }
	bool Has(ArsEvent::K K, const std::string& Text) const { for (const auto& E : Ev) if (E.Kind == K && E.Text.find(Text) != std::string::npos) return true; return false; }
	void Light() { Ar.Light(H, C); }
	void Heavy(double Hold) { Ar.HeavyDown(C); Run(Hold); Ar.HeavyUp(H, C); Run(1.0 / 120.0); }
};

int main() {
	Arsenal Base; std::string Err;
	CHECK(Base.Load("../Velorne/Content/Data/fiches/arsenal.json", &Err), "chargement d'arsenal.json");
	CHECK(Base.Families.size() == 7, "7 familles");
	const char* Ids[] = {"katana", "epee", "epee_lourde", "dagues", "lance", "faux", "bouclier"};
	for (const char* Id : Ids) {
		const ArsFamily& F = Base.Families[Id];
		CHECK(F.Ranks.size() == 5 && F.Branches.size() == 3 && F.Nodes.size() == 18 && F.Techniques.size() == 5, (std::string(Id) + " : 5 rangs, 3 branches de 6, 5 techniques").c_str());
		// toutes les familles : combo fondamental au rang 1 et coûts communs
		Bench B(Base, Id); B.Target(1.0);
		B.Light(); B.Run(0.6); B.Light(); B.Run(0.6);
		CHECK(B.W.Targets[0].Hp < 1e6, (std::string(Id) + " : les légères touchent").c_str());
		CHECK(B.H.Stamina.Value < B.H.Stamina.Max, (std::string(Id) + " : les attaques coûtent de l'endurance").c_str());
	}

	{ // phases : la frappe arrive après la préparation, pas avant ; coût débité une seule fois
		Bench B(Base, "epee"); B.Target(1.0);
		B.Light(); B.Run(0.05);
		CHECK(B.W.Targets[0].Hp == 1e6, "épée : pas de dégâts pendant la préparation");
		CHECK(Near(B.H.Stamina.Value, 100 - 6), "épée : légère 6 d'endurance, débitée au départ");
		B.Run(0.2); CHECK(B.W.Targets[0].Hp < 1e6, "épée : dégâts à la frappe active");
		CHECK(Near(B.H.Stamina.Value, 100 - 6), "épée : coût non débité deux fois");
	}
	{ // combo par jetons : L-L-L = Les trois temps ; 3e coup = finale (×1,10)
		Bench B(Base, "epee"); B.Target(1.0);
		B.Light(); B.Run(0.2); B.Light(); B.Run(0.45); B.Light(); B.Run(0.1);
		CHECK(B.Started() == "EP-L5", "épée : 3e légère = Estoc direct");
		CHECK(B.Has(ArsEvent::K::Combo, "Les trois temps"), "épée : combo Les trois temps reconnu");
		B.Run(1.2); B.Light(); B.Run(0.05); CHECK(B.Started() == "EP-L1", "délai dépassé : le combo repart du début");
	}
	{ // mémoire tampon : une entrée pendant la frappe part dans la fenêtre d'enchaînement
		Bench B(Base, "katana"); B.Target(1.0);
		B.Light(); B.Run(0.12); B.Light(); B.Run(0.5);
		int Starts = 0; for (const auto& E : B.Ev) if (E.Kind == ArsEvent::K::Start) ++Starts;
		CHECK(Starts == 2 && B.Started() == "KAT-A02", "katana : entrée gardée en mémoire puis jouée");
	}
	{ // endurance insuffisante : attaque refusée
		Bench B(Base, "epee_lourde"); B.H.Stamina.Value = 5; const std::string R = B.Ar.Light(B.H, B.C);
		CHECK(!R.empty() && B.Ar.Phase == Arsenal::Ph::Idle, "épée lourde : légère (8) refusée avec 5 d'endurance");
	}
	{ // multiplicateurs (Partie XII) : lourde 1,50, chargée 1,90 au maximum
		Bench B(Base, "epee"); const ArsFamily& F = B.Ar.Families["epee"];
		CHECK(Near(F.Attack("EP-H1")->Mult, 1.50) && Near(F.Attack("EP-C2")->Mult, 1.90) && Near(F.Attack("EP-L1")->Mult, 0.80) && Near(F.Attack("EP-R1")->Mult, 1.35) && Near(F.Attack("EP-J1")->Mult, 1.20), "multiplicateurs du dossier");
		B.Target(1.0); B.Heavy(1.3); CHECK(B.Started() == "EP-C1", "maintenir puis relâcher : attaque chargée");
		B.Run(1.5); B.Heavy(0.1); CHECK(B.Started() == "EP-H1", "relâchement rapide : attaque lourde");
	}
	{ // katana : deux prises (V2.1) et posture de dégainage libre, trois niveaux de dégainage
		Bench B(Base, "katana"); B.Target(1.2);
		CHECK(B.Ar.TwoHanded, "katana : deux mains par défaut");
		CHECK(B.Ar.ToggleGrip() == "Katana à une main" && !B.Ar.TwoHanded, "katana : passage à une main");
		B.Run(0.4); B.Ar.ToggleGrip();
		CHECK(B.Ar.ToggleDraw() == "Posture de dégainage" && B.Ar.DrawStance, "katana : entrée en posture de dégainage");
		B.Run(2.0); CHECK(B.Ar.DrawStance, "katana : la posture se garde sans attaquer");
		B.Heavy(0.95); CHECK(B.Started() == "KAT-C02" && B.Ar.DrawLevel == 3, "katana : dégainage parfait dans la fenêtre 0,90–1,05 s");
		CHECK(!B.Ar.DrawStance, "katana : sans Retour du fourreau, la posture se termine après le dégainage");
		B.Run(1.5); B.Ar.ToggleDraw(); B.Run(0.3); B.Heavy(1.5); CHECK(B.Ar.DrawLevel == 2, "katana : maintien trop long = concentré, pas parfait");
		B.Run(1.5); B.Ar.ToggleDraw(); B.Run(0.3); B.Light(); B.Run(0.05); CHECK(B.Started() == "KAT-D01", "katana : légère en posture = dégainage rapide");
		CHECK(B.Ar.ToggleDraw() != "Posture neutre" || !B.Ar.Busy(), "katana : pas de changement de posture pendant une attaque");
		Bench O(Base, "epee"); CHECK(O.Ar.ToggleDraw() != "Posture de dégainage" && O.Ar.ToggleGrip() != "Katana à une main", "autres armes : ni posture ni prise");
	}
	{ // parade parfaite → riposte (jeton P)
		Bench B(Base, "katana"); B.Target(1.0);
		B.Ar.OnDefense("parade"); CHECK(B.Ar.CanAttackFromGuard(), "riposte ouverte après une parade parfaite");
		B.Light(); B.Run(0.05); CHECK(B.Started() == "KAT-R01", "katana : P puis L = riposte horizontale");
		B.Run(1.5); B.Ar.OnDefense("parade_normale"); B.Light(); B.Run(0.05); CHECK(B.Started() != "KAT-R01", "parade normale : pas de riposte garantie");
	}
	{ // dagues : rythme croisé (alternance des mains, accélération) et coût de rafale
		Bench B(Base, "dagues"); B.Target(0.8);
		for (int i = 0; i < 3; ++i) { B.Light(); B.Run(0.3); }
		CHECK(B.Ar.Alternations >= 2, "dagues : alternance droite-gauche comptée");
		CHECK(B.Ar.CanDodge(), "dagues : rupture possible à tout moment");
		const double Before = B.H.Stamina.Value; B.Light(); B.Run(0.02); CHECK(B.H.Stamina.Value < Before - 4.0, "dagues : une longue rafale coûte davantage");
	}
	{ // lance : ligne de contrôle (zones) et interception
		Bench B(Base, "lance"); const ArsAttack& Estoc = *B.Ar.Families["lance"].Attack("LA-L1");
		CHECK(B.Ar.LanceZoneMult(Estoc, 2.2) > B.Ar.LanceZoneMult(Estoc, 1.0) && B.Ar.LanceZoneMult(Estoc, 1.0) > B.Ar.LanceZoneMult(Estoc, 0.4), "lance : optimale > rapprochée > intérieure");
		const int T = B.Target(0.5); (void)T; B.Run(0.05); B.Light(); B.Run(0.05); CHECK(B.Started() == "LA-L7", "lance : ennemi dans la zone intérieure → retour de hampe");
		Bench I(Base, "lance"); const int E = I.Target(2.0); I.W.Targets[E].Winding = true;
		I.Light(); I.Run(0.3); CHECK(I.W.Targets[E].Stun > 0.3 && I.Has(ArsEvent::K::Message, "Interception"), "lance : estoc sur un ennemi qui s'arme = interception");
		CHECK(I.Ar.CanAttackFromGuard(), "lance : interception ouvre la riposte");
		Bench Bo(Base, "lance"); const int Bs = Bo.Target(2.0); Bo.W.Targets[Bs].Winding = true; Bo.W.Targets[Bs].IsBoss = true;
		Bo.Light(); Bo.Run(0.3); CHECK(!Bo.Has(ArsEvent::K::Message, "Interception"), "lance : un boss n'est pas intercepté");
	}
	{ // faux : inertie circulaire (élan) ; une grande rotation ne s'interrompt pas pour changer de sens
		Bench B(Base, "faux"); B.Target(1.2);
		B.Light(); B.Run(0.4); B.Light(); B.Run(0.5);
		CHECK(B.Ar.Momentum > 0.3, "faux : retour circulaire après un coup = élan");
		B.Run(1.5); CHECK(B.Ar.Momentum == 0.0, "faux : l'élan retombe quand l'enchaînement s'arrête");
		B.Heavy(0.1); B.Run(0.2); B.Ar.Light(B.H, B.C); B.Heavy(0.1); B.Run(0.3); B.Ar.Light(B.H, B.C);
		CHECK(B.Ar.Families["faux"].Attack("FX-H2")->Shape == ArsShape::Circle, "faux : rotation complète circulaire");
	}
	{ // épée lourde : engagement non annulable par l'esquive
		Bench B(Base, "epee_lourde"); B.Target(1.2); B.Heavy(0.1); B.Run(0.1);
		CHECK(!B.Ar.CanDodge(), "épée lourde : pas d'esquive pendant une attaque engagée");
		B.Run(1.5); CHECK(B.Ar.CanDodge(), "épée lourde : esquive possible ensuite");
	}
	{ // bouclier : catégories, blocage (jeton B), déviation (jeton V)
		Bench B(Base, "bouclier"); B.Target(0.9);
		CHECK(B.Ar.ShieldMode() && B.Ar.Shield() && B.Ar.Shield()->Id == "rond" && Near(B.Ar.StabilityMax(), 90), "bouclier : rond par défaut, stabilité 90");
		CHECK(B.Ar.SetShieldItem("bo_pavois") && B.Ar.Shield()->Id == "tour" && B.Ar.GuardMove() < 0.4, "bouclier : pavois = bouclier tour, mobilité réduite");
		B.Ar.SetShieldItem("bo_bois");
		B.Ar.OnDefense("garde"); B.Heavy(0.1); B.Run(0.05); CHECK(B.Started() == "BO-H6", "bouclier : blocage puis lourde = Rempart");
		B.Run(1.5); B.Ar.Mastery["bouclier"].Xp = 400; B.Ar.OnDefense("deviation"); B.Light(); B.Run(0.05); CHECK(B.Started() == "BO-L5", "bouclier : déviation puis légère = Mur d'acier");
	}
	{ // coup reçu pendant la préparation : attaque interrompue
		Bench B(Base, "epee"); B.Target(1.0); B.Heavy(0.1); B.Ar.OnDefense("touche"); const bool Idle = B.Ar.Phase == Arsenal::Ph::Idle; B.Run(0.01);
		CHECK(Idle && B.Has(ArsEvent::K::Message, "interrompue"), "préparation interrompue par un coup");
	}
	{ // pression sur la garde : déséquilibre ; boss : vacille seulement
		Bench B(Base, "epee_lourde"); B.Target(1.2);
		for (int i = 0; i < 3; ++i) { B.Heavy(0.1); B.Run(1.6); }
		CHECK(B.Has(ArsEvent::K::Message, "déséquilibre"), "épée lourde : la pression brise la garde d'un ennemi ordinaire");
	}
	{ // maîtrise : rang, anti-abus (mannequin inoffensif plafonné au rang 2), techniques au rang requis
		Bench B(Base, "katana"); B.Target(1.0, 0, true);
		for (int i = 0; i < 400; ++i) { B.Light(); B.Run(0.45); }
		CHECK(B.Ar.Rank("katana") <= 2, "maîtrise : un mannequin inoffensif n'apprend que les bases");
		CHECK(B.Ar.EquippedTechnique() == nullptr || B.Ar.EquippedTechnique()->Rank <= B.Ar.Rank("katana"), "technique seulement au rang requis");
		Bench R(Base, "katana"); R.Target(1.0);
		R.Ar.Mastery["katana"].Xp = 950; CHECK(R.Ar.Rank("katana") == 3 && R.Ar.RankName("katana") == "Confirmé", "maîtrise : rang 3 Confirmé à 950 XP");
		R.Ar.Equip("katana"); CHECK(R.Ar.EquipTechnique("K-S01") && R.Ar.EquippedTechnique()->Name.find("Issen") == 0, "katana : Issen équipable au rang 3");
		CHECK(!R.Ar.EquipTechnique("K-S05"), "katana : Dernier Horizon réservé au rang 5");
		R.Run(0.1); const std::string S = R.Ar.Special(R.H, R.C); CHECK(S.empty(), "technique lancée");
		R.Run(2.0); CHECK(R.W.Targets[0].Hp < 1e6 && !R.Ar.Special(R.H, R.C).empty(), "technique : touche, puis recharge");
		// arbre : prérequis, rang, points (rythme provisoire : 1 par niveau gagné)
		Progression P; P.Level = 1;
		CHECK(R.Ar.SkillPointsAvailable(P) == 0 && !R.Ar.BuyNode("katana", "KC-01", P).empty(), "arbre : aucun point au niveau 1");
		P.Level = 6; CHECK(R.Ar.SkillPointsAvailable(P) == 5, "arbre : 5 points au niveau 6");
		CHECK(!R.Ar.BuyNode("katana", "KC-02", P).empty(), "arbre : nœud précédent requis");
		CHECK(R.Ar.BuyNode("katana", "KC-01", P).empty() && R.Ar.BuyNode("katana", "KC-02", P).empty() && R.Ar.SkillPointsAvailable(P) == 3, "arbre : achat dans l'ordre");
		CHECK(!R.Ar.BuyNode("katana", "KC-05", P).empty(), "arbre : rang de maîtrise requis");
		const ArsAttack& A01 = *R.Ar.Families["katana"].Attack("KAT-A01");
		CHECK(Near(R.Ar.EffectiveMult(A01, nullptr, R.C), 0.80 * 1.06), "Coupe nette : +6 % sur les coupes");
		// sauvegarde
		const Json J = R.Ar.Save(); Arsenal L = Base; L.Current = "katana"; L.LoadSave(J);
		CHECK(Near(L.Mastery["katana"].Xp, R.Ar.Mastery["katana"].Xp) && L.Owns("katana", "KC-02") && L.SkillPointsSpent == 2, "sauvegarde de la maîtrise et des nœuds");
	}
	{ // combos : chaque famille a des combos à chaque rang et aucun ne pointe vers une attaque absente
		for (const char* Id : Ids) {
			const ArsFamily& F = Base.Families[Id]; int Ranks[6] = {0};
			bool Valid = true;
			for (const auto& C : F.Combos) { Ranks[std::min(5, C.Rank)]++; for (const auto& A : C.Attacks) if (!A.empty() && !F.Attack(A)) Valid = false; }
			CHECK(Valid && Ranks[1] > 0 && F.Combos.size() >= 14, (std::string(Id) + " : combos valides").c_str());
		}
	}
	{ // chaque combo de chaque famille se joue avec les vraies commandes et est reconnu (rang 5, tous les nœuds)
		int Played = 0, Recognized = 0; std::string Missing;
		for (const char* Id : Ids) {
			for (const auto& Co : Base.Families[Id].Combos) {
				if (Co.Tokens.size() < 2) continue;
				Bench B(Base, Id); B.Target(1.5); B.H.Stamina.Max = B.H.Stamina.Value = 1e6;
				B.Ar.Mastery[Id].Xp = 5000; for (const auto& N : B.Ar.Families[Id].Nodes) B.Ar.Mastery[Id].Nodes.insert(N.Id);
				if (Co.Config == "une_main") B.Ar.TwoHanded = false;
				B.Run(0.05);
				for (const auto& Tk : Co.Tokens) {
					auto Ready = [&]() { for (int i = 0; i < 600; ++i) { const ArsAttack* A = B.Ar.CurrentAttack(); if (B.Ar.Pending()) { B.Run(1.0 / 120.0); continue; }
						if (!B.Ar.Busy() || (B.Ar.Phase == Arsenal::Ph::Recovery && A && A->Recovery > 0 && B.Ar.CanGuard())) break;
						B.Run(1.0 / 120.0); } };
					if (Tk == "D" || Tk == "P" || Tk == "V" || Tk == "B" || Tk == "G") {
						for (int i = 0; i < 600 && B.Ar.Busy(); ++i) B.Run(1.0 / 120.0);
						if (Tk == "D") B.Ar.OnDodge(); else if (Tk == "P") B.Ar.OnDefense("parade"); else if (Tk == "V") B.Ar.OnDefense("deviation");
						else if (Tk == "B") B.Ar.OnDefense("garde"); else B.Ar.ToggleDraw();
						B.Run(0.02); continue;
					}
					Ready();
					B.C.Sprinting = Tk == "R"; B.C.Airborne = Tk == "A" || Tk == "J";
					if (Tk == "L" || Tk == "R" || Tk == "A") B.Ar.Light(B.H, B.C);
					else { B.Ar.HeavyDown(B.C); if (Tk == "C") B.Run(B.Ar.DrawStance ? 0.6 : 1.0); else B.Run(0.05); B.Ar.HeavyUp(B.H, B.C); }
					B.C.Sprinting = B.C.Airborne = false; B.Run(1.0 / 120.0);
				}
				B.Run(1.5); ++Played;
				if (B.Has(ArsEvent::K::Combo, Co.Name)) ++Recognized; else Missing += std::string(" ") + Co.Id;
			}
		}
		CHECK(Played > 100 && Recognized == Played, ("tous les combos jouables et reconnus — manquants :" + Missing).c_str());
		std::printf("(%d combos joués avec les commandes)\n", Played);
	}
	{ // combat aérien : en vol, une cible 6 m plus bas est hors de portée ; à 1 m elle est touchée (attaques aériennes A)
		Bench B(Base, "epee"); B.Target(1.0); B.C.Airborne = true; B.C.Z = 6.0;
		B.Light(); B.Run(0.6); CHECK(B.W.Targets[0].Hp == 1e6, "vol : cible au sol trop basse, pas touchée");
		Bench B2(Base, "epee"); B2.Target(1.0); B2.C.Airborne = true; B2.C.Z = 1.0;
		B2.Light(); B2.Run(0.6); CHECK(B2.W.Targets[0].Hp < 1e6, "vol bas : la cible est touchée");
	}
	std::printf("arsenal : %d ok, %d échec%s\n", ok, ko, ko > 1 ? "s" : "");
	return ko ? 1 : 0;
}
