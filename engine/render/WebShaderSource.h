// Compile-time comment compaction for audited shader literals only.
// Anchor-bearing shaders require an explicit audited comment exception.
// Keep arbitrary authored source on the original path.
#pragma once
#include <array>
#include <cstddef>
#include <string_view>

namespace aiverse::render::web_shader {

template<std::size_t N, class Emit>
constexpr void visit(const char (&source)[N], Emit emit,
                     std::string_view keepLineComment = {}) {
    // Translation-phase line splicing can extend a // comment across a
    // newline. Conservatively keep any source containing a backslash.
    for (std::size_t i=0;i+1<N;++i) {
        if (source[i]=='\\') {
            for (std::size_t k=0;k<N;++k) emit(source[k]);
            return;
        }
    }
    for (std::size_t i=0;i+1<N;) {
        const char c=source[i];
        // Preserve quoted preprocessor strings and their delimiters.
        if (c=='"' || c=='\'') {
            emit(source[i++]);
            while (i+1<N) {
                const char q=source[i++];
                emit(q);
                if (q==c) break;
            }
        } else if (c=='/' && i+2<N && source[i+1]=='/') {
            const std::size_t start=i;
            i+=2;
            while (i+1<N && source[i]!='\n' && source[i]!='\r') ++i;
            // Only the exact opted-in comment is an executable injection anchor.
            if (std::string_view(source+start,i-start)==keepLineComment)
                for (std::size_t k=start;k<i;++k) emit(source[k]);
            // Keep the original line ending; don't join preprocessor lines.
        } else if (c=='/' && i+2<N && source[i+1]=='*') {
            std::size_t end=i+2;
            bool multiline=false;
            while (end+2<N && !(source[end]=='*' && source[end+1]=='/')) {
                if (source[end]=='\n'||source[end]=='\r') multiline=true;
                ++end;
            }
            if (end+2>=N) {
                // Invalid input is not repaired by compaction.
                while (i+1<N) emit(source[i++]);
            } else {
                end+=2;
                // Keep multiline block comments unchanged: preprocessor
                // implementations may differ in their newline treatment.
                if (multiline) while (i<end) emit(source[i++]);
                else { emit(' ');i=end; } // never concatenate two tokens
            }
        } else {
            emit(source[i++]);
        }
    }
    emit('\0');
}

template<std::size_t N>
consteval std::size_t compactSize(const char (&source)[N],
                                 std::string_view keepLineComment = {}) {
    std::size_t count=0;
    visit(source,[&](char){++count;},keepLineComment);
    return count;
}

template<std::size_t Size,std::size_t N>
consteval auto compact(const char (&source)[N],
                       std::string_view keepLineComment = {}) {
    std::array<char,Size> result{};
    std::size_t i=0;
    visit(source,[&](char c){result[i++]=c;},keepLineComment);
    return result;
}
} // namespace aiverse::render::web_shader

// Exact-size storage: the original literal is only a constant-evaluation
// input, not a second runtime copy. Native builds retain the original text.
// Opt out for byte-identical shader diagnostics or A/B size measurements.
#if defined(__EMSCRIPTEN__) && !defined(AIVERSE_WEB_KEEP_SHADER_COMMENTS)
#define AIVERSE_WEB_SHADER_SOURCE(name, ...) \
    inline constexpr auto name##WebStorage = ::aiverse::render::web_shader::compact< \
        ::aiverse::render::web_shader::compactSize(__VA_ARGS__)>(__VA_ARGS__); \
    inline constexpr const char* name = name##WebStorage.data()
#define AIVERSE_WEB_CONSTEXPR_SHADER_SOURCE(name, ...) AIVERSE_WEB_SHADER_SOURCE(name, __VA_ARGS__)
// Only use after auditing every source-injection consumer of the literal.
#define AIVERSE_WEB_ANCHORED_SHADER_SOURCE(name, marker, ...) \
    inline constexpr auto name##WebStorage = ::aiverse::render::web_shader::compact< \
        ::aiverse::render::web_shader::compactSize(__VA_ARGS__, marker)>(__VA_ARGS__, marker); \
    inline constexpr const char* name = name##WebStorage.data()
#else
#define AIVERSE_WEB_SHADER_SOURCE(name, ...) inline const char* name = __VA_ARGS__
#define AIVERSE_WEB_CONSTEXPR_SHADER_SOURCE(name, ...) inline constexpr const char* name = __VA_ARGS__
#define AIVERSE_WEB_ANCHORED_SHADER_SOURCE(name, marker, ...) inline const char* name = __VA_ARGS__
#endif
