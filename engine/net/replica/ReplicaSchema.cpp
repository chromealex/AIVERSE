// Hash of a schema and reliable values. The checks, the wire layout and the quantization are Fledge (replica_layout.fdg).
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include "engine/core/Hash.h"
#include "engine/fledge/Call.h"
#include "engine/net/replica/ReplicaWire.h"

namespace nemi::net::replica {

using namespace nemi::fledge::detail;
using wire::FieldLayout;
using wire::ClassRow;

namespace {
static_assert(sizeof(FieldLayout) == sizeof(ReplicaField) && offsetof(FieldLayout, steps) == offsetof(ReplicaField, steps) &&
              offsetof(FieldLayout, comps) == offsetof(ReplicaField, parts) && offsetof(FieldLayout, snap) == offsetof(ReplicaField, snap) &&
              offsetof(FieldLayout, delta) == offsetof(ReplicaField, differs));
static_assert(sizeof(ClassRow) == sizeof(ReplicaClass) && offsetof(ClassRow, slots) == offsetof(ReplicaClass, slots));

std::vector<ReplicaDef> defsOf(const ClassDef& c) {
    std::vector<ReplicaDef> out;
    for (const FieldDef& f : c.fields) out.push_back({f.min, f.max, f.precision, int32_t(f.kind), f.bits, f.reliable, f.interpolate, f.delta});
    return out;
}
Items one(const FieldLayout& f) { return items(std::span(&f, 1)); }
ReplicaValue given(const Value& v) { return {v.i, v.f[0], v.f[1], v.f[2], v.f[3], 0, 0}; }
} // namespace

ClassId Schema::add(ClassDef def) {
    std::vector<std::string> others, names;
    for (auto& c : classes_) others.push_back(c.name);
    for (auto& f : def.fields) names.push_back(f.name);
    auto defs = defsOf(def);
    {
        const ThreadMemory memory;
        const std::string why = text(nemi_fdg_replica_refused(nemi::fledge::detail::given(def.name), GivenTexts(others), GivenTexts(names),
                                                              items(std::span(defs)), def.priority, def.radius, def.positionField));
        if (!why.empty()) throw std::runtime_error(why);
    }
    classes_.push_back(std::move(def));
    return ClassId(classes_.size() - 1);
}

int Schema::field(ClassId cls, const std::string& name) const {
    if (cls >= classes_.size()) return -1;
    auto& fs = classes_[cls].fields;
    for (size_t i = 0; i < fs.size(); ++i) if (fs[i].name == name) return int(i);
    return -1;
}

uint64_t Schema::hash() const {
    // Only what shapes the wire: priority, radius and relevance are the server's business.
    Hasher h;
    h.u32(kProtocol);
    h.u32(uint32_t(classes_.size()));
    for (auto& c : classes_) {
        h.str(c.name);
        h.u32(uint32_t(c.fields.size()));
        for (auto& f : c.fields) {
            h.str(f.name);
            h.u32(uint32_t(f.kind));
            uint64_t b;
            std::memcpy(&b, &f.min, 8); h.u64(b);
            std::memcpy(&b, &f.max, 8); h.u64(b);
            std::memcpy(&b, &f.precision, 8); h.u64(b);
            h.u32(f.bits);
            h.u32((f.reliable ? 1u : 0u) | (f.delta ? 2u : 0u));
        }
    }
    return h.value();
}

namespace wire {

// One splice handles size changes in projected ECS JSON without re-encoding
// its keys, numeric precision or UTF-8. Both endpoints retain the exact bytes.
bool writeFieldDelta(ByteWriter& w, const std::string& base, const std::string& current) {
    const size_t at = w.buf.size();
    w.buf.resize(at + 14 + std::min(current.size(), kMaxStringBytes));
    const SmallMemory memory;
    const int n = nemi_fdg_replica_patch(items(std::span(base)), items(std::span(current)), items(std::span(w.buf).subspan(at)));
    w.buf.resize(at + size_t(n));
    return n > 0;
}

bool readFieldDelta(ByteReader& r, const std::string& base, Value& result) {
    const auto change = r.rest();
    std::string out(kMaxStringBytes, '\0');
    const SmallMemory memory;
    const int n = nemi_fdg_replica_patched(items(std::span(base)), items(change), items(std::span(out)));
    if (n < 0) return false;
    r.skip(change.size());
    out.resize(size_t(n));
    result.s = std::move(out);
    return true;
}

Layout::Layout(const Schema& schema) {
    size_t count = 0;
    for (size_t c = 0; c < schema.size(); ++c) count += schema.cls(ClassId(c)).fields.size();
    fields.resize(count);
    snaps.resize(count);
    int first = 0, sent = 0;
    const ThreadMemory memory;
    for (size_t c = 0; c < schema.size(); ++c) {
        const auto defs = defsOf(schema.cls(ClassId(c)));
        const ReplicaClass row = nemi_fdg_replica_layout(items(std::span(defs)), first, sent, items(std::span(fields)), items(std::span(snaps)));
        rows.push_back({row.reliable, row.first, row.fields, row.sent, row.snaps, row.slots, row.full});
        classes.push_back({std::span<const FieldLayout>(fields).subspan(size_t(first), defs.size())});
        first += row.fields;
        sent += row.snaps;
    }
    while (size_t(1) << classBits < schema.size()) ++classBits;
}

void quantize(const FieldLayout& f, const Value& v, uint64_t* out) {
    const ReplicaValue value = given(v);
    const SmallMemory memory;
    nemi_fdg_replica_press(one(f), items(std::span(&value, 1)), {out, f.comps});
}

void dequantize(const FieldLayout& f, const uint64_t* in, Value& out) {
    const SmallMemory memory;
    const ReplicaValue v = nemi_fdg_replica_open(one(f), {const_cast<uint64_t*>(in), f.comps});
    out.i = v.whole;
    out.f = {v.x, v.y, v.z, v.w};
    out.s.clear();
}

Value normalize(const FieldLayout& f, const Value& v) {
    Value o;
    if (f.comps == 0) {
        o.s = v.s.substr(0, kMaxStringBytes);
        return o;
    }
    uint64_t q[3] = {0, 0, 0};
    quantize(f, v, q);
    dequantize(f, q, o);
    return o;
}

void writeValue(ByteWriter& w, const FieldLayout& f, const Value& v) {
    switch (FieldKind(f.kind)) {
    case FieldKind::Bool: case FieldKind::Int: w.i64(v.i); break;
    case FieldKind::Float: case FieldKind::Vec3: case FieldKind::Quat: {
        uint64_t q[3] = {0, 0, 0};
        quantize(f, v, q);
        for (int a = 0; a < f.comps; ++a) w.u64(q[a]);
        break;
    }
    case FieldKind::String: case FieldKind::Bytes: {
        size_t n = std::min(v.s.size(), kMaxStringBytes);
        w.u32(uint32_t(n));
        w.buf.insert(w.buf.end(), v.s.begin(), v.s.begin() + long(n));
        break;
    }
    }
}

bool readValue(ByteReader& r, const FieldLayout& f, Value& v) {
    v = Value{};
    switch (FieldKind(f.kind)) {
    case FieldKind::Bool: case FieldKind::Int: {
        Value raw; raw.i = r.i64();
        if (!r.ok()) return false;
        v = normalize(f, raw);
        return true;
    }
    case FieldKind::Float: case FieldKind::Vec3: case FieldKind::Quat: {
        uint64_t q[3] = {0, 0, 0};
        for (int a = 0; a < f.comps; ++a) q[a] = r.u64();
        if (!r.ok()) return false;
        if (f.kind == int32_t(FieldKind::Quat) && f.bits < 64) q[0] &= (uint64_t(1) << f.bits) - 1;
        dequantize(f, q, v);
        return true;
    }
    case FieldKind::String: case FieldKind::Bytes: {
        uint32_t n = r.u32();
        if (!r.ok() || n > kMaxStringBytes) return false;
        v.s.resize(n);
        for (uint32_t i = 0; i < n; ++i) v.s[i] = char(r.u8());
        return r.ok();
    }
    }
    return false;
}

} // namespace wire
} // namespace nemi::net::replica
