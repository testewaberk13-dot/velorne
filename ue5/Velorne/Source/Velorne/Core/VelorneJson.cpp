#include "VelorneJson.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace velorne {

static const Json& NullJson() { static const Json N; return N; }

const Json& Json::operator[](size_t i) const { return (T == Type::Array && i < A.size()) ? A[i] : NullJson(); }

bool Json::Has(const std::string& k) const {
	if (T != Type::Object) return false;
	for (const auto& kv : O) if (kv.first == k) return true;
	return false;
}

const Json& Json::Get(const std::string& k) const {
	if (T == Type::Object) for (const auto& kv : O) if (kv.first == k) return kv.second;
	return NullJson();
}

Json Json::GetOr(const std::string& k, const Json& def) const { return Has(k) ? Get(k) : def; }

void Json::Set(const std::string& k, Json v) {
	if (T != Type::Object) *this = MakeObject();
	for (auto& kv : O) if (kv.first == k) { kv.second = std::move(v); return; }
	O.emplace_back(k, std::move(v));
}

bool Json::Erase(const std::string& k) {
	if (T != Type::Object) return false;
	for (size_t i = 0; i < O.size(); ++i) if (O[i].first == k) { O.erase(O.begin() + static_cast<long>(i)); return true; }
	return false;
}

static std::string NumberStr(double n) {
	if (std::isfinite(n) && n == std::floor(n) && std::fabs(n) < 1e15) {
		char b[32]; std::snprintf(b, sizeof b, "%lld", static_cast<long long>(n)); return b;
	}
	char b[40]; std::snprintf(b, sizeof b, "%.15g", n); return b;
}

std::string Json::Str() const {
	switch (T) {
	case Type::Null: return "<null>";
	case Type::Bool: return B ? "true" : "false";
	case Type::Number: return NumberStr(N);
	case Type::String: return S;
	default: return Dump();
	}
}

long long Json::ToInt() const {
	switch (T) {
	case Type::Bool: return B ? 1 : 0;
	case Type::Number: return static_cast<long long>(N);
	case Type::String: return std::atoll(S.c_str());
	default: return 0;
	}
}

double Json::ToFloat() const {
	switch (T) {
	case Type::Bool: return B ? 1.0 : 0.0;
	case Type::Number: return N;
	case Type::String: return std::atof(S.c_str());
	default: return 0.0;
	}
}

bool Json::Truthy() const {
	switch (T) {
	case Type::Null: return false;
	case Type::Bool: return B;
	case Type::Number: return N != 0.0;
	case Type::String: return !S.empty();
	default: return true;
	}
}

bool Json::SameTypeAndValue(const Json& o) const {
	if (T != o.T) return false;
	switch (T) {
	case Type::Null: return true;
	case Type::Bool: return B == o.B;
	case Type::Number: return N == o.N;
	case Type::String: return S == o.S;
	default: return Dump() == o.Dump();
	}
}

// ---------------------------------------------------------------- analyse
namespace {
struct Parser {
	const std::string& s; size_t i = 0; std::string err;
	explicit Parser(const std::string& t) : s(t) {}
	void Ws() { while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) ++i; }
	bool Fail(const char* m) { if (err.empty()) err = std::string(m) + " (position " + std::to_string(i) + ")"; return false; }
	static void Utf8(std::string& out, unsigned cp) {
		if (cp < 0x80) out += static_cast<char>(cp);
		else if (cp < 0x800) { out += static_cast<char>(0xC0 | (cp >> 6)); out += static_cast<char>(0x80 | (cp & 0x3F)); }
		else if (cp < 0x10000) { out += static_cast<char>(0xE0 | (cp >> 12)); out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F)); out += static_cast<char>(0x80 | (cp & 0x3F)); }
		else { out += static_cast<char>(0xF0 | (cp >> 18)); out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F)); out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F)); out += static_cast<char>(0x80 | (cp & 0x3F)); }
	}
	bool Hex4(unsigned& v) {
		if (i + 4 > s.size()) return Fail("\\u incomplet");
		v = 0;
		for (int k = 0; k < 4; ++k) {
			const char c = s[i++]; v <<= 4;
			if (c >= '0' && c <= '9') v |= static_cast<unsigned>(c - '0');
			else if (c >= 'a' && c <= 'f') v |= static_cast<unsigned>(c - 'a' + 10);
			else if (c >= 'A' && c <= 'F') v |= static_cast<unsigned>(c - 'A' + 10);
			else return Fail("\\u invalide");
		}
		return true;
	}
	bool Str(std::string& out) {
		++i;   // "
		while (i < s.size()) {
			const char c = s[i++];
			if (c == '"') return true;
			if (c != '\\') { out += c; continue; }
			if (i >= s.size()) break;
			const char e = s[i++];
			switch (e) {
			case '"': out += '"'; break; case '\\': out += '\\'; break; case '/': out += '/'; break;
			case 'b': out += '\b'; break; case 'f': out += '\f'; break; case 'n': out += '\n'; break;
			case 'r': out += '\r'; break; case 't': out += '\t'; break;
			case 'u': {
				unsigned cp = 0; if (!Hex4(cp)) return false;
				if (cp >= 0xD800 && cp < 0xDC00 && i + 6 <= s.size() && s[i] == '\\' && s[i + 1] == 'u') {
					i += 2; unsigned lo = 0; if (!Hex4(lo)) return false;
					cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
				}
				Utf8(out, cp); break;
			}
			default: return Fail("échappement invalide");
			}
		}
		return Fail("texte non terminé");
	}
	bool Value(Json& out) {
		Ws();
		if (i >= s.size()) return Fail("fin inattendue");
		const char c = s[i];
		if (c == '{') {
			++i; out = Json::MakeObject(); Ws();
			if (i < s.size() && s[i] == '}') { ++i; return true; }
			for (;;) {
				Ws(); if (i >= s.size() || s[i] != '"') return Fail("clé attendue");
				std::string k; if (!Str(k)) return false;
				Ws(); if (i >= s.size() || s[i] != ':') return Fail("« : » attendu"); ++i;
				Json v; if (!Value(v)) return false; out.Set(k, std::move(v));
				Ws(); if (i < s.size() && s[i] == ',') { ++i; continue; }
				if (i < s.size() && s[i] == '}') { ++i; return true; }
				return Fail("« , » ou « } » attendu");
			}
		}
		if (c == '[') {
			++i; out = Json::MakeArray(); Ws();
			if (i < s.size() && s[i] == ']') { ++i; return true; }
			for (;;) {
				Json v; if (!Value(v)) return false; out.Push(std::move(v));
				Ws(); if (i < s.size() && s[i] == ',') { ++i; continue; }
				if (i < s.size() && s[i] == ']') { ++i; return true; }
				return Fail("« , » ou « ] » attendu");
			}
		}
		if (c == '"') { std::string t; if (!Str(t)) return false; out = Json(std::move(t)); return true; }
		if (s.compare(i, 4, "true") == 0) { i += 4; out = Json(true); return true; }
		if (s.compare(i, 5, "false") == 0) { i += 5; out = Json(false); return true; }
		if (s.compare(i, 4, "null") == 0) { i += 4; out = Json(); return true; }
		const char* start = s.c_str() + i; char* end = nullptr;
		const double n = std::strtod(start, &end);
		if (end == start) return Fail("valeur invalide");
		i += static_cast<size_t>(end - start); out = Json(n); return true;
	}
};
} // namespace

bool Json::Parse(const std::string& text, Json& out, std::string* error) {
	Parser p(text);
	size_t start = 0;
	if (text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xEF && static_cast<unsigned char>(text[1]) == 0xBB && static_cast<unsigned char>(text[2]) == 0xBF) start = 3;
	p.i = start;
	const bool ok = p.Value(out);
	if (!ok && error) *error = p.err;
	return ok;
}

bool Json::ParseFile(const std::string& path, Json& out, std::string* error) {
	std::ifstream f(path, std::ios::binary);
	if (!f) { if (error) *error = "fichier introuvable : " + path; return false; }
	std::stringstream ss; ss << f.rdbuf();
	return Parse(ss.str(), out, error);
}

static void Esc(std::string& o, const std::string& s) {
	o += '"';
	for (const char c : s) {
		switch (c) {
		case '"': o += "\\\""; break; case '\\': o += "\\\\"; break; case '\n': o += "\\n"; break;
		case '\r': o += "\\r"; break; case '\t': o += "\\t"; break;
		default:
			if (static_cast<unsigned char>(c) < 0x20) { char b[8]; std::snprintf(b, sizeof b, "\\u%04x", c); o += b; }
			else o += c;
		}
	}
	o += '"';
}

std::string Json::Dump() const {
	std::string o;
	switch (T) {
	case Type::Null: return "null";
	case Type::Bool: return B ? "true" : "false";
	case Type::Number: return NumberStr(N);
	case Type::String: Esc(o, S); return o;
	case Type::Array:
		o += '[';
		for (size_t k = 0; k < A.size(); ++k) { if (k) o += ','; o += A[k].Dump(); }
		return o + ']';
	case Type::Object:
		o += '{';
		for (size_t k = 0; k < O.size(); ++k) { if (k) o += ','; Esc(o, O[k].first); o += ':'; o += O[k].second.Dump(); }
		return o + '}';
	}
	return o;
}

} // namespace velorne
