// Chargement progressif du décor : simule la construction image par image sur les 22 vrais fichiers d'instances (30 puis 10 images/s)
// et vérifie que la carte graphique intégrée n'a jamais un pic ingérable.
#include "../Velorne/Source/Velorne/Core/VelorneLoadBudget.h"
#include "../Velorne/Source/Velorne/Core/VelorneRegion.h"
#include "../Velorne/Source/Velorne/Core/VelorneJson.h"
#include <cstdio>
#include <string>
#include <vector>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, ...) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : "); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

struct Sim { int Frames = 0; float TimeEnd = 0; int MaxFrameInst = 0, MaxFrameGroups = 0; long First10 = 0, Total = 0; };

static Sim Run(const RegionData& R, float Dt) {
	Sim S; size_t Next = 0; float Wait = LoadBudget::StartDelay, El = 0, T = 0;
	while (Next < R.Groups.size() && S.Frames < 100000) {
		++S.Frames; T += Dt; El += Dt; Wait -= Dt;
		if (Wait > 0.f) continue;
		const LoadBudget::Pace P = LoadBudget::PaceAt(El); Wait = P.Wait;
		int Made = 0, Inst = 0;
		while (Next < R.Groups.size() && Made < P.Groups) {
			const int N = (int)R.Groups[Next++].Items.size(); const int St = LoadBudget::Stride(N);
			const int Kept = (N + St - 1) / St; Inst += Kept; ++Made;
			CHECK(Kept <= LoadBudget::MaxPerMesh, "instances gardées par maillage <= %d (%d)", LoadBudget::MaxPerMesh, Kept);
			S.Total += Kept; if (T <= 10.f) S.First10 += Kept;
		}
		S.MaxFrameInst = std::max(S.MaxFrameInst, Inst); S.MaxFrameGroups = std::max(S.MaxFrameGroups, Made);
	}
	S.TimeEnd = T; return S;
}

int main() {
	CHECK(LoadBudget::Stride(10) == 1 && LoadBudget::Stride(1500) == 1 && LoadBudget::Stride(1501) == 2 && LoadBudget::Stride(23660) == 16, "pas d'échantillonnage");
	CHECK(LoadBudget::CullFor(20.f, 6000.f) == 1800.f && LoadBudget::CullFor(100.f, 6000.f) == 3500.f && LoadBudget::CullFor(500.f, 6000.f) == 6000.f, "distances de disparition");
	CHECK(LoadBudget::CullFor(20.f, 1000.f) == 1000.f, "jamais plus loin que la distance de la région");
	const LoadBudget::Pace P0 = LoadBudget::PaceAt(0.f), P1 = LoadBudget::PaceAt(40.f);
	CHECK(P0.Groups == 1 && P0.Wait > 0.39f, "début très lent : un groupe toutes les 0,4 s");
	CHECK(P1.Groups == 4 && P1.Wait == 0.f, "après 40 s : plein rythme");
	CHECK(LoadBudget::PaceAt(20.f).Wait < P0.Wait && LoadBudget::PaceAt(20.f).Groups >= P0.Groups, "accélération progressive");
	const char* ids[] = {"aether","archipel","brumeval","citadelle","corrompues","cote","cristal","desert","dragons","fjord","hurlevents","jungle","lave","marais","mines","monts","neige","oasis","ombres","plaines","temple","volcan","confins"};
	const std::string D = "../Velorne/Content/Data/monde/regions/";
	long worst10 = 0; int worstInst = 0; float worstTime = 0; int n = 0;
	for (const char* id : ids) {
		std::string path = D + id + "/instances.json"; if (std::string(id) == "aether") path = D + "aether/instances.json";
		Json ij; if (!Json::ParseFile(path, ij)) { continue; }
		RegionData R; R.LoadInstances(ij); ++n;
		for (float Dt : {1.f / 30.f, 1.f / 10.f}) {
			const Sim S = Run(R, Dt);
			CHECK(S.MaxFrameGroups <= 4, "%s : <= 4 groupes par image (%d)", id, S.MaxFrameGroups);
			CHECK(S.MaxFrameInst <= 4 * LoadBudget::MaxPerMesh, "%s : pic par image borné (%d)", id, S.MaxFrameInst);
			CHECK(S.TimeEnd < 150.f, "%s : chargement terminé en moins de 150 s (%.0f s à %.0f i/s)", id, S.TimeEnd, 1.f / Dt);
			if (Dt > 0.03f && Dt < 0.04f) { worst10 = std::max(worst10, S.First10); worstInst = std::max(worstInst, S.MaxFrameInst); worstTime = std::max(worstTime, S.TimeEnd); }
		}
	}
	CHECK(n >= 22, "régions testées (%d)", n);
	CHECK(worst10 < 9000, "10 premières secondes : moins de 9 000 instances (pire région : %ld)", worst10);
	std::printf("régions %d, pire pic/image %d, pire fin %.0f s, pire 10 s %ld\n", n, worstInst, worstTime, worst10);
	std::printf("chargement : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
