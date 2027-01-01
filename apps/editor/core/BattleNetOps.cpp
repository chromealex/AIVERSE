#include "BattleNetOps.h"
#include "apps/battle/BattleLoad.h"
#include <stdexcept>

namespace nemi::editor {

Json simulateBattles(const Json& p) {
    battle::BattleLoadConfig cfg;
    bool found = true;
    const auto whole = [&p](const char* key) { return uint32_t(p[key].integer()); };
    cfg.link = net::linkPreset(p.getStr("profile"), &found);
    if (!found) throw std::runtime_error("profile: lan, wifi, 4g, 3g or bad");
    if (p.has("loss")) cfg.link.lossPercent = whole("loss");
    if (p.has("latency")) cfg.link.latencyMs = whole("latency");
    if (p.has("jitter")) cfg.link.jitterMs = whole("jitter");
    cfg.matches = whole("matches");
    cfg.playersPerMatch = whole("players");
    cfg.seconds = whole("seconds");
    cfg.tickRate = whole("tickRate");
    cfg.seed = uint64_t(p["seed"].integer());
    cfg.suspendOne = p.getBool("suspend");
    cfg.rebindOne = p.getBool("rebind");
    cfg.settings = net::battleSettings(cfg.tickRate);
    const std::pair<const char*, uint32_t*> own[] = {{"inputDelay", &cfg.settings.inputDelay}, {"rollbackWindow", &cfg.settings.rollbackWindow},
                                                     {"lagToleranceMs", &cfg.settings.lagToleranceMs}};
    for (const auto& [key, to] : own)
        if (p.has(key)) {
            *to = whole(key);
            cfg.customSettings = true;
        }
    const auto r = battle::runBattleLoad(cfg);
    Json out = Json::object(), settings = Json::object();
    const auto put = [&out](const char* key, auto n) { out.set(key, Json::number(int64_t(n))); };
    const auto part = [&out](const char* key, double v, int digits) { out.set(key, Json::number(v, digits)); };
    put("matches", r.matches);
    put("finished", r.finished);
    put("resultsAgreed", r.consensus);
    put("desyncs", r.desyncs);
    put("rollbacks", r.rollbacks);
    put("maxRollbackTicks", r.maxRollback);
    put("stalledUpdates", r.stalls);
    part("aheadOfConfirmationAvgTicks", r.aheadAvg, 2);
    put("aheadOfConfirmationMaxTicks", r.aheadMax);
    part("serverUpdateP99Ms", r.serverUpdateP99Ms, 3);
    part("serverCpuShare", r.serverCpuShare, 4);
    part("upBytesPerSecPerPlayer", r.upBytesPerSec, 0);
    part("downBytesPerSecPerPlayer", r.downBytesPerSec, 0);
    put("reconnects", r.reconnects);
    put("migrations", r.migrations);
    put("predicted", r.predictedTicks);
    settings.set("tickRate", Json::number(int64_t(cfg.settings.tickRate)));
    for (const auto& [key, value] : own) settings.set(key, Json::number(int64_t(*value)));
    out.set("settings", settings);
    out.set("summary", Json::string(r.summary()));
    return out;
}

} // namespace nemi::editor
