#pragma once
// For tests of the model shader: what one variant of it (engine/render/ModelProgram.h) really has, without the parts that its defines
// switch off, and, with glslang, whether every backend takes it.
#include "engine/render/ModelProgram.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#if defined(NEMI_MODEL_GLSLANG)
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "glslang/Public/ResourceLimits.h"
#include "glslang/Public/ShaderLang.h"
#endif

namespace nemi::test {

// The lines of a shader that its preprocessor leaves. It knows whole numbers, defined(), comparisons, !, && and ||, which is all that the
// model shader uses.
class Conditions {
public:
    static std::string chosen(const std::string& text, std::map<std::string, std::string> defines = {}) {
        Conditions one;
        one.names_ = std::move(defines);
        std::string out;
        struct Level { bool on, taken; };
        std::vector<Level> stack;
        const auto on = [&] {
            for (const auto& level : stack) if (!level.on) return false;
            return true;
        };
        size_t at = 0;
        while (at < text.size()) {
            auto end = text.find('\n', at);
            if (end == std::string::npos) end = text.size();
            std::string_view line(text.data() + at, end - at);
            at = end + 1;
            const auto word = line.find_first_not_of(" \t");
            if (word == std::string_view::npos || line[word] != '#') {
                if (on()) out.append(line).push_back('\n');
                continue;
            }
            line.remove_prefix(word + 1);
            const auto rest = [&](std::string_view name) { return std::string(line.substr(name.size())); };
            const auto is = [&](std::string_view name) {
                return line.starts_with(name) && (line.size() == name.size() || !std::isalnum(static_cast<unsigned char>(line[name.size()])));
            };
            if (is("ifdef") || is("ifndef")) {
                std::string name = rest(is("ifdef") ? "ifdef" : "ifndef");
                name = name.substr(name.find_first_not_of(' '));
                name = name.substr(0, name.find_first_of(" \t/"));
                const bool yes = one.names_.count(name) == (is("ifdef") ? 1u : 0u);
                stack.push_back({yes, yes});
            } else if (is("if")) {
                const bool yes = on() && one.value(rest("if"));
                stack.push_back({yes, yes});
            } else if (is("elif") || is("else")) {
                if (stack.empty()) throw std::logic_error("#else without #if");
                Level level = stack.back();
                stack.pop_back();
                const bool yes = !level.taken && on() && (is("else") || one.value(rest("elif")));
                stack.push_back({yes, level.taken || yes});
            } else if (is("endif")) {
                if (stack.empty()) throw std::logic_error("#endif without #if");
                stack.pop_back();
            } else if (on()) {
                if (is("define")) {
                    std::string body = rest("define ");
                    size_t i = 0;
                    while (i < body.size() && name(body[i])) ++i;
                    one.names_[body.substr(0, i)] = i < body.size() && body[i] == ' ' ? body.substr(i + 1) : "";
                } else if (is("undef")) {
                    one.names_.erase(rest("undef "));
                }
                out.append("#").append(line).push_back('\n');
            }
        }
        if (!stack.empty()) throw std::logic_error("#if without #endif");
        return out;
    }

private:
    std::map<std::string, std::string> names_;
    std::string text_;
    size_t at_ = 0;

    static bool name(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }
    void space() { while (at_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[at_]))) ++at_; }
    bool take(std::string_view what) {
        space();
        if (text_.compare(at_, what.size(), what) != 0) return false;
        at_ += what.size();
        return true;
    }
    std::string word() {
        space();
        const size_t from = at_;
        while (at_ < text_.size() && name(text_[at_])) ++at_;
        return text_.substr(from, at_ - from);
    }
    long value(const std::string& condition) {
        const auto keptText = text_;
        const auto keptAt = at_;
        text_ = condition.substr(0, condition.find("//"));
        at_ = 0;
        const long result = either();
        space();
        if (at_ != text_.size()) throw std::logic_error("condition not understood: " + condition);
        text_ = keptText;
        at_ = keptAt;
        return result;
    }
    long either() {
        long left = both();
        while (take("||")) { const long right = both(); left = left || right; }
        return left;
    }
    long both() {
        long left = compared();
        while (take("&&")) { const long right = compared(); left = left && right; }
        return left;
    }
    long compared() {
        const long left = one();
        if (take("==")) return left == one();
        if (take("!=")) return left != one();
        if (take(">=")) return left >= one();
        if (take("<=")) return left <= one();
        if (take(">")) return left > one();
        if (take("<")) return left < one();
        return left;
    }
    long one() {
        if (take("!")) return !one();
        if (take("(")) {
            const long inside = either();
            if (!take(")")) throw std::logic_error("no ) in " + text_);
            return inside;
        }
        const std::string found = word();
        if (found.empty()) throw std::logic_error("condition not understood: " + text_);
        if (found == "defined") {
            const bool open = take("(");
            const std::string asked = word();
            if (open && !take(")")) throw std::logic_error("no ) in " + text_);
            return names_.count(asked);
        }
        if (std::isdigit(static_cast<unsigned char>(found[0]))) return std::strtol(found.c_str(), nullptr, 0);
        const auto known = names_.find(found);
        return known == names_.end() || known->second.empty() ? 0 : value(known->second);
    }
};

// The parts of the three texts that the variant uses. defines: what the backend adds, such as GL_ES, NEMI_HDR or NEMI_VULKAN.
inline render::ModelTexts chosen(const render::ModelVariant& variant, const std::map<std::string, std::string>& defines = {}) {
    const auto texts = render::modelTexts(variant);
    auto metal = defines;
    metal["__METAL_VERSION__"] = "310";
    return {Conditions::chosen(texts.vertex, defines), Conditions::chosen(texts.fragment, defines), texts.metal.empty() ? "" : Conditions::chosen(texts.metal, metal)};
}

// The entry point of the fragment shader without the functions before it: what is called and what is not. (In Metal all functions stay in the text.)
inline std::string body(const std::string& fragment) {
    auto at = fragment.find("void main()");
    if (at == std::string::npos) at = fragment.find("\nfragment ");
    if (at == std::string::npos) throw std::logic_error("no entry point of a fragment shader");
    return fragment.substr(at);
}

// The text without what differs only in form from one language to the other: spaces, brackets, the f after a number and the number after a name.
inline std::string terms(const std::string& text) {
    const auto letter = [](char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; };
    std::string out;
    for (size_t at = 0; at < text.size();) {
        if (!letter(text[at])) {
            if (!std::isspace(static_cast<unsigned char>(text[at])) && text[at] != '(' && text[at] != ')') out += text[at];
            ++at;
            continue;
        }
        size_t end = at;
        while (end < text.size() && letter(text[end])) ++end;
        std::string word = text.substr(at, end - at);
        at = end;
        if (std::isdigit(static_cast<unsigned char>(word[0]))) {
            if (word.back() == 'f') word.pop_back();
        } else {
            while (word.size() > 1 && word.back() == '_') word.pop_back();
            const auto last = word.find_last_not_of("0123456789");
            if (last != std::string::npos && last > 0 && last + 1 < word.size() && word[last] == '_') word.resize(last);
        }
        out += word;
    }
    return out;
}

inline bool has(const std::string& text, std::string_view part) { return text.find(part) != std::string::npos; }

inline size_t count(const std::string& text, std::string_view part) {
    size_t n = 0;
    for (size_t at = text.find(part); at != std::string::npos; at = text.find(part, at + part.size())) ++n;
    return n;
}

// The rays that a surface with grains (mode 2), heights (3) or both (4) sends, and no others. Metal has all the functions; what is called says it.
inline bool traces(const render::ModelTexts& texts, int mode) {
    const auto& gl = texts.fragment;
    if (has(gl, " = trace_grains(") != (mode == 2 || mode == 4) || has(gl, " = trace_height(") != (mode >= 3) || has(gl, " = trace_composite(") != (mode == 4)) return false;
    if (texts.metal.empty()) return true;
    const auto main = body(texts.metal);
    return has(main, " traced_grains(") == (mode == 2) && has(main, " traced_heights(") == (mode >= 3) &&
           (mode < 3 || (has(texts.metal, " hit = trace_height(at.") == (mode == 3) && has(texts.metal, " hit = trace_composite(at.") == (mode == 4)));
}

// The fragment shader up to where the pixels of the other level of detail are gone. It then shows which of the two levels it is: the one that
// comes in red, the one that goes green.
inline std::string lodProbe(const std::string& fragment, bool metal) {
    const auto chosen = fragment.find(metal ? " = pattern(pixel);" : " = pattern(_");
    const auto gone = fragment.find(metal ? "discard_fragment();" : "discard;", chosen);
    auto end = fragment.find("\n    }\n", gone);
    if (chosen == std::string::npos || gone == std::string::npos || end == std::string::npos) throw std::logic_error("the model shader has no two levels of detail");
    end += 7;
    return fragment.substr(0, end) + (metal ? "    drawn.shown = float4(lod.y, 1.0f - lod.y, 0.0f, 1.0f);\n    return drawn;\n}\n"
                                            : "    _fs2p_location0 = vec4(lod_1.y, 1.0 - lod_1.y, 0.0, 1.0);\n}\n");
}

#if defined(NEMI_MODEL_GLSLANG)
// GLSL ES 3.00, GLSL 3.30 and SPIR-V. Between InitializeProcess and FinalizeProcess of glslang.
inline bool compiles(const render::ModelTexts& texts, bool hdr, const char* label = "") {
    for (const bool es : {true, false}) {
        const std::string prefix = (es ? "#version 300 es\nprecision highp float;\nprecision highp int;\n" : "#version 330 core\n") + gfx::colorShaderPrefix(false, hdr);
        glslang::TShader vertex(EShLangVertex), fragment(EShLangFragment);
        glslang::TProgram program;
        for (auto* shader : {&vertex, &fragment}) {
            const std::string text = prefix + (shader == &vertex ? texts.vertex : texts.fragment);
            const char* source = text.c_str();
            shader->setStrings(&source, 1);
            if (!shader->parse(GetDefaultResources(), es ? 300 : 330, es ? EEsProfile : ECoreProfile, false, true, EShMsgDefault)) {
                std::fprintf(stderr, "%s %s: %s\n", label, es ? "GLSL ES 3.00" : "GLSL 3.30", shader->getInfoLog());
                return false;
            }
            program.addShader(shader);
        }
        if (!program.link(EShMsgDefault)) {
            std::fprintf(stderr, "%s %s: %s\n", label, es ? "GLSL ES 3.00" : "GLSL 3.30", program.getInfoLog());
            return false;
        }
    }
    gfx::vk::SpirvProgram native;
    if (!gfx::vk::compileProgram(texts.vertex, texts.fragment, hdr, native)) {
        std::fprintf(stderr, "%s SPIR-V: %s\n", label, native.error.c_str());
        return false;
    }
    return true;
}
inline bool compiles(const render::ModelVariant& variant, bool hdr, const char* label = "") { return compiles(render::modelTexts(variant, false), hdr, label); }
inline bool compilesHere(const std::string& vertex, const std::string& fragment) {
    glslang::InitializeProcess();
    render::ModelTexts texts;
    texts.vertex = vertex;
    texts.fragment = fragment;
    const bool ok = compiles(texts, false);
    glslang::FinalizeProcess();
    return ok;
}
// For a test that has nothing else to do with glslang.
inline bool compilesHere(const render::ModelVariant& variant, bool hdr) {
    glslang::InitializeProcess();
    const bool ok = compiles(variant, hdr);
    glslang::FinalizeProcess();
    return ok;
}
#else
inline bool compilesHere(const render::ModelVariant&, bool) { return true; } // a build without glslang
inline bool compilesHere(const std::string&, const std::string&) { return true; }
#endif

} // namespace nemi::test
