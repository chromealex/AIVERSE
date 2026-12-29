// The C++ side of engine/fledge/collab_host.fdg and collab_guest.fdg.
#include "engine/collab/fledge/Held.h"
#include "engine/net/Crypto.h"

namespace nemi::collab {

void chance(void*, void* to, int32_t count) { net::secureRandom(to, size_t(count)); }

bool decodeChange(const Json& json, Change& out, const Limits& limits, std::string* error) {
    const std::string text = json.dump(-1);
    auto most = numbers(limits);
    const fledge::detail::ThreadMemory memory;
    fl_str made{};
    if (nemi_fdg_collab_change(given(text), items(std::span(most)), &made)) {
        if (error) *error = nemi_fdg_error();
        return false;
    }
    out.json = Json::parse(fledge::detail::text(made));
    out.actor = ActorId(out.json.getInt("actor"));
    out.label = out.json.getStr("label");
    out.by = out.json.getStr("by");
    return true;
}

Json sanitizePresenceState(const Json& state, const Limits& limits) {
    const std::string text = state.dump(-1);
    auto most = numbers(limits);
    const fledge::detail::ThreadMemory memory;
    fl_str out{};
    const int32_t code = nemi_fdg_collab_known_state(given(text), items(std::span(most)), &out);
    return Json::parse(need(code, out));
}

// ---------------------------------------------------------------- host

Host::State::State(const Json& doc, const std::string& key, const Limits& limits)
    : held([this, text = doc.dump(-1), key, most = numbers(limits)](const std::string& saved) mutable {
          const auto say = [](void* to, HostSay what, int32_t who, fl_str text) {
              static_cast<State*>(to)->said.push_back({what, who, fledge::detail::text(text)});
          };
          const bool again = !saved.empty();
          const Function made = nemi_fdg_collab_host(given(again ? saved : text), given(key), items(std::span(most)), again, {say, this}, {chance, nullptr});
          text = {};
          return made;
      }) {}

void Host::State::change(HostDo what, int who, uint64_t n, const std::string& text) {
    held.change(what, int32_t(who), int64_t(n), given(text));
    document.fresh = facts.fresh = false;
    if (!held.ask(HostDo_IS_LARGE, 0, int64_t(0), given({}))) return;
    held.ask(HostDo_SAVE, 0, int64_t(0), given({}));
    const std::string saved = std::move(said.back().text);
    said.pop_back();
    held.renew(saved);
}

const Json& Host::State::look(HostDo what, Kept& kept) const {
    if (!kept.fresh) {
        held.ask(what, 0, int64_t(0), given({}));
        kept.json = Json::parse(said.back().text);
        said.pop_back();
        kept.fresh = true;
    }
    return kept.json;
}

std::vector<Host::State::Said> Host::State::take(Host& owner) {
    std::vector<Said> all = std::exchange(said, {}), out;
    for (Said& s : all) {
        if (s.what != HostSay_ACCEPTED) {
            out.push_back(std::move(s));
            continue;
        }
        if (!owner.onAccepted) continue;
        const Json j = Json::parse(s.text);
        Change c;
        c.json = j["change"];
        c.actor = ActorId(s.who);
        c.name = j.getStr("name");
        c.label = c.json.getStr("label");
        c.by = c.json.getStr("by");
        owner.onAccepted(uint64_t(j.getInt("seq")), c);
    }
    return out;
}

Host::Host(const Json& document, Limits limits) : Host(document, std::string(), limits) {}
Host::Host(const Json& document, const std::string& key, Limits limits) : state_(std::make_unique<State>(document, key, limits)) {}
Host::~Host() = default;

std::vector<Host::Out> Host::onLine(int conn, const std::string& line) {
    state_->change(HostDo_HEAR, conn, 0, line);
    std::vector<Out> out;
    for (auto& s : state_->take(*this)) {
        if (s.what == HostSay_SEND) out.push_back({s.who, std::move(s.text)});
        else for (Out& o : out) o.close |= o.conn == s.who;
    }
    return out;
}

std::vector<Host::Out> Host::onDisconnect(int conn) {
    state_->change(HostDo_GONE, conn);
    std::vector<Out> out;
    for (auto& s : state_->take(*this)) out.push_back({s.who, std::move(s.text)});
    return out;
}

const Json& Host::document() const { return state_->look(HostDo_DOCUMENT, state_->document); }
uint64_t Host::seq() const { return uint64_t(state_->look(HostDo_STATE, state_->facts).getInt("seq")); }
size_t Host::online() const { return size_t(state_->look(HostDo_STATE, state_->facts).getInt("online")); }
const Json& Host::participants() const { return state_->look(HostDo_STATE, state_->facts)["people"]; }

// ---------------------------------------------------------------- participant

Client::State::State(const std::string& name, const std::string& kind, const std::string& color, const Limits& limits)
    : held([this, name, kind, color, most = numbers(limits)](const std::string& saved) mutable {
          const auto say = [](void* to, GuestSay what, int32_t, fl_str text) {
              static_cast<State*>(to)->said.push_back({what, fledge::detail::text(text)});
          };
          if (saved.empty()) return nemi_fdg_collab_guest(given(name), given(kind), given(color), items(std::span(most)), {say, this}, {chance, nullptr});
          return nemi_fdg_collab_guest_again(given(saved), items(std::span(most)), {say, this}, {chance, nullptr});
      }) {}

bool Client::State::change(GuestDo what, uint64_t n, const std::string& text, const std::string& label) {
    const bool out = held.change(what, int64_t(n), given(text), given(label));
    document.fresh = confirmed.fresh = facts.fresh = false;
    if (held.ask(GuestDo_IS_LARGE, int64_t(0), given({}), given({}))) {
        held.ask(GuestDo_SAVE, int64_t(0), given({}), given({}));
        const std::string saved = std::move(said.back().text);
        said.pop_back();
        held.renew(saved);
    }
    return out;
}

const Json& Client::State::look(GuestDo what, Kept& kept) const {
    if (!kept.fresh) {
        held.ask(what, int64_t(0), given({}), given({}));
        kept.json = Json::parse(said.back().text);
        said.pop_back();
        kept.fresh = true;
    }
    return kept.json;
}

std::string Client::State::line() {
    std::string out;
    for (Said& s : take())
        if (s.what == GuestSay_LINE) out = std::move(s.text);
    return out;
}

Client::Client(const std::string& name, const std::string& kind, const std::string& color, Limits limits)
    : state_(std::make_unique<State>(name, kind, color, limits)) {}
Client::~Client() = default;

std::string Client::helloLine() const {
    state_->held.ask(GuestDo_HELLO, int64_t(0), given({}), given({}));
    std::string out = std::move(state_->said.back().text);
    state_->said.pop_back();
    return out;
}

std::vector<std::string> Client::onLine(const std::string& line) {
    state_->change(GuestDo_HEAR, 0, line);
    std::vector<std::string> out;
    for (auto& s : state_->take()) out.push_back(std::move(s.text));
    return out;
}

void Client::disconnected() { state_->change(GuestDo_LOST); }

namespace {
const char* named(int author, const char* person, const char* agent) { return author == 1 ? agent : person; }
} // namespace

bool Client::joined() const { return state_->look(GuestDo_STATE, state_->facts).getBool("joined"); }
bool Client::everJoined() const { return state_->look(GuestDo_STATE, state_->facts).getBool("ever"); }
ActorId Client::actor() const { return ActorId(state_->look(GuestDo_STATE, state_->facts).getInt("actor")); }
uint64_t Client::seq() const { return uint64_t(state_->look(GuestDo_STATE, state_->facts).getInt("seq")); }
std::string Client::lastError() const { return state_->look(GuestDo_STATE, state_->facts).getStr("error"); }
size_t Client::pending() const { return size_t(state_->look(GuestDo_STATE, state_->facts).getInt("pending")); }
const Json& Client::peers() const { return state_->look(GuestDo_STATE, state_->facts)["peers"]; }
const Json& Client::recent() const { return state_->look(GuestDo_STATE, state_->facts)["recent"]; }
bool Client::canUndo(int author) const { return state_->look(GuestDo_STATE, state_->facts).getBool(named(author, "canUndo", "agentCanUndo")); }
bool Client::canRedo(int author) const { return state_->look(GuestDo_STATE, state_->facts).getBool(named(author, "canRedo", "agentCanRedo")); }
std::string Client::undoLabel(int author) const { return state_->look(GuestDo_STATE, state_->facts).getStr(named(author, "undoLabel", "agentUndoLabel")); }
const Json& Client::document() const { return state_->look(GuestDo_DOCUMENT, state_->document); }
const Json& Client::confirmed() const { return state_->look(GuestDo_CONFIRMED, state_->confirmed); }

// Nothing else changes with it, so what was fetched stays.
bool Client::takeChanged() { return state_->held.change(GuestDo_TAKE_CHANGED, int64_t(0), given({}), given({})); }

std::string Client::edit(const Json& operations, const std::string& label, int author) {
    state_->change(GuestDo_EDIT, uint64_t(author == 1), operations.dump(-1), label);
    return state_->line();
}
std::string Client::commit(const Json& after, const std::string& label, int author) {
    state_->change(GuestDo_COMMIT, uint64_t(author == 1), after.dump(-1), label);
    return state_->line();
}
void Client::setAgentName(const std::string& name) { state_->change(GuestDo_AGENT, 0, name); }

namespace {
Client::UndoResult told(std::vector<std::pair<bool, std::string>> said) {
    Client::UndoResult r;
    for (auto& [isLine, text] : said) {
        if (isLine) {
            r.line = std::move(text);
            continue;
        }
        const Json j = Json::parse(text);
        r.label = j.getStr("label");
        r.applied = size_t(j.getInt("applied"));
        r.skipped = size_t(j.getInt("skipped"));
        r.done = j.getBool("done");
    }
    return r;
}
} // namespace

Client::UndoResult Client::undo(int author) {
    state_->change(GuestDo_UNDO, uint64_t(author == 1));
    std::vector<std::pair<bool, std::string>> said;
    for (auto& s : state_->take()) said.emplace_back(s.what == GuestSay_LINE, std::move(s.text));
    return told(std::move(said));
}
Client::UndoResult Client::redo(int author) {
    state_->change(GuestDo_REDO, uint64_t(author == 1));
    std::vector<std::pair<bool, std::string>> said;
    for (auto& s : state_->take()) said.emplace_back(s.what == GuestSay_LINE, std::move(s.text));
    return told(std::move(said));
}

std::string Client::setPresence(const Json& state) {
    state_->change(GuestDo_PRESENCE, 0, state.dump(-1));
    return state_->line();
}

} // namespace nemi::collab
