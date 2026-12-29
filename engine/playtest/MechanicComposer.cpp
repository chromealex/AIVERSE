// Mechanics from a description are read and planned by engine/fledge/mechanic_*.fdg; here is their JSON and what writes a plan into the rules.
#include "MechanicComposer.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <charconv>
#include <stdexcept>

namespace nemi::playtest {
using namespace fledge::detail;

namespace {
Json num(double v) { return Json::number(v, 3); }
Json string(const std::string& s) { return Json::string(s); }
std::string joined(const std::vector<std::string>& path) {
    std::string s;
    for (auto& k : path) s += (s.empty() ? "" : ".") + k;
    return s;
}

void need(int status) {
    if (status) throw std::runtime_error(nemi_fdg_error());
}
Items letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }

// Every number as it is, not rounded as for documents.
void addPart(JsonRows& to, const MechanicPart& p) {
    Json j = Json::object();
    for (auto& [k, v] : {std::pair{"effect", &p.effect}, {"trigger", &p.trigger}, {"type", &p.type}, {"target", &p.target}, {"other", &p.other}, {"text", &p.text}}) j.set(k, Json::string(*v));
    for (auto [k, v] : {std::pair{"amount", p.amount}, {"percent", p.percent}, {"seconds", p.seconds}, {"radius", p.radius}, {"chance", p.chance}, {"every", p.every}, {"range", p.range}, {"count", double(p.count)}}) {
        char digits[32];
        j.set(k, Json::numberText(std::string(digits, std::to_chars(digits, std::end(digits), v).ptr)));
    }
    Json notes = Json::array();
    for (auto& s : p.notes) notes.push(Json::string(s));
    j.set("notes", std::move(notes));
    to.add(j);
}

std::vector<MechanicPart> partsFrom(const Json& all) {
    std::vector<MechanicPart> out;
    for (const Json& j : all.items()) {
        out.push_back(mechanicPartFrom(j));
        for (const Json& s : j["notes"].items()) out.back().notes.push_back(s.str());
    }
    return out;
}

void write(Json& rules, const MechanicChange& c, const Json& to) {
    Json* at = &rules;
    for (size_t i = 0; i + 1 < c.path.size(); ++i) at = &at->member(c.path[i]);
    if (to.isNull()) at->erase(c.path.back()); else at->set(c.path.back(), to);
}

std::vector<std::string> words(const std::string& line) {
    std::vector<std::string> out;
    for (size_t from = 0; from < line.size();) {
        const size_t to = std::min(line.find(' ', from), line.size());
        out.push_back(line.substr(from, to - from));
        from = to + 1;
    }
    return out;
}
} // namespace

Json mechanicTriggers() {
    static const Json all = [] {   // it never changes
        const ThreadMemory memory;
        return Json::parse(text(nemi_fdg_mechanic_triggers()));
    }();
    return all;
}
Json mechanicEffects() {
    static const Json all = [] {   // it never changes
        const ThreadMemory memory;
        return Json::parse(text(nemi_fdg_mechanic_effects()));
    }();
    return all;
}

MechanicReading readMechanic(const std::string& source, const Json& rules, const std::string& type) {
    JsonRows all;
    all.add(rules);
    const ThreadMemory memory;
    fl_str out{};
    need(nemi_fdg_mechanic_read(letters(all), items(std::span(all.rows)), given(source), given(type), &out));
    const Json read = Json::parse(text(out));
    MechanicReading reading{partsFrom(read["parts"]), {}};
    for (const Json& s : read["unknown"].items()) reading.unknown.push_back(s.str());
    return reading;
}

MechanicPlan planMechanic(const Json& rules, std::vector<MechanicPart> parts) {
    JsonRows all;
    all.list(2);
    all.add(rules);
    all.list(parts.size());
    for (auto& p : parts) addPart(all, p);
    const ThreadMemory memory;
    fl_str out{};
    need(nemi_fdg_mechanic_plan(letters(all), items(std::span(all.rows)), &out));
    const Json made = Json::parse(text(out));
    MechanicPlan plan{partsFrom(made["parts"]), rules, mechanicChangesFrom(made["changes"])};
    for (auto& c : plan.changes) write(plan.rules, c, c.after);
    return plan;
}

std::vector<std::string> mechanicSystems(const MechanicPart& p) {
    const BriefMemory memory;
    return words(text(nemi_fdg_mechanic_systems(given(p.effect), given(p.trigger))));
}
std::vector<std::string> mechanicComponents(const MechanicPart& p) {
    const BriefMemory memory;
    return words(text(nemi_fdg_mechanic_components(given(p.effect), given(p.trigger))));
}
MechanicSign mechanicSign(const MechanicPart& p) {
    const BriefMemory memory;
    fl_str out{};
    need(nemi_fdg_mechanic_sign(given(p.effect), given(p.trigger), given(p.target), &out));
    const std::string sign = text(out);
    return {sign.substr(1), sign[0] == '+'};
}

Json mechanicPartJson(const MechanicPart& p) {
    Json j = Json::object();
    j.set("effect", string(p.effect)); j.set("trigger", string(p.trigger)); j.set("type", string(p.type)); j.set("target", string(p.target));
    if (!p.other.empty()) j.set("other", string(p.other));
    for (auto [k, v] : {std::pair{"amount", p.amount}, {"percent", p.percent}, {"seconds", p.seconds}, {"radius", p.radius}, {"chance", p.chance}, {"every", p.every}, {"range", p.range}}) if (v > 0) j.set(k, num(v));
    if (p.count) j.set("count", Json::number(int64_t(p.count)));
    if (!p.text.empty()) j.set("text", string(p.text));
    if (!p.notes.empty()) { Json n = Json::array(); for (auto& s : p.notes) n.push(string(s)); j.set("notes", std::move(n)); }
    return j;
}
MechanicPart mechanicPartFrom(const Json& j) {
    if (!j.isObject()) throw std::runtime_error("mechanic: a part is an object {effect, trigger, type, ...}");
    MechanicPart p;
    for (auto& [k, v] : j.members()) {
        double* n = k == "amount" ? &p.amount : k == "percent" ? &p.percent : k == "seconds" ? &p.seconds : k == "radius" ? &p.radius : k == "chance" ? &p.chance : k == "every" ? &p.every : k == "range" ? &p.range : nullptr;
        std::string* s = k == "effect" ? &p.effect : k == "trigger" ? &p.trigger : k == "type" ? &p.type : k == "target" ? &p.target : k == "other" ? &p.other : k == "text" ? &p.text : nullptr;
        if (n) { if (!v.isNumber() || v.toDouble() < 0) throw std::runtime_error("mechanic: " + k + " must be a number, 0 or more"); *n = v.toDouble(); }
        else if (s) { if (!v.isString()) throw std::runtime_error("mechanic: " + k + " must be a string"); *s = v.str(); }
        else if (k == "count") { if (!v.isNumber() || v.integer() < 0 || v.integer() > 1000) throw std::runtime_error("mechanic: count must be 1..20"); p.count = int(v.integer()); }
        else if (k != "notes") throw std::runtime_error("mechanic: a part has no '" + k + "'");
    }
    return p;
}
Json mechanicChangesJson(const std::vector<MechanicChange>& changes) {
    Json out = Json::array();
    for (auto& c : changes) {
        Json j = Json::object(), path = Json::array();
        for (auto& k : c.path) path.push(string(k));
        j.set("at", string(joined(c.path))); j.set("path", std::move(path));
        if (!c.before.isNull()) j.set("before", c.before);
        if (!c.after.isNull()) j.set("after", c.after);
        out.push(std::move(j));
    }
    return out;
}
std::vector<MechanicChange> mechanicChangesFrom(const Json& j) {
    std::vector<MechanicChange> out;
    for (auto& c : j.items()) {
        MechanicChange m{{}, c["before"], c["after"]};
        for (auto& k : c["path"].items()) m.path.push_back(k.str());
        if (m.path.empty()) throw std::runtime_error("mechanic: a change needs its path");
        out.push_back(std::move(m));
    }
    return out;
}
void applyMechanic(Json& rules, const std::vector<MechanicChange>& changes, bool undo) {
    Json next = rules;
    for (auto& c : changes) {
        const Json &from = undo ? c.after : c.before, &to = undo ? c.before : c.after;
        const Json* now = &next;
        for (auto& k : c.path) now = &(*now)[k];
        if (!(*now == from)) throw std::runtime_error("mechanic: '" + joined(c.path) + "' has changed since the plan was made; make the plan again");
        write(next, c, to);
    }
    rules = std::move(next);
}

} // namespace nemi::playtest
