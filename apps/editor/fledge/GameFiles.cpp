#include "GameFiles.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {

std::string bytes(const fl_arr_u8& made) {
    return made.len ? std::string(reinterpret_cast<const char*>(made.ptr), size_t(made.len)) : std::string();
}

} // namespace

std::string adpcmFile(std::span<const int16_t> pcm, int channels, int rate, bool loop) {
    const EditorMemory memory;
    return bytes(nemi_editor_fdg_file_adpcm(items(pcm), channels, rate, loop));
}

std::string tgaFile(std::span<const uint8_t> px, int w, int h, bool alpha) {
    const EditorMemory memory;
    return bytes(nemi_editor_fdg_file_tga(items(px), w, h, alpha));
}

std::vector<uint8_t> halvedPicture(std::span<const uint8_t> px, int w, int h) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_file_halved(items(px), w, h));
}

bool openAstc(std::string_view file, AstcFile& out) {
    const EditorMemory memory;
    const auto found = copiedAs<int32_t>(nemi_editor_fdg_file_astc(items(std::span(file))));
    if (found.size() != 5) return false;
    out = {found[0], found[1], found[2], found[3], file.substr(16, size_t(found[4]))};
    return true;
}

std::string astcKtx2(int block, bool srgb, int w, int h, std::span<const std::string> levels) {
    std::vector<int64_t> sizes;
    for (const auto& level : levels) sizes.push_back(int64_t(level.size()));
    std::string out;
    {
        const EditorMemory memory;
        out = bytes(nemi_editor_fdg_file_astc_ktx2(block, srgb, w, h, items(std::span(sizes))));
    }
    for (size_t i = levels.size(); i-- > 0;) {
        out.resize((out.size() + 15) / 16 * 16);
        out += levels[i];
    }
    return out;
}

} // namespace nemi::fledge
