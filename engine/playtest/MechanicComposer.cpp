#include "MechanicComposer.h"
#include "engine/data/JsonCompose.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <stdexcept>
#include <string_view>

namespace aiverse::playtest {
namespace {
using Words = std::vector<std::string>;

enum Trig : uint8_t { Hit = 1, Cast = 2, Pulse = 4, Death = 8, Always = 16 };
struct TriggerDef { const char *id, *title, *titleRu; Trig bit; Words systems, components, words; };
const std::vector<TriggerDef>& triggers() {
    static const std::vector<TriggerDef> t = {
        {"hit", "on every hit of its weapon", "при попадании оружием", Hit, {"weapons", "projectiles"}, {"Combat"},
         {"удар", "попада", "атак", "выстрел", "стреля", "стрел", "бьет", "hit", "attack", "shot", "shoot", "strike", "arrow"}},
        {"cast", "as an ability", "как способность", Cast, {"abilities", "orders"}, {"AbilityState", "Orders"},
         {"способност", "умен", "умеет", "заклинан", "кнопк", "кастует", "может", "ability", "abilities", "spell", "cast", "skill", "can"}},
        {"pulse", "around itself, again and again", "вокруг себя раз за разом", Pulse, {"effects"}, {"Statuses"},
         {"аур", "рядом", "вокруг", "кажд", "раз", "aura", "around", "nearby", "every"}},
        {"death", "when it dies", "при гибели", Death, {"death"}, {"Unit"},
         {"смерт", "умира", "умер", "гибел", "гибн", "погиб", "death", "die", "dies", "dying", "killed"}},
        {"always", "all the time", "всегда", Always, {}, {}, {"всегда", "постоянн", "always", "permanent"}},
    };
    return t;
}

// `words`: alternatives; "a+b" needs both. The longest match wins.
struct EffectDef {
    const char *id, *title, *titleRu;
    uint8_t triggers;                // allowed; the first of hit, cast, pulse, death, always is the default
    const char* target;              // enemies | allies | self
    const char* fixedTarget;         // not empty: the only one that makes sense
    MechanicPart def;                // default numbers
    Words numbers;                   // the ones it reads
    Words systems, components, words;
    MechanicSign sign;
};
MechanicPart numbers(double amount, double percent, double seconds, double radius, double every, int count = 0) {
    MechanicPart p;
    p.amount = amount; p.percent = percent; p.seconds = seconds; p.radius = radius; p.every = every; p.count = count;
    return p;
}
const std::vector<EffectDef>& effects() {
    static const std::vector<EffectDef> e = {
        {"slow", "Slows", "Замедляет", Hit | Cast | Pulse | Death, "enemies", "", numbers(0, 40, 3, 3, 12), {"percent", "seconds", "radius"},
         {"effects", "movement"}, {"Statuses", "Mobile"}, {"замедл", "заморажив", "slow", "chill"}, {"foe.walked", false}},
        {"poison", "Damages over time", "Наносит урон со временем", Hit | Cast | Pulse | Death, "enemies", "", numbers(4, 0, 5, 3, 12), {"amount", "seconds", "radius"},
         {"effects"}, {"Statuses", "Unit"}, {"отравл", "яд", "поджиг", "поджег", "горит", "горя", "кровотеч", "poison", "burn", "bleed", "ignite", "venom"}, {"foe.lost", true}},
        {"damage", "Deals damage", "Наносит урон", Cast | Pulse | Death, "enemies", "", numbers(40, 0, 0, 3, 10), {"amount", "radius"},
         {"effects"}, {"Unit"}, {"взрыв", "взрыва", "урон", "нанос", "молни", "explode", "explosion", "damage", "blast", "lightning", "fireball"}, {"foe.lost", true}},
        {"stun", "Stuns", "Оглушает", Hit | Cast | Pulse | Death, "enemies", "", numbers(0, 0, 2, 3, 15), {"seconds", "radius"},
         {"effects", "movement", "weapons"}, {"Buffs", "Mobile"}, {"оглуш", "ошелом", "парализ", "stun", "paraly"}, {"foe.walked", false}},
        {"root", "Holds in place", "Обездвиживает", Hit | Cast | Pulse | Death, "enemies", "", numbers(0, 0, 3, 3, 15), {"seconds", "radius"},
         {"effects", "movement"}, {"Statuses", "Mobile"}, {"обездвиж", "опутыв", "корн", "приков", "root", "entangle", "snare", "hold+place"}, {"foe.walked", false}},
        {"push", "Pushes away", "Отталкивает", Hit | Cast | Pulse | Death, "enemies", "", numbers(2, 0, 0, 3, 10), {"amount", "radius"},
         {"effects"}, {"Transform"}, {"отталкив", "отброс", "отбрас", "push", "knock"}, {"foe.thrown", true}},
        {"pull", "Pulls closer", "Притягивает", Hit | Cast | Pulse | Death, "enemies", "", numbers(2, 0, 0, 5, 10), {"amount", "radius"},
         {"effects"}, {"Transform"}, {"притягив", "подтягив", "pull"}, {"foe.thrown", true}},
        {"weaken", "Makes it take more damage", "Делает уязвимым", Hit | Cast | Pulse | Death, "enemies", "", numbers(0, 30, 5, 3, 12), {"percent", "seconds", "radius"},
         {"effects"}, {"Statuses", "Unit"}, {"уязвим", "ослабл", "проклин", "vulnerab", "weaken", "curse", "more+damage+take"}, {"foe.lost", true}},
        {"convert", "Wins over to its side", "Переманивает на свою сторону", Cast | Hit | Death, "enemies", "enemies", numbers(0, 100, 0, 2, 30), {"radius"},
         {"effects"}, {"Owner"}, {"переман", "обраща", "подчин", "гипнот", "convert", "charm", "hypnot"}, {"foe.joined", true}},
        {"heal", "Heals", "Лечит", Cast | Pulse | Death | Hit, "allies", "", numbers(40, 0, 0, 4, 8), {"amount", "radius"},
         {"effects"}, {"Unit"}, {"леч", "лечит", "исцел", "вылеч", "heal", "cure"}, {"ally.hp", true}},
        {"shield", "Shields", "Прикрывает щитом", Cast | Pulse | Death, "allies", "", numbers(60, 0, 8, 4, 15), {"amount", "seconds", "radius"},
         {"effects"}, {"Statuses"}, {"щит", "барьер", "прикрыв", "shield", "barrier"}, {"ally.lost", false}},
        {"haste", "Speeds up", "Ускоряет", Cast | Pulse | Death | Hit, "allies", "", numbers(0, 30, 6, 4, 15), {"percent", "seconds", "radius"},
         {"effects", "movement"}, {"Statuses", "Mobile"}, {"ускор", "быстрее", "haste", "speed", "faster"}, {"ally.walked", true}},
        {"strengthen", "Raises damage", "Усиливает урон", Cast | Pulse | Death, "allies", "", numbers(0, 25, 8, 4, 15), {"percent", "seconds", "radius"},
         {"effects", "weapons"}, {"Statuses", "Combat"}, {"усилив", "воодушев", "больше+урон", "повыша+урон", "strengthen", "inspire", "empower", "raise+damage", "increase+damage", "more+damage"}, {"foe.lost", true}},
        {"protect", "Gives armour", "Даёт броню", Cast | Pulse | Death, "allies", "", numbers(0, 40, 8, 4, 15), {"percent", "seconds", "radius"},
         {"effects"}, {"Statuses", "Unit"}, {"брон", "защища", "защит", "armor", "armour", "protect"}, {"ally.lost", false}},
        {"summon", "Summons", "Призывает", Cast | Death | Pulse, "self", "self", numbers(0, 0, 30, 0, 20, 2), {"count", "seconds"},
         {"effects", "abilities"}, {"Summon", "Unit"}, {"призыв", "призов", "вызыва", "порожда", "появля", "summon", "spawn", "call"}, {"mine", true}},
        {"blink", "Jumps through space", "Телепортируется", Cast, "self", "self", numbers(0, 0, 0, 0, 10), {"range"},
         {"effects"}, {"Transform"}, {"телепорт", "перемеща+мгнов", "скачок", "blink", "teleport"}, {"self.thrown", true}},
        {"invisible", "Becomes invisible", "Становится невидимым", Cast, "self", "self", numbers(0, 0, 8, 0, 20), {"seconds"},
         {"effects", "targeting"}, {"Statuses", "Combat"}, {"невидим", "маскир", "скрыва", "invisib", "stealth", "cloak"}, {"self.lost", false}},
        {"lifesteal", "Heals itself by what it deals", "Лечится от своих ударов", Always, "self", "self", numbers(0, 30, 0, 0, 0), {"percent"},
         {"weapons", "effects"}, {"Statuses", "Combat", "Unit"}, {"вампир", "кража+жизн", "крадет+жизн", "высасыв", "lifesteal", "vampir", "steal+life", "drain+life", "leech"}, {"self.hp", true}},
        {"regen", "Heals by itself", "Восстанавливается", Always, "self", "self", numbers(5, 0, 0, 0, 0), {"amount"},
         {"effects"}, {"Statuses", "Unit"}, {"регенер", "восстанавлив", "самолеч", "regenerat", "recover"}, {"self.hp", true}},
        {"income", "Earns a resource", "Приносит ресурс", Always, "self", "self", numbers(1, 0, 0, 0, 0), {"amount"},
         {"economy"}, {"PlayerEconomy", "Unit"}, {"принос", "добыва", "зарабат", "доход", "earn", "income", "produce+gold", "generate"}, {"stock", true}},
        {"train", "Produces units by itself", "Сам выпускает юнитов", Always, "self", "self", numbers(0, 0, 0, 0, 6), {"every"},
         {"dungeon"}, {"AutoTrainState"}, {"производ", "выпуска", "обуча", "train", "produces", "builds+units"}, {"mine", true}},
    };
    return e;
}
const EffectDef* effectDef(const std::string& id) { for (auto& e : effects()) if (id == e.id) return &e; return nullptr; }
const TriggerDef* triggerDef(const std::string& id) { for (auto& t : triggers()) if (id == t.id) return &t; return nullptr; }
const char* defaultTrigger(const EffectDef& e, bool armed) {
    const Trig order[] = {Hit, Cast, Pulse, Death, Always};
    // helpful effects lead with an ability; harmful ones ride on the weapon if there is one
    for (Trig t : order) if ((e.triggers & t) && !(t == Hit && (!armed || std::string_view(e.target) != "enemies" || std::string_view(e.id) == "convert")))
        for (auto& d : triggers()) if (d.bit == t) return d.id;
    return "cast";
}

// ---------------------------------------------------------------- words
std::string lower(std::string_view s) {              // ASCII and Cyrillic; ё is е
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        const auto c = uint8_t(s[i]);
        const auto d = i + 1 < s.size() ? uint8_t(s[i + 1]) : uint8_t(0);
        if (c < 0x80) r += char(c >= 'A' && c <= 'Z' ? c + 32 : c);
        else if (c == 0xD0 && d >= 0x90 && d <= 0x9F) { r += char(0xD0); r += char(d + 0x20); ++i; }
        else if (c == 0xD0 && d >= 0xA0 && d <= 0xAF) { r += char(0xD1); r += char(d - 0x20); ++i; }
        else if ((c == 0xD0 && d == 0x81) || (c == 0xD1 && d == 0x91)) { r += "\xD0\xB5"; ++i; }
        else r += char(c);
    }
    return r;
}
size_t letters(std::string_view s) { size_t n = 0; for (char c : s) n += (uint8_t(c) & 0xC0) != 0x80; return n; }
std::string firstLetters(const std::string& s, size_t n) {
    size_t i = 0;
    for (; i < s.size(); ++i) if ((uint8_t(s[i]) & 0xC0) != 0x80 && n-- == 0) break;
    return s.substr(0, i);
}
bool starts(const std::string& word, std::string_view stem) { return word.compare(0, stem.size(), stem) == 0; }
struct Token { std::string word; double value = 0; bool number = false, percent = false; };
std::vector<Token> tokens(const std::string& text) {
    std::vector<Token> out;
    const std::string s = lower(text);
    for (size_t i = 0; i < s.size();) {
        const auto c = uint8_t(s[i]);
        if (c >= '0' && c <= '9') {
            size_t j = i;
            std::string n;
            while (j < s.size() && ((s[j] >= '0' && s[j] <= '9') || ((s[j] == '.' || s[j] == ',') && j + 1 < s.size() && s[j + 1] >= '0' && s[j + 1] <= '9'))) { n += s[j] == ',' ? '.' : s[j]; ++j; }
            Token t;
            t.number = true;
            t.value = n.size() > 9 ? 1e9 : Json::parse(n.front() == '0' && n.size() > 1 && n[1] != '.' ? "0" : n.substr(0, n.find('.', n.find('.') == std::string::npos ? 0 : n.find('.') + 1))).toDouble();
            if (j < s.size() && s[j] == '%') { t.percent = true; ++j; }
            out.push_back(t);
            i = j;
        } else if (c >= 0x80 || (c >= 'a' && c <= 'z')) {
            size_t j = i;
            while (j < s.size() && (uint8_t(s[j]) >= 0x80 || (s[j] >= 'a' && s[j] <= 'z'))) ++j;
            Token t;
            t.word = s.substr(i, j - i);
            static const std::pair<const char*, double> named[] = {{"один", 1}, {"одного", 1}, {"одну", 1}, {"два", 2}, {"две", 2}, {"двух", 2}, {"двоих", 2}, {"три", 3}, {"трех", 3}, {"троих", 3},
                {"четыре", 4}, {"четырех", 4}, {"пять", 5}, {"пяти", 5}, {"шесть", 6}, {"шести", 6}, {"десять", 10}, {"десяти", 10}, {"one", 1}, {"two", 2}, {"three", 3}, {"four", 4}, {"five", 5}, {"six", 6}, {"ten", 10}};
            for (auto& [w, v] : named) if (t.word == w) { t.number = true; t.value = v; }
            if (t.word == "вдвое" || t.word == "half") { t.number = t.percent = true; t.value = 50; }
            out.push_back(std::move(t));
            i = j;
        } else ++i;
    }
    return out;
}
bool any(const std::vector<Token>& t, std::initializer_list<const char*> stems) {
    for (auto& w : t) for (auto* s : stems) if (!w.word.empty() && starts(w.word, s)) return true;
    return false;
}
// Letters matched by one alternative ("a+b": all of them), 0 if it does not match.
size_t matched(const std::vector<Token>& t, const std::string& alternative) {
    size_t total = 0;
    for (size_t from = 0; from <= alternative.size();) {
        const size_t to = std::min(alternative.find('+', from), alternative.size());
        const std::string stem = alternative.substr(from, to - from);
        const bool whole = letters(stem) <= 3;                     // "яд" must not find "ядро", "can" not "cannon"
        if (std::none_of(t.begin(), t.end(), [&](const Token& w) { return starts(w.word, stem) && (!whole || letters(w.word) <= letters(stem) + 2); })) return 0;
        total += letters(stem);
        from = to + 1;
    }
    return total;
}
size_t best(const std::vector<Token>& t, const Words& alternatives) {
    size_t m = 0;
    for (auto& a : alternatives) m = std::max(m, matched(t, a));
    return m;
}
// Clauses: sentences, commas and "and" ("1,5" stays whole).
std::vector<std::string> clauses(const std::string& text) {
    std::vector<std::string> out;
    std::string now;
    const auto flush = [&] { if (now.find_first_not_of(" \t") != std::string::npos) { now.erase(0, now.find_first_not_of(" \t")); now.erase(now.find_last_not_of(" \t") + 1); out.push_back(now); } now.clear(); };
    const auto digit = [&](size_t i) { return i < text.size() && text[i] >= '0' && text[i] <= '9'; };
    for (size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if ((c == ',' || c == '.') && i && digit(i - 1) && digit(i + 1)) { now += c; continue; }
        if (c == ',' || c == '.' || c == ';' || c == '\n' || c == '!' || c == '?' || c == ':') { flush(); continue; }
        bool cut = false;
        if (c == ' ') for (std::string_view w : {" и ", " а ", " затем ", " потом ", " также ", " and ", " then ", " also "})
            if (text.compare(i, w.size(), w) == 0) { flush(); i += w.size() - 2; cut = true; break; }
        if (!cut) now += c;
    }
    flush();
    return out;
}

// ---------------------------------------------------------------- types named in the text
struct TypeName { std::string id; std::vector<Words> names; };
std::vector<TypeName> typeNames(const Json& types) {
    std::vector<TypeName> out;
    const auto split = [](const std::string& s) { Words w; for (auto& t : tokens(s)) if (!t.word.empty()) w.push_back(t.word); return w; };
    for (auto& [id, t] : types.members()) {
        TypeName n{id, {}};
        if (Words w = split(id); !w.empty()) n.names.push_back(w);
        for (const char* key : {"name", "nameRu", "nameEn"}) if (t.has(key)) if (Words w = split(t.getStr(key)); !w.empty()) n.names.push_back(w);
        out.push_back(std::move(n));
    }
    return out;
}
bool sameWord(const std::string& word, const std::string& name) {   // "лучники", "лучника" are "лучник"; "wolves" is "wolf"
    const size_t n = letters(name), w = letters(word);
    if (n < 3) return word == name;
    return w + 2 >= n && w <= n + 3 && starts(word, firstLetters(name, std::max<size_t>(3, n > 4 ? n - 2 : n - 1)));
}
struct Named { std::string id; size_t at; };
std::vector<Named> namedTypes(const std::vector<Token>& t, const std::vector<TypeName>& types) {
    std::vector<Named> out;
    for (size_t at = 0; at < t.size();) {
        std::string id;
        size_t length = 0, close = 0;
        for (auto& type : types) for (auto& name : type.names) {
            if (at + name.size() > t.size()) continue;
            size_t exact = 0;
            bool all = true;
            for (size_t k = 0; k < name.size() && all; ++k) { all = sameWord(t[at + k].word, name[k]); exact += t[at + k].word == name[k]; }
            if (all && (name.size() > length || (name.size() == length && exact > close))) { id = type.id; length = name.size(); close = exact; }
        }
        if (length) { if (out.empty() || out.back().id != id) out.push_back({id, at}); at += length; } else ++at;
    }
    return out;
}

// ---------------------------------------------------------------- numbers
void readNumbers(const std::vector<Token>& t, MechanicPart& p) {
    const auto word = [&](size_t i, std::initializer_list<const char*> stems) { return i < t.size() && std::any_of(stems.begin(), stems.end(), [&](const char* s) { return starts(t[i].word, s); }); };
    for (size_t i = 0; i < t.size(); ++i) {
        if (!t[i].number) continue;
        const double v = t[i].value;
        const bool chance = word(i - 1, {"шанс", "вероятн", "chance"}) || word(i - 2, {"шанс", "вероятн", "chance"}) || word(i + 1, {"шанс", "вероятн", "chance"});
        const bool percent = t[i].percent || word(i + 1, {"процент", "percent"});
        const bool seconds = word(i + 1, {"сек", "sec"}) || (i + 1 < t.size() && (t[i + 1].word == "с" || t[i + 1].word == "s"));
        if (chance && percent) p.chance = v;
        else if (percent) p.percent = v;
        else if (seconds) {
            const bool again = word(i - 1, {"кажд", "раз", "every", "each", "cooldown"}) || word(i - 2, {"кажд", "раз", "перезаряд", "every", "cooldown"}) || word(i - 1, {"перезаряд"}) || word(i + 2, {"cooldown"});
            (again ? p.every : p.seconds) = v;
        } else if (word(i - 1, {"радиус", "radius"}) || word(i - 2, {"радиус", "radius"})) p.radius = v;
        else if (word(i - 1, {"дальност", "range"}) || word(i - 2, {"дальност", "range"})) p.range = v;
        else if (word(i + 1, {"радиус", "radius"})) p.radius = v;
        else { p.amount = v; p.count = int(std::clamp(v, 0.0, 1000.0)); }
    }
    if (p.chance <= 0 && any(t, {"иногда", "изредка", "sometimes", "occasionally"})) { p.chance = 25; p.notes.push_back("sometimes: a chance of 25 %"); }
}

// ---------------------------------------------------------------- rules
Json num(double v) { return Json::number(v, 3); }
Json text(const std::string& s) { return Json::string(s); }
Json resolved(const Json& rules) { return needsExtends(rules) ? resolveExtends(rules) : rules; }
std::string statusId(const MechanicPart& p) { return p.type + "_" + p.effect + (p.trigger == "hit" ? "" : "_" + p.trigger); }

// The effect of a part as the engine reads it (docs/game-format.md "Effects"); a status goes to rules.statuses.
Json effectJson(const MechanicPart& p, Json& statuses, const Json& rules) {
    Json e = Json::object();
    const bool area = p.trigger == "pulse" || p.trigger == "death" || (p.trigger == "cast" && p.radius > 0 && p.target != "self");
    const bool ownHit = p.trigger == "hit" && p.target != "enemies";
    const std::string id = statusId(p);
    Json s;
    const auto mod = [&](const char* stat, double mul) { Json m = Json::object(); m.set("stat", text(stat)); m.set("mul", num(mul)); if (!s.has("mods")) s.set("mods", Json::array()); s.member("mods").push(std::move(m)); };
    const auto status = [&](bool good) { s = Json::object(); const EffectDef* d = effectDef(p.effect); s.set("name", text(d->titleRu)); Json tags = Json::array(); tags.push(text(good ? "buff" : "debuff")); s.set("tags", std::move(tags)); };
    const auto type = [&](const char* t) { e.set("type", text(t)); };
    if (p.effect == "slow") { status(false); mod("speed", 1 - p.percent / 100); }
    else if (p.effect == "poison") { status(false); Json t = Json::object(); t.set("damage", num(p.amount)); t.set("interval", num(1)); s.set("tick", std::move(t)); }
    else if (p.effect == "root") { status(false); Json f = Json::array(); f.push(text("root")); s.set("flags", std::move(f)); }
    else if (p.effect == "weaken") { status(false); mod("damageTaken", 1 + p.percent / 100); }
    else if (p.effect == "shield") { status(true); s.set("shield", num(p.amount)); }
    else if (p.effect == "haste") { status(true); mod("speed", 1 + p.percent / 100); mod("attackSpeed", 1 + p.percent / 100); }
    else if (p.effect == "strengthen") { status(true); mod("damage", 1 + p.percent / 100); }
    else if (p.effect == "protect") { status(true); mod("damageTaken", 1 - p.percent / 100); }
    else if (p.effect == "invisible") { status(true); Json f = Json::array(); f.push(text("invisible")); s.set("flags", std::move(f)); }
    else if (p.effect == "damage") { type("damage"); e.set("amount", num(p.amount)); }
    else if (p.effect == "heal") { type("heal"); e.set("amount", num(p.amount)); }
    else if (p.effect == "stun") { type("stun"); e.set("duration", num(p.seconds)); }
    else if (p.effect == "push" || p.effect == "pull") { type("knockback"); e.set("amount", num(p.effect == "push" ? p.amount : -p.amount)); if (p.trigger != "death") e.set("fromCaster", Json::fromBool(true)); }
    else if (p.effect == "convert") { type("convert"); e.set("percent", num(p.percent / 100)); }
    else if (p.effect == "blink") type("blink");
    else if (p.effect == "summon") { type("spawn"); e.set("unit", text(p.other)); e.set("count", Json::number(int64_t(p.count))); if (p.seconds > 0) e.set("duration", num(p.seconds)); if (p.trigger != "death") e.set("limit", Json::number(int64_t(p.count * 2))); return e; }
    else throw std::runtime_error("mechanic: no effect '" + p.effect + "'");
    if (!s.isNull()) {
        if (rules["statuses"].has(id) && !(rules["statuses"][id] == s)) throw std::runtime_error("mechanic: the rules already have another status '" + id + "'");
        statuses.set(id, std::move(s));
        type("status"); e.set("status", text(id)); e.set("duration", num(p.seconds));
    }
    if (area) e.set("radius", num(p.radius));
    if (p.target == "self" || ownHit) e.set("affects", text("self")); else if (p.target == "allies" || area) e.set("affects", text(p.target));
    if (p.chance > 0 && p.chance < 100) e.set("chance", num(p.chance / 100));
    return e;
}
void diff(const Json& a, const Json& b, std::vector<std::string>& path, std::vector<MechanicChange>& out) {
    if (a == b) return;
    if (!a.isObject() || !b.isObject()) { out.push_back({path, a, b}); return; }
    const auto step = [&](const std::string& k) { path.push_back(k); diff(a[k], b[k], path, out); path.pop_back(); };
    for (auto& [k, v] : a.members()) step(k);
    for (auto& [k, v] : b.members()) if (!a.has(k)) step(k);
}
std::string joined(const std::vector<std::string>& path) { std::string s; for (auto& k : path) s += (s.empty() ? "" : ".") + k; return s; }

// Fills what the text left out and refuses what the engine would only ignore.
void complete(MechanicPart& p, const Json& type, const Json& rules) {
    const EffectDef* d = effectDef(p.effect);
    if (!d) throw std::runtime_error("mechanic: unknown effect '" + p.effect + "'");
    const bool armed = type["weapons"].size() > 0;
    if (p.trigger.empty()) p.trigger = defaultTrigger(*d, armed);
    const TriggerDef* t = triggerDef(p.trigger);
    if (!t) throw std::runtime_error("mechanic: unknown trigger '" + p.trigger + "' (hit, cast, pulse, death, always)");
    if (!(d->triggers & t->bit)) {
        const std::string wanted = p.trigger;
        p.trigger = defaultTrigger(*d, armed);
        p.notes.push_back("'" + p.effect + "' does not work " + t->title + ": taken " + triggerDef(p.trigger)->title);
        t = triggerDef(p.trigger);
    }
    if (p.trigger == "hit" && !armed) { p.trigger = "cast"; p.notes.push_back(p.type + " has no weapon: taken as an ability"); }
    if (p.target.empty()) p.target = d->target;
    if (*d->fixedTarget) p.target = d->fixedTarget;
    if (p.target != "enemies" && p.target != "allies" && p.target != "self") throw std::runtime_error("mechanic: target must be enemies, allies or self");
    if (p.trigger == "death" && p.target == "self") { p.target = d->target; if (p.target == "self" && p.effect != "summon") throw std::runtime_error("mechanic: '" + p.effect + "' has nobody to act on after death"); }
    const auto fill = [&](double& v, double def, double lo, double hi, const char* what) {
        if (v <= 0) v = def;
        if (def <= 0) { v = 0; return; }
        if (!std::isfinite(v) || v < lo || v > hi) throw std::runtime_error("mechanic: " + p.effect + ": " + what + " must be " + num(lo).numberLiteral() + ".." + num(hi).numberLiteral());
    };
    const bool grows = p.effect == "haste" || p.effect == "strengthen" || p.effect == "weaken" || p.effect == "lifesteal";
    fill(p.amount, d->def.amount, .01, 100000, "amount");
    fill(p.percent, d->def.percent, 1, grows ? 400 : p.effect == "convert" ? 100 : 95, "percent");
    fill(p.seconds, d->def.seconds, .1, 600, "seconds");
    fill(p.radius, p.trigger == "hit" || p.target == "self" ? 0 : d->def.radius, .5, 40, "radius");
    fill(p.every, p.trigger == "pulse" ? 2 : p.trigger == "cast" || p.effect == "train" ? d->def.every : 0, .25, 3600, "every");
    fill(p.range, p.trigger != "cast" ? 0 : 7, .5, 60, "range");
    if (p.chance < 0 || p.chance > 100) throw std::runtime_error("mechanic: chance must be 0..100");
    if (p.trigger == "always") p.chance = 0;
    if (d->def.count) { if (p.count <= 0) p.count = d->def.count; if (p.count > 20) throw std::runtime_error("mechanic: count must be 1..20"); } else p.count = 0;
    if (p.effect == "summon" || p.effect == "train") {
        if (p.other.empty()) throw std::runtime_error("mechanic: '" + p.effect + "' needs a unit type of the game: " + p.text);
        if (!rules["types"].has(p.other)) throw std::runtime_error("mechanic: unknown type '" + p.other + "'");
    } else if (p.effect == "income") {
        const Json& res = rules["resources"];
        if (p.other.empty()) { if (res.isObject() && res.size()) p.other = res.members().front().first; else if (res.isArray() && res.size()) p.other = res[size_t(0)].isString() ? res[size_t(0)].str() : res[size_t(0)].getStr("id"); }
        if (p.other.empty()) throw std::runtime_error("mechanic: the game has no resources to earn");
    } else p.other.clear();
}
} // namespace

Json mechanicTriggers() {
    Json out = Json::array();
    for (auto& t : triggers()) {
        Json j = Json::object(), s = Json::array(), c = Json::array();
        j.set("id", text(t.id)); j.set("title", text(t.title)); j.set("titleRu", text(t.titleRu));
        for (auto& x : t.systems) s.push(text(x));
        for (auto& x : t.components) c.push(text(x));
        j.set("systems", std::move(s)); j.set("components", std::move(c));
        out.push(std::move(j));
    }
    return out;
}
Json mechanicEffects() {
    Json out = Json::array();
    for (auto& e : effects()) {
        Json j = Json::object(), t = Json::array(), s = Json::array(), c = Json::array(), n = Json::array();
        j.set("id", text(e.id)); j.set("title", text(e.title)); j.set("titleRu", text(e.titleRu));
        for (auto& d : triggers()) if (e.triggers & d.bit) t.push(text(d.id));
        for (auto& x : e.systems) s.push(text(x));
        for (auto& x : e.components) c.push(text(x));
        for (auto& x : e.numbers) n.push(text(x));
        j.set("triggers", std::move(t)); j.set("target", text(e.target)); j.set("systems", std::move(s)); j.set("components", std::move(c)); j.set("numbers", std::move(n));
        j.set("shows", text(std::string(e.sign.more ? "more " : "less ") + e.sign.measure));
        out.push(std::move(j));
    }
    return out;
}

MechanicReading readMechanic(const std::string& source, const Json& rulesIn, const std::string& type) {
    if (source.size() > 4000) throw std::runtime_error("mechanic: the description is longer than 4000 bytes");
    const Json rules = resolved(rulesIn);
    const auto types = typeNames(rules["types"]);
    MechanicReading out;
    std::string subject = type;
    if (!type.empty() && !rules["types"].has(type)) throw std::runtime_error("mechanic: unknown type '" + type + "'");
    std::string trigger;                               // "when it dies, explodes": the condition came first
    for (const std::string& clause : clauses(source)) {
        const auto words = tokens(clause);
        const auto named = namedTypes(words, types);
        const EffectDef* effect = nullptr;
        size_t score = 0;
        for (auto& e : effects()) if (const size_t m = best(words, e.words); m > score) { score = m; effect = &e; }
        const TriggerDef* when = nullptr;
        size_t strong = 0;
        for (auto& t : triggers()) if (const size_t m = best(words, t.words); m > strong || (m && t.bit == Death)) { strong = m; when = &t; if (t.bit == Death) break; }
        // the type before the effect is who has it, the one after it is who is called
        std::string other;
        bool found = false;
        for (auto& n : named) {
            const bool calls = effect && (std::string_view(effect->id) == "summon" || std::string_view(effect->id) == "train");
            size_t at = words.size();
            if (effect) for (size_t i = 0; i < words.size(); ++i) for (auto& w : effect->words) if (i < at && !words[i].word.empty() && starts(words[i].word, w)) at = i;
            if (calls && n.at > at) other = n.id;
            else if (n.at <= at && type.empty() && !found) { subject = n.id; found = true; }
        }
        if (!effect) {
            MechanicPart extra;
            readNumbers(words, extra);
            const bool hasNumbers = extra.amount > 0 || extra.percent > 0 || extra.seconds > 0 || extra.radius > 0 || extra.every > 0 || extra.chance > 0 || extra.range > 0;
            if (when && !hasNumbers) { trigger = when->id; if (out.parts.empty() || named.size() || when->bit == Death || when->bit == Hit) continue; }
            if (hasNumbers && !out.parts.empty()) {     // "... , for 3 seconds": belongs to what was just said
                auto& p = out.parts.back();
                const auto take = [](double& to, double from) { if (from > 0) to = from; };
                take(p.amount, extra.amount); take(p.percent, extra.percent); take(p.seconds, extra.seconds); take(p.radius, extra.radius);
                take(p.chance, extra.chance); take(p.every, extra.every); take(p.range, extra.range);
                if (extra.count) p.count = extra.count;
                p.text += ", " + clause;
                continue;
            }
            const bool onlyName = !named.empty() && words.size() <= 2;
            if (!onlyName) out.unknown.push_back(clause);
            continue;
        }
        MechanicPart p;
        p.effect = effect->id; p.type = subject; p.other = other; p.text = clause;
        readNumbers(words, p);
        if (when) p.trigger = when->id; else if (!trigger.empty()) p.trigger = trigger;
        if (p.trigger == "pulse" && any(words, {"способност", "умен", "умеет", "может", "заклинан", "ability", "spell", "cast"})) p.trigger = "cast";
        if (any(words, {"себя", "себе", "сам", "itself", "himself", "self"}) && !any(words, {"вокруг", "around"})) p.target = "self";
        else if (any(words, {"союзн", "своих", "свои", "дружеств", "allies", "ally", "friendl"})) p.target = "allies";
        else if (any(words, {"враг", "вражес", "противник", "enem", "foe"}) && std::string_view(effect->target) == "enemies") p.target = "enemies";
        if (effect->triggers == Always || (p.trigger == "hit" && !(effect->triggers & Hit))) p.trigger.clear();    // "attacks" in passing
        trigger.clear();
        out.parts.push_back(std::move(p));
    }
    for (auto& p : out.parts) if (p.type.empty()) {
        std::string list;
        size_t n = 0;
        for (auto& [id, t] : rules["types"].members()) if (n++ < 40) list += (list.empty() ? "" : ", ") + id;
        throw std::runtime_error("mechanic: whose mechanic is it? Name a unit type in the text or pass 'type': " + list);
    }
    return out;
}

MechanicPlan planMechanic(const Json& rulesIn, std::vector<MechanicPart> parts) {
    if (parts.empty()) throw std::runtime_error("mechanic: nothing to add");
    if (parts.size() > 16) throw std::runtime_error("mechanic: at most 16 parts at once");
    MechanicPlan plan;
    plan.rules = rulesIn;
    for (auto& p : parts) {
        const Json rules = resolved(plan.rules);
        if (!rules["types"].has(p.type)) throw std::runtime_error("mechanic: unknown type '" + p.type + "'");
        const Json& type = rules["types"][p.type];
        complete(p, type, rules);
        Json& own = plan.rules.member("types").member(p.type);      // inherited lists are written out whole: "extends" replaces arrays
        Json statuses = Json::object();
        const EffectDef& d = *effectDef(p.effect);
        const std::string id = statusId(p);
        const auto list = [&](const char* key) { Json l = type[key]; return l.isArray() ? l : Json::array(); };
        const auto hold = [&](Json status) {                         // a permanent status of the type
            if (rules["statuses"].has(id)) throw std::runtime_error("mechanic: " + p.type + " already has '" + id + "'");
            statuses.set(id, std::move(status));
            Json l = list("statuses"); l.push(text(id)); own.set("statuses", std::move(l));
        };
        if (p.effect == "income") {
            Json income = type["income"].isObject() ? type["income"] : Json::object();
            income.set(p.other, num(income[p.other].toDouble() + p.amount));
            own.set("income", std::move(income));
        } else if (p.effect == "train") {
            if (type.has("autoTrain")) throw std::runtime_error("mechanic: " + p.type + " already produces units by itself");
            Json a = Json::object(); a.set("unit", text(p.other)); a.set("interval", num(p.every)); own.set("autoTrain", std::move(a));
        } else if (p.trigger == "always") {
            Json s = Json::object(); s.set("name", text(d.titleRu));
            if (p.effect == "regen") { Json t = Json::object(); t.set("heal", num(p.amount)); t.set("interval", num(1)); s.set("tick", std::move(t)); }
            else { Json m = Json::object(), l = Json::array(); m.set("stat", text("lifesteal")); m.set("add", num(p.percent / 100)); l.push(std::move(m)); s.set("mods", std::move(l)); }
            hold(std::move(s));
        } else {
            Json e = effectJson(p, statuses, rules);
            if (p.trigger == "hit") {
                Json weapons = list("weapons");
                for (auto& w : weapons.itemsMut()) {
                    const Json old = w["onHit"];
                    Json all = Json::array();
                    if (old.isArray()) all = old;
                    else if (old.isObject() && old.has("effects")) for (Json x : old["effects"].items()) {   // the chance of the old block stays with its effects
                        if (old.has("chance")) x.set("chance", num(old["chance"].toDouble() * x["chance"].toDouble(1)));
                        all.push(std::move(x));
                    } else if (old.isObject()) all.push(old);
                    all.push(e);
                    w.set("onHit", std::move(all));
                }
                own.set("weapons", std::move(weapons));
            } else if (p.trigger == "cast") {
                Json l = list("abilities"), a = Json::object(), es = Json::array();
                if (l.size() >= 8) throw std::runtime_error("mechanic: " + p.type + " already has 8 abilities");
                for (auto& x : l.items()) if (x.getStr("id") == p.effect) throw std::runtime_error("mechanic: " + p.type + " already has the ability '" + p.effect + "'");
                a.set("id", text(p.effect)); a.set("name", text(d.titleRu));
                const bool point = p.effect == "blink" || p.target == "enemies", none = p.effect == "summon" || p.target == "self" || p.target == "allies";
                a.set("target", text(none && p.effect != "blink" ? "none" : point ? "point" : "unit"));
                if (point && !none) a.set("range", num(p.range));
                if (p.effect == "blink") a.set("range", num(p.range));
                a.set("cooldown", num(p.every)); a.set("autocast", Json::fromBool(p.effect != "blink"));
                es.push(std::move(e)); a.set("effects", std::move(es));
                l.push(std::move(a)); own.set("abilities", std::move(l));
            } else if (p.trigger == "death") {
                Json l = list("onDeath"); if (type["onDeath"].isObject()) l.push(type["onDeath"]);
                l.push(std::move(e)); own.set("onDeath", std::move(l));
            } else {
                Json s = Json::object(), t = Json::object(), es = Json::array();
                s.set("name", text(d.titleRu)); es.push(std::move(e));
                t.set("interval", num(p.every)); t.set("effects", std::move(es)); s.set("tick", std::move(t));
                const std::string field = id + "_around";
                if (rules["statuses"].has(field)) throw std::runtime_error("mechanic: " + p.type + " already has '" + field + "'");
                statuses.set(field, std::move(s));
                Json l = list("statuses"); l.push(text(field)); own.set("statuses", std::move(l));
            }
        }
        for (auto& [k, v] : statuses.members()) plan.rules.member("statuses").set(k, v);
    }
    plan.parts = std::move(parts);
    std::vector<std::string> path;
    diff(rulesIn, plan.rules, path, plan.changes);
    return plan;
}

std::vector<std::string> mechanicSystems(const MechanicPart& p) {
    Words out;
    if (auto* t = triggerDef(p.trigger)) out = t->systems;
    if (auto* e = effectDef(p.effect)) for (auto& s : e->systems) if (std::find(out.begin(), out.end(), s) == out.end()) out.push_back(s);
    return out;
}
std::vector<std::string> mechanicComponents(const MechanicPart& p) {
    Words out;
    if (auto* t = triggerDef(p.trigger)) out = t->components;
    if (auto* e = effectDef(p.effect)) for (auto& s : e->components) if (std::find(out.begin(), out.end(), s) == out.end()) out.push_back(s);
    return out;
}
MechanicSign mechanicSign(const MechanicPart& p) {
    const EffectDef* e = effectDef(p.effect);
    if (!e) throw std::runtime_error("mechanic: unknown effect '" + p.effect + "'");
    MechanicSign s = e->sign;
    if (const size_t dot = s.measure.find('.'); dot != std::string::npos && p.effect != "strengthen" && !*e->fixedTarget)
        s.measure = (p.target == "self" || (p.trigger == "hit" && p.target == "allies") ? "self" : p.target == "allies" ? "ally" : "foe") + s.measure.substr(dot);
    if (p.effect == "haste" && p.trigger == "hit") s = {"foe.lost", true};      // it stands and shoots faster
    return s;
}

Json mechanicPartJson(const MechanicPart& p) {
    Json j = Json::object();
    j.set("effect", text(p.effect)); j.set("trigger", text(p.trigger)); j.set("type", text(p.type)); j.set("target", text(p.target));
    if (!p.other.empty()) j.set("other", text(p.other));
    for (auto [k, v] : {std::pair{"amount", p.amount}, {"percent", p.percent}, {"seconds", p.seconds}, {"radius", p.radius}, {"chance", p.chance}, {"every", p.every}, {"range", p.range}}) if (v > 0) j.set(k, num(v));
    if (p.count) j.set("count", Json::number(int64_t(p.count)));
    if (!p.text.empty()) j.set("text", text(p.text));
    if (!p.notes.empty()) { Json n = Json::array(); for (auto& s : p.notes) n.push(text(s)); j.set("notes", std::move(n)); }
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
        for (auto& k : c.path) path.push(text(k));
        j.set("at", text(joined(c.path))); j.set("path", std::move(path));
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
        Json* at = &next;
        for (size_t i = 0; i + 1 < c.path.size(); ++i) at = &at->member(c.path[i]);
        if (to.isNull()) at->erase(c.path.back()); else at->set(c.path.back(), to);
    }
    rules = std::move(next);
}

} // namespace aiverse::playtest
