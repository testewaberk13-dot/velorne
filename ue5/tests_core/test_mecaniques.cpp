// Mécaniques de zone (12/12/2026) : froid, chaleur, courants, marées, montures, mirages, alternance Lumière/Ombre.
#include "../Velorne/Source/Velorne/Core/VelorneMecaniques.h"
#include <cstdio>
using namespace velorne;
static int verifs = 0, echecs = 0;
#define VERIF(c, ...) do { ++verifs; if (!(c)) { ++echecs; std::printf("ÉCHEC l.%d : ", __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)
int main() {
	Mecaniques M; VERIF(M.LoadFile("../Velorne/Content/Data/fiches/mecaniques.json"), "chargement");
	VERIF(M.Zones.size() == 6 && M.Abris.size() == 9, "zones/abris (%zu,%zu)", M.Zones.size(), M.Abris.size());
	// alternance : 240 s de lumière, 240 s d'ombre, périodique
	VERIF(M.Lumiere(0) && M.Lumiere(239) && !M.Lumiere(240) && !M.Lumiere(479) && M.Lumiere(480) && M.Lumiere(480 * 7 + 10), "alternance périodique");
	const MecEffets L = M.Evaluer(240, 540, 10, false, "confins"), O = M.Evaluer(240, 540, 300, false, "confins");
	VERIF(L.Lumiere && L.RegenPvPs == 1.0 && L.DegatsSubis == 1.0 && !O.Lumiere && O.DegatsSubis > 1.0 && O.DegatsInfliges < 1.0, "règles de combat lumière/ombre");
	VERIF(M.Evaluer(240, 540, 300, false, "foret").DegatsSubis == 1.0, "hors Confins : pas d'alternance");
	// froid : actif en zone neige, annulé par un abri
	VERIF(M.Evaluer(240, 10, 0).Froid && M.Evaluer(240, 10, 0).EnduranceDrainPs > 0, "froid en zone neige");
	VERIF(!M.Evaluer(210, 41, 0).Froid && M.Evaluer(210, 41, 0).Abrite, "abri contre le froid");
	VERIF(!M.Evaluer(100, 10, 0).Froid, "pas de froid dans le désert");
	// chaleur : volcan, abri de refroidissement
	VERIF(M.Evaluer(150, 110, 0).Chaleur && M.Evaluer(150, 110, 0).PvPertePs > 0, "chaleur au volcan");
	VERIF(!M.Evaluer(127, 102, 0).Chaleur, "abri de refroidissement");
	// courants : poussée constante, déterministe
	const MecEffets C = M.Evaluer(40, 390, 0); VERIF(C.Courant && C.PousseX > 0 && C.PousseY < 0, "courant nord de l'archipel");
	VERIF(M.Evaluer(40, 390, 123).PousseX == C.PousseX, "courant constant dans le temps");
	// marées : 0..1, périodique, basse en 3/4 de période
	VERIF(M.Maree(0) > 0.49 && M.Maree(0) < 0.51 && M.Maree(180) > 0.99 && M.MareeBasse(540) && !M.MareeBasse(180) && std::abs(M.Maree(100) - M.Maree(820)) < 1e-9, "marées");
	// montures : vitesse x1,6 en plaine, refusée au marais et au temple
	VERIF(M.Evaluer(120, 170, 0, true).VitesseMult == 1.6 && M.Evaluer(120, 170, 0, false).VitesseMult == 1.0, "monture en plaine");
	VERIF(M.Evaluer(40, 100, 0, true).VitesseMult == 1.0 && !M.MontureAutorisee(240, 450), "monture refusée au marais / au temple");
	// mirages : actifs en journée, révélés de près
	VERIF(M.MirageActif(12) && !M.MirageActif(20) && M.MirageReel(3) && !M.MirageReel(10), "mirages");
	std::printf("%d vérifications, %d échecs\n", verifs, echecs);
	return echecs ? 1 : 0;
}
