// Commandes : valeurs par défaut, remappage, conflits, contextes sol / vol, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneBindings.h"
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main()
{
	Bindings B;
	CHECK(B.Primary("saut", 0) == "SpaceBar" && B.Primary("saut", 1) == "Gamepad_FaceButton_Bottom" && B.Keys("avancer", 0).size() == 3, "valeurs par défaut du jeu");
	CHECK(B.Primary("monter", 0) == "SpaceBar", "monter et sauter partagent l'espace (sol / vol)");
	CHECK(B.Rebind("saut", 0, "J") == "Grappin" && B.Primary("saut", 0) == "J" && B.Primary("grappin", 0) == "SpaceBar", "J pris par le grappin : échange (le grappin reçoit l'espace)");
	CHECK(B.Primary("monter", 0) == "SpaceBar", "l'action de vol garde l'espace");
	CHECK(B.Rebind("saut", 0, "SpaceBar") == "Grappin", "rendre l'espace au saut : l'action de vol n'est pas touchée, le grappin si");
	CHECK(B.Rebind("attaque", 0, "Z") == "Avancer" && B.Primary("avancer", 0) == "W", "Z retiré à Avancer qui garde W et Haut");
	CHECK(B.Rebind("potion", 0, "F1") == "" , "même touche pour la même action : pas de conflit");
	CHECK(B.Rebind("potion", 1, "Gamepad_FaceButton_Top") == "Coup lourd" && B.Primary("lourd", 1).empty(), "manette : le coup lourd perd la touche (la potion n'en avait pas à lui rendre)");
	CHECK(B.Rebind("ecran_sac", 0, "C") == "Fiche du personnage" && B.Primary("ecran_perso", 0) == "U", "écrans : échange entre écrans seulement");
	CHECK(B.Rebind("inconnu", 0, "A").empty() && B.Rebind("saut", 0, "").empty(), "action inconnue ou touche vide : rien");
	Json J = B.ToJson(); Bindings L; L.FromJson(J);
	CHECK(L.Primary("potion", 1) == "Gamepad_FaceButton_Top" && L.Primary("ecran_perso", 0) == "U" && L.Primary("saut", 0) == "SpaceBar", "sauvegarde : aller-retour");
	B.Reset("saut", 0); CHECK(B.Primary("saut", 0) == "SpaceBar", "réinitialiser une action");
	B.ResetAll(); CHECK(B.IsDefault() && B.Primary("attaque", 0) == "LeftMouseButton", "tout réinitialiser");
	Bindings M; Json Bad = Json::MakeObject(); Json Ob = Json::MakeObject(); Json Ar = Json::MakeArray(); Ar.Push("X"); Ob.Set("fantome", Ar); Bad.Set("clavier", Ob); M.FromJson(Bad); CHECK(M.IsDefault(), "action fantôme ignorée");
	std::printf("%d vérifications réussies, %d échecs\n", ok, ko); return ko == 0 ? 0 : 1;
}
