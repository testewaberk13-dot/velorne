// Mines explorables (MineLevel, MiningNode et MineManager de Godot, P10), indépendantes d'Unreal : plan des salles
// (3 niveaux de 4 × 3 salles), liaisons, gabarits, filons, parois fissurées, étais, lampes, leviers, huile, éboulement.
// Mètres du monde du jeu. Le décor et la physique sont construits côté Unreal à partir de ce plan.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

struct V3 { double X = 0, Y = 0, Z = 0; };
struct MineDef { std::string Id, Name, Refuge, Signature, Alpha, Hidden, Enemy, Danger; std::vector<std::string> Res; };
const std::vector<MineDef>& MineDefs();
const MineDef* FindMine(const std::string& Id);

struct MineRoom { int C = 0, R = 0, L = 0; std::string Tpl; V3 Center; std::vector<int> Links; int Dark = 2; };
struct MineLink { int A = 0, B = 0; std::string Kind; };
struct MiningNode {
	std::string Id; V3 At; int ToolLevel = 1, HitsToMine = 3, RespawnDays = 3, Hits = 0, DepletedDay = -1; bool Depleted = false; std::vector<std::string> Drops;
	/** Un coup : renvoie vrai quand le filon est épuisé (les objets tombent). */
	bool Hit(int Tool, int Day) { if (Depleted || Tool < ToolLevel) return false; if (++Hits >= HitsToMine) { Depleted = true; DepletedDay = Day; return true; } return false; }
	void OnDay(int Day) { if (Depleted && RespawnDays > 0 && Day - DepletedDay >= RespawnDays) { Depleted = false; Hits = 0; } }
};
struct MineCracked { std::string Id; V3 At; bool Broken = false; };
struct MineProp { std::string Id; V3 At; bool Broken = false, Repaired = false; };
struct MineLamp { std::string Id; V3 At; bool Lit = false; int Room = 0; };

class MineLevel {
public:
	static constexpr double Room = 12.0, Depth = -60.0, LevelH = 10.0;
	static constexpr int Cols = 4, Rows = 3, Levels = 3;
	std::string Id;
	V3 Origin;
	std::vector<MineRoom> Rooms;     // ordre d'insertion de Godot : niveau, ligne, colonne
	std::vector<MineLink> Links;
	std::vector<MiningNode> Nodes;
	std::vector<MineCracked> Cracked;
	std::vector<MineProp> Props;
	std::vector<MineLamp> Lamps;
	double Oil = 100, Torch = 0;
	bool AssistVision = false, RailsOn = false;
	double ElevY = 0; double ElevDir = 1;
	struct Rockfall { bool Active = false; V3 At; double T = 0; } Fall;
	std::vector<int> LeverSeq; std::vector<int> LeverOrder{2, 0, 1};

	void Build(const std::string& MineId, double SurfaceX, double SurfaceZ);
	static int Index(int C, int R, int L) { return L * (Rows * Cols) + R * Cols + C; }
	const MineRoom& At(int C, int R, int L) const { return Rooms[static_cast<size_t>(Index(C, R, L))]; }
	V3 RoomCenter(int C, int R, int L) const { return {Origin.X + C * Room, Origin.Y - L * LevelH, Origin.Z + R * Room}; }
	int ReachableFromEntry() const;
	int PathsEntryToBottom() const;

	struct Result { bool Ok = false; std::vector<std::string> Messages; std::string OpenAccess; };
	Result StartRockfall(const V3& At);
	Result BreakWall(const std::string& WallId, const std::string& Tool);
	bool RepairProp(const std::string& PropId);
	bool LightLamp(const std::string& LampId);
	/** Obscurité de la salle (0 à 3) diminuée par la lumière portée, les lampes allumées et l'assistance. */
	int DarknessAt(int RoomIndex) const;
	Result Lever(int I);
	Result ActivateRails() { RailsOn = true; return {true, {"Le circuit ferroviaire est réactivé."}, ""}; }
	void RefillOil() { Oil = 100; }
	/** Un pas : huile, ascenseur, éboulement. HeroDistToFall : distance du héros au point de chute (m). Renvoie les dégâts au héros. */
	double Step(double Dt, bool InMine, double HeroDistToFall);
	Json ToJson() const;
	void FromJson(const Json& J);
private:
	void Link(int A, int B, const std::string& Kind);
	bool HasLink(int A, int B) const;
};

} // namespace velorne
