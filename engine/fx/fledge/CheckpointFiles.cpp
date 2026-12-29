// Files with the state of particles on the GPU over checkpoint_files.fdg.
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraCheckpointTimelineFile.h"
#include "engine/fx/SpectraDiagnosticBundle.h"
#include <algorithm>

namespace nemi::spectra {
namespace {

using namespace fledge::detail;

fl_arr_int ints(const void* first, size_t bytes) { return {static_cast<int32_t*>(const_cast<void*>(first)), int64_t(bytes / 4)}; }
fl_arr_f32 reals(const void* first, size_t bytes) { return {static_cast<float*>(const_cast<void*>(first)), int64_t(bytes / 4)}; }
fl_arr_u8 file(const uint8_t* first, size_t bytes) { return {const_cast<uint8_t*>(first), int64_t(bytes)}; }

template<class List> fl_arr_int ints(const List& list) { return ints(list.data(), list.size() * sizeof(list[0])); }
template<class List> fl_arr_f32 reals(const List& list) { return reals(list.data(), list.size() * sizeof(list[0])); }

// The answer as a file, if there is one.
bool take(const fl_arr_u8& from, std::vector<uint8_t>& to) {
    if (from.len) to.assign(from.ptr, from.ptr + from.len);
    return from.len > 0;
}

bool fits(const GpuCheckpoint& c) {
    return c.slots.size() <= kGpuCheckpointExportMaxSlots && c.sourceTokens.size() == c.slots.size() && c.remainingLifetime.size() == c.slots.size() &&
           c.freeSlotOrder.size() <= c.slots.size() && c.aliveSlotOrder.size() <= c.slots.size();
}

} // namespace

bool validOwnedGpuCheckpoint(const GpuCheckpoint& c) {
    if (!c.gpuOwnedAllocation || !fits(c)) return false;
    const ThreadMemory memory;
    return nemi_fdg_state_owned(reals(c.slots), ints(c.slots), reals(c.remainingLifetime), ints(c.sourceTokens), ints(c.freeSlotOrder), ints(c.aliveSlotOrder),
                                reals(c.birthParameters));
}

bool validateGpuCheckpointDiagnostic(const std::vector<uint8_t>& data, GpuCheckpointExportHeader* decodedHeader) {
    if (data.size() > kGpuCheckpointExportMaxBytes) return false;
    const ThreadMemory memory;
    if (nemi_fdg_faults_check(file(data.data(), data.size())) != 0) return false;
    if (decodedHeader) std::memcpy(decodedHeader, data.data(), sizeof *decodedHeader);
    return true;
}

bool encodeGpuCheckpointDiagnostic(const GpuCheckpoint& capture, uint64_t capturedRevision, std::vector<uint8_t>& output, size_t maxBytes) {
    if (!capture.complete || capture.slots.size() > kGpuCheckpointExportMaxSlots || capture.remainingLifetime.size() != capture.slots.size()) return false;
    const ThreadMemory memory;
    const uint32_t seed[3] = {capture.shaderBirthSeed, capture.shaderBirthOrdinal, capture.shaderBirthSeedEnabled};
    return take(nemi_fdg_faults_write(ints(capture.slots), ints(capture.remainingLifetime), capturedRevision, capture.frameSerial, ints(seed, sizeof seed),
                                      int64_t(std::min(maxBytes, kGpuCheckpointExportMaxBytes))),
                output);
}

bool decodeGpuCheckpointRng(const std::vector<uint8_t>& data, GpuCheckpointRngTrailer& out) {
    GpuCheckpointExportHeader header{};
    if (!validateGpuCheckpointDiagnostic(data, &header)) return false;
    out = {};
    if (header.version == 3) std::memcpy(&out, data.data() + data.size() - sizeof out, sizeof out);
    return true;
}

bool encodeRestoreCheckpoint(const GpuCheckpoint& c, const std::string& identity, std::vector<uint8_t>& out) {
    if (!c.complete || !c.hostStateComplete || !fits(c)) return false;
    const ThreadMemory memory;
    const uint32_t seed[3] = {c.shaderBirthSeed, c.shaderBirthOrdinal, c.shaderBirthSeedEnabled};
    return take(nemi_fdg_state_write(given(identity), reals(c.slots), ints(c.slots), reals(c.remainingLifetime), ints(c.remainingLifetime), ints(c.sourceTokens),
                                     ints(c.freeSlotOrder), ints(c.aliveSlotOrder), reals(c.birthParameters), ints(c.birthParameters), ints(seed, sizeof seed),
                                     c.gpuOwnedAllocation),
                out);
}

bool decodeRestoreCheckpoint(const std::vector<uint8_t>& bytes, const std::string& expectedIdentity, GpuCheckpoint& out) {
    if (bytes.size() > kRestoreCheckpointMaxBytes) return false;
    const ThreadMemory memory;
    const fl_arr_u8 from = file(bytes.data(), bytes.size());
    int32_t size[3] = {};
    if (!nemi_fdg_state_check(from, given(expectedIdentity), {size, 3})) return false;
    GpuCheckpoint c;
    const size_t n = size_t(size[0]), free = size_t(size[1]);
    c.slots.resize(n);
    c.remainingLifetime.resize(n);
    c.sourceTokens.resize(n);
    c.freeSlotOrder.resize(free);
    c.gpuOwnedAllocation = size[2] != 0;
    if (c.gpuOwnedAllocation) c.aliveSlotOrder.resize(n - free);
    uint32_t seed[3] = {};
    if (!nemi_fdg_state_read(from, int32_t(expectedIdentity.size()), reals(c.slots), ints(c.slots), reals(c.remainingLifetime), ints(c.remainingLifetime),
                             ints(c.sourceTokens), ints(c.freeSlotOrder), ints(c.aliveSlotOrder), reals(c.birthParameters), ints(c.birthParameters),
                             ints(seed, sizeof seed), c.gpuOwnedAllocation))
        return false;
    c.shaderBirthSeed = seed[0];
    c.shaderBirthOrdinal = seed[1];
    c.shaderBirthSeedEnabled = seed[2] != 0;
    c.complete = c.hostStateComplete = true;
    out = std::move(c);
    return true;
}

bool encodeTimelineCheckpoint(const std::vector<uint8_t>& payload, uint32_t tick, uint32_t bursts, std::vector<uint8_t>& out) {
    if (payload.size() > kRestoreCheckpointMaxBytes) return false;
    const ThreadMemory memory;
    return take(nemi_fdg_moment_write(file(payload.data(), payload.size()), int32_t(tick), int32_t(bursts)), out);
}

bool decodeTimelineCheckpoint(const std::vector<uint8_t>& bytes, uint32_t& tick, uint32_t& bursts, std::vector<uint8_t>& payload) {
    if (bytes.size() > kTimelineCheckpointHeaderBytes + kRestoreCheckpointMaxBytes) return false;
    const ThreadMemory memory;
    int32_t clock[2] = {};
    if (!nemi_fdg_moment_check(file(bytes.data(), bytes.size()), {clock, 2})) return false;
    std::vector<uint8_t> next(bytes.begin() + kTimelineCheckpointHeaderBytes, bytes.end());
    tick = uint32_t(clock[0]);
    bursts = uint32_t(clock[1]);
    payload.swap(next);
    return true;
}

std::string gpuDiagnosticErrorString(GpuDiagnosticError code) {
    const ThreadMemory memory;
    return text(nemi_fdg_faults_text(int32_t(code)));
}

GpuDiagnosticInspection inspectGpuCheckpointDiagnostic(const uint8_t* data, size_t size) {
    static_assert(offsetof(GpuDiagnosticInspection, maxLiveSlot) == offsetof(GpuDiagnosticInspection, liveSlots) + 28);
    static_assert(offsetof(GpuDiagnosticInspection, maxPosition) == offsetof(GpuDiagnosticInspection, minPosition) + 12);
    if (data && reinterpret_cast<uintptr_t>(data) % 4) {
        const std::vector<uint8_t> aligned(data, data + std::min(size, kGpuCheckpointExportMaxBytes + 1));
        return inspectGpuCheckpointDiagnostic(aligned.data(), aligned.size());
    }
    GpuDiagnosticInspection out;
    const ThreadMemory memory;
    out.error = GpuDiagnosticError(nemi_fdg_faults_check(file(data, data ? std::min(size, kGpuCheckpointExportMaxBytes + 1) : 0)));
    if (out.error == GpuDiagnosticError::TruncatedHeader || out.error == GpuDiagnosticError::TooLarge) return out;
    std::memcpy(&out.header, data, sizeof out.header);
    if (!out.structurallyValid()) return out;
    out.hasRngMetadata = out.header.version == 3;
    if (out.hasRngMetadata) std::memcpy(&out.rng, data + size - sizeof out.rng, sizeof out.rng);
    out.containsLivePositions = nemi_fdg_faults_inspect(reals(data, size), ints(data, size), ints(&out.liveSlots, 32), reals(out.minPosition, 24));
    return out;
}

std::string gpuDiagnosticReportJson(const GpuDiagnosticInspection& s, GpuDiagnosticReportPrivacy privacy) {
    const ThreadMemory memory;
    return text(nemi_fdg_faults_report(int32_t(s.error), int32_t(s.header.physicalSlots), s.header.payloadCrc32, s.header.gpuFrameSerial, s.header.capturedRevision,
                                       ints(&s.liveSlots, 32), s.containsLivePositions, reals(s.minPosition, 24), privacy.includeWorldBounds,
                                       privacy.includeGpuIdentifiers));
}

bool makeSafeGpuDiagnosticZip(const GpuDiagnosticInspection& s, const std::vector<GpuSafeTimelineFrame>& frames, std::vector<uint8_t>& output) {
    if (frames.size() > kGpuSafeBundleMaxFrames) return false;
    std::vector<uint32_t> rows;
    rows.reserve(frames.size() * 8);
    for (const auto& f : frames)
        rows.insert(rows.end(), {f.sample, f.estimatedParticles, f.freshGroups, f.staleGroups, f.pendingGroups, f.killsAwaitingCompletion, f.stepAccepted, f.deviceHealthy});
    const ThreadMemory memory;
    return take(nemi_fdg_faults_bundle(int32_t(s.error), int32_t(s.header.physicalSlots), ints(&s.liveSlots, 32), ints(rows)), output);
}

} // namespace nemi::spectra
