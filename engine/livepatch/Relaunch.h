#pragma once
// LivePatch Stage 36 — mobile hot relaunch and preview parity (Android, iOS; also Web until Stage 37 decides).
//
// A mobile build never loads code. When a logic edit targets such a session the owner chooses per proposal:
//   "preview"  — check now: the data equivalent of the edit (a Stage 33 Logic target: rules tuning, native:<id>
//                config) is applied through the normal Session transaction. It is a preview only: the project patch
//                that is carried over is the C++ module, never the preview.
//   "relaunch" — rebuild and check from the same tick: the device writes a relaunch bundle (this file) at the
//                paused tick, uploads it through the bridge, the Stage 34 carry-over builds the commit with the C++
//                module, the build is redeployed and restores the bundle through the existing save-state load path,
//                paused at the same tick. The rebuilt build then runs the same number of ticks and compares them
//                with the preview trace recorded by the old build from the same snapshot (parity report).
//
// The bundle, its checks and the comparison are engine/fledge/relaunch.fdg; what runs the simulation is Relaunch.cpp.
//
// Bundle wire form: "LPRLN1\n", u32 little-endian header length, exact UTF-8 JSON header, then the host's save bytes
// (opaque here; GameClient stores a MatchFiles save slot). No code, paths or URLs are carried. A snapshot holding a
// desktop code swap (Stage 35 code:<id> differing from its base) is refused: the rebuilt build contains the code
// statically, so such a snapshot must first be swapped back to "static".
#include "engine/data/Json.h"
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::livepatch {

inline constexpr std::string_view kRelaunchMagic = "LPRLN1\n";
inline constexpr std::size_t kRelaunchMaxSave = 15u * 1024u * 1024u;
inline constexpr std::size_t kRelaunchMaxHeader = 512u * 1024u;
inline constexpr uint32_t kParityMaxTicks = 300;
inline constexpr std::size_t kParityMaxProbes = 32;

// One watched value per tick ("touched fields"): a NativeState value, a component field, a resource count.
// An absent value (entity gone, key missing) reads as std::nullopt.
struct ParityProbe {
    std::string name;
    std::function<std::optional<int64_t>(Simulation&)> read;
};

// N ticks from one snapshot: the state hash without live data marks (Simulation::stateChecksum) and every probe.
struct ParityTrace {
    uint64_t tick = 0;                                         // snapshot tick (first recorded tick is tick + 1)
    std::string target, payloadSha256;                         // the preview's Logic target and payload hash ("" = none)
    std::vector<uint64_t> state;                               // state[i] after tick + i + 1
    std::vector<std::string> probes;
    std::vector<std::vector<std::optional<int64_t>>> values;   // values[i][p]
};

// Why probes with these names and this many ticks cannot be recorded, or "".
std::string wrongParityProbes(uint32_t ticks, const std::vector<std::string>& names);

// Records `ticks` ticks from the current state, optionally after `prepare` (the preview: a Logic reload), then
// restores the exact pre-trace state with loadState (which also drops the preview's recorded reload, so the preview
// is never persisted) and verifies the checksum. The host must be paused, local and not in playback.
std::optional<ParityTrace> recordParityTrace(Simulation& sim, uint32_t ticks, const std::vector<ParityProbe>& probes,
                                             const std::function<bool(Simulation&, std::string*)>& prepare, std::string* err = nullptr);

// The data equivalent of a Logic proposal as a parity `prepare` step.
std::function<bool(Simulation&, std::string*)> previewReload(std::string target, std::string payload);

struct RelaunchBundle {
    std::string patchId, buildSha, projectHash;   // hex 32 / 40 / 64: the proposal and the build that wrote it
    uint64_t tick = 0, checksum = 0, stateChecksum = 0;
    std::string save;                             // host save bytes (Simulation::serialize inside)
    std::optional<ParityTrace> preview;           // preview trace from the same snapshot, if the old build ran one
};

// Refuses a snapshot that holds an active desktop code swap (code:<id> differing from its base).
bool relaunchSnapshotPortable(const Simulation& sim, std::string* err = nullptr);

std::optional<std::string> encodeRelaunch(const RelaunchBundle& b, std::string* err = nullptr);
std::optional<RelaunchBundle> decodeRelaunch(std::string_view bytes, std::string* err = nullptr);

// After the rebuilt build restored the save: the same tick and the same state hash. The full checksum may differ
// only by live data marks of the old build (none for a portable snapshot without reloads).
bool relaunchRestored(Simulation& sim, const RelaunchBundle& b, std::string* err = nullptr);

// Parity of the rebuilt build against the bundle's preview: records the same ticks and probes from the restored
// snapshot (no preview step; the C++ code is compiled in) and compares. Without a preview in the bundle the report
// is not comparable and only says so.
Json relaunchParity(Simulation& sim, const RelaunchBundle& b, const std::vector<ParityProbe>& probes, std::string* err = nullptr);

} // namespace nemi::livepatch
