#pragma once
// Changes of the shader texts that Fledge gives, for programs whose slots depend on what else a variant has.
#include <string>

namespace nemi::render::shader_text {

inline void replaceAll(std::string& text, const std::string& from, const std::string& to) {
    for (size_t at = 0; (at = text.find(from, at)) != std::string::npos; at += to.size()) text.replace(at, from.size(), to);
}

// Give a texture or a uniform block another slot. Metal has the samplers of a table (`id`) beside them.
inline void moveTexture(std::string& text, bool metal, int from, int to) {
    const auto a = std::to_string(from), b = std::to_string(to);
    if (metal) {
        replaceAll(text, "[[texture(" + a + ")]]", "[[texture(" + b + ")]]");
        replaceAll(text, "[[sampler(" + a + ")]]", "[[sampler(" + b + ")]]");
        replaceAll(text, "[[id(" + std::to_string(2 * from) + ")]]", "[[id(" + std::to_string(2 * to) + ")]]");
    } else {
        replaceAll(text, "tex" + a, "tex" + b);
    }
}

inline void moveUniform(std::string& text, bool metal, int from, int to) {
    if (metal) replaceAll(text, "[[buffer(" + std::to_string(from + 1) + ")]]", "[[buffer(" + std::to_string(to + 1) + ")]]");
    else replaceAll(text, "uniform U" + std::to_string(from) + " {", "uniform U" + std::to_string(to) + " {");
}

} // namespace nemi::render::shader_text
