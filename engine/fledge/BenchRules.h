#pragma once
// What apps/renderbench decides without a window or a device. The rules are in Fledge: bench_recipe.fdg (scene.json), bench_walk.fdg (the
// start of a walk), bench_inputs.fdg (what baked light depends on), bench_stats.fdg (times of frames).
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::fledge {

using Texts = std::vector<std::string>;

// Three texts for each thing that is wrong: "error" or "warning", where, what.
Texts benchRecipe(const std::string& recipe, const std::string& profile, const Texts& rooms, const Texts& effects, const Texts& sky);
std::string benchRecipePage();

bool benchPoseName(std::string_view s);
using BenchPoses = std::vector<std::pair<std::string, std::vector<double>>>;
// These two throw std::runtime_error with what is wrong; the first takes numbers alone.
std::vector<double> benchStart(std::string_view text);
std::vector<double> benchStart(std::string_view text, const BenchPoses& poses);

struct BenchHash {
    BenchHash();
    // Only the last bytes of a file may be no multiple of eight.
    void add(std::span<const uint8_t> bytes);
    uint64_t end() const;
private:
    uint64_t state_, size_ = 0;
};
// Files of the geometry; `times` may be empty.
struct BenchInputs {
    Texts names, times;
    std::vector<int64_t> sizes;
    std::vector<uint64_t> hashes;
};
// Takes the hashes that an earlier run knows, and says which; `before` is how many files it had.
std::vector<bool> benchKnownInputs(const std::string& memo, BenchInputs& inputs, size_t& before);
std::string benchInputsText(const BenchInputs& inputs);
Texts benchChangedInputs(const std::string& baked, const BenchInputs& inputs);
std::string benchLightRecipe(const std::string& recipe);

inline constexpr size_t BenchBars = 9;
struct BenchWork { std::string name; double ms = 0; std::string note; };
struct BenchFrame {
    uint64_t number = 0, serial = 0;
    double at = 0, interval = 0, body = 0;   // seconds since the start; milliseconds
    bool startup = false;
};
size_t benchBar(double ms);
std::vector<BenchWork> benchMerged(const std::vector<BenchWork>& work);
std::string benchTraceLine(const BenchFrame& frame, const std::vector<BenchWork>& merged, const std::string& context);
// The record, then the lines for people.
Texts benchSlowFrame(const BenchFrame& frame, const std::vector<BenchWork>& merged, const std::vector<BenchWork>& workers);

struct BenchTotals { double totalMs = 0, maxMs = 0; uint64_t count = 0, stallFrames = 0; };
struct BenchRun {
    double threshold = 0, longest = 0, longestStream = 0;
    uint64_t frames = 0, slow = 0, startupSlow = 0;
    std::vector<int64_t> bars, startupBars;
    std::span<const float> intervals;
    const std::map<std::string, BenchTotals>& totals;
    Texts worst;
};
std::string benchReport(const BenchRun& run);

using BenchTimes = std::map<std::string, std::vector<float>>;
struct BenchPass { std::string name; double start = 0, ms = 0; };
std::map<std::string, float> benchCardShares(const std::vector<BenchPass>& passes);
std::string benchCardLine(uint64_t frame, double ms, uint32_t encoders, const std::map<std::string, float>& shares);
std::string benchCardReport(uint64_t frames, uint64_t dropped, std::span<const float> frameMs, const BenchTimes& times, const std::map<std::string, uint64_t>& encoders);
Texts benchWalkLines(std::span<const float> intervals, const BenchTimes& work, const BenchTimes& card, bool timed, size_t top);

} // namespace nemi::fledge
