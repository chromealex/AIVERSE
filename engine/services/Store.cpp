// What the store hears and says is made by engine/fledge/service_text.fdg.
#include "Store.h"

#include "ServiceProvider.h"
#include "engine/fledge/Call.h"
#include "engine/platform/Plugins.h"

namespace nemi::store {
namespace {
using namespace fledge::detail;

constexpr const char* kNone = "no store on this platform";

struct State {
    bool loaded = false;
    std::string provider;
    std::vector<std::string> goods; // the catalog of game.json: id, id at the store and type of each product
    std::function<void(const Purchase&)> handler;
    int listener = 0;
};
State& S() { static State s; return s; }

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    const std::string block = plugins::gameSection("store");
    {
        const SmallMemory memory;
        s.goods = texts(nemi_fdg_store_catalog(given(block)));
    }
    s.provider = services::firstProvider("store", "appstore googleplay rustore yandex-games steam mock-store");
}

ProductType typeNamed(const std::string& s) { return s == "nonConsumable" ? ProductType::NonConsumable : s == "subscription" ? ProductType::Subscription : ProductType::Consumable; }

std::vector<Purchase> bought(const std::string& reply, bool list) {
    const SmallMemory memory;
    const auto rows = texts(nemi_fdg_store_bought(GivenTexts(S().goods), given(reply), list));
    std::vector<Purchase> out;
    for (size_t i = 0; i + 6 < rows.size(); i += 7) {
        const std::string& state = rows[i + 1];
        out.push_back({rows[i], state == "purchased" ? PurchaseState::Purchased : state == "pending" ? PurchaseState::Pending : state == "cancelled" ? PurchaseState::Cancelled : PurchaseState::Failed,
                       rows[i + 2], rows[i + 3], rows[i + 4], rows[i + 5], !rows[i + 6].empty()});
    }
    return out;
}

void ensureListener() {
    State& s = S();
    if (s.listener || s.provider.empty()) return;
    s.listener = plugins::addListener(s.provider, [](const std::string& ev, const std::string& data) {
        if (ev == "purchase" && S().handler) S().handler(bought(data, false).at(0));
    });
}
} // namespace

bool available() { load(); return !S().provider.empty(); }
std::string provider() { load(); return S().provider; }
ProductType typeOf(const std::string& id) {
    load();
    const SmallMemory memory;
    return typeNamed(text(nemi_fdg_store_type(GivenTexts(S().goods), given(id))));
}

void products(std::function<void(bool, const std::vector<Product>&, const std::string&)> cb, const std::vector<std::string>& ids) {
    if (!available()) { if (cb) cb(false, {}, kNone); return; }
    std::string args;
    {
        const SmallMemory memory;
        args = text(nemi_fdg_store_wares_message(GivenTexts(S().goods), GivenTexts(ids)));
    }
    plugins::call(S().provider, "products", args, [cb](const plugins::Result& r) {
        if (!cb) return;
        if (!r.ok) { cb(false, {}, r.error); return; }
        std::vector<std::string> rows;
        {
            const SmallMemory memory;
            rows = texts(nemi_fdg_store_wares(GivenTexts(S().goods), given(r.data)));
        }
        std::vector<Product> out;
        for (size_t i = 0; i + 6 < rows.size(); i += 7)
            out.push_back({rows[i], rows[i + 1], rows[i + 2], rows[i + 3], std::strtoll(rows[i + 4].c_str(), nullptr, 10), rows[i + 5], typeNamed(rows[i + 6])});
        cb(true, out, "");
    });
}

void purchase(const std::string& productId, std::function<void(const Purchase&)> cb) {
    load();
    ensureListener();
    Purchase failed;
    failed.productId = productId;
    failed.error = kNone;
    if (!available()) { if (cb) cb(failed); return; }
    std::string args;
    {
        const SmallMemory memory;
        args = text(nemi_fdg_store_buy_message(GivenTexts(S().goods), given(productId)));
    }
    plugins::call(S().provider, "purchase", args, [cb, failed](const plugins::Result& r) {
        if (!cb) return;
        Purchase p = failed;
        if (r.ok) p = bought(r.data, false).at(0);
        else { p.state = r.error == "cancelled" ? PurchaseState::Cancelled : PurchaseState::Failed; p.error = r.error; }
        if (p.productId.empty()) p.productId = failed.productId;
        cb(p);
    });
}

void restore(std::function<void(bool, const std::vector<Purchase>&, const std::string&)> cb) {
    load();
    ensureListener();
    if (!available()) { if (cb) cb(false, {}, kNone); return; }
    plugins::call(S().provider, "restore", "{}", [cb](const plugins::Result& r) {
        if (!cb) return;
        if (!r.ok) { cb(false, {}, r.error); return; }
        auto out = bought(r.data, true);
        for (auto& p : out) p.restored = true;
        cb(true, out, "");
    });
}

void finish(const Purchase& p, std::function<void(bool, const std::string&)> cb) {
    if (!available()) { if (cb) cb(false, kNone); return; }
    std::string args;
    {
        const SmallMemory memory;
        args = text(nemi_fdg_store_finish_message(GivenTexts(S().goods), given(p.productId), given(p.token)));
    }
    plugins::call(S().provider, "finish", args, [cb](const plugins::Result& r) { if (cb) cb(r.ok, r.error); });
}

void onPurchase(std::function<void(const Purchase&)> handler) {
    load();
    S().handler = std::move(handler);
    ensureListener();
}

} // namespace nemi::store
