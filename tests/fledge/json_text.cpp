// Reading and writing of JSON (Json.cpp over game_data.fdg). The recorded result is that of the C++ that the Fledge code took
// the place of: it must not change with the platform.
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <string>
using namespace nemi;

namespace {
uint64_t state = 1;
size_t next(size_t most) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return size_t(state % most);
}

uint32_t hash = 2166136261u;
void add(const std::string& bytes) {
    for (const char c : bytes) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ uint32_t(bytes.size())) * 16777619u;
}

template <size_t N> std::string pick(const char* const (&from)[N]) { return from[next(N)]; }
const char* const kSpace[] = {"", "", "", " ", "\t", "\r\n", "// c \" [\n"};
const char* const kLetters[] = {"a", "bc", "xyz", "\\n", "\\\"", "\\\\", "\\/", "\\q", "\\b\\f\\r\\t", "\\u0041", "\\u00e9", "\\ud83D", "\\u0001", "\xd0\x96", "\xff", "\x01"};
const char* const kPlain[] = {"true", "false", "null", "0", "-0", "1.50", "-7e3", "00.1", "12345678901234567890", "-"};

std::string word() {
    std::string s = "\"";
    for (size_t n = next(6) ? next(5) : next(60); n > 0; --n) s += pick(kLetters);
    return s + "\"";
}

std::string document(int deep) {
    std::string s = pick(kSpace);
    const size_t kind = next(deep > 5 ? 4 : 9);
    if (kind < 3) s += pick(kPlain);
    else if (kind == 3) s += word();
    else {
        const bool object = kind > 6;
        s += object ? '{' : '[';
        for (size_t n = next(6); n > 0; --n) {
            s += pick(kSpace);
            if (object) {
                s += word();
                s += pick(kSpace);
                s += ':';
            }
            s += document(deep + 1);
            if (n > 1 || !next(6)) s += ',';
        }
        s += pick(kSpace);
        s += object ? '}' : ']';
    }
    return s + pick(kSpace);
}

void one(const std::string& text) {
    try {
        const Json made = Json::parse(text);
        for (const int indent : {-1, 0, 2}) add(made.dump(indent));
        NEMI_TEST_CHECK(Json::parse(made.dump()) == made);
    } catch (const JsonError& e) {
        add(e.what());
    }
}
} // namespace

int main() {
    const Json j = Json::parse("{\"name\": \"a\\u0416\\n\", \"list\": [1, 2.50, true, null,], \"at\": {\"x\": 1}} // end");
    NEMI_TEST_CHECK(j.getStr("name") == "a\xd0\x96\n" && j["list"].size() == 4 && j["list"][size_t(1)].numberLiteral() == "2.50");
    NEMI_TEST_CHECK(j["list"][size_t(2)].boolean() && j["list"][size_t(3)].isNull());
    NEMI_TEST_CHECK(j.dump(-1) == "{\"name\":\"a\xd0\x96\\n\",\"list\":[1,2.50,true,null],\"at\":{\"x\":1}}");
    NEMI_TEST_CHECK(j.dump() == "{\n  \"name\": \"a\xd0\x96\\n\",\n  \"list\": [1, 2.50, true, null],\n  \"at\": {\"x\": 1}\n}" ||
                    j.dump() == "{\"name\": \"a\xd0\x96\\n\", \"list\": [1,2.50,true,null], \"at\": {\"x\": 1}}");
    {
        // A document that is read between two calls of Fledge leaves the memory of the first one alone.
        const fledge::detail::ThreadMemory memory;
        const auto kept = nemi_fdg_data_wanted(fledge::detail::given(""), fledge::detail::given(""), fledge::detail::given("rules.json"));
        for (int i = 0; i < 100; ++i) one("[\"" + std::string(5000, 'x') + "\\n\"]");
        NEMI_TEST_CHECK(fledge::detail::texts(kept).at(0) == "rules.json");
    }
    hash = 2166136261u;
    for (int i = 0; i < 20000; ++i) {
        std::string text = document(0);
        one(text);
        const size_t at = next(text.size() + 1);
        if (next(2)) text.resize(at);
        else text.insert(at, 1, "{}[]\",:\\/ tn0"[next(13)]);
        one(text);
    }
    for (const size_t deep : {size_t(256), size_t(257)}) one(std::string(deep, '[') + std::string(deep, ']'));
    if (hash != 0x61bc885cu) {
        std::printf("json text: got %08x\n", unsigned(hash));
        return 1;
    }
    std::puts("json text: passed");
}
