#include "Json.h"
#include "engine/fledge/Call.h"
#include <charconv>
#include <system_error>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <cstdlib>

namespace nemi {
using namespace fledge::detail;

namespace { const Json kNullJson{}; }

// The kinds of values in engine/fledge/game_data.fdg are those of Json::Type; it reads and writes the text.
namespace {
constexpr int32_t kName = 6, kEnd = 7, kPart = 8, kEscape = 9;
struct Row {
    int32_t kind, start, size, count, after;
};
} // namespace

struct JsonText {
    const char* source;
    Json root;
    std::vector<Json*> open; // lists and objects around the next value
    std::string name, parts; // of the next value; the parts of its text before the last escape

    static void give(void* context, int32_t kind, int32_t from, int32_t to) {
        auto& self = *static_cast<JsonText*>(context);
        const auto put = [&](std::string& out) {
            if (self.parts.empty()) {
                out.assign(self.source + from, size_t(to - from));
                return;
            }
            out = std::move(self.parts.append(self.source + from, size_t(to - from)));
            self.parts.clear();
        };
        switch (kind) {
        case kName: put(self.name); return;
        case kEnd: self.open.pop_back(); return;
        case kPart: self.parts.append(self.source + from, size_t(to - from)); return;
        case kEscape:
            for (int i = 0; i < to; ++i) self.parts += char(uint32_t(from) >> 8 * i & 0xFF);
            return;
        default: break;
        }
        Json* at = &self.root;
        if (!self.open.empty()) {
            Json& into = *self.open.back();
            at = into.isObject() ? &into.object_.emplace_back(std::move(self.name), Json()).second : &into.array_.emplace_back();
        }
        at->type_ = Json::Type(kind);
        if (at->type_ == Json::Type::Bool) at->bool_ = self.source[from] == 't';
        else if (at->type_ < Json::Type::Array) put(at->text_);
        else self.open.push_back(at);
    }

    struct Output {
        std::string out;
        const std::string& texts;
        static void give(void* to, fl_str piece) { static_cast<Output*>(to)->out.append(piece.ptr, size_t(piece.len)); }
        static void part(void* to, int32_t from, int32_t end) {
            auto& self = *static_cast<Output*>(to);
            self.out.append(self.texts, size_t(from), size_t(end - from));
        }
    };

    static int32_t keep(const std::string& text, std::string& texts) {
        const size_t start = texts.size();
        texts += text;
        if (texts.size() > kMost) throw JsonError("JSON text is too large");
        return int32_t(start);
    }

    static void list(const Json& j, std::vector<Row>& rows, std::string& texts) {
        const size_t at = rows.size();
        rows.push_back({int32_t(j.type_), 0, 0, 0, 0});
        if (j.type_ == Json::Type::Bool) rows[at].start = j.bool_;
        else if (j.type_ == Json::Type::Number || j.type_ == Json::Type::String) {
            rows[at].start = keep(j.text_, texts);
            rows[at].size = int32_t(j.text_.size());
        } else if (j.type_ == Json::Type::Array) {
            rows[at].count = int32_t(j.array_.size());
            for (const auto& v : j.array_) list(v, rows, texts);
        } else if (j.type_ == Json::Type::Object) {
            rows[at].count = int32_t(j.object_.size());
            for (const auto& [name, v] : j.object_) {
                const int32_t start = keep(name, texts);
                rows.push_back({kName, start, int32_t(name.size()), 0, int32_t(rows.size() + 1)});
                list(v, rows, texts);
            }
        }
        rows[at].after = int32_t(rows.size());
    }
};

Json Json::parse(const std::string& text) {
    if (text.size() > kMost) throw JsonError("JSON text is too large");
    const ThreadMemory memory;
    JsonText made{text.data(), {}, {}, {}, {}};
    const fl_str error = nemi_fdg_data_scan(given(text), {JsonText::give, &made});
    if (error.len) throw JsonError(fledge::detail::text(error));
    return std::move(made.root);
}

Json Json::parseFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw JsonError("cannot open " + path);
    std::stringstream ss; ss << f.rdbuf();
    try { return parse(ss.str()); }
    catch (const JsonError& e) { throw JsonError(path + ": " + e.what()); }
}

thread_local JsonAccessLog* Json::accessLog_ = nullptr;
void Json::noteKey(const std::string& key) const { if (type_ == Type::Object) accessLog_->keys.emplace_back(this, key); }
void Json::noteIterated() const { if (type_ == Type::Object) accessLog_->iterated.push_back(this); }
void Json::noteDefault(const std::string& key, std::string def) const {
    if (type_ == Type::Object) accessLog_->defaults.push_back({this, key, std::move(def)});
}

bool Json::has(const std::string& key) const {
    if (accessLog_) noteKey(key);
    for (auto& [k, v] : object_) if (k == key) return true;
    return false;
}
const Json& Json::operator[](const std::string& key) const {
    if (accessLog_) noteKey(key);
    for (auto& [k, v] : object_) if (k == key) return v;
    return kNullJson;
}
const Json& Json::operator[](size_t i) const { return i < array_.size() ? array_[i] : kNullJson; }

Real Json::fx(Real def) const {
    if (type_ != Type::Number) return def;
    bool ok = false;
    Real f = Real::parse(text_, &ok);
    if (!ok) throw JsonError("number '" + text_ + "' is not a plain decimal (exponents are not allowed in game data)");
    return f;
}
int64_t Json::integer(int64_t def) const {
    if (type_ != Type::Number) return def;
    // A plain integer literal is read exactly: 64-bit ids and seeds exceed the
    // Fixed range (48 integer bits), where the Fixed path would overflow.
    int64_t exact = 0;
    const char* first = text_.data();
    const char* last = first + text_.size();
    const auto [end, error] = std::from_chars(first, last, exact);
    if (error == std::errc() && end == last) return exact;
    if (error == std::errc::result_out_of_range && end == last)   // both numeric modes refuse, never wrap
        throw JsonError("integer '" + text_ + "' is out of range");
    return fx().toInt();
}


// ---------------------------------------------------------------- building / editing

Json Json::number(Real v) { return number(v.toDouble(), 5); }
Json Json::number(int64_t v) { Json j; j.type_ = Type::Number; j.text_ = std::to_string(v); return j; }
Json Json::number(double v, int decimals) {
    Json j;
    j.type_ = Type::Number;
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.*f", decimals, v);
    std::string s = buf;
    if (s.find('.') != std::string::npos) {
        while (!s.empty() && s.back() == '0') s.pop_back();
        if (!s.empty() && s.back() == '.') s.pop_back();
    }
    if (s == "-0") s = "0";
    j.text_ = s;
    return j;
}
Json Json::numberText(std::string literal) { Json j; j.type_ = Type::Number; j.text_ = std::move(literal); return j; }

Json& Json::set(const std::string& key, Json v) {
    if (type_ != Type::Object) { *this = object(); }
    for (auto& [k, x] : object_) if (k == key) { x = std::move(v); return x; }
    object_.emplace_back(key, std::move(v));
    return object_.back().second;
}
bool Json::erase(const std::string& key) {
    for (size_t i = 0; i < object_.size(); ++i)
        if (object_[i].first == key) { object_.erase(object_.begin() + long(i)); return true; }
    return false;
}
Json& Json::push(Json v) {
    if (type_ != Type::Array) *this = array();
    array_.push_back(std::move(v));
    return array_.back();
}
void Json::eraseAt(size_t i) { if (i < array_.size()) array_.erase(array_.begin() + long(i)); }
Json* Json::find(const std::string& key) {
    for (auto& [k, v] : object_) if (k == key) return &v;
    return nullptr;
}
Json& Json::member(const std::string& key) {
    if (Json* j = find(key)) return *j;
    return set(key, object());
}
double Json::toDouble(double def) const { return type_ == Type::Number ? std::strtod(text_.c_str(), nullptr) : def; }

bool Json::operator==(const Json& o) const {
    if (type_ != o.type_) return false;
    switch (type_) {
        case Type::Null: return true;
        case Type::Bool: return bool_ == o.bool_;
        case Type::Number: case Type::String: return text_ == o.text_;
        case Type::Array: return array_ == o.array_;
        case Type::Object: return object_ == o.object_;
    }
    return false;
}

std::string Json::dump(int indent) const {
    std::vector<Row> rows;
    std::string texts;
    JsonText::list(*this, rows, texts);
    const ThreadMemory memory;
    JsonText::Output made{{}, texts};
    nemi_fdg_data_dump(fledge::detail::items(std::span(rows)), given(texts), indent, {JsonText::Output::give, &made},
                       {JsonText::Output::part, &made});
    return std::move(made.out);
}

} // namespace nemi
