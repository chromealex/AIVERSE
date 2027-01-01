#pragma once
#include "engine/core/SaveFormat.h"
#include "engine/sim/Replay.h"
#include "engine/pack/Sha256.h"
#include "engine/fledge/ClientFiles.h"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <random>

namespace nemi::client {
// The layout of the files is in Fledge (engine/fledge/match_file.fdg).
struct MatchFile {
    std::string map, setup, simulation;
    uint64_t seed = 0, contentHash = 0;
    std::vector<std::pair<uint8_t,std::string>> bots;
    Replay replay;
    bool nativeReplay = false;
};

class MatchFiles {
public:
    static const char* fileSuffix(bool replay) { return suffix(replay); }   // LivePatch Stage 36 relaunch slot
    static bool validName(const std::string& name) {
        return fledge::files::isMatchName(name);
    }
    static std::vector<std::string> list(const std::filesystem::path& root, bool replay) {
        std::vector<std::string> names;
        std::error_code ec;
        for (std::filesystem::directory_iterator it(root,ec), end; !ec && it != end; it.increment(ec)) {
            const auto& path = it->path();
            const auto name = path.stem().string();
            const int kind = it->is_regular_file(ec) ? fledge::files::matchKind(name, path.extension().string(), replay) : 0;
            if (kind) names.push_back(kind == 1 ? name : name+".rpl");
        }
        std::sort(names.begin(),names.end());
        return names;
    }
    static bool write(const std::filesystem::path& root,const std::string& name,bool replay,
                      const MatchFile& data,std::string& error) {
        if (!validName(name)) { error="Invalid slot name"; return false; }
        if (!replay && (data.simulation.empty() || data.bots.size()>255)) { error="Incomplete match snapshot"; return false; }
        const std::string record = replay ? data.replay.encode() : std::string();
        const std::string& body = replay ? record : data.simulation;
        size_t size = body.size() + data.map.size() + data.setup.size() + 35; // with the numbers of the head
        ByteWriter players;
        if (!replay) {
            players.u8(uint8_t(data.bots.size()));
            for (const auto& [player,state] : data.bots) { players.u8(player); players.str(state); }
        }
        size += players.buf.size();
        if (size > maxBytes) { error="Match file exceeds size limit"; return false; }
        const auto head = fledge::files::matchHead(data.map, data.setup, data.seed, data.contentHash, replay, body.size());
        std::error_code ec;
        std::filesystem::create_directories(root,ec);
        if (ec) { error=ec.message(); return false; }
        const auto target = root/(name+suffix(replay));
        auto temp = target;
        temp += "." + std::to_string(std::random_device{}()) + ".tmp";
        std::ofstream out(temp,std::ios::binary|std::ios::trunc);
        out.write(reinterpret_cast<const char*>(head.data()), std::streamsize(head.size()));
        out.write(body.data(), std::streamsize(body.size()));
        out.write(reinterpret_cast<const char*>(players.buf.data()), std::streamsize(players.buf.size()));
        out.close();
        if (out) std::filesystem::rename(temp,target,ec);
        if (!out || ec) {
            error = ec ? ec.message() : "Could not write match file";
            std::filesystem::remove(temp,ec);
            return false;
        }
        return true;
    }
    static bool read(const std::filesystem::path& root,const std::string& name,bool replay,
                     MatchFile& result,std::string& error) {
        const bool native = replay && name.size()>4 && name.substr(name.size()-4)==".rpl";
        const auto stem = native ? name.substr(0,name.size()-4) : name;
        if (!validName(stem)) { error="Invalid slot name"; return false; }
        return readPath(root/(native ? name : name+suffix(replay)), replay, native, nullptr, result, error);
    }

    // GPU-TWIN: exempt — bounded, opt-in file admission before local playback.
    static bool readLocalReplay(const std::filesystem::path& path, const char* expectedSha256,
                                MatchFile& result, std::string& error) {
        std::error_code ec;
        const bool native = path.extension() == ".rpl";
        if (!path.is_absolute() || (!native && path.extension() != suffix(true)) ||
            !validName(path.stem().string()) ||
            !std::filesystem::is_regular_file(std::filesystem::symlink_status(path, ec))) {
            error = "Invalid local replay";
            return false;
        }
        // Keep the exact path. A slot lookup would reinterpret a stem ending in .rpl.
        return readPath(path, true, native, expectedSha256, result, error);
    }

private:
    static bool readPath(const std::filesystem::path& path, bool replay, bool native,
                         const char* expectedSha256, MatchFile& result, std::string& error) {
        std::error_code ec;
        const auto size = std::filesystem::file_size(path,ec);
        if (ec || size > maxBytes) { error=ec ? ec.message() : "Match file exceeds size limit"; return false; }
        std::ifstream in(path,std::ios::binary);
        std::string bytes(size_t(size),'\0');
        if (!in.read(bytes.data(),std::streamsize(size))) { error="Could not read match file"; return false; }
        if (expectedSha256) {
            const auto digest = pack::sha256(bytes.data(), bytes.size());
            if (in.peek() != std::char_traits<char>::eof() || pack::toHex(digest.data(),digest.size()) != expectedSha256) {
                error = "Local replay changed";
                return false;
            }
        }
        if (native) {
            MatchFile data;
            if (!data.replay.decode(bytes,&error)) return false;
            data.nativeReplay = true;
            data.map = data.replay.mapPath; data.seed = data.replay.seed; data.contentHash = data.replay.dataHash;
            data.setup = R"({"spectator":true,"human":1})";
            result = std::move(data);
            return true;
        }
        std::array<fledge::files::PlayerPlace, 255> players;
        const auto at = fledge::files::matchPlaces({reinterpret_cast<const uint8_t*>(bytes.data()),bytes.size()}, replay, players);
        using fledge::files::MatchFault;
        if (at.fault == MatchFault::Unknown) { error="Unsupported match file"; return false; }
        // The generation is told before the client tries to locate the old map or compare data hashes.
        if (at.fault == MatchFault::Old) { error=kLegacySaveError; return false; }
        MatchFile data;
        if (replay && !data.replay.decode(bytes.substr(size_t(at.body),size_t(at.bodySize)),&error)) return false;
        if (at.fault != MatchFault::None) { error="Invalid match file"; return false; }
        data.map=bytes.substr(size_t(at.map),size_t(at.mapSize)); data.setup=bytes.substr(size_t(at.setup),size_t(at.setupSize));
        data.seed=at.seed; data.contentHash=at.content;
        if (!replay) {
            for (int i=0; i<at.players; ++i)
                data.bots.emplace_back(uint8_t(players[size_t(i)].player),bytes.substr(size_t(players[size_t(i)].at),size_t(players[size_t(i)].size)));
            data.simulation=bytes.substr(size_t(at.body),size_t(at.bodySize));
        }
        result=std::move(data);
        return true;
    }
    static constexpr size_t maxBytes=256u<<20;
    static const char* suffix(bool replay) { return replay ? ".avreplay" : ".avsave"; }
};
} // namespace nemi::client
