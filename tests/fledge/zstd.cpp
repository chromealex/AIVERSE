// Data in the format of zstd (engine/fledge/Zstd.h). The two texts were packed by zstd 1.5.6, the library that the package took
// the place of. The recorded results must not change with the platform.
#include "engine/fledge/Zstd.h"
#include <cstdio>
#include <vector>
using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static uint32_t hash = 2166136261u;
static void add(const std::string& text) {
    for (const char c : text) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ uint32_t(text.size())) * 16777619u;
}

static int wrong = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("zstd: %s\n", what), ++wrong;
}

static std::string words(size_t size) {
    std::string out;
    while (out.size() < size) {
        out += "word" + std::to_string(next() % 300);
        out += next() % 9 ? " " : ".\n";
    }
    out.resize(size);
    return out;
}

static const uint8_t kNumbers[] = {
    40,181,47,253,100,249,16,37,14,0,22,226,62,9,192,59,196,108,118,173,171,19,7,57,0,58,0,61,0,99,
    204,218,238,150,249,195,189,214,24,253,1,124,108,173,69,123,208,76,222,132,103,154,61,102,173,142,237,0,58,90,
    214,144,189,98,158,216,68,204,231,110,174,229,24,28,0,199,90,189,119,150,77,204,220,215,113,16,178,7,215,170,
    177,46,239,158,70,88,110,148,87,136,65,185,81,110,240,52,66,211,56,117,15,89,139,227,201,149,221,95,91,99,
    80,185,194,239,0,52,130,7,48,35,116,5,217,33,102,114,19,179,124,111,173,166,177,236,229,86,152,115,33,207,
    91,65,156,247,82,65,166,233,153,41,215,207,12,77,83,148,244,67,138,250,152,228,227,10,1,160,3,71,213,81,
    37,201,167,74,170,229,241,137,79,212,212,196,227,22,42,43,110,161,178,44,212,70,105,97,5,27,201,144,118,76,
    103,212,21,2,192,208,25,82,170,75,77,148,210,99,168,100,232,81,87,212,181,168,43,234,146,161,215,167,139,82,
    20,179,126,73,138,37,241,163,88,18,63,252,152,154,152,199,60,46,46,177,53,194,114,35,129,87,168,97,212,146,
    148,147,84,182,198,49,91,144,164,233,210,29,1,229,251,255,255,223,1,122,250,187,10,19,227,32,180,245,136,247,
    75,112,147,87,53,8,223,227,52,134,7,197,245,197,225,62,90,161,85,218,6,153,42,42,155,247,118,75,138,48,
    14,13,229,235,212,74,105,139,172,32,129,81,49,99,202,227,0,40,63,59,206,197,73,183,196,56,139,115,208,113,
    188,71,169,210,57,32,82,3,210,57,138,203,239,165,133,78,79,157,240,231,183,128,94,232,244,197,179,120,231,58,
    148,47,139,65,214,28,36,180,14,12,177,72,17,177,69,66,70,171,33,98,8,63,168,47,57,82,202,14,54,61,
    252,175,48,186,72,45,19,231,50,102,72,13,137,126,253,5,80,189,146,138,184,178,49,190,93,49,1,11,107,35,
    177,112,132,81,83,87,13,255,122,36,244,171,79,252,183,177,
};
static const uint8_t kSame[] = {
    40,181,47,253,0,72,84,0,0,16,120,120,1,0,251,255,57,192,2,2,0,16,120,3,159,4,120,
};

int main() {
    std::string out;
    // Level 19 with a checksum, 1200 numbers.
    std::string numbers;
    for (int i = 0; i < 1200; ++i) numbers += std::to_string(i * i % 1000) + ",";
    out.assign(numbers.size(), '\0');
    check(unzstd(kNumbers, sizeof kNumbers, out.data(), out.size()) && out == numbers, "level 19 is not read as it was");
    // Level 3 without the size of the content and without a checksum.
    const std::string same(300000, 'x');
    out.assign(same.size(), '\0');
    check(unzstd(kSame, sizeof kSame, out.data(), out.size()) && out == same, "a frame without its size is not read as it was");

    size_t packed = 0;
    for (int round = 0; round < 60; ++round) {
        std::string data = round % 3 == 0 ? words(next() % 40000) : std::string(next() % 9000, 'a');
        if (round % 3 == 1)
            for (char& c : data) c = char(next());
        if (round == 0) data.clear();
        const std::string small = zstd(data, 1 + round % 22);
        add(small);
        packed += small.size();
        out.assign(data.size(), '\0');
        check(unzstd(small.data(), small.size(), out.data(), out.size()) && out == data, "what was packed is not read as it was");
        // Not the size that is asked for.
        std::vector<char> more(data.size() + 1);
        check(!unzstd(small.data(), small.size(), more.data(), more.size()), "too few bytes are taken");
        if (!data.empty()) check(!unzstd(small.data(), small.size(), more.data(), data.size() - 1), "too many bytes are taken");
        // Damaged: the checksum is told apart from the content, so no change goes unseen.
        std::string bad = small;
        bad[next() % bad.size()] ^= char(1u << next() % 8);
        const bool read = unzstd(bad.data(), bad.size(), out.data(), out.size());
        check(!read || out == data, "damaged data is taken");
        check(!unzstd(small.data(), next() % small.size(), out.data(), out.size()), "data that ends early is taken");
    }
    check(!unzstd("", 0, out.data(), 0), "no data is taken");
    if (hash != 0x8e074463) std::printf("zstd: 0x%08x, not as recorded\n", hash), ++wrong;
    if (!wrong) std::printf("zstd: as recorded, %zu bytes packed\n", packed);
    return wrong != 0;
}
