// Desktop stand-ins for the platform services, so that purchases, ads, consent, achievements, notifications and links can be built and
// tested without a phone. What they answer is engine/fledge/service_mocks.fdg. The bridge registers one when game.json "plugins" lists it
// (or NEMI_MOCK_PLUGINS=1); packaged builds leave this file out unless the game lists a mock (CMake NEMI_MOCK_PLUGINS).
//
//   NEMI_MOCK_STORE = purchased (default) | pending | cancelled | failed       outcome of purchase()
//   NEMI_MOCK_ADS = ok (default) | noreward | fail                             outcome of show()
//   NEMI_MOCK_ATT = authorized (default) | denied | restricted                 answer to the ATT prompt
//   NEMI_MOCK_CONSENT = granted (default) | denied | outside                   the player's answer / not in a consent region
//   NEMI_MOCK_LINK = <url>, NEMI_MOCK_DEFERRED_LINK = <url>                    the launch link, the ad link of the install
//   NEMI_MOCK_PUSH_OPENED = <json>                                             started from a notification with this data
//   NEMI_MOCK_ANALYTICS_LOG, NEMI_MOCK_SOCIAL_LOG = <file>                     every call appended as "method {json}"
#include "MockPlugins.h"

#include "engine/fledge/Call.h"
#include "engine/platform/Plugins.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <mutex>

namespace nemi::services {
namespace {
struct Kind { const char *name, *setting, *log; };
constexpr Kind kKinds[] = {
    {"mock-store", "NEMI_MOCK_STORE", nullptr},
    {"mock-ads", "NEMI_MOCK_ADS", nullptr},
    {"mock-analytics", "NEMI_MOCK_DEFERRED_LINK", "NEMI_MOCK_ANALYTICS_LOG"},
    {"mock-att", "NEMI_MOCK_ATT", nullptr},
    {"mock-social", nullptr, "NEMI_MOCK_SOCIAL_LOG"},
    {"mock-push", "NEMI_MOCK_PUSH_OPENED", nullptr},
    {"mock-links", "NEMI_MOCK_LINK", nullptr},
    {"mock-consent", "NEMI_MOCK_CONSENT", nullptr},
};

std::string env(const char* name) {
    const char* v = name ? std::getenv(name) : nullptr;
    return v ? v : "";
}

std::mutex& logMutex() { static std::mutex m; return m; }
std::vector<std::string>& analyticsLog() { static std::vector<std::string> v; return v; }

class Mock : public plugins::NativePlugin {
public:
    explicit Mock(const Kind& kind) : kind_(kind) {}
    void call(const std::string& method, const std::string& args, plugins::Reply reply) override {
        note(method, args);
        std::vector<std::string> said;
        {
            using namespace fledge::detail;
            const std::string set = env(kind_.setting);
            std::lock_guard<std::mutex> l(m_);
            const SmallMemory memory;
            said = texts(nemi_fdg_service_mock(given(kind_.name), given(state_), given(method), given(args), given(set), int64_t(std::time(nullptr))));
            state_ = said[0];
        }
        for (size_t i = 1; i + 1 < said.size(); i += 2) {
            if (said[i] == "=") reply.ok(said[i + 1]);
            else if (said[i] == "!") reply.fail(said[i + 1]);
            else plugins::emit(kind_.name, said[i], said[i + 1]);
        }
    }

private:
    void note(const std::string& method, const std::string& args) const {
        if (!kind_.log) return;
        const bool analytics = kind_.name == std::string("mock-analytics");
        if (analytics && method == "lifecycle") return;
        std::lock_guard<std::mutex> l(logMutex());
        if (analytics) analyticsLog().push_back(method + " " + args);
        if (const std::string path = env(kind_.log); !path.empty())
            if (FILE* f = std::fopen(path.c_str(), "a")) { std::fprintf(f, "%s %s\n", method.c_str(), args.c_str()); std::fclose(f); }
    }
    const Kind& kind_;
    std::mutex m_;
    std::string state_;
};
} // namespace

std::vector<std::string> mockAnalyticsLog(bool clear) {
    std::lock_guard<std::mutex> l(logMutex());
    std::vector<std::string> out = analyticsLog();
    if (clear) analyticsLog().clear();
    return out;
}

void registerMockPlugin(const std::string& name) {
    if (plugins::available(name)) return; // keep an already registered instance (and its state)
    for (const Kind& k : kKinds) if (name == k.name) plugins::registerPlugin(name, std::make_shared<Mock>(k));
}

void registerMockPlugins() {
    for (const Kind& k : kKinds) registerMockPlugin(k.name);
}

} // namespace nemi::services
