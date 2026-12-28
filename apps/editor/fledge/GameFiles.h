#pragma once
// Sounds and textures of a game that is built, for tools/audiopack and tools/nemibuild. Written in Fledge (game_files.fdg).
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// A WAV file of IMA ADPCM. `channels`: 1 or 2, their samples one after another. `loop`: the sound starts again after its end.
std::string adpcmFile(std::span<const int16_t> pcm, int channels, int rate, bool loop);

// Pictures have four bytes for each pixel, w and h must fit them.
std::string tgaFile(std::span<const uint8_t> px, int w, int h, bool alpha);
std::vector<uint8_t> halvedPicture(std::span<const uint8_t> px, int w, int h);

struct AstcFile {
    int blockW = 0, blockH = 0, w = 0, h = 0;
    std::string_view blocks; // in the bytes of the file
};
bool openAstc(std::string_view bytes, AstcFile& out);
// A KTX 2.0 file. levels[0] is the largest.
std::string astcKtx2(int block, bool srgb, int w, int h, std::span<const std::string> levels);

} // namespace nemi::fledge
