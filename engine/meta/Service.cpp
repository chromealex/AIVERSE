#include "Service.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <deque>
#include <exception>
#include <optional>
#include <stdexcept>

namespace nemi::meta {
namespace {
using namespace fledge::detail;

struct Row {
    std::string section, key, value;
};

// What a call of Fledge asks its host. The texts stay until the call is over. An exception must not go through Fledge, so it waits.
struct Rows {
    const Json &state;
    const RewardDraw *draw = nullptr;
    std::deque<std::string> texts;
    std::vector<Row> changed;
    std::string detail, data;
    std::exception_ptr thrown;

    const Json &section(std::string_view name) const {
        if (name.starts_with("live/")) return state["live"][std::string(name.substr(5))];
        return state[std::string(name)];
    }
    fl_str keep(std::string s) { return given(texts.emplace_back(std::move(s))); }

    static fl_str fetch(void *ctx, fl_str section, fl_str key) {
        auto &self = *static_cast<Rows *>(ctx);
        const Json &row = self.section({section.ptr, size_t(section.len)})[text(key)];
        return row.isNull() ? given("") : self.keep(row.dump(-1));
    }
    static fl_str list(void *ctx, fl_str section) {
        auto &self = *static_cast<Rows *>(ctx);
        Json keys = Json::array();
        for (const auto &[key, row] : self.section({section.ptr, size_t(section.len)}).members()) keys.push(Json::string(key));
        return self.keep(keys.dump(-1));
    }
    static int64_t drawn(void *ctx, int64_t total) {
        auto &self = *static_cast<Rows *>(ctx);
        try {
            return !self.draw || !*self.draw ? -1 : self.thrown ? 0 : (*self.draw)(total);
        } catch (...) {
            self.thrown = std::current_exception();
            return 0;
        }
    }
    static void tell(void *ctx, fl_str section, fl_str key, fl_str value) {
        auto &self = *static_cast<Rows *>(ctx);
        if (section.len) self.changed.push_back({text(section), text(key), text(value)});
        else self.detail = text(key), self.data = text(value);
    }
};

std::vector<std::string> named(const std::set<std::string> &features) { return {features.begin(), features.end()}; }

std::string failure() {
    const char *why = nemi_fdg_error();
    return why ? why : "meta service: stopped";
}

// Rows put into the state, with what stood there before.
struct Change {
    Json *section;
    std::string key;
    std::optional<Json> before;
    size_t at;
};

Json &place(Json &state, const std::string &section) {
    return section.starts_with("live/") ? state.member("live").member(section.substr(5)) : state.member(section);
}

size_t position(const Json &section, const std::string &key) {
    const auto &members = section.members();
    return size_t(std::find_if(members.begin(), members.end(), [&](const auto &m) { return m.first == key; }) - members.begin());
}

void apply(Json &section, const std::string &key, std::optional<Json> value, size_t at) {
    auto &members = section.membersMut();
    if (at < members.size() && members[at].first == key) {
        if (value) members[at].second = std::move(*value);
        else members.erase(members.begin() + std::ptrdiff_t(at));
    } else if (value) {
        members.insert(members.begin() + std::ptrdiff_t(at), {key, std::move(*value)});
    }
}
} // namespace

std::string wrongDefinitions(const std::string &kind, const Json &definitions) {
    const ThreadMemory memory;
    const std::string source = definitions.dump(-1);
    const fl_str why = nemi_fdg_meta_wrong(given(kind), given(source));
    return why.ptr ? text(why) : failure();
}

ServiceConfig ServiceConfig::parse(const Json &definitions) {
    if (const auto why = wrongDefinitions("service", definitions); !why.empty()) throw std::runtime_error(why);
    return {definitions};
}

Service::Service(ServiceConfig config, Json state, Commit commit, RewardDraw draw)
    : Service(modules::all(), std::move(config), std::move(state), std::move(commit), std::move(draw)) {}

Service::Service(Modules modules, ServiceConfig config, Json state, Commit commit, RewardDraw draw)
    : definitions_(config.definitions.dump(-1)), picked_(named(modules.features)), commit_(std::move(commit)), draw_(std::move(draw)) {
    const ThreadMemory memory;
    const std::string before = state.isNull() ? std::string() : state.dump(-1);
    fl_str opened{};
    if (nemi_fdg_meta_open(given(definitions_), given(before), GivenTexts(picked_), &opened) != 0) throw std::runtime_error(failure());
    state_ = Json::parse(text(opened));
}

ServiceReply Service::execute(const Principal &who, const ServiceRequest &request, Time now) {
    Rows rows{state_, &draw_, {}, {}, {}, {}, {}};
    const int64_t revision = state_.getInt("revision");
    int32_t code = 0;
    {
        const ThreadMemory memory;
        const std::vector<std::string> words{who.player, request.service, request.action, request.operation, request.arguments.dump(-1)};
        code = nemi_fdg_meta_answer(given(definitions_), GivenTexts(picked_), GivenTexts(words), who.authority, now, revision, state_.getInt("time"),
                                    {Rows::fetch, &rows}, {Rows::list, &rows}, {Rows::drawn, &rows}, {Rows::tell, &rows});
        if (rows.data.empty()) return {{Code::Invalid, failure()}, Json::object()};
    }
    if (rows.thrown) {
        try {
            std::rethrow_exception(rows.thrown);
        } catch (const std::exception &e) {
            return {{Code::Invalid, e.what()}, Json::object()};
        }
    }
    ServiceReply reply{{Code(code), std::move(rows.detail)}, Json::parse(rows.data)};
    if (rows.changed.empty()) return reply;

    std::vector<Change> done;
    done.reserve(rows.changed.size());
    std::vector<std::string> made; // parts of `live` that this request is the first to use
    for (const Row &row : rows.changed) { // all sections stand before pointers to them are kept
        if (row.section.starts_with("live/") && !state_["live"].has(row.section.substr(5))) made.push_back(row.section.substr(5));
        place(state_, row.section);
    }
    for (const Row &row : rows.changed) {
        Json &section = place(state_, row.section);
        const size_t at = position(section, row.key);
        done.push_back({&section, row.key, at < section.size() ? std::optional(section[row.key]) : std::nullopt, at});
        apply(section, row.key, row.value.empty() ? std::nullopt : std::optional(Json::parse(row.value)), at);
    }
    const Json last = state_["time"];
    state_.set("revision", Json::number(revision + 1));
    state_.set("time", Json::number(int64_t(now)));
    ServiceReply refused{{Code::Conflict, "storage CAS"}, Json::object()};
    try {
        if (!commit_ || commit_(revision, state_)) return reply;
    } catch (const std::exception &e) {
        refused = {{Code::Invalid, e.what()}, Json::object()};
    }
    for (auto change = done.rbegin(); change != done.rend(); ++change) apply(*change->section, change->key, std::move(change->before), change->at);
    for (const std::string &name : made) state_.member("live").erase(name);
    state_.set("revision", Json::number(revision));
    state_.set("time", last);
    return refused;
}

Json Service::view(const std::string &player, Time now) const {
    Rows rows{state_, nullptr, {}, {}, {}, {}, {}};
    const ThreadMemory memory;
    fl_str seen{};
    if (nemi_fdg_meta_view(given(definitions_), GivenTexts(picked_), given(player), now, state_.getInt("revision"), {Rows::fetch, &rows}, {Rows::list, &rows}, &seen) != 0)
        throw std::runtime_error(failure());
    return Json::parse(text(seen));
}

namespace {
Json fresh(const std::string &player) {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_meta_new_profile(given(player))));
}

Json amounts(const Bundle &bundle) {
    Json out = Json::object();
    for (const auto &[asset, amount] : bundle) out.set(asset, Json::number(int64_t(amount)));
    return out;
}
} // namespace

Economy::Economy(const Json &definitions, const std::string &player) : Economy(definitions, fresh(player)) {}

Economy::Economy(const Json &definitions, const Json &profile, Commit commit) : definitions_(definitions.dump(-1)), commit_(std::move(commit)) {
    if (const auto why = wrongDefinitions("economy", definitions); !why.empty()) throw std::runtime_error(why);
    const std::string source = profile.dump(-1);
    {
        const ThreadMemory memory;
        const fl_str why = nemi_fdg_meta_wrong_profile(given(definitions_), given(source));
        if (!why.ptr || why.len) throw std::runtime_error(why.ptr ? text(why) : failure());
    }
    take(profile);
}

void Economy::take(Json profile) {
    stored_ = std::move(profile);
    profile_ = {stored_.getStr("player"), stored_.getInt("revision"), {}};
    for (const auto &[asset, amount] : stored_["balances"].members()) profile_.balances[asset] = stored_["balances"].getInt(asset);
}

Result Economy::transact(const std::string &operation, const Bundle &cost, const Bundle &reward) {
    Json arguments = Json::object();
    arguments.set("cost", amounts(cost));
    arguments.set("reward", amounts(reward));
    return run("transact", arguments, 0, operation);
}

Result Economy::run(const std::string &action, const Json &arguments, Time now, const std::string &operation) {
    struct Told {
        std::string detail, profile;
    } told;
    const std::string before = stored_.dump(-1), given_ = arguments.dump(-1);
    int32_t code = 0;
    {
        const ThreadMemory memory;
        code = nemi_fdg_meta_purse(given(definitions_), given(before), given(action), given(given_), now, given(operation),
                                   {[](void *ctx, fl_str detail, fl_str profile) { *static_cast<Told *>(ctx) = {text(detail), text(profile)}; }, &told});
        if (told.detail.empty() && told.profile.empty()) return {Code::Invalid, failure()};
    }
    if (told.profile.empty()) return {Code(code), told.detail};
    Json next = Json::parse(told.profile);
    if (next.getInt("revision") == profile_.revision) return {Code(code), told.detail};
    if (commit_ && !commit_(profile_.revision, next)) return {Code::Conflict, "storage CAS"};
    take(std::move(next));
    return {Code(code), told.detail};
}
} // namespace nemi::meta
