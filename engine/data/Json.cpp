#include "Json.h"
#include "engine/fledge/Call.h"
#include <charconv>
#include <system_error>
#include <fstream>
#include <memory>
#include <optional>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <cstdlib>

namespace nemi {
using namespace fledge::detail;

namespace { const Json kNullJson{}; }

// The kinds of values in engine/fledge/game_data.fdg are those of Json::Type; it reads and writes the text.
namespace {
constexpr int32_t kName = 6;
constexpr size_t kSmall = 32768;
struct TextSpot {
    int32_t kind, from, to, count;
};
struct Row {
    int32_t kind, size;
};

Items bytes(const std::string& text) { return fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(text.data()), text.size())); }

// The rows and texts of the last document: most are small, and the next one needs no new memory. A large one gives it back.
template <class T> struct Kept {
    T& list;
    explicit Kept(T& from) : list(from) { list.clear(); }
    ~Kept() {
        if (list.capacity() > (size_t(1) << 20) / sizeof(typename T::value_type)) T().swap(list);
    }
};
} // namespace

struct JsonText {
    // Places in the text of a document that is read, see TextSpot in game_data.fdg.
    struct Reading {
        const char *source, *plain; // the second has the texts that had escapes
        const TextSpot* at;

        void text(std::string& out) {
            const auto& x = *at++;
            out.assign((x.count ? plain : source) + x.from, size_t(x.to - x.from));
        }

        void value(Json& to) {
            const auto& x = *at;
            to.type_ = Json::Type(x.kind);
            switch (to.type_) {
            case Json::Type::Null: ++at; return;
            case Json::Type::Bool: to.bool_ = source[x.from] == 't'; ++at; return;
            case Json::Type::Number:
            case Json::Type::String: text(to.text_); return;
            case Json::Type::Array:
                ++at;
                to.array_.resize(size_t(x.count));
                for (auto& item : to.array_) value(item);
                return;
            case Json::Type::Object:
                ++at;
                to.object_.resize(size_t(x.count));
                for (auto& [name, item] : to.object_) {
                    text(name);
                    value(item);
                }
                return;
            }
        }
    };

    static int32_t size(size_t of) {
        if (of > kMost) throw JsonError("JSON text is too large");
        return int32_t(of);
    }

    static void list(const Json& j, std::vector<Row>& rows, std::string& texts) {
        const auto kind = int32_t(j.type_);
        switch (j.type_) {
        case Json::Type::Null: rows.push_back({kind, 0}); return;
        case Json::Type::Bool: rows.push_back({kind, j.bool_}); return;
        case Json::Type::Number:
        case Json::Type::String:
            rows.push_back({kind, size(j.text_.size())});
            texts += j.text_;
            return;
        case Json::Type::Array:
            rows.push_back({kind, size(j.array_.size())});
            for (const auto& item : j.array_) list(item, rows, texts);
            return;
        case Json::Type::Object:
            rows.push_back({kind, size(j.object_.size())});
            for (const auto& [name, item] : j.object_) {
                rows.push_back({kName, size(name.size())});
                texts += name;
                list(item, rows, texts);
            }
            return;
        }
    }
};

Json Json::parse(const std::string& text) {
    if (text.size() > kMost) throw JsonError("JSON text is too large");
    const BriefMemory memory;
    const auto most = size_t(nemi_fdg_data_most_rows(int32_t(text.size())));
    // Memory that is not filled first: a document uses a small part of it.
    struct Room {
        std::unique_ptr<TextSpot[]> rows;
        std::unique_ptr<uint8_t[]> plain;
        explicit Room(size_t count) : rows(new TextSpot[count]), plain(new uint8_t[count * 2]) {}
    };
    static thread_local std::optional<Room> small;
    std::optional<Room> large;
    if (most > kSmall) large.emplace(most);
    else if (!small) small.emplace(kSmall);
    const Room& room = large ? *large : *small;
    const fl_str error = nemi_fdg_data_scan(bytes(text), fledge::detail::items(std::span(room.rows.get(), most)),
                                            fledge::detail::items(std::span(room.plain.get(), text.size())));
    if (error.len) throw JsonError(fledge::detail::text(error));
    Json made;
    JsonText::Reading{text.data(), reinterpret_cast<const char*>(room.plain.get()), room.rows.get()}.value(made);
    return made;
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
    static thread_local std::vector<Row> keptRows;
    static thread_local std::string keptTexts;
    const Kept rowsKept(keptRows);
    const Kept textsKept(keptTexts);
    auto& rows = rowsKept.list;
    auto& texts = textsKept.list;
    JsonText::list(*this, rows, texts);
    JsonText::size(texts.size());
    const BriefMemory memory;
    // Room for most documents; one with deep lines or many escapes is written again with the size that Fledge asks for.
    size_t most = texts.size() + texts.size() / 8 + rows.size() * size_t(indent < 0 ? 4 : 8 + 3 * std::min(indent, 64)) + 16;
    static thread_local std::unique_ptr<uint8_t[]> small;
    std::unique_ptr<uint8_t[]> large;
    for (;;) {
        most = std::min(std::max(most, kSmall), kMost);
        if (most > kSmall) large.reset(new uint8_t[most]); // not filled
        else if (!small) small.reset(new uint8_t[kSmall]);
        uint8_t* out = large ? large.get() : small.get();
        const auto size = size_t(nemi_fdg_data_dump(fledge::detail::items(std::span(rows)), bytes(texts), indent, fledge::detail::items(std::span(out, most))));
        if (size <= most) return std::string(reinterpret_cast<const char*>(out), size);
        most = size;
    }
}

} // namespace nemi
