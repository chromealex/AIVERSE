// What the operations of apps/editor/fledge/online_ops.fdg ask of the network code: whether the game client accepts the project's
// "online" block, and which queues the project's numbers allow.
#include "OnlineOps.h"
#include "FledgeOps.h"
#include "engine/net/LockstepMode.h"
#include "engine/net/MatchTicket.h"
#include "engine/net/lockstep/ProjectMultiplayer.h"
#include "engine/net/online/OnlineLua.h"

namespace nemi::editor {

Json onlineClient(const Workspace& ws, const Json& block) {
    using namespace nemi::net::lockstep;
    Json changed, out = Json::object(), modes = Json::object();
    if (block.isObject()) {
        changed = ws.project.manifest;
        changed.set("online", block);
    }
    const Json& game = block.isObject() ? changed : ws.project.manifest;
    try {
        const auto client = online::onlineConfigFromManifest(game, "");
        out.set("configured", Json::fromBool(bool(client)));
        if (client) out.set("compatibilityKey", Json::string(net::compatibilityKey(client->appVersion, client->protocol, client->map.empty() ? "default" : client->map)));
    } catch (const std::exception& e) {
        out.set("error", Json::string(e.what()));
    }
    const auto play = checkProjectMultiplayer(game);
    modes.set("multiplayerMode", Json::string(multiplayerModeName(play.mode)));
    modes.set("numericMode", Json::string(numericModeName(play.numericMode)));
    modes.set("lockstepQueuesAllowed", Json::fromBool(play.ok() && play.numericModeSet && play.numericMode == NumericMode::Deterministic));
    modes.set("buildNumericMode", Json::string(numericModeName(kNumericMode)));
    out.set("modes", std::move(modes));
    return out;
}

void registerOnlineOps(Workspace& ws) { registerFledgeOps(ws, "online"); }

} // namespace nemi::editor
