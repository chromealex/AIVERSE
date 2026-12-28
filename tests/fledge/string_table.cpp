// Tables of texts and the round trip of a translation (engine/i18n/Translation.h). The recorded result is that of the C++ that
// the Fledge code took the place of: it must not change with the platform.
#include "engine/data/Json.h"
#include "engine/i18n/Translation.h"
#include <cstdio>
#include <stdexcept>
using namespace nemi;
using namespace nemi::i18n;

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

static const char* const kKeys[] = {"menu.play", "hud.gold", "hud.units", "a", "menu", "type.kn\\\"ight", "tech.\xd0\x90", "one"};
static const char* const kValues[] = {"\"Gold {n}\"", "\"{amount}\"", "\"{{x}}\"", "\"Золото {n}\"", "\"a\\nb // c\"", "\"{\"", "\" \"",
                                      "{\"one\": \"{count} unit\", \"other\": \"{count} units\"}", "{\"other\": \"{n}\"}",
                                      "{\"one\": \"a\", \"few\": \"b\", \"many\": \"\", \"other\": \"c\"}", "{\"x\": \"deep\"}", "3"};
static const char* const kTags[] = {"en", "de", "ru", "ja", "en-GB", "pt-BR", "ar"};

static std::string table(bool marks) {
    std::string s = "// head\n{\n  \"@language\": \"X\",\n";
    for (size_t left = next(7); left > 0; --left) {
        s += "  \"" + pick(kKeys) + "\": ";
        s += kValues[next(next(9) ? 11 : 12)];
        s += left > 1 ? "," : "";
        s += marks && next(3) == 0 ? "  // TODO\n" : "\n";
    }
    return s + "}\n";
}

static void add(const std::vector<Issue>& issues) {
    for (const auto& i : issues) add(std::to_string(int(i.severity)) + i.language + i.key + i.message);
}

static bool read(Catalog& into, const std::string& text) {
    try {
        into.merge(Json::parse(text));
        return true;
    } catch (const std::exception& error) {
        add(error.what());
        return false;
    }
}

int main() {
    size_t applied = 0, wrong = 0;
    for (int round = 0; round < 20000; ++round) {
        Catalog base, target;
        const std::string raw = table(true), tag = pick(kTags);
        if (!read(base, table(false)) || !read(target, raw)) continue;
        for (const auto& [key, e] : target.entries()) {
            add(key + e.text);
            for (const auto& form : e.forms) add(form);
        }
        const auto todo = todoKeys(raw);
        for (const auto& key : todo) add(key);
        add(check(base, "en", target, tag));
        add(pendingBatch(base, "en", target, tag, todo, next(4)).dump(-1));
        const LanguageStatus status = languageStatus(base, target, tag, todo);
        add(std::to_string(status.translated) + " " + std::to_string(status.todo) + " " + std::to_string(status.missing));
        std::string answers = "{";
        for (size_t left = next(5); left > 0; --left) {
            answers += "\"" + pick(kKeys) + "\":";
            answers += pick(kValues) + ",";
        }
        const ApplyResult result = applyTranslations(next(9) ? raw : "", base, "en", tag, Json::parse(answers + "}"));
        add(result.text);
        add(result.issues);
        applied += result.applied.size();
        wrong += result.errors();
    }
    for (const char* const tag : kTags) add(builtinSelfName(tag));
    std::printf("string tables: %zu answers taken, %zu errors, digest %08x\n", applied, wrong, hash);
    return hash == 0x800320c8u ? 0 : 1;
}
