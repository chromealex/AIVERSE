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
#include <cstring>

namespace nemi {
using namespace fledge::detail;

namespace { const Json kNullJson{}; }

// The kinds of values in engine/fledge/game_data.fdg are those of Json::Type; it reads and writes the text.
namespace {
constexpr int32_t kName = 6;
constexpr size_t kSmall = 32768;
using TextSpot = JsonRows::Spot; // TextSpot of game_data.fdg
struct Row {
    int32_t kind, size;
};

Items bytes(const std::string& text) { return fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(text.data()), text.size())); }

// Items that are put one after another. The next document uses the same memory; one that grew above 1 MB is given back.
template <class T> struct Kept {
    std::unique_ptr<T[]> at;
    size_t size = 0, room = 0;

    // Room for `more` items; `size` is up to the caller.
    T* next(size_t more) {
        if (size + more > room) grow(more);
        return at.get() + size;
    }
    void add(T x) {
        *next(1) = x;
        ++size;
    }
    void grow(size_t more) {
        room = std::max(size + more, std::max(room * 2, size_t(256)));
        std::unique_ptr<T[]> to(new T[room]);
        std::copy_n(at.get(), size, to.get());
        at = std::move(to);
    }
    void clear() {
        size = 0;
        if (room > (size_t(1) << 20) / sizeof(T)) at.reset(), room = 0;
    }
};

// Most texts of a document are a few letters: two parts that overlap are faster than a call of memcpy.
void copyShort(uint8_t* to, const char* from, size_t size) {
    if (size > 16) std::memcpy(to, from, size);
    else if (size >= 8) std::memcpy(to, from, 8), std::memcpy(to + size - 8, from + size - 8, 8);
    else if (size >= 4) std::memcpy(to, from, 4), std::memcpy(to + size - 4, from + size - 4, 4);
    else
        for (size_t i = 0; i < size; ++i) to[i] = uint8_t(from[i]);
}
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

    // The rows and texts of a document that is written, see ShortRow in game_data.fdg.
    struct Listing {
        Kept<Row> rows;
        Kept<uint8_t> texts;
        size_t numbers = 0; // that are items of lists: these stand side by side

        void text(int32_t kind, const std::string& from) {
            const size_t length = from.size();
            rows.add({kind, JsonText::size(length)});
            copyShort(texts.next(length), from.data(), length);
            texts.size += length;
        }

        void value(const Json& j) {
            const auto kind = int32_t(j.type_);
            switch (j.type_) {
            case Json::Type::Null: rows.add({kind, 0}); return;
            case Json::Type::Bool: rows.add({kind, j.bool_}); return;
            case Json::Type::Number:
            case Json::Type::String: text(kind, j.text_); return;
            case Json::Type::Array:
                rows.add({kind, JsonText::size(j.array_.size())});
                for (const auto& item : j.array_) {
                    if (item.type_ == Json::Type::Number) {
                        text(int32_t(Json::Type::Number), item.text_);
                        ++numbers;
                    } else value(item);
                }
                return;
            case Json::Type::Object:
                rows.add({kind, JsonText::size(j.object_.size())});
                for (const auto& [name, item] : j.object_) {
                    text(kName, name);
                    value(item);
                }
                return;
            }
        }
    };

    // One line without spaces, for documents that go to Fledge and to other programs many times in a second: two passes, one over the tree
    // of C++ and one in Fledge, take twice the time. It goes with this tree; Fledge writes its own documents with `write`.
    struct OneLine {
        Kept<char> to;

        void put(std::string_view s) {
            char* out = to.next(s.size());
            for (size_t i = 0; i < s.size(); ++i) out[i] = s[i]; // most are short: faster than memcpy
            to.size += s.size();
        }
        void quoted(const std::string& s) {
            char* out = to.next(s.size() + 2);
            *out++ = '"';
            for (const char c : s) {
                if (static_cast<unsigned char>(c) < 0x20 || c == '"' || c == '\\') return put(written(Json::string(s), -1));
                *out++ = c;
            }
            *out = '"';
            to.size += s.size() + 2;
        }
        template <class List, class Item> void list(char open, const List& items, char close, Item&& item) {
            put({&open, 1});
            bool more = false;
            for (const auto& x : items) {
                if (more) put(",");
                more = true;
                item(x);
            }
            put({&close, 1});
        }
        void value(const Json& j) {
            switch (j.type_) {
            case Json::Type::Null: return put("null");
            case Json::Type::Bool: return put(j.bool_ ? "true" : "false");
            case Json::Type::Number: return put(j.text_);
            case Json::Type::String: return quoted(j.text_);
            case Json::Type::Array: return list('[', j.array_, ']', [&](const Json& item) { value(item); });
            case Json::Type::Object:
                return list('{', j.object_, '}', [&](const auto& member) {
                    quoted(member.first);
                    put(":");
                    value(member.second);
                });
            }
        }
    };

    static std::string written(const Json& j, int indent);
};

void JsonRows::list(size_t count) { rows.push_back({int32_t(Json::Type::Array), 0, 0, JsonText::size(count)}); }

size_t JsonRows::object() {
    rows.push_back({int32_t(Json::Type::Object), 0, 0, 0});
    return rows.size() - 1;
}

void JsonRows::member(size_t object, std::string_view name) {
    ++rows[object].count;
    put(kName, name);
}

void JsonRows::add(std::string_view text) { put(int32_t(Json::Type::String), text); }

void JsonRows::put(int32_t kind, std::string_view text) {
    const size_t from = texts.size();
    rows.push_back({kind, int32_t(from), JsonText::size(from + text.size()), 0});
    copyShort(reinterpret_cast<uint8_t*>(texts.next(text.size())), text.data(), text.size());
    texts.took(text.size());
}

void JsonRows::add(const Json& j) {
    const auto kind = int32_t(j.type_);
    switch (j.type_) {
    case Json::Type::Null: rows.push_back({kind, 0, 0, 0}); return;
    case Json::Type::Bool: put(kind, j.bool_ ? "true" : "false"); return;
    case Json::Type::Number:
    case Json::Type::String: put(kind, j.text_); return;
    case Json::Type::Array: {
        const size_t row = rows.size();
        list(j.array_.size());
        rows.next(j.array_.size());
        for (const Json& item : j.array_) {
            if (item.type_ == Json::Type::Number) put(int32_t(Json::Type::Number), item.text_); // most long lists are of numbers
            else add(item);
        }
        rows[row].to = JsonText::size(rows.size());
        return;
    }
    case Json::Type::Object: {
        const size_t row = rows.size();
        rows.push_back({kind, 0, 0, JsonText::size(j.object_.size())});
        for (const auto& [name, item] : j.object_) {
            put(kName, name);
            add(item);
        }
        rows[row].to = JsonText::size(rows.size());
        return;
    }
    }
}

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

std::string JsonText::written(const Json& j, int indent) {
    static thread_local Listing kept;
    auto& [rows, texts, numbers] = kept;
    struct Clear {
        ~Clear() { kept.rows.clear(), kept.texts.clear(), kept.numbers = 0; }
    } const clear;
    kept.value(j);
    size(texts.size);
    const BriefMemory memory;
    // Room for most documents; one with deep lines or many escapes is written again with the size that Fledge asks for.
    size_t most = texts.size + texts.size / 8 + numbers * 2 + (rows.size - numbers) * size_t(indent < 0 ? 4 : 8 + 3 * std::min(indent, 64)) + 16;
    static thread_local std::unique_ptr<uint8_t[]> small;
    for (;;) {
        most = std::min(most, kMost);
        std::string large;
        uint8_t* out;
        if (most > kSmall) {
            large.resize(most);
            out = reinterpret_cast<uint8_t*>(large.data());
        } else {
            if (!small) small.reset(new uint8_t[kSmall]);
            most = kSmall;
            out = small.get();
        }
        const auto size = size_t(nemi_fdg_data_dump(fledge::detail::items(std::span(rows.at.get(), rows.size)), fledge::detail::items(std::span(texts.at.get(), texts.size)), indent,
                                                    fledge::detail::items(std::span(out, most))));
        if (size > most) {
            most = size;
            continue;
        }
        if (large.empty()) return std::string(reinterpret_cast<const char*>(out), size);
        large.resize(size);
        if (large.capacity() > size + size / 4) large.shrink_to_fit();
        return large;
    }
}

std::string Json::dump(int indent) const {
    if (indent >= 0) return JsonText::written(*this, indent);
    static thread_local JsonText::OneLine kept;
    struct Clear {
        ~Clear() { kept.to.clear(); }
    } const clear;
    kept.value(*this);
    return std::string(kept.to.at.get(), kept.to.size);
}

} // namespace nemi
