#include "LanDiscovery.h"
#ifndef __EMSCRIPTEN__
#include "../core/Hash.h"
#include "engine/fledge/NetSecure.h"
#include <algorithm>

namespace nemi::net {
namespace {
uint64_t gameKey(const std::string& game) { Hasher hash; hash.str(game); return hash.value(); }
}

void LanDiscovery::close() {
    socket_.close(); hosts_.clear(); relayPort_ = 0; nextQuery_ = 0; query_ = 0;
}

bool LanDiscovery::browse(const std::string& game, const std::string& broadcast) {
    close();
    gameId_ = gameKey(game);
    return Address::resolve(broadcast,port,broadcast_,true) && socket_.openBroadcast(0);
}

bool LanDiscovery::advertise(const std::string& game, const std::string& label, uint16_t relayPort) {
    close();
    if (!relayPort || !socket_.openBroadcast(port)) return false;
    gameId_ = gameKey(game); label_ = label.substr(0,60); relayPort_ = relayPort;
    return true;
}

void LanDiscovery::update(uint64_t now) {
    if (!socket_.isOpen()) return;
    if (!relayPort_ && now >= nextQuery_) {
        ++query_;
        const auto packet = fledge::net::lanWrite(fledge::net::kLanCall, gameId_, query_, 0, {});
        socket_.sendBroadcast(broadcast_, packet.data(), packet.size());
        nextQuery_ = now + 1500;
    }
    for (int i=0; i<32; ++i) {
        uint8_t bytes[fledge::net::kLanSize + 1];
        Address sender;
        const auto n = socket_.recvFrom(sender,bytes,sizeof(bytes));
        if (n < 0) break;
        const auto word = fledge::net::lanRead({bytes, size_t(n)}, gameId_);
        if (relayPort_ && word.kind == fledge::net::kLanCall) {
            const auto reply = fledge::net::lanWrite(fledge::net::kLanAnswer, gameId_, word.call, relayPort_, label_);
            socket_.sendTo(sender, reply.data(), reply.size());
        } else if (!relayPort_ && word.kind == fledge::net::kLanAnswer && word.call == query_) {
            const std::string label(reinterpret_cast<const char*>(bytes) + fledge::net::kLanLabel, size_t(word.labelSize));
            const auto source = sender.str();
            const auto split = source.rfind(':');
            if (split==std::string::npos) continue;
            const auto address = source.substr(0,split+1)+std::to_string(word.port);
            if (hosts_.size()<128 || hosts_.count(address)) hosts_[address] = {label,now};
        }
    }
    for (auto it=hosts_.begin(); it!=hosts_.end();) {
        if (now-it->second.lastSeen>5000) it=hosts_.erase(it);
        else ++it;
    }
}
} // namespace nemi::net
#endif
