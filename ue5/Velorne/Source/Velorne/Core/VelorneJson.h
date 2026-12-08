// Valeur JSON minimale, indépendante d'Unreal, au comportement des Variants Godot issus de JSON.parse_string
// (tous les nombres sont des réels ; les objets gardent l'ordre d'insertion des clés).
#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace velorne {

class Json {
public:
	enum class Type { Null, Bool, Number, String, Array, Object };

	Json() = default;
	Json(std::nullptr_t) {}
	Json(bool b) : T(Type::Bool), B(b) {}
	Json(double n) : T(Type::Number), N(n) {}
	Json(int n) : T(Type::Number), N(static_cast<double>(n)) {}
	Json(const char* s) : T(Type::String), S(s) {}
	Json(std::string s) : T(Type::String), S(std::move(s)) {}
	static Json MakeArray() { Json j; j.T = Type::Array; return j; }
	static Json MakeObject() { Json j; j.T = Type::Object; return j; }

	Type GetType() const { return T; }
	bool IsNull() const { return T == Type::Null; }
	bool IsBool() const { return T == Type::Bool; }
	bool IsNumber() const { return T == Type::Number; }
	bool IsString() const { return T == Type::String; }
	bool IsArray() const { return T == Type::Array; }
	bool IsObject() const { return T == Type::Object; }

	bool AsBool() const { return B; }
	double AsNumber() const { return N; }
	const std::string& AsString() const { return S; }
	const std::vector<Json>& Items() const { return A; }
	std::vector<Json>& Items() { return A; }
	const std::vector<std::pair<std::string, Json>>& Members() const { return O; }

	size_t Size() const { return T == Type::Array ? A.size() : (T == Type::Object ? O.size() : 0); }
	bool Empty() const { return Size() == 0; }
	const Json& operator[](size_t i) const;
	bool Has(const std::string& k) const;
	const Json& Get(const std::string& k) const;                 // Null si absent
	Json GetOr(const std::string& k, const Json& def) const;      // comme dict.get(k, def)
	void Set(const std::string& k, Json v);
	bool Erase(const std::string& k);
	void Push(Json v) { if (T != Type::Array) { *this = MakeArray(); } A.push_back(std::move(v)); }

	// Conversions à la Godot : str(), int(), float(), bool()
	std::string Str() const;
	long long ToInt() const;
	double ToFloat() const;
	bool Truthy() const;           // NarrState.truthy
	bool SameTypeAndValue(const Json& o) const;   // typeof(a) == typeof(b) and a == b

	static bool Parse(const std::string& text, Json& out, std::string* error = nullptr);
	static bool ParseFile(const std::string& path, Json& out, std::string* error = nullptr);
	std::string Dump() const;

private:
	Type T = Type::Null;
	bool B = false;
	double N = 0;
	std::string S;
	std::vector<Json> A;
	std::vector<std::pair<std::string, Json>> O;
};

} // namespace velorne
