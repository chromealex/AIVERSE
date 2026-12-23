// Where a world server keeps what it must not lose: one snapshot and the records since. One owner at a time: taking the
// journal ends the right of the previous owner to write, so a server that only looked dead cannot continue beside its
// replacement.
#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::net::shard {
class ShardJournal {
public:
    virtual ~ShardJournal() = default;
    // Takes the journal; 0 when another process holds it. Records that were cut off by a crash are gone, damaged ones fail.
    virtual uint64_t take(std::string& snapshot, std::vector<std::string>& records, std::string& why) = 0;
    // All records are on disk when this returns true. False: nothing may be sent any more.
    virtual bool append(uint64_t lease, const std::vector<std::string>& records) = 0;
    // The snapshot takes the place of everything before it, or nothing changes.
    virtual bool replace(uint64_t lease, const std::string& snapshot) = 0;
};

// In memory: tests, a trial inside one process, the web demo.
class MemoryJournal final : public ShardJournal {
public:
    uint64_t take(std::string& snapshot, std::vector<std::string>& records, std::string&) override {
        snapshot = snapshot_; records = records_;
        return ++lease_;
    }
    bool append(uint64_t lease, const std::vector<std::string>& records) override {
        if (lease != lease_ || !write()) return false;
        records_.insert(records_.end(), records.begin(), records.end());
        return after();
    }
    bool replace(uint64_t lease, const std::string& snapshot) override {
        if (lease != lease_ || !write()) return false;
        snapshot_ = snapshot; records_.clear();
        return after();
    }
    // The machine stops at the write with this number, before or after its bytes reach the disk. 0 = never.
    void stopAt(uint64_t write, bool stored) { stop_ = write; stored_ = stored; }
    uint64_t writes() const { return writes_; }
    size_t bytes() const { size_t n = snapshot_.size(); for (const auto& r : records_) n += r.size(); return n; }
private:
    bool write() { return ++writes_ != stop_ || stored_; }
    bool after() const { return writes_ != stop_; }
    std::string snapshot_;
    std::vector<std::string> records_;
    uint64_t lease_ = 0, writes_ = 0, stop_ = 0;
    bool stored_ = false;
};

#ifndef __EMSCRIPTEN__
// In a folder of its own: `world.<n>.snapshot` published by rename, `world.<n>.wal` in the frames of the region WAL.
std::unique_ptr<ShardJournal> openFileJournal(const std::string& folder);
#endif
} // namespace aiverse::net::shard
