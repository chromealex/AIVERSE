#include "MsgPack.h"
#include "Encoding.h"
#include "engine/fledge/Call.h"

#include <cstring>
#include <bit>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace nemi::meta::msgpack {

using namespace fledge::detail;

// ---------------------------------------------------------------- Value

Value Value::boolean(bool b) { Value v; v.type_ = Type::Bool; v.b_ = b; return v; }
Value Value::integer(int64_t x) {
    if (x >= 0) return uinteger(uint64_t(x));
    Value v; v.type_ = Type::Int; v.i_ = x; return v;
}
Value Value::uinteger(uint64_t x) { Value v; v.type_ = Type::UInt; v.u_ = x; return v; }
Value Value::float32(float x) { Value v; v.type_ = Type::Float32; v.d_ = double(x); return v; }
Value Value::float64(double x) { Value v; v.type_ = Type::Float64; v.d_ = x; return v; }
Value Value::str(std::string s) { Value v; v.type_ = Type::Str; v.s_ = std::move(s); return v; }
Value Value::bin(Bytes b) { Value v; v.type_ = Type::Bin; v.bin_ = std::move(b); return v; }
Value Value::array(std::vector<Value> items) { Value v; v.type_ = Type::Array; v.items_ = std::move(items); return v; }
Value Value::map() { Value v; v.type_ = Type::Map; return v; }
Value Value::ext(int8_t type, Bytes data) { Value v; v.type_ = Type::Ext; v.ext_ = type; v.bin_ = std::move(data); return v; }

int64_t Value::asInt(int64_t def) const {
    if (type_ == Type::Int) return i_;
    if (type_ == Type::UInt && u_ <= uint64_t(INT64_MAX)) return int64_t(u_);
    return def;
}
uint64_t Value::asUInt(uint64_t def) const {
    if (type_ == Type::UInt) return u_;
    if (type_ == Type::Int && i_ >= 0) return uint64_t(i_);
    return def;
}
double Value::asDouble(double def) const {
    switch (type_) {
    case Type::Int: return double(i_);
    case Type::UInt: return double(u_);
    case Type::Float32: case Type::Float64: return d_;
    default: return def;
    }
}
const Value& Value::operator[](size_t i) const {
    static const Value kNil;
    return type_ == Type::Array && i < items_.size() ? items_[i] : kNil;
}
const Value* Value::find(std::string_view k) const {
    if (type_ != Type::Map) return nullptr;
    for (size_t i = 0; i + 1 < items_.size(); i += 2)
        if (items_[i].type_ == Type::Str && items_[i].s_ == k) return &items_[i + 1];
    return nullptr;
}
Value& Value::push(Value v) {
    if (type_ != Type::Array) *this = array();
    items_.push_back(std::move(v));
    return items_.back();
}
Value& Value::set(Value key, Value v) {
    if (type_ != Type::Map) *this = map();
    for (size_t i = 0; i + 1 < items_.size(); i += 2)
        if (items_[i] == key) { items_[i + 1] = std::move(v); return items_[i + 1]; }
    items_.push_back(std::move(key));
    items_.push_back(std::move(v));
    return items_.back();
}
bool Value::operator==(const Value& o) const {
    if (isInteger() && o.isInteger()) {
        if ((type_ == Type::Int) != (o.type_ == Type::Int)) return false;   // a negative never equals an unsigned
        return type_ == Type::Int ? i_ == o.i_ : u_ == o.u_;
    }
    if (type_ != o.type_) return false;
    switch (type_) {
    case Type::Nil: return true;
    case Type::Bool: return b_ == o.b_;
    case Type::Float32: case Type::Float64: return d_ == o.d_ || (std::isnan(d_) && std::isnan(o.d_));
    case Type::Str: return s_ == o.s_;
    case Type::Bin: return bin_ == o.bin_;
    case Type::Ext: return ext_ == o.ext_ && bin_ == o.bin_;
    case Type::Array: case Type::Map: return items_ == o.items_;
    default: return false;
    }
}

// ---------------------------------------------------------------- bytes

namespace {
// As in msgpack.fdg, where the kinds of values have the numbers of Type.
struct Item {
    int64_t bits, size;
    int32_t kind, extra;
};
constexpr int32_t kTrouble = 11;
constexpr size_t kKept = size_t(1) << 20;

// The values of a message in the order in which they are written, handed over a few at a time.
struct Row {
    static constexpr size_t kItems = 512, kText = 16384;
    std::vector<Item> items = std::vector<Item>(kItems);
    Bytes bytes = Bytes(kText), space, out;
    size_t count = 0, used = 0;
    bool old = false;

    void write() {
        const size_t most = count * 9 + used;   // as `room` in msgpack.fdg
        if (space.size() < most) space.resize(most);
        const int32_t size = nemi_fdg_msgpack_write(fledge::detail::items(std::span(items.data(), count)), fledge::detail::items(std::span(bytes.data(), used)), old,
                                                    fledge::detail::items(std::span(space)));
        out.insert(out.end(), space.begin(), space.begin() + size);
        count = used = 0;
    }
    template <class Text> void text(Item& item, const Text& t) {
        const size_t n = t.size();
        if (used + n > bytes.size()) {
            if (count) write();
            if (n > bytes.size()) bytes.resize(n);
        }
        item.bits = int64_t(used);
        item.size = int64_t(n);
        if (n) std::memcpy(bytes.data() + used, t.data(), n);
        used += n;
    }
    void add(const Value& v) {
        const Type type = v.type();
        Item item{0, 0, int32_t(type), 0};
        switch (type) {
        case Type::Nil: break;
        case Type::Bool: item.bits = v.asBool(); break;
        case Type::Int: item.bits = v.asInt(); break;
        case Type::UInt: item.bits = int64_t(v.asUInt()); break;
        case Type::Float32: item.bits = std::bit_cast<uint32_t>(float(v.asDouble())); break;
        case Type::Float64: item.bits = std::bit_cast<int64_t>(v.asDouble()); break;
        case Type::Str: text(item, v.asStr()); break;
        case Type::Ext: item.extra = v.extType(); [[fallthrough]];
        case Type::Bin: text(item, v.asBin()); break;
        case Type::Array: case Type::Map: item.bits = int64_t(v.size()); break;
        }
        items[count++] = item;
        if (count == kItems) write();
        if (type == Type::Array || type == Type::Map)
            for (const Value& e : v.items()) add(e);   // of a map: keys and values in turn
    }
};

Value built(const Item*& at, const uint8_t* data) {
    const Item& item = *at++;
    const uint8_t* text = data + item.bits;
    switch (Type(item.kind)) {
    case Type::Nil: break;
    case Type::Bool: return Value::boolean(item.bits != 0);
    case Type::Int: return Value::integer(item.bits);
    case Type::UInt: return Value::uinteger(uint64_t(item.bits));
    case Type::Float32: return Value::float32(std::bit_cast<float>(uint32_t(item.bits)));
    case Type::Float64: return Value::float64(std::bit_cast<double>(item.bits));
    case Type::Str: return Value::str(std::string(text, text + item.size));
    case Type::Bin: return Value::bin(Bytes(text, text + item.size));
    case Type::Ext: return Value::ext(int8_t(item.extra), Bytes(text, text + item.size));
    case Type::Array: {
        Value out = Value::array();
        for (int64_t i = 0; i < item.bits; ++i) out.push(built(at, data));
        return out;
    }
    case Type::Map: {
        Value out = Value::map();
        for (int64_t i = 0; i < item.bits; ++i) {
            Value key = built(at, data);
            out.set(std::move(key), built(at, data));
        }
        return out;
    }
    }
    return {};
}
} // namespace

Bytes encode(const Value& v, EncodeOptions o) {
    thread_local Row row;   // kept: messages are many and small
    row.old = o.legacyRaw;
    row.out.clear();
    row.count = row.used = 0;
    const ThreadMemory memory;
    row.add(v);
    if (row.count) row.write();
    Bytes out(row.out);
    if (row.out.capacity() + row.space.capacity() + row.bytes.capacity() > kKept) row = {};
    return out;
}

bool decode(const uint8_t* data, size_t n, Value& out, std::string* error, size_t* consumed, DecodeLimits limits) {
    const auto refused = [&](std::string why) {
        if (error) *error = std::move(why);
        return false;
    };
    if (!data && n) return refused("null data");
    if (n > kMost) return refused("more than 2 GB of data");
    const ThreadMemory memory;
    const auto read = nemi_fdg_msgpack_read(items(std::span(data, n)), limits.maxDepth, limits.maxItems);
    static_assert(sizeof(*read.ptr) == sizeof(Item));
    const std::span list(reinterpret_cast<const Item*>(read.ptr), size_t(read.len));
    if (list.front().kind == kTrouble) return refused(text(nemi_fdg_msgpack_trouble(list.front().extra, list.front().bits)));
    const Item* at = list.data();
    out = built(at, data);
    if (consumed) *consumed = size_t(list.back().bits);
    return true;
}

// ---------------------------------------------------------------- JSON bridge

Json toJson(const Value& v) {
    switch (v.type()) {
    case Type::Nil: return Json();
    case Type::Bool: return Json::fromBool(v.asBool());
    case Type::Int: return Json::number(v.asInt());
    case Type::UInt: return Json::numberText(std::to_string(v.asUInt()));
    case Type::Float32: case Type::Float64: {
        const double d = v.asDouble();
        if (!std::isfinite(d)) return Json();
        char buf[40];
        std::snprintf(buf, sizeof buf, "%.17g", d);
        return Json::numberText(buf);
    }
    case Type::Str: return Json::string(v.asStr());
    case Type::Bin: return Json::string(enc::base64(v.asBin().data(), v.asBin().size()));
    case Type::Ext: {
        Json j = Json::object();
        j.set("$ext", Json::number(int64_t(v.extType())));
        j.set("data", Json::string(enc::base64(v.asBin().data(), v.asBin().size())));
        return j;
    }
    case Type::Array: {
        Json j = Json::array();
        for (auto& e : v.items()) j.push(toJson(e));
        return j;
    }
    case Type::Map: {
        Json j = Json::object();
        for (size_t i = 0; i < v.size(); ++i) {
            const Value& k = v.key(i);
            j.set(k.isStr() ? k.asStr() : toJson(k).dump(-1), toJson(v.val(i)));
        }
        return j;
    }
    }
    return Json();
}

Value fromJson(const Json& j) {
    switch (j.type()) {
    case Json::Type::Null: return Value::nil();
    case Json::Type::Bool: return Value::boolean(j.boolean());
    case Json::Type::String: return Value::str(j.str());
    case Json::Type::Number: {
        const std::string& lit = j.numberLiteral();
        const bool integral = lit.find_first_of(".eE") == std::string::npos;
        if (integral) {
            errno = 0;
            char* end = nullptr;
            if (!lit.empty() && lit[0] == '-') {
                const long long x = std::strtoll(lit.c_str(), &end, 10);
                if (errno == 0 && end && *end == 0) return Value::integer(x);
            } else {
                const unsigned long long x = std::strtoull(lit.c_str(), &end, 10);
                if (errno == 0 && end && *end == 0) return Value::uinteger(x);
            }
        }
        return Value::float64(std::strtod(lit.c_str(), nullptr));
    }
    case Json::Type::Array: {
        Value a = Value::array();
        for (auto& e : j.items()) a.push(fromJson(e));
        return a;
    }
    case Json::Type::Object: {
        Value m = Value::map();
        for (auto& [k, e] : j.members()) m.set(Value::str(k), fromJson(e));
        return m;
    }
    }
    return Value::nil();
}

} // namespace nemi::meta::msgpack
