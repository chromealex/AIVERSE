#include "engine/fledge/BenchRules.h"

#include "engine/fledge/Call.h"

#include <stdexcept>

namespace nemi::fledge {
namespace {
using namespace detail;

void check(int32_t failed) {
    if (!failed) return;
    const char* why = nemi_fdg_error();
    throw std::runtime_error(why ? why : "stopped");
}

struct Work {
    GivenTexts names, notes;
    std::vector<double> ms;
    explicit Work(const std::vector<BenchWork>& from) {
        for (const auto& w : from) {
            names.list.push_back(given(w.name));
            notes.list.push_back(given(w.note));
            ms.push_back(w.ms);
        }
    }
};

struct Times {
    GivenTexts names;
    std::vector<int32_t> counts;
    std::vector<float> ms;
    explicit Times(const BenchTimes& from) {
        for (const auto& [name, list] : from) {
            names.list.push_back(given(name));
            counts.push_back(int32_t(list.size()));
            ms.insert(ms.end(), list.begin(), list.end());
        }
    }
};
} // namespace

Texts benchRecipe(const std::string& recipe, const std::string& profile, const Texts& rooms, const Texts& effects, const Texts& sky) {
    const ThreadMemory memory;
    return texts(nemi_fdg_bench_recipe(given(recipe), given(profile), GivenTexts(rooms), GivenTexts(effects), GivenTexts(sky)));
}

std::string benchRecipePage() {
    const ThreadMemory memory;
    return text(nemi_fdg_bench_recipe_page());
}

bool benchPoseName(std::string_view s) {
    const ThreadMemory memory;
    return nemi_fdg_bench_pose_name(given(s));
}

std::vector<double> benchStart(std::string_view text) {
    const ThreadMemory memory;
    fl_arr_f64 out{};
    check(nemi_fdg_bench_start_numbers(given(text), &out));
    return copiedAs<double>(out);
}

std::vector<double> benchStart(std::string_view text, const BenchPoses& poses) {
    const ThreadMemory memory;
    GivenTexts names;
    std::vector<int32_t> counts;
    std::vector<double> values;
    for (const auto& [name, list] : poses) {
        names.list.push_back(given(name));
        counts.push_back(int32_t(list.size()));
        values.insert(values.end(), list.begin(), list.end());
    }
    fl_arr_f64 out{};
    check(nemi_fdg_bench_start(given(text), names, items(std::span(counts)), items(std::span(values)), &out));
    return copiedAs<double>(out);
}

BenchHash::BenchHash() : state_(nemi_fdg_bench_hash_start()) {}
void BenchHash::add(std::span<const uint8_t> bytes) {
    state_ = nemi_fdg_bench_hash(state_, items(bytes));
    size_ += bytes.size();
}
uint64_t BenchHash::end() const { return nemi_fdg_bench_hash_end(state_, size_); }

std::vector<bool> benchKnownInputs(const std::string& memo, BenchInputs& inputs, size_t& before) {
    const ThreadMemory memory;
    inputs.hashes.resize(inputs.names.size());
    std::vector<uint8_t> known(inputs.names.size());
    before = size_t(nemi_fdg_bench_inputs_known(given(memo), GivenTexts(inputs.names), items(std::span(inputs.sizes)), GivenTexts(inputs.times),
        items(std::span(inputs.hashes)), items(std::span(known))));
    return {known.begin(), known.end()};
}

std::string benchInputsText(const BenchInputs& inputs) {
    const ThreadMemory memory;
    return text(nemi_fdg_bench_inputs_text(GivenTexts(inputs.names), items(std::span(inputs.sizes)), GivenTexts(inputs.times), items(std::span(inputs.hashes))));
}

Texts benchChangedInputs(const std::string& baked, const BenchInputs& inputs) {
    const ThreadMemory memory;
    return texts(nemi_fdg_bench_inputs_changed(given(baked), GivenTexts(inputs.names), items(std::span(inputs.sizes)), items(std::span(inputs.hashes))));
}

std::string benchLightRecipe(const std::string& recipe) {
    const ThreadMemory memory;
    fl_str out{};
    check(nemi_fdg_bench_light_recipe(given(recipe), &out));
    return text(out);
}

size_t benchBar(double ms) { return size_t(nemi_fdg_bench_bar(ms)); }

std::vector<BenchWork> benchMerged(const std::vector<BenchWork>& work) {
    const ThreadMemory memory;
    Work w(work);
    std::vector<double> sums(work.size());
    auto said = texts(nemi_fdg_bench_merged(w.names, w.notes, items(std::span(w.ms)), items(std::span(sums))));
    std::vector<BenchWork> out(said.size() / 2);
    for (size_t i = 0; i < out.size(); ++i) out[i] = {std::move(said[i]), sums[i], std::move(said[out.size() + i])};
    return out;
}

std::string benchTraceLine(const BenchFrame& f, const std::vector<BenchWork>& merged, const std::string& context) {
    const ThreadMemory memory;
    Work w(merged);
    return text(nemi_fdg_bench_trace_line(w.names, items(std::span(w.ms)), int64_t(f.number), int64_t(f.serial), f.at, f.interval, f.body, f.startup, given(context)));
}

Texts benchSlowFrame(const BenchFrame& f, const std::vector<BenchWork>& merged, const std::vector<BenchWork>& workers) {
    const ThreadMemory memory;
    Work w(merged), others(workers);
    return texts(nemi_fdg_bench_slow(w.names, w.notes, others.names, others.notes, items(std::span(w.ms)), int64_t(f.number), f.at, f.interval, f.body, f.startup));
}

std::string benchReport(const BenchRun& run) {
    const ThreadMemory memory;
    int64_t counts[3] = {int64_t(run.frames), int64_t(run.slow), int64_t(run.startupSlow)};
    GivenTexts names;
    std::vector<double> totals, longest;
    std::vector<int64_t> frames, slow;
    for (const auto& [name, t] : run.totals) {
        names.list.push_back(given(name));
        totals.push_back(t.totalMs);
        longest.push_back(t.maxMs);
        frames.push_back(int64_t(t.count));
        slow.push_back(int64_t(t.stallFrames));
    }
    return text(nemi_fdg_bench_report(run.threshold, run.longest, run.longestStream, items(std::span(counts)), items(std::span(run.bars)), items(std::span(run.startupBars)),
        items(run.intervals), names, items(std::span(totals)), items(std::span(longest)), items(std::span(frames)), items(std::span(slow)), GivenTexts(run.worst)));
}

std::map<std::string, float> benchCardShares(const std::vector<BenchPass>& passes) {
    std::map<std::string, float> out;
    for (const auto& p : passes) out[p.name] = 0;
    int32_t at = 0;
    std::map<std::string_view, int32_t> place;
    for (const auto& [name, ms] : out) place[name] = at++;
    std::vector<double> starts, ms;
    std::vector<int32_t> row;
    for (const auto& p : passes) {
        starts.push_back(p.start);
        ms.push_back(p.ms);
        row.push_back(place[p.name]);
    }
    std::vector<float> shares(out.size());
    const ThreadMemory memory;
    nemi_fdg_bench_card_shares(items(std::span(starts)), items(std::span(ms)), items(std::span(row)), items(std::span(shares)));
    for (auto& [name, share] : out) share = shares[size_t(place[name])];
    std::erase_if(out, [](const auto& s) { return s.second == 0; });
    return out;
}

std::string benchCardLine(uint64_t frame, double ms, uint32_t encoders, const std::map<std::string, float>& shares) {
    const ThreadMemory memory;
    GivenTexts names;
    std::vector<float> list;
    for (const auto& [name, share] : shares) {
        names.list.push_back(given(name));
        list.push_back(share);
    }
    return text(nemi_fdg_bench_card_line(int64_t(frame), ms, int32_t(encoders), names, items(std::span(list))));
}

std::string benchCardReport(uint64_t frames, uint64_t dropped, std::span<const float> frameMs, const BenchTimes& times, const std::map<std::string, uint64_t>& encoders) {
    const ThreadMemory memory;
    Times t(times);
    std::vector<int64_t> many;
    for (const auto& [name, list] : times) many.push_back(int64_t(encoders.at(name)));
    return text(nemi_fdg_bench_card_report(int64_t(frames), int64_t(dropped), items(frameMs), t.names, items(std::span(many)), items(std::span(t.counts)), items(std::span(t.ms))));
}

Texts benchWalkLines(std::span<const float> intervals, const BenchTimes& work, const BenchTimes& card, bool timed, size_t top) {
    const ThreadMemory memory;
    Times w(work), c(card);
    return texts(nemi_fdg_bench_walk_lines(items(intervals), w.names, items(std::span(w.counts)), items(std::span(w.ms)), c.names, items(std::span(c.counts)),
        items(std::span(c.ms)), timed, int32_t(top)));
}

} // namespace nemi::fledge
