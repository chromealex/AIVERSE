#include "StudioTelemetry.h"

#include "apps/editor/fledge/EditorOps.h"
#include <chrono>
#include <cstdlib>
#include <utility>

namespace nemi::studio {
namespace {
std::string env(const char* name) {
    const char* v = std::getenv(name);
    return v ? std::string(v) : std::string();
}
// A step of apps/editor/fledge/studio_telemetry.fdg.
Json step(const char* name, const Json& params, const std::string& game = {}) {
    return fledge::editorStep("studio_telemetry", name, params, Json::object(), game)["result"];
}
Json turn(const Json& params, const std::string& typed, const std::string& gameJsonText) {
    Json asked = Json::object();
    asked.set("params", params);
    asked.set("typed", Json::string(typed));
    asked.set("computer", Json::string(env("NEMI_TELEMETRY_SERVER")));
    return step("turn", asked, gameJsonText);
}
}  // namespace

StudioTelemetry::StudioTelemetry(Fetch fetch) : fetch_(fetch ? std::move(fetch) : Fetch(pack::httpRequest)) {}

std::string StudioTelemetry::serverFor(const std::string& gameJsonText) const {
    return turn(Json::object(), server_, gameJsonText).getStr("server");
}

Json StudioTelemetry::status(const std::string& server) const {
    Json asked = Json::object();
    asked.set("server", Json::string(server));
    asked.set("token", Json::fromBool(!token_.empty() || !env("NEMI_TELEMETRY_READ_TOKEN").empty()));
    std::lock_guard<std::mutex> lock(state_->m);
    asked.set("fetching", Json::fromBool(state_->fetching));
    asked.set("error", Json::string(state_->error));
    asked.set("fetchedAt", Json::number(state_->fetchedAt));
    asked.set("summary", Json::string(state_->summary));
    asked.set("crash", Json::string(state_->crash));
    return step("shown", asked);
}

void StudioTelemetry::start(const std::string& url, bool crash) {
    pack::HttpCall call;
    call.url = url;
    call.timeoutMs = 10000;
    call.forbidRedirects = true;
    call.maxReplyBytes = 4u << 20;
    const std::string token = !token_.empty() ? token_ : env("NEMI_TELEMETRY_READ_TOKEN");
    if (!token.empty()) call.headers.emplace_back("Authorization", "Bearer " + token);
    uint64_t gen;
    {
        std::lock_guard<std::mutex> lock(state_->m);
        state_->fetching = true;
        state_->error.clear();
        gen = ++state_->generation;
    }
    std::weak_ptr<State> weak = state_;
    const bool started = fetch_(call, [weak, gen, crash](pack::HttpReply r) {
        auto s = weak.lock();
        if (!s) return;
        Json answer = Json::object();
        answer.set("status", Json::number(int64_t(r.status)));
        answer.set("late", Json::fromBool(r.timeout));
        answer.set("crash", Json::fromBool(crash));
        std::string wrong = step("heard", answer).str();
        std::lock_guard<std::mutex> lock(s->m);
        if (gen != s->generation) return;   // a newer request replaced this one
        s->fetching = false;
        s->error = std::move(wrong);
        if (!s->error.empty()) return;
        (crash ? s->crash : s->summary) = std::move(r.body);
        s->fetchedAt = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    });
    if (!started) {
        std::lock_guard<std::mutex> lock(state_->m);
        state_->fetching = false;
        state_->error = "No HTTP stack in this build";
    }
}

Json StudioTelemetry::handle(const Json& params, const std::string& gameJsonText) {
    const Json now = turn(params, server_, gameJsonText);
    if (params.getStr("action") == "connect") {
        server_ = now.getStr("typed");
        token_ = params.getStr("token");
        std::lock_guard<std::mutex> lock(state_->m);
        state_->summary.clear(); state_->crash.clear(); state_->error.clear(); state_->fetchedAt = 0; ++state_->generation; state_->fetching = false;
    }
    if (const std::string url = now.getStr("url"); !url.empty()) start(url, now.getBool("crash"));
    return status(now.getStr("server"));
}

}  // namespace nemi::studio
