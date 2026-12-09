// Animaux de Brumeval : enclos, étang, fuite des oiseaux, chat qui suit, chien du garde, renard de nuit.
#include "../Velorne/Source/Velorne/Core/VelorneBruAnimals.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)

int main()
{
	Json D; std::string Err;
	if (!Json::ParseFile("../Velorne/Content/Data/monde/brumeval_vie.json", D, &Err)) { std::printf("JSON : %s\n", Err.c_str()); return 1; }
	BruAnimals A; A.Setup(D);
	int Poules = 0, Moutons = 0, Canards = 0, Oiseaux = 0;
	for (const Critter& C : A.C) { Poules += C.Kind == "poule"; Moutons += C.Kind == "mouton"; Canards += C.Kind == "canard"; Oiseaux += C.Kind == "oiseau"; }
	CHECK(A.C.size() == 25 && Poules == 6 && Moutons == 5 && Canards == 3 && Oiseaux == 7, "6 poules, 5 moutons, 3 canards, 7 oiseaux, cheval, chat, chien, renard");
	CHECK(A.Find("mousse") && A.Find("pataud") && A.Find("renard"), "chat, chien et renard identifiés");
	const Critter* Cat0 = A.Find("mousse");
	CHECK(std::hypot(Cat0->Lx - Cat0->HomeX, Cat0->Lz - Cat0->HomeZ) < 1e-9 && std::fabs(Cat0->HomeX + 6.42) < 0.05 && std::fabs(Cat0->HomeZ + 6.94) < 0.05, "le chat commence devant l'auberge");

	BruView V; V.Px = 60; V.Pz = 60; V.Hour = 12; V.Walkable = [](double, double) { return true; };
	for (int I = 0; I < 60 * 120; ++I) A.Update(1.0 / 60.0, V);   // 2 minutes de jeu, héros loin
	bool Dedans = true; double MinX = 1e9, MaxX = -1e9;
	for (const Critter& C : A.C)
	{
		if (C.Beh == "peck" || C.Beh == "graze") Dedans = Dedans && C.Lx >= C.Ax0 - 0.01 && C.Lx <= C.Ax1 + 0.01 && C.Lz >= C.Az0 - 0.01 && C.Lz <= C.Az1 + 0.01;
		if (C.Beh == "duck") { MinX = std::min(MinX, C.Lx); MaxX = std::max(MaxX, C.Lx); }
	}
	CHECK(Dedans, "poules et moutons restent dans leur enclos");
	CHECK(MinX > -13 - 4.0 && MaxX < -13 + 4.0, "les canards tournent sur l'étang");
	const Critter* Fox = A.Find("renard"); CHECK(!Fox->Visible, "pas de renard en plein jour");

	{	BruAnimals B; B.Setup(D);
		const Critter& O = B.C[static_cast<size_t>(std::find_if(B.C.begin(), B.C.end(), [](const Critter& C) { return C.Kind == "oiseau"; }) - B.C.begin())];
		BruView W; W.Px = O.Lx + 1.0; W.Pz = O.Lz; W.Hour = 12; B.Update(0.1, W);
		CHECK(O.State == "fly", "l'oiseau s'envole quand on s'approche");
		W.Px = 200; W.Pz = 200;
		for (int I = 0; I < 60 * 40; ++I) B.Update(1.0 / 60.0, W);
		CHECK(O.State == "idle" && O.Fly == 0.0 && std::hypot(O.Lx - O.Hx, O.Lz - O.Hz) < 1.0, "puis il revient se poser"); }

	{	BruAnimals B; B.Setup(D); Critter* Cat = B.Find("mousse");
		BruView W; W.Hour = 12; W.Px = Cat->Lx + 0.5; W.Pz = Cat->Lz; W.HeroFace = 0.0;
		CHECK(B.PetCat(W.Px, W.Pz) && Cat->Follow > 44, "on caresse le chat : il suit 45 s");
		W.Px += 10; W.Pz += 10;
		for (int I = 0; I < 60 * 10; ++I) B.Update(1.0 / 60.0, W);
		CHECK(std::hypot(Cat->Lx - W.Px, Cat->Lz - W.Pz) < 2.5, "le chat rejoint le héros");
		for (int I = 0; I < 60 * 60; ++I) B.Update(1.0 / 60.0, W);
		CHECK(std::hypot(Cat->Lx - Cat->HomeX, Cat->Lz - Cat->HomeZ) < 0.5, "puis rentre à l'auberge de jour");
		BruAnimals L; L.Setup(D); CHECK(!L.PetCat(0, 0), "trop loin pour caresser le chat"); }

	{	BruAnimals B; B.Setup(D); Critter* Dog = B.Find("pataud");
		BruView W; W.Hour = 12; W.Px = 100; W.Pz = 100; W.HasGuard = true; W.Gx = 10; W.Gz = 10; W.Gf = 0;
		for (int I = 0; I < 60 * 20; ++I) B.Update(1.0 / 60.0, W);
		CHECK(std::hypot(Dog->Lx - (10 + 0.6), Dog->Lz - (10 - 1.3)) < 0.6, "le chien suit Hugues");
		W.GuardShown = false; B.Update(0.1, W); CHECK(!Dog->Visible, "chien caché avec son maître"); }

	{	BruAnimals B; B.Setup(D); Critter* F = B.Find("renard");
		BruView W; W.Hour = 23; W.Px = 39; W.Pz = 3;
		B.Update(0.1, W); CHECK(F->Visible, "le renard sort la nuit");
		for (int I = 0; I < 60 * 60 && !B.FoxVanished; ++I) { W.Px = F->Lx; W.Pz = F->Lz + 3.0; B.Update(1.0 / 60.0, W); }
		CHECK(B.FoxVanished && !F->Visible, "suivi de près, il mène à la souche puis disparaît");
		BruAnimals N; N.Setup(D); BruView X; X.Hour = 23; X.FoxFound = true; N.Update(0.1, X); CHECK(!N.Find("renard")->Visible, "plus de renard une fois le secret trouvé");
		BruAnimals M; M.Setup(D); BruView Y; Y.Hour = 23; Y.Px = 300; Y.Pz = 300;
		for (int I = 0; I < 60 * 60; ++I) M.Update(1.0 / 60.0, Y);
		CHECK(!M.FoxVanished && M.Find("renard")->Visible, "sans témoin, il attend au premier point"); }
	std::printf("animaux : %d ok, %d échec\n", ok, ko);
	return ko ? 1 : 0;
}
