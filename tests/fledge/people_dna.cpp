// What a digital person is made of (people_dna.fdg): the same file, and the same answer to wrong ones, as the C++ that did it before.
#include "engine/character/vivid/HumanDNA.h"
#include <chrono>
#include <cstdio>
#include <functional>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Dice {
    uint64_t s = 77;
    uint32_t next(uint32_t n) {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(s >> 33) % n;
    }
};
uint64_t hash = 14695981039346656037ull;
void add(const std::string& t) {
    for (const unsigned char c : t) hash = (hash ^ c) * 1099511628211ull;
    hash = (hash ^ 255) * 1099511628211ull;
}
const char* const kValues[] = {"0", "0.5", "1", "0.123456789", "-1", "3", "1.4", "60", "2.5", "8192", "100", "\"text\"", "null", "true", "[0.1,0.2,0.3]", "[0.1,2,0.3]",
                               "[1]", "{}", "\"a.b\"", "\"bad name\"", "\"head\"", "[\"tail\",\"ear\"]", "[\"tail\",\"tail\"]", "4294967296"};
void change(Json& j, Dice& dice) {
    static const char* const parts[] = {"anatomy", "skin", "eyes", "groom", "rig"};
    const Json value = Json::parse(kValues[dice.next(std::size(kValues))]);
    const uint32_t what = dice.next(12);
    if (what < 9) {
        Json& part = j.member(parts[dice.next(5)]);
        if (!part.isObject() || part.members().empty()) return;
        const auto& all = part.members();
        const std::string key = dice.next(40) == 0 ? "other" : (all.begin() + dice.next(uint32_t(all.size())))->first;
        part.set(key, value);
    } else if (what < 10) {
        Json& rest = j.member("expressionRest");
        const uint32_t at = dice.next(52);
        if (rest.size() == 52) rest.at(at) = value;
    } else {
        const auto& all = j.members();
        const std::string key = (all.begin() + dice.next(uint32_t(all.size())))->first;
        j.set(key, value);
    }
}
} // namespace

int main(int argc, char**) {
    Dice dice;
    int good = 0;
    for (int round = 0; round < 6000; ++round) {
        static const char* const names[] = {"neutral", "warm", "cool", "stylized"};
        Json j = HumanDNA::preset(names[round % 4]).toJson();
        for (uint32_t n = 1 + dice.next(2); n > 0; --n) {
            try {
                change(j, dice);
            } catch (const std::exception&) {
            }
        }
        try {
            const HumanDNA d = HumanDNA::fromJson(j);
            add(d.toJson().dump(-1));
            ++good;
        } catch (const std::exception& e) {
            add(e.what());
        }
    }
    std::printf("people_dna: %d of 6000 good, %016llx\n", good, (unsigned long long)hash);
    if (argc > 1) {
        const Json j = HumanDNA::preset("warm").toJson();
        const HumanDNA d = HumanDNA::fromJson(j);
        const auto time = [](const char* name, const std::function<void()>& f) {
            const auto from = std::chrono::steady_clock::now();
            for (int i = 0; i < 2000; ++i) f();
            std::printf("  %s %.2f us\n", name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / 2000);
        };
        time("check", [&] { d.validate(); });
        time("read", [&] { (void)HumanDNA::fromJson(j); });
        time("write", [&] { (void)d.toJson(); });
    }
    return hash == 0x18dcf68b83581dcfull || argc > 1 ? 0 : 1;
}
