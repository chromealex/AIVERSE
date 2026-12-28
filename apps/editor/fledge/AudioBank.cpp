#include "AudioBank.h"
#include "Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
std::vector<fl_str> givenAll(const std::vector<std::string>& list) {
    std::vector<fl_str> out;
    out.reserve(list.size());
    for (const auto& x : list) out.push_back(given(x));
    return out;
}
} // namespace

AudioChoice audioChoice(const std::string& bank, std::string_view profile) {
    const EditorMemory memory;
    nemi_editor_c::AudioChoice made{};
    need(nemi_editor_fdg_audio_choice(given(bank), given(profile), &made));
    AudioChoice out;
    static_assert(sizeof out == sizeof made);
    std::memcpy(&out, &made, sizeof out);
    return out;
}

AudioPlan audioPlan(const std::string& bank, const AudioChoice& choice) {
    AudioPlan out;
    out.files.resize(bank.size() / 3 + 1); // a path takes two quotes and a comma or a bracket
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_audio_plan(given(bank), value(choice), items(std::span(out.files)), &made));
    const auto all = texts(made);
    out.files.resize(std::stoul(all.at(0)));
    const auto end = all.begin() + 1 + int64_t(out.files.size());
    out.paths.assign(all.begin() + 1, end);
    out.warnings.assign(end, all.end());
    return out;
}

int audioCodec(std::string_view name) { return nemi_editor_fdg_audio_codec(given(name)); }

bool isLossyAudio(std::string_view path, std::string_view bytes) {
    const BriefEditorMemory memory;
    std::vector<uint8_t> head(bytes.begin(), bytes.begin() + int64_t(std::min<size_t>(bytes.size(), 4)));
    return nemi_editor_fdg_audio_is_lossy(given(path), items(std::span(head)));
}

std::string audioFileName(std::string_view path, int codec, bool codecToo) {
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_audio_new_name(given(path), codec, codecToo));
}

std::string bankWithNames(const std::string& bank, const std::map<std::string, std::string>& names) {
    std::vector<fl_str> from, to;
    for (const auto& [old, now] : names) {
        from.push_back(given(old));
        to.push_back(given(now));
    }
    const EditorMemory memory;
    fl_str made{};
    need(nemi_editor_fdg_audio_with_names(given(bank), items(std::span(from)), items(std::span(to)), &made));
    return text(made);
}

std::string audioLabel(int codec, float quality, bool mono, int rate) {
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_audio_label(codec, quality, mono, rate));
}

std::string audioReport(const AudioReport& r) {
    auto from = givenAll(r.from), to = givenAll(r.to), labels = givenAll(r.labels), warnings = givenAll(r.warnings);
    const EditorMemory memory;
    return text(nemi_editor_fdg_audio_report(items(std::span(from)), items(std::span(to)), items(std::span(labels)),
                                             items(std::span(r.sizes)), items(std::span(warnings))));
}

} // namespace nemi::fledge
