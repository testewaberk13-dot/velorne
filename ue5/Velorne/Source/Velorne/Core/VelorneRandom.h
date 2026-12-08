// Vélorne — règles de jeu indépendantes d'Unreal (compilées et testées hors moteur, puis dans le module Unreal).
// Source de hasard injectable : les tests rejouent exactement la suite de tirages produite par Godot.
#pragma once
#include <cstdint>
#include <vector>

namespace velorne {

struct IRandom {
	virtual ~IRandom() = default;
	virtual double Next01() = 0;   // [0, 1[
};

// Rejoue une suite fixée (tests d'équivalence).
struct SequenceRandom final : IRandom {
	std::vector<double> Values; size_t Index = 0;
	explicit SequenceRandom(std::vector<double> v) : Values(static_cast<std::vector<double>&&>(v)) {}
	double Next01() override { return Index < Values.size() ? Values[Index++] : 0.0; }
};

// Valeur fixe (équivalent de CombatWorld.fixed_random).
struct FixedRandom final : IRandom {
	double Value; explicit FixedRandom(double v) : Value(v) {}
	double Next01() override { return Value; }
};

// Générateur par défaut pour le jeu (xorshift64*, déterministe à graine égale).
struct XorShiftRandom final : IRandom {
	uint64_t State;
	explicit XorShiftRandom(uint64_t seed = 0x9E3779B97F4A7C15ull) : State(seed ? seed : 1) {}
	double Next01() override {
		State ^= State >> 12; State ^= State << 25; State ^= State >> 27;
		return static_cast<double>((State * 2685821657736338717ull) >> 11) * (1.0 / 9007199254740992.0);
	}
};

} // namespace velorne
