// Replaceable, unordered snapshots. Loss never blocks the reliable command stream.
// At most one incomplete message and one completed message are retained per peer.
// The code is Fledge (engine/fledge/net_link.fdg).
#pragma once
#include "Reliable.h"
#include <optional>

namespace nemi::net {

class LatestChannel {
public:
    void queue(const Bytes& message);   // more than 128 KiB are dropped
    void flush(uint32_t token, const std::function<void(const Bytes&)>& send);
    // Payload of a Latest packet (after the header). Returns false on malformed input.
    bool receive(std::span<const uint8_t> body);
    bool recv(Bytes& out);

private:
    struct State {   // laid out as in net_link.fdg
        uint32_t sent = 0, coming = 0, delivered = 0;
        int32_t slices = 0, missing = 0, last = 0, wanted = 0;
    };
    State state_;
    std::optional<Bytes> out_, in_;
    Bytes room_;                        // slices of the snapshot that is coming in
    std::vector<char> have_;
};

} // namespace nemi::net
