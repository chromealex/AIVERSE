// rules.json put together from several files, entries that extend others, and the way back (engine/data/JsonCompose.h). The
// recorded result is that of the C++ that the Fledge code took the place of: it must not change with the platform.
#include "engine/data/JsonCompose.h"
#include <cstdio>
using namespace nemi;

static uint64_t state = 1;
static size_t next(size_t most) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return size_t(state % most);
}

static uint32_t hash = 2166136261u;
static void add(const std::string& bytes) {
    for (const char c : bytes) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ uint32_t(bytes.size())) * 16777619u;
}

template <size_t N> static std::string pick(const char* const (&from)[N]) { return from[next(N)]; }

static const char* const kNames[] = {"a", "b", "types", "x", "extends", "abstract", "id", "include", "#a", "[0]"};
static const char* const kValues[] = {"\"a\"", "\"q\\n\\u0041\"", "\"\\u0416\\ud83d\"", "\"\"", "1.50", "-7e3", "true", "false", "null",
                                      "{}", "[]", "[1, \"a\",]", "{\"a\": {\"b\": 1}, \"x\": [2]}", "{\"b\": 3, \"a\": {\"x\": 4}} // c\n"};
static const char* const kFiles[] = {"r.json", "s/a.json", "s/b.json", "c.json", "../o.json"};
static const char* const kIncludes[] = {"s/a.json", "./s//b.json", "c.json", "../c.json", "b.json", "../o.json", "../../o.json", "", "/x", "../r.json"};

static std::string entry(bool item) {
    std::string s = "{";
    if (item && next(9)) s += "\"id\":\"" + pick(kNames) + "\",";
    if (!next(3)) {
        s += "\"extends\":";
        s += next(5) ? "\"" + pick(kNames) + "\"," : pick(kValues) + ",";
    }
    if (!next(4)) s += "\"abstract\":true,";
    for (size_t left = next(4); left > 0; --left) {
        s += "\"" + pick(kNames) + "\":";
        s += pick(kValues) + ",";
    }
    return s + "}";
}

static std::string file(size_t self) {
    std::string s = "{";
    if (self == 0 || next(3) == 0) {
        s += "\"include\":[";
        for (size_t left = 1 + next(2); left > 0; --left) s += "\"" + std::string(kIncludes[next(self == 0 && next(4) ? 3 : 10)]) + "\",";
        s += "],";
    }
    for (size_t left = next(4); left > 0; --left) {
        const bool list = next(2) == 0;
        s += next(3) ? "\"" + std::string(1, char('p' + self)) + char('a' + next(4)) + "\":" : "\"types\":";
        if (next(5) == 0) {
            s += pick(kValues) + ",";
            continue;
        }
        s += list ? "[" : "{";
        for (size_t n = next(5); n > 0; --n) {
            if (!list) s += "\"" + pick(kNames) + "\":";
            s += entry(list) + ",";
        }
        s += list ? "]," : "},";
    }
    s += "}";
    if (next(30) == 0) s.erase(next(s.size()), 1);
    return s;
}

int main() {
    int whole = 0, resolved = 0;
    for (int round = 0; round < 40000; ++round) {
        const std::string root = next(2) ? "g/" : "";
        std::map<std::string, std::string> files;
        for (size_t i = 0; i < 5; ++i)
            if (i == 0 || next(5)) files[i < 4 ? root + kFiles[i] : root.empty() ? "../o.json" : "o.json"] = file(i);
        const JsonReadText read = [&](const std::string& path, std::string& out) {
            const auto it = files.find(path);
            if (it == files.end()) return false;
            out = it->second;
            return true;
        };
        try {
            JsonOrigin origin;
            Json doc = composeJson(root + "r.json", read, &origin);
            ++whole;
            add(doc.dump(-1));
            for (const auto& name : origin.files) add(name);
            doc.set(pick(kNames), Json::object());
            if (!doc.members().empty()) {
                Json& first = doc.membersMut()[0].second;
                if (first.isObject()) first.set("new", Json::array());
            }
            for (const auto& [name, part] : splitComposed(doc, origin)) add(name + part.dump(-1));
            add(readComposedJson(root + "r.json", read).dump(-1));
            ++resolved;
        } catch (const JsonError& error) {
            add(error.what());
        }
    }
    std::printf("game data: %d composed, %d resolved, digest %08x\n", whole, resolved, hash);
    return hash == 0xca133d28u ? 0 : 1;
}
