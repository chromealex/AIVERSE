// Tags, plural forms, placeholders, pseudo-localization and markup keys (engine/i18n/Localization.h), written in Fledge.
// The recorded digests are those of the C++ that it took the place of, for the same made-up texts.
#include "engine/i18n/Localization.h"
#include <cstdio>
#include <iterator>
using namespace nemi::i18n;

static uint32_t state = 1;
static uint32_t next(uint32_t below) {
    state ^= state << 13, state ^= state >> 17, state ^= state << 5;
    return state % below;
}

struct Digest {
    uint32_t value = 2166136261u;
    void add(uint32_t v) { value = (value ^ v) * 16777619u; }
    void text(const std::string& t) {
        add(uint32_t(t.size()));
        for (char c : t) add(uint8_t(c));
    }
    void texts(const std::vector<std::string>& list) {
        add(uint32_t(list.size()));
        for (const auto& t : list) text(t);
    }
};

int main() {
    Digest plurals, tags, filled, names, pseudo, keys;
    for (const char* tag : {"ja", "zh", "ko", "vi", "th", "id", "ms", "lo", "my", "km", "yue", "ru", "uk", "be", "pl", "cs", "sk", "hr",
                            "sr", "bs", "sh", "lt", "lv", "ro", "sl", "ar", "he", "iw", "ga", "fr", "hi", "bn", "fa", "am", "zu", "hy",
                            "kab", "pt", "pt-PT", "pt_PT", "pt-BR", "en", "de", "xx", "", "C", "RU-ru"}) {
        for (int64_t n = -30; n < 250; ++n) plurals.add(uint32_t(pluralOf(tag, n)));
        plurals.add(uint32_t(pluralOf(tag, 9000000000000000021)));
        for (Plural p : requiredPlurals(tag)) plurals.add(uint32_t(p));
    }
    static constexpr const char* parts[] = {"{a}", "{b}", "{{", "}}", "'k.a' | tr", "\"k.b\"|tr(lang)", "'x' | trim", "<!--", "-->",
                                            "{{ 'm.p' | tr }}", "<p a=\"", "\">", "{", "}", "'", "\"", "Text ", "{long name}", "'q'|tr_",
                                            "'z'|  tr", "\xd0\x9f", "\xf0"};
    static constexpr char letters[] = "aZbYrU-_-.@CPOSIX1\xc3\xa9";
    for (int i = 0; i < 20000; ++i) {
        std::string tag, pattern;
        for (uint32_t n = next(12); n; --n) tag += letters[next(uint32_t(std::size(letters) - 1))];
        for (uint32_t n = next(9); n; --n) pattern += parts[next(uint32_t(std::size(parts)))];
        tags.text(normalizeTag(tag));
        tags.text(baseLanguage(tag));
        filled.text(format(pattern, Args().str("a", tag).num("b", int64_t(next(1000)) - 500)));
        filled.text(visibleText(pattern));
        names.texts(placeholders(pattern));
        pseudo.text(pseudoLocalize(pattern));
        keys.texts(markupKeys(pattern + "\"'")); // the C++ gave up at a quote without a second one
    }

    int failures = 0;
    const auto recorded = [&](const char* what, const Digest& d, uint32_t wanted) {
        if (d.value == wanted) return;
        std::fprintf(stderr, "FAIL: %s: 0x%08xu\n", what, d.value);
        ++failures;
    };
    recorded("plural forms", plurals, 0x1fbb7e93u);
    recorded("tags", tags, 0xbdbe79fdu);
    recorded("filled patterns", filled, 0xa534cbafu);
    recorded("placeholders", names, 0x4f162764u);
    recorded("pseudo-localization", pseudo, 0x982f8ca6u);
    recorded("markup keys", keys, 0x707508d4u);
    // The quote that ends the last attribute has none after it; the C++ lost the keys behind it.
    if (markupKeys("<p a=\"b\">{{ 'k' | tr }}</p>") != std::vector<std::string>{"k"}) {
        std::fputs("FAIL: a key after the last attribute\n", stderr);
        ++failures;
    }
    if (!failures) std::puts("locale text: OK");
    return failures != 0;
}
