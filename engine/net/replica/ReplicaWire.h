// Internal to engine/net/replica: wire layout and quantization shared by Server and Client.
// Not part of the public contract (Replica.h); tests include it for round-trip checks.
#pragma once
#include <cstdint>
#include <span>
#include <vector>
#include "engine/net/replica/Replica.h"
#include "engine/sim/Command.h"

namespace nemi::net::replica::wire {

constexpr uint32_t kMagic = 0x43504C52;   // "RLPC"
constexpr size_t kMaxStringBytes = 4096;
constexpr uint32_t kMaxObjectId = 1u << 24;
constexpr uint32_t kMaxInputFramesPerPacket = 32;

enum class Msg : uint8_t {
    // client -> server
    Hello = 1, Input = 2, Message = 3,
    // server -> client
    Welcome = 64, Reject = 65, Snapshot = 66, Field = 67, Forget = 68, Remote = 69, FieldDelta = 70,
};
enum class RejectReason : uint8_t { Protocol = 1, Schema = 2, Full = 3, Timeout = 4, Kicked = 5 };

// ---------------------------------------------------------------- layout (replica_layout.fdg; ReplicaSchema.cpp checks that the rows match)
struct FieldLayout {
    double low = 0, high = 0, precision = 0;
    int64_t from = 0;           // Int: the lowest value
    uint64_t steps = 0;         // Int / Float / Vec3: largest quantized value
    int32_t kind = 0;           // FieldKind
    int32_t comps = 1;          // quantized slots (Vec3: 3)
    int32_t bits = 0;           // bits per slot
    int32_t slot = 0;           // offset into the object's slots
    int32_t snap = -1;          // place among the fields of snapshots (-1: reliable path)
    bool interpolate = false;
    // Int / Float / Vec3 of 8+ bits: in a delta entry a flag bit says "difference to the value the client
    // confirmed" (5-bit width + zigzag per component) instead of the absolute value.
    bool delta = false;
};

struct ClassRow {
    uint64_t reliable = 0;      // bits of the fields on the reliable path
    int32_t first = 0, fields = 0;   // in Layout::fields
    int32_t sent = 0, snaps = 0;     // in Layout::snaps
    int32_t slots = 0;          // quantized slots of the snapshot fields + 1 for the owner
    int32_t full = 0;           // bits of all snapshot fields and the owner
};

struct ClassLayout {
    std::span<const FieldLayout> fields;
};

struct Layout {
    std::vector<FieldLayout> fields, snaps;   // of all classes
    std::vector<ClassRow> rows;
    std::vector<ClassLayout> classes;
    int classBits = 1;
    explicit Layout(const Schema& schema);
    Layout(const Layout&) = delete;
    Layout& operator=(const Layout&) = delete;
};

// Quantized slots of one field (out[0..comps)).
void quantize(const FieldLayout& f, const Value& v, uint64_t* out);
void dequantize(const FieldLayout& f, const uint64_t* in, Value& out);
// Value as the client will see it (quantize + dequantize; strings truncated to the limit).
Value normalize(const FieldLayout& f, const Value& v);

// Reliable field values travel byte-aligned.
// GPU-TWIN: exempt — bounded wire encoding for a single ordered reliable field.
// A failed write emits no bytes. A failed decode leaves the old baseline intact.
bool writeFieldDelta(ByteWriter& w, const std::string& base, const std::string& current);
bool readFieldDelta(ByteReader& r, const std::string& base, Value& result);
void writeValue(ByteWriter& w, const FieldLayout& f, const Value& v);
bool readValue(ByteReader& r, const FieldLayout& f, Value& v);

inline void writeBytes(ByteWriter& w, const Bytes& b) { w.u32(uint32_t(b.size())); w.buf.insert(w.buf.end(), b.begin(), b.end()); }
inline bool readBytes(ByteReader& r, Bytes& out, size_t limit) {
    uint32_t n = r.u32();
    if (!r.ok() || n > limit) return false;
    out.resize(n);
    for (uint32_t i = 0; i < n; ++i) out[i] = r.u8();
    return r.ok();
}

} // namespace nemi::net::replica::wire
