#include "ShardJournal.h"
#ifndef __EMSCRIPTEN__
#include "engine/platform/StagedWrite.h"
#include "engine/world/RegionWalReader.h"
#include "engine/world/RegionWalWriter.h"
#include "engine/world/RegionWorldSessionLock.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace aiverse::net::shard {
namespace {
namespace fs = std::filesystem;
using Wal = world::RegionWalWriter;
using Result = world::RegionWalWrite;

class FileJournal final : public ShardJournal {
public:
    explicit FileJournal(fs::path folder) : folder_(std::move(folder)) {}

    uint64_t take(std::string& snapshot, std::vector<std::string>& records, std::string& why) override {
        std::error_code ec;
        fs::create_directories(folder_, ec);
        if (!lock_.held() && lock_.acquire(folder_) != world::RegionWorldLockResult::Ok) { why = "the journal is in use by another server"; return 0; }
        snapshot.clear(); records.clear();
        generation_ = 0;
        std::vector<fs::path> old;
        for (const auto& e : fs::directory_iterator(folder_, ec)) {
            const auto name = e.path().filename().string();
            if (name.starts_with("world.") && name.ends_with(".snapshot")) generation_ = std::max(generation_, number(name));
        }
        for (const auto& e : fs::directory_iterator(folder_, ec)) {
            const auto name = e.path().filename().string();
            if (name.starts_with("world.") && (number(name) != generation_ || name.ends_with(".new"))) old.push_back(e.path());
        }
        if (generation_) {
            std::ifstream in(file(".snapshot"), std::ios::binary);
            world::RegionWalFrame frame;
            const auto scan = world::RegionWalReader::scan(in, 0, [&](const world::RegionWalFrame& f) { snapshot.append(f.payload.begin(), f.payload.end()); return true; });
            if (scan.status != world::RegionWalScan::End || !scan.frames) { why = "the snapshot is damaged"; return 0; }
        }
        if (wal_.open(file(".wal"), 0, true) != Result::Ok) { why = "the journal is damaged"; return 0; }
        std::ifstream in(file(".wal"), std::ios::binary);
        bool good = true;
        world::RegionWalReader::scan(in, 0, [&](const world::RegionWalFrame& f) { return good = unpack(f.payload, records); });
        if (!good) { why = "the journal is damaged"; return 0; }
        for (const auto& p : old) fs::remove(p, ec); // left by a crash between two generations
        return ++lease_;
    }
    bool append(uint64_t lease, const std::vector<std::string>& records) override {
        if (!lease || lease != lease_) return false;
        for (size_t i = 0; i < records.size();) {
            world::RegionWalFrame f{wal_.lastSequence() + 1, {}};
            do pack(records[i++], f.payload); while (i < records.size() && f.payload.size() + records[i].size() + 4 <= kFrame);
            if (wal_.append(f) != Result::Ok) return lose();
        }
        return true;
    }
    bool replace(uint64_t lease, const std::string& snapshot) override {
        if (!lease || lease != lease_) return false;
        std::string bytes;
        uint64_t sequence = 0;
        for (size_t at = 0; at < snapshot.size() || !sequence; at += kFrame) {
            const auto part = snapshot.substr(at, kFrame);
            std::vector<uint8_t> out;
            if (!world::RegionWalCodec::encode({++sequence, {part.begin(), part.end()}}, out)) return lose();
            bytes.append(out.begin(), out.end());
        }
        const uint64_t before = generation_++;
        std::error_code ec;
        fs::remove(file(".wal"), ec); // never published: the snapshot that names it does not exist yet
        Wal next;
        if (next.open(file(".wal")) != Result::Ok) return lose();
        next.close();
        try {
            const auto name = file(".snapshot").filename().string();
            platform::stagedWrite(folder_, name, name + ".new", bytes, "world snapshot");
        } catch (const std::exception&) { return lose(); }
        // Opening the new records again also puts the folder entries of both files on disk.
        if (wal_.open(file(".wal")) != Result::Ok) return lose();
        for (const char* kind : {".snapshot", ".wal"}) fs::remove(folder_ / ("world." + std::to_string(before) + kind), ec);
        return true;
    }

private:
    static constexpr size_t kFrame = 8u << 20;
    static uint64_t number(const std::string& name) { return std::strtoull(name.c_str() + 6, nullptr, 10); }
    static void pack(const std::string& r, std::vector<uint8_t>& out) {
        for (int i = 0; i < 4; ++i) out.push_back(uint8_t(r.size() >> (8 * i)));
        out.insert(out.end(), r.begin(), r.end());
    }
    static bool unpack(const std::vector<uint8_t>& in, std::vector<std::string>& out) {
        for (size_t at = 0; at < in.size();) {
            if (in.size() - at < 4) return false;
            size_t n = 0;
            for (int i = 0; i < 4; ++i) n |= size_t(in[at++]) << (8 * i);
            if (n > in.size() - at) return false;
            out.emplace_back(in.begin() + std::ptrdiff_t(at), in.begin() + std::ptrdiff_t(at + n));
            at += n;
        }
        return true;
    }
    fs::path file(const char* kind) const { return folder_ / ("world." + std::to_string(generation_) + kind); }
    bool lose() { ++lease_; wal_.close(); return false; }

    fs::path folder_;
    world::RegionWorldSessionLock lock_;
    Wal wal_;
    uint64_t lease_ = 0, generation_ = 0;
};
} // namespace

std::unique_ptr<ShardJournal> openFileJournal(const std::string& folder) { return std::make_unique<FileJournal>(folder); }
} // namespace aiverse::net::shard
#endif
