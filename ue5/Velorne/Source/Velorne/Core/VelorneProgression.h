// Progression du personnage (référence de progression V1.0 + partie 2, annexe v0.7 ; validée par le créateur le 09/12/2026),
// indépendante d'Unreal : niveau 1 à 200, XP = 100 × L^1,25 par niveau (surplus conservé), 1 point d'attribut par niveau,
// cinq attributs (Force, Magie, Intelligence, Vitalité, Agilité), rendements décroissants 100/65/40/20 %, statistiques dérivées.
// Les points de compétence sont séparés ; leur rythme d'obtention n'est pas encore défini (aucun n'est accordé).
#pragma once
#include <array>
#include <string>
#include "VelorneJson.h"

namespace velorne {

enum class Attr { Force = 0, Magie, Intelligence, Vitalite, Agilite };

struct Progression {
	static constexpr int MaxLevel = 200, BaseAttr = 10, MaxInvest = 199;
	static constexpr double BaseHp = 600, BaseStamina = 100, BaseMana = 100, BaseLevitation = 100;
	static constexpr int Version = 1;

	int Level = 1;
	long long XpInLevel = 0;            // XP accumulée vers le niveau suivant
	long long TotalXp = 0;              // XP totale reçue (affichage, statistiques)
	int AttrPoints = 0;                 // points d'attribut non dépensés (ils ne disparaissent pas)
	int SkillPoints = 0;                // séparés des points d'attribut ; rythme à définir par le créateur
	std::array<int, 5> Invested{};      // points investis par attribut

	static long long XpToNext(int Level);                // round(100 × L^1,25) ; 0 au niveau 200
	/** Ajoute l'XP, passe autant de niveaux que nécessaire (1 point par niveau), conserve le surplus. Renvoie les niveaux gagnés. */
	int AddXp(long long Xp);
	/** Dépense un point d'attribut. Faux si aucun point ou attribut déjà à 199 points investis. */
	bool Invest(Attr A);
	/** Réinitialisation : rend tous les points investis, sans en créer (conditions d'accès à arbitrer). */
	void ResetAttributes();
	int Value(Attr A) const { return BaseAttr + Invested[static_cast<size_t>(A)]; }   // valeur affichée (base 10 + investis)

	/** Valeur effective B(P) d'un nombre de points investis : 50 à 100 %, 50 à 65 %, 50 à 40 %, reste à 20 %. */
	static double Effective(int Points);
	double B(Attr A) const { return Effective(Invested[static_cast<size_t>(A)]); }

	// statistiques dérivées (calculées, jamais sauvegardées)
	double MaxHp() const { return BaseHp + B(Attr::Vitalite) * 8.0; }
	double MaxStamina() const { return BaseStamina + B(Attr::Vitalite) * 1.5; }
	double MaxMana() const { return BaseMana + B(Attr::Intelligence) * 1.5; }
	double MaxLevitation() const { return BaseLevitation + B(Attr::Intelligence) * 1.0; }
	double PhysBonus() const { return B(Attr::Force) * 0.0035; }            // +0,35 % par point effectif
	double MagBonus() const { return B(Attr::Magie) * 0.0035; }
	double SpeedBonus() const { return B(Attr::Agilite) * 0.0008; }          // +0,08 % de vitesse par point effectif
	double DodgeCostReduction() const;                                       // 0,15 %/pt, plafond 20 %
	double ParryBonus() const;                                               // 0,03 %/pt, plafond 5 %
	/** Affinité Force d'un style d'arme (annexe v0.8 : épée 0,85, lance 0,75, katana et faux 0,70, arc 0,55, dagues 0,45). */
	static double ForceAffinity(const std::string& StyleId);

	static const char* Name(Attr A);
	/** Aperçu avant investissement (une ligne par effet : avant → après). */
	std::string Preview(Attr A) const;
	Json ToJson() const;
	void FromJson(const Json& J);
	/** Ancienne sauvegarde (niveau = 1 + XP / 100) : le niveau atteint est gardé, l'XP du niveau convertie au prorata, points accordés. */
	static Progression FromLegacyXp(long long OldXp);
};

} // namespace velorne
