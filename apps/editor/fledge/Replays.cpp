#include "Replays.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view list) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(list.data())), int64_t(list.size())};
}
} // namespace

std::vector<std::string> replayFiles(ReplayText kind, std::string_view owner, std::string_view all) {
    const BriefEditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_replay_files(int32_t(kind), given(owner), bytes(all), &made));
    return texts(made);
}

std::string replayWithNames(std::string_view document, const std::map<std::string, std::string>& names) {
    std::vector<fl_str> from, to;
    for (const auto& [old, now] : names) {
        from.push_back(given(old));
        to.push_back(given(now));
    }
    const EditorMemory memory;
    fl_str made{};
    need(nemi_editor_fdg_replay_with_names(given(document), items(std::span(from)), items(std::span(to)), &made));
    return text(made);
}

uint64_t replayMixed(uint64_t before, std::string_view more) { return nemi_editor_fdg_replay_mixed(before, bytes(more)); }

size_t replayGlbText(std::span<const uint8_t, 20> head, uint64_t size, uint64_t room) {
    const EditorMemory memory;
    int32_t length = 0;
    need(nemi_editor_fdg_replay_glb(items(head), int64_t(size), int64_t(room), &length));
    return size_t(length);
}

void checkReplayPath(std::string_view path) {
    const BriefEditorMemory memory;
    need(nemi_editor_fdg_replay_path(given(path)));
}

bool isReplayGuid(std::string_view guid) { return nemi_editor_fdg_replay_guid(given(guid)); }

} // namespace nemi::fledge
