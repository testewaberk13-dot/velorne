#include "VelorneBindings.h"
#include <algorithm>

namespace velorne {

const std::vector<BindEntry>& Bindings::Defaults()
{
	static const std::vector<BindEntry> D = {
	{"avancer", "Avancer", "Déplacement", {"Z", "W", "Up"}, {}, 0, false},
	{"reculer", "Reculer", "Déplacement", {"S", "Down"}, {}, 0, false},
	{"gauche", "Aller à gauche", "Déplacement", {"Q", "A", "Left"}, {}, 0, false},
	{"droite", "Aller à droite", "Déplacement", {"D", "Right"}, {}, 0, false},
	{"saut", "Sauter", "Déplacement", {"SpaceBar"}, {"Gamepad_FaceButton_Bottom"}, 1, false},
	{"course", "Courir", "Déplacement", {"LeftShift"}, {"Gamepad_LeftThumbstick"}, 0, false},
	{"esquive", "Esquiver", "Déplacement", {"LeftControl"}, {"Gamepad_FaceButton_Right"}, 0, false},
	{"voler", "Voler (lévitation)", "Vol", {"V"}, {"Gamepad_DPad_Up"}, 0, false},
	{"monter", "Monter", "Vol", {"SpaceBar"}, {"Gamepad_FaceButton_Bottom"}, 2, false},
	{"descendre", "Descendre", "Vol", {"C", "X"}, {"Gamepad_DPad_Down"}, 2, false},
	{"attaque", "Attaquer", "Combat", {"LeftMouseButton"}, {"Gamepad_FaceButton_Left"}, 0, false},
	{"lourd", "Coup lourd", "Combat", {"R"}, {"Gamepad_FaceButton_Top"}, 0, false},
	{"sort", "Lancer le sort", "Combat", {"E"}, {"Gamepad_RightTrigger"}, 0, false},
	{"garde", "Garde / parade", "Combat", {"F"}, {"Gamepad_LeftShoulder"}, 0, false},
	{"viser", "Viser", "Combat", {"RightMouseButton"}, {"Gamepad_LeftTrigger"}, 0, false},
	{"arme", "Changer d'arme", "Combat", {"T"}, {"Gamepad_RightShoulder"}, 0, false},
	{"verrou", "Verrouiller la cible", "Combat", {"Tab", "MiddleMouseButton"}, {"Gamepad_RightThumbstick"}, 0, false},
	{"technique", "Technique d'arme", "Combat", {"O"}, {}, 0, false},
	{"arsenal", "Menu des armes", "Combat", {"L"}, {}, 0, false},
	{"prise", "Changer de prise", "Combat", {"Y"}, {}, 0, false},
	{"degainage", "Posture de dégainage", "Combat", {"LeftAlt"}, {}, 0, false},
	{"grappin", "Grappin", "Combat", {"J"}, {}, 0, false},
	{"invoquer", "Invoquer", "Magie", {"B"}, {}, 0, false},
	{"capacite", "Capacité d'invocation", "Magie", {"H"}, {}, 0, false},
	{"spin", "Spin magique", "Magie", {"P"}, {}, 0, false},
	{"race", "Capacité de race", "Personnage", {"F6"}, {}, 0, false},
	{"potion", "Potion de soin", "Consommables", {"F1"}, {}, 0, false},
	{"ether", "Éther", "Consommables", {"F2"}, {}, 0, false},
	{"autre_conso", "Tonique, antidote, élixir", "Consommables", {"Home"}, {}, 0, false},
	{"compagnon", "Ordre au compagnon", "Compagnon", {"F7"}, {}, 0, false},
	{"interagir", "Interagir", "Monde", {"G", "Enter"}, {"Gamepad_Special_Left"}, 0, false},
	{"voyage", "Voyager", "Monde", {"M"}, {}, 0, false},
	{"carte", "Carte du monde", "Monde", {"N"}, {}, 0, false},
	{"journal", "Journal de Brumeval", "Monde", {"K"}, {}, 0, false},
	{"attributs", "Attributs", "Monde", {"I"}, {}, 0, false},
	{"sauver", "Sauvegarder", "Système", {"F5"}, {}, 0, false},
	{"charger", "Charger", "Système", {"F9"}, {}, 0, false},
	{"nouvelle", "Nouvelle partie", "Système", {"F8"}, {}, 0, false},
	{"ecran_menu", "Menu", "Écrans", {"Escape"}, {"Gamepad_Special_Right"}, 0, true},
	{"ecran_perso", "Fiche du personnage", "Écrans", {"C"}, {}, 0, true},
	{"ecran_sac", "Inventaire", "Écrans", {"U"}, {}, 0, true},
	{"ecran_magie", "Magies", "Écrans", {"F3"}, {}, 0, true},
	{"ecran_quetes", "Quêtes", "Écrans", {"K"}, {}, 0, true},
	{"ecran_social", "Social et compagnons", "Écrans", {"F4"}, {}, 0, true},
	{"ecran_reglages", "Paramètres", "Écrans", {"F10"}, {}, 0, true}
	};
	return D;
}

const BindEntry* Bindings::Find(const std::string& Id) { for (const BindEntry& E : Defaults()) if (E.Id == Id) return &E; return nullptr; }

const std::vector<std::string>& Bindings::Keys(const std::string& Id, int Dev) const
{
	static const std::vector<std::string> None;
	const int D = Dev ? 1 : 0; const auto It = Over[D].find(Id); if (It != Over[D].end()) return It->second;
	const BindEntry* E = Find(Id); return E ? (D ? E->Pad : E->Kb) : None;
}

static bool Compatible(int A, int B) { return !(A != 0 && B != 0 && A != B); }

std::string Bindings::Rebind(const std::string& Id, int Dev, const std::string& Key)
{
	const int D = Dev ? 1 : 0; const BindEntry* Me = Find(Id); if (!Me || Key.empty()) return "";
	const std::string Old = Primary(Id, D); std::string Hit;
	for (const BindEntry& O : Defaults()) {
		if (O.Id == Id || O.Polled != Me->Polled || !Compatible(O.Context, Me->Context)) continue;
		std::vector<std::string> K = Keys(O.Id, D); auto It = std::find(K.begin(), K.end(), Key); if (It == K.end()) continue;
		K.erase(It); if (K.empty() && !Old.empty()) K.push_back(Old);   // échange
		Over[D][O.Id] = K; Hit = O.Label;
	}
	Over[D][Id] = {Key};
	return Hit;
}

Json Bindings::ToJson() const
{
	Json J = Json::MakeObject();
	for (int D = 0; D < 2; ++D) { Json O = Json::MakeObject(); for (const auto& KV : Over[D]) { Json A = Json::MakeArray(); for (const std::string& K : KV.second) A.Push(K); O.Set(KV.first, A); } J.Set(D ? "manette" : "clavier", O); }
	return J;
}

void Bindings::FromJson(const Json& J)
{
	ResetAll();
	for (int D = 0; D < 2; ++D) for (const auto& KV : J.Get(D ? "manette" : "clavier").Members()) {
		if (!Find(KV.first)) continue;
		std::vector<std::string> K; for (const Json& E : KV.second.Items()) if (!E.AsString().empty()) K.push_back(E.AsString());
		Over[D][KV.first] = K;
	}
}

}   // namespace velorne
