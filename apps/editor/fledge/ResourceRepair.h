#pragma once
// New links in files of models that others made: GLB, OBJ, MTL and COLLADA. Only the bytes of a link or of the JSON chunk
// change. The code is Fledge (resource_repair.fdg). What cannot be done throws std::runtime_error.
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// The length of the JSON in a whole GLB file, which starts at byte 20. The chunks after it have to be sound.
size_t glbJsonLength(std::string_view bytes);
// Header, first chunk and padding of a GLB file with this JSON and `tail` more bytes; empty if that is too long.
std::string glbPrefix(std::string_view json, uint64_t tail);
bool glbPrefixFits(std::string_view prefix, uint64_t tail);

// Up to 8 MB of bytes as small hexadecimal digits, and back.
std::string toHex(std::string_view bytes);
std::string fromHex(std::string_view text);
// The same without a limit: pictures and layers of maps.
std::string bytesToHex(std::string_view bytes);
std::string hexToBytes(std::string_view text);

struct TextSlot {
    std::string key, value;
    size_t begin = 0, end = 0;   // where `value` stands
};
// The material files of an OBJ file, or the pictures in an MTL file. A key is the line and the word before the path.
std::vector<TextSlot> wavefrontSlots(std::string_view text, bool obj);
// The text with new values in the slots with these keys; each key needs its slot.
std::string patchedSlots(std::string_view text, const std::vector<TextSlot>& slots, const std::map<std::string, std::string>& values);

// 1 or 2: UTF-16 with the low or the high byte first, by the mark at the start; 0: another text.
int utf16Order(std::string_view text);
// UTF-8 in that order with a mark; with 0 the text itself.
std::string toUtf16(std::string_view text, int order);
// Text for an element of XML.
std::string xmlEscaped(std::string_view text);

} // namespace nemi::fledge
