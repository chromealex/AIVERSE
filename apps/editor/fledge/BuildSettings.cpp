#include "BuildSettings.h"
#include "Call.h"
#include <system_error>

namespace nemi::fledge {
using namespace detail;

namespace {
// Of a call that writes a text or fails.
template <class Call> std::string said(Call call) {
    const EditorMemory memory;
    fl_str made{};
    need(call(&made));
    return text(made);
}
} // namespace

bool smallBuild(const std::string& game, const std::string& target, const std::string& config) {
    const EditorMemory memory;
    bool small = false;
    need(nemi_editor_fdg_build_small(given(game), given(target), given(config), &small));
    return small;
}

std::string androidAbiFilters(const std::string& game, const std::string& config) {
    return said([&](fl_str* out) { return nemi_editor_fdg_build_abis(given(game), given(config), out); });
}

std::string webExceptions(const std::string& game) {
    return said([&](fl_str* out) { return nemi_editor_fdg_build_exceptions(given(game), out); });
}

std::string webShaderWarmup(const std::string& game, const std::string& asked) {
    return said([&](fl_str* out) { return nemi_editor_fdg_build_warmup(given(game), given(asked), out); });
}

std::string webGraphicsMode(const std::string& game) {
    return said([&](fl_str* out) { return nemi_editor_fdg_build_web_graphics(given(game), out); });
}

std::string withWebGraphicsMode(const std::string& game, const std::string& mode) {
    return said([&](fl_str* out) { return nemi_editor_fdg_build_with_web_graphics(given(game), given(mode), out); });
}

std::string WebGraphicsPlan::cmakeVars() const {
    return std::string(" -DNEMI_WEBGPU=") + (webgpu ? "ON" : "OFF") + " -DNEMI_WEBGPU_PACK=" +
           (pack.empty() ? std::string() : "\"" + pack.generic_string() + "\"");
}

WebGraphicsPlan webGraphicsPlan(const std::string& game, const std::filesystem::path& project) {
    WebGraphicsPlan plan;
    plan.mode = webGraphicsMode(game);
    std::error_code error;
    const auto pack = project / kWebGpuPackPath;
    if (std::filesystem::is_regular_file(pack, error)) plan.packBytes = std::filesystem::file_size(pack, error);
    if (error) plan.packBytes = 0;
    const EditorMemory memory;
    plan.webgpu = nemi_editor_fdg_build_uses_webgpu(given(plan.mode), plan.packBytes > 0);
    if (plan.webgpu && plan.packBytes > 0) plan.pack = pack;
    plan.note = text(nemi_editor_fdg_build_web_graphics_note(given(plan.mode), plan.packBytes > 0, given(kWebGpuPackPath)));
    return plan;
}

std::string bridgeNetworkSecurityXml(bool release) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_build_bridge_network(release));
}

bool splitsPack(const std::string& game, const std::string& target, const SplitWords& words) {
    const EditorMemory memory;
    bool split = false;
    need(nemi_editor_fdg_build_splits(given(game), given(target), words.split, &split));
    return split;
}

PackSplit packSplit(const std::string& game, const std::string& target, const SplitWords& words,
                    const std::vector<std::string>& splash, const std::vector<std::string>& needed) {
    GivenTexts splashes(splash), others(needed);
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_build_split(given(game), given(target), given(words.chunk), given(words.base), given(words.total), words.fill,
                                     splashes, others, &made));
    const auto all = texts(made);
    PackSplit out{all.at(0), std::stoull(all.at(1)), std::stoull(all.at(2)), std::stoull(all.at(3)), all.at(4) == "1", {}, {}, {}};
    auto at = all.begin() + 5;
    for (auto* list : {&out.first, &out.order, &out.sources}) {
        const auto count = std::stol(*at++);
        list->assign(at, at + count);
        at += count;
    }
    return out;
}

} // namespace nemi::fledge
