#pragma once
#include "engine/data/Json.h"
#include <charconv>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>

namespace aiverse::net::replica {

// GPU-TWIN: exempt — bounded field authorization and reliable message I/O.
// Attach to a World entity. A qualified name indexes dynamic gameplay data,
// never memory offsets or writable fields of native simulation components.
class EcsFields {
    enum class Audience { Server, Owner, Public };
    struct Entry {
        int32_t value, low, high;
        Audience audience;
        bool ownerWrites;
    };
    std::map<std::string, Entry> entries_;
    bool dirty_ = true;

    static int32_t number(const Json& j) {
        const auto s = j.dump(-1);
        int32_t n = 0;
        auto [end, error] = std::from_chars(s.data(), s.data() + s.size(), n);
        if (!j.isNumber() || error != std::errc{} || end != s.data() + s.size())
            throw std::runtime_error("replication requires signed 32-bit integer literals");
        return n;
    }

public:
    // 32 entries with 64-byte keys and signed int32 values fit in a 4096-byte field.
    static EcsFields read(const Json& scene) {
        EcsFields result;
        if (!scene.has("replication")) return result;
        const auto& rows = scene["replication"];
        if (!rows.isArray() || rows.size() > 32) throw std::runtime_error("expected up to 32 replication fields");
        for (const auto& row : rows.items()) {
            auto key = row.getStr("key"), visible = row.getStr("read"), writer = row.getStr("write");
            const auto dot = key.find('.');
            if (row.size() != 6 || key.size() > 64 || dot == std::string::npos || !dot || dot + 1 == key.size() ||
                key.find('.', dot + 1) != std::string::npos ||
                key.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.") != std::string::npos)
                throw std::runtime_error("expected Component.field and six replication properties");
            Audience audience = Audience::Server;
            if (visible == "public") audience = Audience::Public;
            else if (visible == "owner") audience = Audience::Owner;
            else if (visible != "server") throw std::runtime_error("unknown replication audience");
            if (writer != "server" && (writer != "owner" || audience == Audience::Server))
                throw std::runtime_error("invalid replication writer");
            Entry e{number(row["initial"]), number(row["min"]), number(row["max"]), audience, writer == "owner"};
            if (e.value < e.low || e.value > e.high || !result.entries_.emplace(key, e).second)
                throw std::runtime_error("duplicate field or invalid replication bounds");
        }
        return result;
    }

    bool empty() const { return entries_.empty(); }
    std::optional<int32_t> get(const std::string& key) const {
        auto it = entries_.find(key);
        if (it == entries_.end()) return {};
        return it->second.value;
    }

    // Only the authenticated host chooses the request origin.
    enum class Origin { Server, VerifiedOwner };
    bool set(const std::string& key, int64_t value, Origin origin) {
        auto it = entries_.find(key);
        if (it == entries_.end()) return false;
        auto& e = it->second;
        if ((origin != Origin::Server && !e.ownerWrites) || value < e.low || value > e.high) return false;
        if (value != e.value && e.audience != Audience::Server) dirty_ = true;
        e.value = int32_t(value);
        return true;
    }

    // Coalesce writes until the next broadcast. Private and public states
    // are separate complete projections. Server-only names never go on wire.
    bool project(std::string& shared, std::string& owner) {
        if (!dirty_) return false;
        Json a = Json::object(), b = Json::object();
        for (const auto& [key, e] : entries_) {
            if (e.audience == Audience::Server) continue;
            (e.audience == Audience::Public ? a : b).set(key, Json::number(int64_t(e.value)));
        }
        shared = a.size() ? a.dump(-1) : "";
        owner = b.size() ? b.dump(-1) : "";
        dirty_ = false;
        return true;
    }
};
} // namespace aiverse::net::replica
