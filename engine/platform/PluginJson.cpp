// The host side of engine/fledge/plugin_text.fdg: the tree of values that the callers keep.
#include "PluginJson.h"

#include "engine/fledge/Call.h"

#include <cstdlib>

namespace nemi::plugins::json {
namespace {

using namespace fledge::detail;

static_assert(sizeof(PlugPart) == 16);

// The kinds of engine/fledge/plugin_text.fdg: those of Value::Type, then the names of fields.
constexpr int32_t kName = 6;

std::string words(const PlugPart& p, const std::string& from) {
    const std::string_view raw(from.data() + p.at, size_t(p.size));
    return p.count ? text(nemi_fdg_plugin_plain(given(raw))) : std::string(raw);
}

// The value at `i` of a document; `i` goes on behind it.
Value made(const std::vector<PlugPart>& parts, size_t& i, const std::string& from) {
    const PlugPart p = parts[i++];
    Value v;
    v.type = Value::Type(p.kind);
    switch (v.type) {
    case Value::Type::Null: break;
    case Value::Type::Bool: v.b = p.size > 0; break;
    case Value::Type::Number: case Value::Type::String: v.s = words(p, from); break;
    case Value::Type::Array:
        v.arr.reserve(size_t(p.count));
        for (int32_t n = 0; n < p.count; ++n) v.arr.push_back(made(parts, i, from));
        break;
    case Value::Type::Object:
        v.obj.reserve(size_t(p.count));
        for (int32_t n = 0; n < p.count; ++n) {
            std::string name = words(parts[i++], from);
            v.obj.emplace_back(std::move(name), made(parts, i, from));
        }
        break;
    }
    return v;
}

// A document as a row of parts with its texts behind each other.
struct Row {
    std::vector<PlugPart> parts;
    std::string words;

    void add(int32_t kind, const std::string& s) {
        parts.push_back({kind, int32_t(words.size()), int32_t(s.size()), 0});
        words += s;
    }
    void add(const Value& v) {
        if (v.type == Value::Type::Number || v.type == Value::Type::String) return add(int32_t(v.type), v.s);
        const size_t own = parts.size();
        parts.push_back({int32_t(v.type), 0, v.b, 0});
        if (v.type == Value::Type::Array) {
            for (const Value& item : v.arr) add(item);
            parts[own].count = int32_t(v.arr.size());
        } else if (v.type == Value::Type::Object) {
            for (const Member& m : v.obj) { add(kName, m.first); add(m.second); }
            parts[own].count = int32_t(v.obj.size());
        }
        parts[own].at = int32_t(parts.size());
    }
};

const Value& nullValue() { static const Value n; return n; }
} // namespace

const Value* Value::find(const std::string& key) const {
    for (auto& [k, v] : obj) if (k == key) return &v;
    return nullptr;
}
const Value& Value::operator[](const std::string& key) const { const Value* v = find(key); return v ? *v : nullValue(); }
std::string Value::str(const std::string& def) const {
    if (type == Type::String || type == Type::Number) return s;
    if (type == Type::Bool) return b ? "true" : "false";
    return def;
}
double Value::num(double def) const {
    if (type == Type::Number || type == Type::String) { char* e = nullptr; double d = std::strtod(s.c_str(), &e); return e != s.c_str() ? d : def; }
    return def;
}
int64_t Value::i64(int64_t def) const {
    if (type == Type::Number || type == Type::String) { char* e = nullptr; long long d = std::strtoll(s.c_str(), &e, 10); return e != s.c_str() ? int64_t(d) : def; }
    return def;
}
bool Value::boolean(bool def) const {
    if (type == Type::Bool) return b;
    if (type == Type::String) return s == "true" || s == "1";
    if (type == Type::Number) return num() != 0;
    return def;
}
Value& Value::set(const std::string& key, Value v) {
    type = Type::Object;
    for (auto& [k, old] : obj) if (k == key) { old = std::move(v); return *this; }
    obj.emplace_back(key, std::move(v));
    return *this;
}

bool parse(const std::string& document, Value& out, std::string* error) {
    const SmallMemory memory;
    const std::vector<PlugPart> parts = copiedAs<PlugPart>(nemi_fdg_plugin_read(given(document)));   // later calls take it back
    if (parts.back().kind < 0) {
        if (error) *error = text(nemi_fdg_plugin_fault(parts.back()));
        out = Value();
        return false;
    }
    size_t i = 0;
    out = made(parts, i, document);
    return true;
}
Value parseOr(const std::string& document, Value fallback) {
    Value v;
    return parse(document, v) ? v : fallback;
}
std::string dump(const Value& v, const std::string& platform) {
    Row row;
    row.add(v);
    const SmallMemory memory;
    return text(nemi_fdg_plugin_write(items(std::span(row.parts)), given(row.words), given(platform)));
}
std::string stripComments(const std::string& document) {
    const SmallMemory memory;
    return text(nemi_fdg_plugin_bare(given(document)));
}
std::string quote(const std::string& s) {
    const SmallMemory memory;
    return text(nemi_fdg_plugin_quote(given(s)));
}

} // namespace nemi::plugins::json
