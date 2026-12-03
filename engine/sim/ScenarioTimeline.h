#pragma once
#include "Replay.h"
#include "Simulation.h"
#include <future>
#include <optional>

namespace aiverse::timeline {

// The owner supplies freshly set up simulations with identical rules, map and seed.
using Factory = std::function<std::unique_ptr<Simulation>()>;
struct Options {
    uint64_t contentHash = 0;
    size_t checkpointBytes = 32u << 20;
    uint32_t interval = 20, fullEvery = 8;
};
struct Frame {
    uint32_t tick;
    uint64_t checksum;
    bool delta;
    std::string bytes;
};
struct Entry {
    uint32_t tick;
    std::string kind, text;
    bool bookmark = false;
};
struct Cursor {
    uint32_t tick = 0;
    bool paused = true;
    unsigned speedPercent = 100;
    uint64_t remainder = 0;
    void seek(uint32_t to, uint32_t end);
    void advance(uint32_t milliseconds, uint32_t rate, uint32_t end);
};

class Branch {
public:
    Branch(Factory factory, Options options, std::string name);
    Branch(Branch&&) noexcept = default;
    Branch& operator=(Branch&&) noexcept = default;
    Branch(const Branch&) = delete;
    const std::string& name() const { return name_; }
    const Replay& recording() const { return replay_; }
    const std::vector<Entry>& journal() const { return journal_; }
    const std::vector<Frame>& checkpoints() const { return frames_; }
    const Simulation& current() const { return *live_; }
    size_t retainedBytes() const { return retained_; }
    // Only inputs newly admitted at this tick. Pending inputs belong to Simulation.
    bool step(std::vector<Command> inputs = {});
    std::unique_ptr<Simulation> at(uint32_t tick) const;
    Branch fork(uint32_t tick, std::string name) const;
    void note(uint32_t tick, std::string text, bool bookmark);
    std::optional<Entry> find(std::string_view query, uint32_t start = 0) const;
    std::optional<uint32_t> firstDifference(const Branch& other) const;
    std::string encode() const;
    static Branch decode(Factory factory, Options options, const std::string& bytes);
    // Ownership of the immutable archive moves to the worker, never the World or a callback into it.
    std::future<bool> writeAsync(std::function<bool(const std::string&)> sink) const;
private:
    Factory factory_;
    Options options_;
    std::string name_;
    Replay replay_;
    std::unique_ptr<Simulation> live_;
    std::vector<Entry> journal_;
    std::vector<Frame> frames_;
    size_t retained_ = 0;
    void capture(bool forceFull);
    std::string materialize(size_t index) const;
    void verify(const Simulation& sim) const;
};
} // namespace aiverse::timeline
