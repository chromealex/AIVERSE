// Store, ads, analytics and the other services of a game: what their plugins are told and how the answers are read, with the digest
// of the C++ before the move.
#include "by_order.h"
#include "engine/platform/PluginJson.h"
#include "engine/platform/Plugins.h"
#include "engine/services/Ads.h"
#include "engine/services/Analytics.h"
#include "engine/services/Consent.h"
#include "engine/services/Links.h"
#include "engine/services/Privacy.h"
#include "engine/services/Push.h"
#include "engine/services/Social.h"
#include "engine/services/Store.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <random>

using namespace nemi;

namespace {
std::mt19937_64 numbers(7);
std::string heard; // all that plugins and callbacks got

int upTo(int count) { return int(numbers() % uint64_t(count)); }
template <size_t N> std::string one(const char* const (&of)[N]) { return of[upTo(int(N))]; }

void note(std::initializer_list<std::string_view> texts) {
    for (const auto text : texts) (heard += text) += '|';
    heard += '\n';
}

std::string word() {
    static const char* const words[] = {"gems", "noads", "com.x.noads", "a", "id", "", "x y", "\"q\"", "\\n", "п\xd1\x80", "\t", "true", "12", "app.x", "%41+b"};
    return one(words);
}

std::string value(int depth);
std::string object(int depth) {
    static const char* const names[] = {"id", "productId", "state", "token", "orderId", "error", "receipt", "restored", "title", "description", "price",
                                        "priceMicros", "currency", "type", "shown", "rewarded", "url", "deferred", "data", "status", "canRequestAds",
                                        "personalized", "optionsRequired", "granted", "value", "name", "language", "unlocked", "progress", "a"};
    std::string out = "{";
    for (int i = 0, count = upTo(12); i < count; ++i) out += (i ? "," : "") + plugins::json::quote(one(names)) + ":" + value(depth + 1);
    return out + "}";
}
std::string value(int depth) {
    static const char* const written[] = {"0", "1", "-1", "990000", "1.50", "2e3", "0.1", "123456789012", "true", "false", "null"};
    static const char* const states[] = {"purchased", "restored", "pending", "cancelled", "canceled", "notRequired", "required", "obtained", "denied",
                                         "authorized", "restricted", "subscription", "non_consumable", "nonConsumable"};
    switch (upTo(depth > 2 ? 3 : 5)) {
        case 0: return one(written);
        case 1: return plugins::json::quote(word());
        case 2: return plugins::json::quote(one(states));
        case 3: return object(depth);
        default: return "[" + object(depth) + "," + value(depth + 1) + "]";
    }
}
std::string answer() {
    const int kind = upTo(10);
    return kind == 0 ? "{broken" : kind == 1 ? "" : kind < 4 ? "[" + object(1) + "," + object(1) + "]" : object(0);
}

struct Listening : plugins::NativePlugin {
    std::string name;
    explicit Listening(std::string of) : name(std::move(of)) {}
    void call(const std::string& method, const std::string& args, plugins::Reply reply) override {
        note({name, method, args});
        if (method == "init") return reply.ok();
        if (upTo(5) == 0) reply.fail(upTo(3) ? "no" : "cancelled");
        else reply.ok(answer());
        if (upTo(6) == 0) plugins::emit(name, upTo(2) ? "purchase" : "link", answer());
    }
};

std::string flag(bool on) { return on ? "yes" : "no"; }
std::string shown(const store::Purchase& p) {
    return p.productId + "," + std::to_string(int(p.state)) + "," + p.token + "," + p.orderId + "," + p.error + "," + p.receipt + "," + flag(p.restored);
}
auto done(const char* what) {
    return [what](bool ok, const std::string& error) { note({what, flag(ok), error}); };
}

void shop() {
    switch (upTo(4)) {
        case 0:
            return store::products([](bool ok, const std::vector<store::Product>& all, const std::string& error) {
                note({"products", flag(ok), error});
                for (const auto& p : all) note({p.id, p.title, p.description, p.price, std::to_string(p.priceMicros), p.currency, std::to_string(int(p.type))});
            }, {word(), word()});
        case 1: return store::purchase(word(), [](const store::Purchase& p) { note({"bought", shown(p)}); });
        case 2:
            return store::restore([](bool ok, const std::vector<store::Purchase>& all, const std::string& error) {
                note({"restored", flag(ok), error});
                for (const auto& p : all) note({shown(p)});
            });
        default: {
            store::Purchase bought;
            bought.productId = word();
            bought.token = word();
            store::finish(bought, done("finished"));
        }
    }
}

void measure() {
    static const double amounts[] = {0, 1.5, -2, 1e6, .25};
    const double amount = amounts[upTo(5)];
    switch (upTo(6)) {
        case 0: return analytics::event(word(), answer());
        case 1: return analytics::design(word(), answer(), upTo(2) ? std::optional(amount) : std::nullopt);
        case 2: return analytics::progression(analytics::Progression(upTo(3)), "w:" + word() + "::" + word() + ":d", answer(), int64_t(numbers() >> 12));
        case 3: return analytics::resource(analytics::Flow(upTo(2)), word(), amount, word(), word(), answer());
        case 4: return analytics::purchase(word(), int64_t(numbers() >> 12), word(), word(), word(), answer(), answer());
        default:
            analytics::setUserId(word());
            analytics::setUserProperty(word(), word());
            note({analytics::cleanFields(answer())});
    }
}

void company() {
    switch (upTo(7)) {
        case 0: return social::user([](const social::User& u) { note({u.id, u.name, u.language, u.country, flag(u.ok), u.error}); });
        case 1: return social::unlock(word(), done("unlocked"));
        case 2:
            return social::achievements([](bool ok, const std::vector<social::Achievement>& all, const std::string& error) {
                note({"achievements", flag(ok), error});
                for (const auto& a : all) note({a.id, a.name, a.description, flag(a.unlocked), std::to_string(a.unlockTime)});
            });
        case 3: return social::progress(word(), upTo(5), upTo(5));
        case 4: return social::setStat(word(), upTo(9) * .25);
        case 5: return social::setPresence(word(), word());
        default: return social::invite(word(), word());
    }
}

void messages() {
    switch (upTo(6)) {
        case 0: {
            push::Local local;
            local.id = word();
            local.title = word();
            local.body = word();
            local.delay = upTo(9000) / 8.0;
            local.category = word();
            local.tag = word();
            local.data = answer();
            return push::schedule(local, done("scheduled"));
        }
        case 1: return push::requestPermission([](bool granted) { note({"push", flag(granted)}); });
        case 2: return push::token([](const std::string& token) { note({"token", token}); });
        case 3: return links::initial([](const links::Link& l) { note({"first link", l.url, l.source, l.dataJson}); });
        case 4:
            return consent::request([](const consent::Result& r) {
                note({consent::name(r.status), flag(r.canRequestAds), flag(r.personalized), flag(r.privacyOptionsRequired), r.error});
            }, upTo(2));
        default: return privacy::requestTracking([](privacy::Tracking t) { note({"tracking", privacy::name(t)}); });
    }
}

void address() {
    static const char* const parts[] = {":", "/", "//", "?", "&", "=", "#", "%41", "%4", "%zz", "+", "a", "game", "x y", "%2F", "п"};
    std::string url;
    for (int i = upTo(12); i > 0; --i) url += one(parts);
    const auto link = links::parse(url);
    note({url, link.scheme, link.host, link.path});
    for (const auto& [name, text] : link.query) note({name, text});
}
} // namespace

int main() {
    plugins::configureGame(R"({"store": {"providers": "shop", "x": 1, "products": [{"id": "gems"}, {"id": "noads", "type": "non_consumable", "ids": "com.x.noads"}, {"id": ""},
        {"type": 3}, {"id": "a", "type": "subscription", "ids": {"linux": "L", "android": "A", "windows": "L", "macos": "L"}}]},
        "ads": {"providers": ["nobody", "adverts"]}, "analytics": {"providers": ["counts", "counts", "adverts"]}, "social": {"providers": "club"},
        "push": {"providers": "post"}, "links": {"providers": "post"}, "consent": {"providers": "club"}, "privacy": {"providers": "club"}})");
    for (const char* name : {"shop", "adverts", "counts", "club", "post"}) plugins::registerPlugin(name, std::make_shared<Listening>(name));
    store::onPurchase([](const store::Purchase& p) { note({"news", shown(p)}); });
    links::onLink([](const links::Link& l) { note({"link", l.url, l.source, flag(l.deferred), l.dataJson}); });
    for (int i = 0; i < 4000; ++i) {
        switch (upTo(6)) {
            case 0: shop(); break;
            case 1: ads::show(ads::Format(upTo(3)), [](const ads::ShowResult& r) { note({"ad", flag(r.shown), flag(r.rewarded), r.error}); }, word()); break;
            case 2: measure(); break;
            case 3: company(); break;
            case 4: messages(); break;
            default: address();
        }
        plugins::pump();
        plugins::pump();
    }
    note({store::provider(), ads::provider(), social::provider(), push::provider(), consent::provider(), privacy::provider(), std::to_string(int(store::typeOf("a")))});
    uint64_t digest = 0xcbf29ce484222325ull;
    for (const unsigned char c : heard) digest = (digest ^ c) * 0x100000001b3ull;
    if (std::getenv("NEMI_SERVICES_TRACE")) std::fputs(heard.c_str(), stdout);
    std::printf("services: %zu bytes, %016llx\n", heard.size(), static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == BY_ORDER(0xcd4002c9c01fa147ull, 0xc2df522d70defb5cull));
}
