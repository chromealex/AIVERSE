#include "ResourceRepair.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
int64_t length(uint64_t bytes) {
    return bytes > uint64_t(std::numeric_limits<int64_t>::max()) ? -1 : int64_t(bytes);
}
} // namespace

size_t glbJsonLength(std::string_view bytes) {
    const EditorMemory memory;
    int32_t out = 0;
    need(nemi_editor_fdg_glb_json(given(bytes), &out));
    return size_t(out);
}

std::string glbPrefix(std::string_view json, uint64_t tail) {
    if (json.size() > kMost) return {};
    const EditorMemory memory;
    return text(nemi_editor_fdg_glb_prefix(given(json), length(tail)));
}

bool glbPrefixFits(std::string_view prefix, uint64_t tail) {
    const EditorMemory memory;
    return nemi_editor_fdg_glb_prefix_fits(given(prefix), length(tail));
}

std::string toHex(std::string_view bytes) {
    if (bytes.size() > kMost) throw std::runtime_error("Resource snapshot exceeds budget");
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_hex(given(bytes), &out));
    return text(out);
}

std::string fromHex(std::string_view from) {
    if (from.size() > kMost) throw std::runtime_error("Invalid resource snapshot length");
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_unhex(given(from), &out));
    return text(out);
}

std::string bytesToHex(std::string_view bytes) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_layer_hex(given(bytes)));
}

std::string hexToBytes(std::string_view from) {
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_layer_bytes(given(from), &out));
    return text(out);
}

std::vector<TextSlot> wavefrontSlots(std::string_view from, bool obj) {
    const EditorMemory memory;
    const auto found = nemi_editor_fdg_wavefront(given(from), obj);
    std::vector<TextSlot> out;
    out.reserve(size_t(found.len));
    for (int64_t i = 0; i < found.len; ++i) {
        const auto& at = found.ptr[i];
        out.push_back({std::to_string(at.line) + "/" + std::string(from.substr(size_t(at.key), size_t(at.key_end - at.key))),
                       std::string(from.substr(size_t(at.from), size_t(at.to - at.from))), size_t(at.from), size_t(at.to)});
    }
    return out;
}

std::string patchedSlots(std::string_view from, const std::vector<TextSlot>& slots, const std::map<std::string, std::string>& values) {
    if (from.size() > kMost) throw std::runtime_error("Overlapping resource text spans");
    std::vector<fl_str> names, keys, texts;
    std::vector<int32_t> begins, ends;
    for (const auto& slot : slots) {
        names.push_back(given(slot.key));
        // A place outside of the text is refused there.
        begins.push_back(slot.begin > kMost ? -1 : int32_t(slot.begin));
        ends.push_back(slot.end > kMost ? int32_t(kMost) : int32_t(slot.end));
    }
    for (const auto& [key, value] : values) {
        keys.push_back(given(key));
        texts.push_back(given(value));
    }
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_patched(given(from), items(std::span(names)), items(std::span(begins)), items(std::span(ends)),
                                 items(std::span(keys)), items(std::span(texts)), &out));
    return text(out);
}

int utf16Order(std::string_view from) {
    const EditorMemory memory;
    return nemi_editor_fdg_utf16_order(given(from));
}

std::string toUtf16(std::string_view from, int order) {
    if (order == 0) return std::string(from);
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_utf16(given(from), order, &out));
    return text(out);
}

std::string xmlEscaped(std::string_view from) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_xml_escaped(given(from)));
}

} // namespace nemi::fledge
