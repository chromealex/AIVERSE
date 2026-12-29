// Files of the game client (engine/fledge/match_file.fdg behind apps/client/MatchFiles.h, engine/fledge/pulse_route.fdg behind
// apps/client/ClientPulseRoute.h): good ones and ones with faults by chance. The sums are those of the C++ that read them before.
#include <algorithm>
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include "apps/client/ClientPulseRoute.h"
#include "apps/client/MatchFiles.h"
#include "engine/core/Hash.h"
#include "engine/core/Random.h"

using namespace nemi;
namespace fs = std::filesystem;

namespace {
Random chance(15);
int below(int n) { return int(chance.below(uint32_t(n))); }
float between(float a, float b) { return a + (b - a) * float(below(100001)) / 100000.f; }

void put(const fs::path& path, const std::string& bytes) { std::ofstream(path, std::ios::binary) << bytes; }

std::string got(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

void add(Hasher& sum, const std::string& s) {
    sum.u32(uint32_t(s.size()));
    for (const char c : s) sum.u32(uint8_t(c));
}

void add(Hasher& sum, float v) {
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    sum.u32(bits);
}

std::string number(float v) {
    char out[64];
    std::snprintf(out, sizeof out, "%.9g", double(v));
    return out;
}

std::string line(uint64_t frame, bool first) {
    // The camera looks along an axis, so that no cosine of a platform gets into the sums.
    const float x = between(-100, 100), y = between(-5, 5), z = between(-900, 900), far = between(0.1f, 300);
    std::string o = "{\"f\":" + std::to_string(frame) + ", \"startup\":false,\"ms\":" + number(between(1, 40));
    o += ",\"more\":{\"a\":[1,2,{\"b\":null}]},\"ctx\":{\"region\":\"map.8\",\"yaw\":0,\"eye\":[";
    o += number(x) + "," + number(y) + "," + number(z + far) + "],\"events\":[\"load\"";
    o += first ? ",\"first_view\"" : "";
    o += "],\"pose\":{\"v\":1,\"size\":[" + std::to_string(1 + below(4000)) + ",540],\"target\":[" + number(x) + "," + number(y) + "," + number(z);
    // One number by chance in an expression: their order in one is left to the compiler.
    o += "],\"distance\":" + number(far) + ",\"pitch\":0,\"yaw\":0,\"fovY\":" + number(between(0.1f, 3));
    o += below(2) ? ",\"ortho\":true" : ",\"ortho\":false";
    o += ",\"near\":0.05,\"far\":" + number(between(1, 4000));
    o += ",\"halfHeight\":" + number(between(0, 9));
    o += ",\"aspect\":1.7778,\"shift\":[" + number(between(-1, 1));
    return o + ",0.002]}}}\n";
}

uint64_t routes(const fs::path& file, int& good) {
    Hasher sum;
    const char* bits[] = {"\"", "\\", "{", "}", "[", "]", ",", ":", "1", "0", "-", "+", ".", "e", "9", "\n", " ", "null", "true", "\\u0066",
                          "18446744073709551616", "1e39", "1e400", "\"f\":1,", "first_view", "map.", "\x01"};
    for (int n = 0; n < 1500; ++n) {
        uint64_t frame = below(3) ? 1 : 18446744073709551000ull;
        std::string text = below(2) ? "{\"f\":" + std::to_string(frame++) + ",\"startup\":true,\"ms\":3}\n" : "";
        const int points = 1 + below(3);
        for (int i = 0; i < points; ++i, frame += uint64_t(1 + below(3))) {
            if (!below(3)) text += "{\"gpu\":" + std::to_string(below(1 << 30)) + ",\"ms\":2.5}\n";
            text += line(frame, i == 0);
        }
        for (int k = below(3); k > 0; --k) {
            const size_t at = size_t(below(int(text.size())));
            const std::string bit = bits[below(27)];
            const int how = below(4);
            if (how == 0) text.erase(at, size_t(1 + below(3)));
            else if (how == 1) text.insert(at, bit);
            else if (how == 2) text[at] = char(below(256));
            else text.replace(at, bit.size(), bit);
            if (text.empty()) text = "x";
        }
        put(file, text);
        client::ClientPulseRoute way;
        const bool loaded = way.load(file.string().c_str(), nullptr);
        sum.u32(loaded);
        good += loaded;
        // Which size a point has is only told by whether it fits, so the points are looked at through one that does.
        for (int i = 0; loaded && i < points && !way.complete(); ++i) {
            pulse::Frame sample;
            sample.region = "map.8";
            for (int width = 1; width <= 4000 && !sample.routeFrame; ++width) {
                client::ClientPulseRoute look = way;
                render::Camera view;
                look.apply(sample, view, width, 540);
                if (!sample.routeFrame) continue;
                sum.u64(*sample.routeFrame);
                sum.u32(uint32_t(width) * 2 + view.ortho);
                for (const float v : {view.target.x, view.target.y, view.target.z, view.distance, view.fovY, view.zNear, view.zFar,
                                      view.orthoHalfHeightOverride, view.designAspect, view.lensShift.x, view.lensShift.y}) add(sum, v);
            }
            break;
        }
    }
    return sum.value();
}

uint64_t matches(const fs::path& root, int& good) {
    Hasher sum;
    const auto blob = [](int most) {
        std::string s(size_t(below(most)), '\0');
        for (char& c : s) c = char(below(256));
        return s;
    };
    for (int n = 0; n < 4000; ++n) {
        client::MatchFile match;
        const bool record = below(2) != 0;
        match.map = below(20) ? "maps/a.json" : "";
        match.setup = blob(40);
        match.seed = uint64_t(below(1 << 30));
        match.seed = match.seed << 32 | uint64_t(below(1 << 30));
        match.contentHash = match.seed * 0x9e3779b97f4a7c15ull;
        match.simulation = below(20) ? blob(300) : std::string("RTSV").substr(0, size_t(below(5)));
        for (int i = below(5); i > 0; --i) {
            const auto player = uint8_t(below(256));
            match.bots.emplace_back(player, blob(30));
        }
        match.replay.module = "game";
        match.replay.mapPath = match.map;
        match.replay.endTick = uint32_t(below(99));
        std::string error;
        const bool written = client::MatchFiles::write(root, "a", record, match, error);
        add(sum, error);
        if (!written) continue;
        const auto file = root / (std::string("a") + client::MatchFiles::fileSuffix(record));
        std::string bytes = got(file);
        add(sum, bytes);
        for (int k = below(3); k > 0 && !bytes.empty(); --k) {
            const int how = below(4), size = int(bytes.size());
            if (how == 0) bytes.resize(size_t(below(size)));
            else if (how == 1) bytes += blob(6);
            else if (how == 2) { const int at = below(size); bytes[size_t(at)] = char(below(256)); }
            else { const int at = below(std::min(size, 30)); bytes[size_t(at)] = char(below(6)); }
        }
        put(file, bytes);
        client::MatchFile back;
        error.clear();
        const bool read = client::MatchFiles::read(root, "a", record, back, error);
        good += read;
        sum.u32(read);
        add(sum, error);
        if (!read) continue;
        add(sum, back.map);
        add(sum, back.setup);
        add(sum, back.simulation);
        sum.u64(back.seed);
        sum.u64(back.contentHash);
        sum.u32(back.replay.endTick);
        for (const auto& [player, state] : back.bots) { sum.u32(player); add(sum, state); }
    }
    return sum.value();
}
} // namespace

int main() {
    const auto root = fs::temp_directory_path() / ("nemi-client-files-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(root);
    int ways = 0, files = 0;
    const uint64_t way = routes(root / "way", ways), match = matches(root, files);
    fs::remove_all(root);
    const bool same = way == 0x4ab89333ffa96684 && match == 0x1159a2ac9fe84227;
    std::printf("client files: %d good ways of 1500 %016" PRIx64 ", %d good matches %016" PRIx64 "%s\n", ways, way, files, match, same ? "" : " DIFFERENT");
    return same ? 0 : 1;
}
