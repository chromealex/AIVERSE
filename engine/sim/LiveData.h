// LivePatch live data reload (docs/livepatch.md, Stage 33): owners of simulation-affecting data (rules tuning,
// native module configuration, later AI graphs and mechanics configs) register a named target; a reload is applied
// at a paused, quiescent tick boundary and recorded as reserved player-0 system commands (kLiveEditCommand, op
// Reload) that carry the payload bytes themselves, so replays and save states need no side table.
//
// The simulation knows no data format. An owner provides two functions:
//   fold(state, payload) -> next state   pure: validates the payload against the current state blob, no mutation
//   install(state, live)                  makes the owner use that state; live = true at the reload itself (the
//                                         owner may migrate World state), false when the World already matches
//                                         (snapshot restore, save-state load)
// The base state is captured with save() on the first reload. Rollback (loadState) and save loading reinstall a
// state blob; the checksum covers every target whose state differs from its base.
#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "../core/Hash.h"
#include "LiveEdit.h"

namespace aiverse {

inline constexpr int64_t kLiveDataOp = 4;                        // LiveEditOp values 1..3 are object edits
inline constexpr std::size_t kLiveDataChunkBytes = 32000;        // 4000 words; readCommand accepts <= 4096 args
inline constexpr std::size_t kLiveDataMaxBytes = 1024u * 1024u;  // hard cap of one reload payload
inline constexpr std::size_t kLiveDataMaxChunks = (kLiveDataMaxBytes + kLiveDataChunkBytes - 1) / kLiveDataChunkBytes;

struct LiveDataOwner {
    std::string target, title;                     // target: liveEditName characters ("rules", "native:<id>")
    std::size_t maxBytes = 256u * 1024u;           // payload bound, <= kLiveDataMaxBytes
    std::function<std::string(const Simulation&)> save;   // canonical current state blob
    std::function<bool(const Simulation&, const std::string& state, std::string_view payload, std::string& next,
                       std::string* why)> fold;
    std::function<bool(Simulation&, const std::string& state, bool live)> install;   // false: unchanged
};

inline uint64_t liveDataHash(std::string_view bytes) {
    Hasher h;
    h.str(bytes);
    return h.value();
}

// Wire form of one chunk: args = {version, kLiveDataOp, targetBytes, 0, packed target words..., index, count,
// totalBytes, payloadHash, chunkBytes, packed data words...}; target/point/units empty, param = kLiveDataOp.
inline std::vector<Command> encodeLiveData(std::string_view target, std::string_view payload) {
    std::vector<Command> out;
    if (!liveEditName(target) || payload.empty() || payload.size() > kLiveDataMaxBytes) return out;
    const std::size_t count = (payload.size() + kLiveDataChunkBytes - 1) / kLiveDataChunkBytes;
    const uint64_t hash = liveDataHash(payload);
    auto pack = [](std::vector<int64_t>& args, std::string_view s) {
        for (std::size_t i = 0; i < s.size(); i += 8) {
            uint64_t word = 0;
            for (std::size_t k = 0; k < 8 && i + k < s.size(); ++k) word |= uint64_t(uint8_t(s[i + k])) << (8 * k);
            args.push_back(int64_t(word));
        }
    };
    for (std::size_t i = 0; i < count; ++i) {
        Command c;
        c.type = kLiveEditCommand;
        c.player = 0;
        c.param = kLiveDataOp;
        c.args = {kLiveEditVersion, kLiveDataOp, int64_t(target.size()), 0};
        pack(c.args, target);
        const std::string_view part = payload.substr(i * kLiveDataChunkBytes, kLiveDataChunkBytes);
        c.args.insert(c.args.end(), {int64_t(i), int64_t(count), int64_t(payload.size()), int64_t(hash),
                                     int64_t(part.size())});
        pack(c.args, part);
        out.push_back(std::move(c));
    }
    return out;
}

struct LiveDataChunk {
    std::string target, data;
    std::size_t index = 0, count = 0, total = 0;
    uint64_t hash = 0;
};

inline bool isLiveDataCommand(const Command& c) noexcept {
    return c.type == kLiveEditCommand && c.args.size() >= 2 && c.args[1] == kLiveDataOp;
}

inline bool decodeLiveDataChunk(const Command& c, LiveDataChunk& out) {
    if (c.type != kLiveEditCommand || c.player != 0 || c.param != kLiveDataOp || c.args.size() < 9 ||
        c.args[0] != kLiveEditVersion || c.args[1] != kLiveDataOp || c.args[3] != 0 || !c.units.empty() || c.flags ||
        c.target != kNullEntity || !(c.point == Vec3{}))
        return false;
    const int64_t tn = c.args[2];
    if (tn < 1 || tn > int64_t(kLiveEditMaxName)) return false;
    const std::size_t tw = (std::size_t(tn) + 7) / 8, head = 4 + tw;
    if (c.args.size() < head + 5) return false;
    auto unpack = [&](std::size_t from, std::size_t n, std::string& s) {
        s.assign(n, '\0');
        const std::size_t words = (n + 7) / 8;
        if (c.args.size() < from + words) return false;
        for (std::size_t i = 0; i < n; ++i) s[i] = char(uint64_t(c.args[from + i / 8]) >> (8 * (i % 8)) & 0xff);
        for (std::size_t i = n; i < words * 8; ++i)
            if ((uint64_t(c.args[from + i / 8]) >> (8 * (i % 8)) & 0xff) != 0) return false;   // canonical padding
        return true;
    };
    LiveDataChunk k;
    if (!unpack(4, std::size_t(tn), k.target) || !liveEditName(k.target)) return false;
    const int64_t index = c.args[head], count = c.args[head + 1], total = c.args[head + 2], bytes = c.args[head + 4];
    if (count < 1 || count > int64_t(kLiveDataMaxChunks) || index < 0 || index >= count || total < 1 ||
        total > int64_t(kLiveDataMaxBytes) || bytes < 1 || bytes > int64_t(kLiveDataChunkBytes))
        return false;
    // Every chunk but the last is full; the last holds the rest.
    const int64_t expect = index + 1 < count ? int64_t(kLiveDataChunkBytes) : total - index * int64_t(kLiveDataChunkBytes);
    if (bytes != expect || (count - 1) * int64_t(kLiveDataChunkBytes) >= total) return false;
    if (!unpack(head + 5, std::size_t(bytes), k.data) || c.args.size() != head + 5 + (std::size_t(bytes) + 7) / 8)
        return false;
    k.index = std::size_t(index);
    k.count = std::size_t(count);
    k.total = std::size_t(total);
    k.hash = uint64_t(c.args[head + 3]);
    out = std::move(k);
    return true;
}

// Reassembles consecutive chunks of one reload. feed() returns the complete payload after the last chunk; any
// malformed, out-of-order or interleaved chunk drops the partial payload (the reload is then not applied).
class LiveDataAssembler {
public:
    struct Done { std::string target, payload; };
    std::optional<Done> feed(const Command& c) {
        LiveDataChunk k;
        if (!decodeLiveDataChunk(c, k)) { reset(); return std::nullopt; }
        if (k.index == 0) next_ = 0;
        if (k.index == 0) {
            reset();
            cur_ = std::move(k);
        } else if (!cur_ || k.index != next_ || k.count != cur_->count || k.total != cur_->total ||
                   k.hash != cur_->hash || k.target != cur_->target) {
            reset();
            return std::nullopt;
        } else {
            cur_->data += k.data;
        }
        next_ += 1;
        if (next_ != cur_->count) return std::nullopt;
        Done d;
        const bool ok = cur_->data.size() == cur_->total && liveDataHash(cur_->data) == cur_->hash;
        if (ok) d = {std::move(cur_->target), std::move(cur_->data)};
        reset();
        if (!ok) return std::nullopt;
        return d;
    }
    void reset() { cur_.reset(); next_ = 0; }
    bool partial() const { return cur_.has_value(); }

private:
    std::optional<LiveDataChunk> cur_;
    std::size_t next_ = 0;
};

} // namespace aiverse
