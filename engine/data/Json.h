// Small dependency-free JSON reader for game data.
// Numbers are kept as their source text and converted with Fixed::parse, so data loading
// never goes through float and is bit-identical on every platform.
#pragma once
#include <algorithm>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include <utility>
#include <stdexcept>
#include <cstdint>
#include "../core/Fixed.h"

namespace nemi {

class Json;
// Tools only (rules_lint, rules_schema): while installed on a thread, every key lookup (has, [],
// get*) on an object and every walk over an object's members is recorded, so a tool can tell
// which keys a loader actually reads. Off by default; the simulation never installs one.
struct JsonAccessLog {
    std::vector<std::pair<const Json*, std::string>> keys;   // (object, key) lookups, present or not
    std::vector<const Json*> iterated;                        // objects whose members were walked
    struct Default { const Json* object; std::string key; std::string def; };
    std::vector<Default> defaults;   // typed reads with a default (getFx / getInt / getStr / getBool): rules_prune
};

class Json {
public:
    enum class Type { Null, Bool, Number, String, Array, Object };

    // Arrays / objects nested deeper than this are rejected with a JsonError instead of
    // recursing until the stack overflows (untrusted text from MCP, packs, user files).
    static constexpr int kMaxParseDepth = 256;
    static Json parse(const std::string& text);       // throws JsonError
    static Json parseFile(const std::string& path);   // throws JsonError

    Type type() const { return type_; }
    bool isNull() const { return type_ == Type::Null; }
    bool isObject() const { return type_ == Type::Object; }
    bool isArray() const { return type_ == Type::Array; }
    bool isNumber() const { return type_ == Type::Number; }
    bool isString() const { return type_ == Type::String; }

    // Object access. Member order is preserved from the file (deterministic iteration).
    bool has(const std::string& key) const;
    const Json& operator[](const std::string& key) const; // returns null Json if missing
    const std::vector<std::pair<std::string, Json>>& members() const { if (accessLog_) noteIterated(); return object_; }

    // Array access
    size_t size() const { return type_ == Type::Array ? array_.size() : type_ == Type::Object ? object_.size() : 0; }
    const Json& operator[](size_t i) const;
    const std::vector<Json>& items() const { return array_; }

    // Values (with defaults when missing / wrong type)
    std::string str(const std::string& def = "") const { return type_ == Type::String ? text_ : def; }
    bool boolean(bool def = false) const { return type_ == Type::Bool ? bool_ : def; }
    Real fx(Real def = {}) const;
    int64_t integer(int64_t def = 0) const;

    // Convenience: obj.get("speed", 1_fx)
    Real getFx(const std::string& key, Real def = {}) const { if (accessLog_) noteDefault(key, "n" + std::to_string(q16(def))); return (*this)[key].fx(def); }
    int64_t getInt(const std::string& key, int64_t def = 0) const { if (accessLog_) noteDefault(key, "i" + std::to_string(def)); return (*this)[key].integer(def); }
    std::string getStr(const std::string& key, const std::string& def = "") const { if (accessLog_) noteDefault(key, "s" + def); return (*this)[key].str(def); }
    bool getBool(const std::string& key, bool def = false) const { if (accessLog_) noteDefault(key, def ? "b1" : "b0"); return (*this)[key].boolean(def); }

    // ---- building / editing (editor, MCP, tools; the simulation only reads)
    static Json object() { Json j; j.type_ = Type::Object; return j; }
    static Json array() { Json j; j.type_ = Type::Array; return j; }
    static Json string(std::string s) { Json j; j.type_ = Type::String; j.text_ = std::move(s); return j; }
    static Json fromBool(bool b) { Json j; j.type_ = Type::Bool; j.bool_ = b; return j; }
    static Json number(Real v);
    static Json number(int64_t v);
    static Json number(double v, int decimals = 3);       // tools only: rounded, no exponent
    static Json numberText(std::string literal);           // keeps the literal exactly
    Json& set(const std::string& key, Json v);             // replaces in place or appends (keeps order)
    bool erase(const std::string& key);
    Json& push(Json v);
    void eraseAt(size_t i);
    Json* find(const std::string& key);                    // mutable member, nullptr if missing
    Json& at(size_t i) { return array_[i]; }
    Json& member(const std::string& key);                  // creates an empty object member if missing
    std::vector<Json>& itemsMut() { return array_; }
    std::vector<std::pair<std::string, Json>>& membersMut() { return object_; }
    const std::string& numberLiteral() const { return text_; }
    double toDouble(double def = 0) const;                 // tools only
    // Serialize. indent < 0: compact. Short arrays of scalars stay on one line.
    std::string dump(int indent = 2) const;
    bool operator==(const Json& o) const;

    static void setAccessLog(JsonAccessLog* log) { accessLog_ = log; }   // nullptr: off
    static JsonAccessLog* accessLog() { return accessLog_; }

private:
    static thread_local JsonAccessLog* accessLog_;
    void noteKey(const std::string& key) const;
    void noteIterated() const;
    void noteDefault(const std::string& key, std::string def) const;
    friend struct JsonText;
    friend struct JsonRows;
    Type type_ = Type::Null;
    bool bool_ = false;
    std::string text_; // string value or number literal
    std::vector<Json> array_;
    std::vector<std::pair<std::string, Json>> object_;
};

struct JsonError : std::runtime_error { using std::runtime_error::runtime_error; };

// Items one after another whose memory is not filled first; it moves, but is not copied.
template <class T> class JsonRoom {
public:
    size_t size() const { return size_; }
    size_t capacity() const { return room_; }
    T* data() { return at_.get(); }
    const T* data() const { return at_.get(); }
    T* begin() { return at_.get(); }
    T* end() { return at_.get() + size_; }
    const T* begin() const { return at_.get(); }
    const T* end() const { return at_.get() + size_; }
    T& operator[](size_t i) { return at_[i]; }
    const T& operator[](size_t i) const { return at_[i]; }
    void clear() { size_ = 0; }
    void reserve(size_t room) {
        if (room > room_) grow(room);
    }
    // Room for `more` items behind the last one; `took` says how many of them there are now.
    T* next(size_t more) {
        if (size_ + more > room_) grow(size_ + more < room_ * 2 ? room_ * 2 : size_ + more);
        return at_.get() + size_;
    }
    void took(size_t more) { size_ += more; }
    void push_back(const T& x) {
        *next(1) = x;
        ++size_;
    }

    JsonRoom() = default;
    JsonRoom(JsonRoom&& o) noexcept : at_(std::move(o.at_)), size_(std::exchange(o.size_, 0)), room_(std::exchange(o.room_, 0)) {}
    JsonRoom& operator=(JsonRoom&& o) noexcept {
        at_ = std::move(o.at_);
        size_ = std::exchange(o.size_, 0);
        room_ = std::exchange(o.room_, 0);
        return *this;
    }

private:
    void grow(size_t room) {
        std::unique_ptr<T[]> to(new T[room]);
        std::copy_n(at_.get(), size_, to.get());
        at_ = std::move(to);
        room_ = room;
    }
    std::unique_ptr<T[]> at_;
    size_t size_ = 0, room_ = 0;
};

// Documents for Fledge without a text in between (game_rows.fdg): the values one after another and their texts.
struct JsonRows {
    struct Spot {
        int32_t kind, from, to, count; // of its text; `count`: how many items it has, then `to` is the row after them or 0
    };
    JsonRoom<Spot> rows;
    JsonRoom<char> texts;

    void add(const Json& value);
    void add(std::string_view text);
    void list(size_t count); // the next `count` values belong to a list
    size_t object();         // its members follow, one `member` and one value each; gives its place for `member`
    void member(size_t object, std::string_view name);

    // The way back: `rows` has kind and count of each value, one after another, `text()` gives the texts of names, numbers, truths ("true")
    // and texts in the same order.
    template <class Text> static void read(Json& to, const int32_t*& rows, Text&& text) {
        to.type_ = Json::Type(*rows++);
        const auto count = size_t(*rows++);
        switch (to.type_) {
        case Json::Type::Null: return;
        case Json::Type::Bool: to.bool_ = text() == "true"; return;
        case Json::Type::Number:
        case Json::Type::String: to.text_ = text(); return;
        case Json::Type::Array:
            to.array_.resize(count);
            for (auto& item : to.array_) read(item, rows, text);
            return;
        case Json::Type::Object:
            to.object_.resize(count);
            for (auto& [name, item] : to.object_) {
                name = text();
                read(item, rows, text);
            }
            return;
        }
    }

private:
    void put(int32_t kind, std::string_view text);
};

} // namespace nemi
