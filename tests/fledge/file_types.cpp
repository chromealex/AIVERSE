// The type of project files on Linux and words in documents of the interface: the digest was the same with the C++ they were moved from.
#include "apps/editor/fledge/FileTypes.h"
#include "tests/TestCheck.h"

#include <cstdio>
#include <random>
#include <string>
#include <vector>

int main() {
    using namespace nemi;
    std::mt19937 random(7);
    const auto any = [&](int n) { return int(random() % unsigned(n)); };
    uint64_t digest = 0xcbf29ce484222325ull;
    const auto add = [&](const std::string& s) {
        for (const char c : s + '\n') digest = (digest ^ uint8_t(c)) * 0x100000001b3ull;
    };
    const auto made = [&](const std::vector<std::string>& parts, int most) {
        std::string out;
        for (int n = any(most); n > 0; --n) out += parts[size_t(any(int(parts.size())))];
        return out;
    };
    const fledge::FileKind kind{"application/x-nemi-project", "application-x-nemi-project", "nemi-editor.desktop", "nemi-editor"};
    const std::vector<std::string> names{"/", "a", "b c", "\"", "$", "`", "\\", "%", "'", "é", "~", "NemiStudio", "/NemiStudio", "\t"};
    const std::vector<std::string> lines{"[Default Applications]\n", "[Added Associations]\n", "application/x-nemi-project=", "nemi-editor.desktop;\n",
                                         "other.desktop;b.desktop\n", "text/plain=x\n", "\n", "\r\n", "[", "a"};
    const std::vector<std::string> marks{"<", ">", "<!--", "-->", "<title>", "</title>", "{{", "}}", "\"", "'", " ", "\n", "word", "Слово", "✓", "12", "&amp;", "<b a=\"x>y\">", "<!-->", "语"};
    int registered = 0;
    size_t words = 0;
    for (int i = 0; i < 20000; ++i) {
        const std::string program = "/" + made(names, 6), list = made(lines, 10);
        add(fledge::desktopCommand(program));
        const std::string entry = fledge::desktopEntry(kind, program);
        add(entry);
        add(fledge::typeOpener(kind, list));
        const std::string own = fledge::withOpener(kind, list);
        add(own);
        const auto state = fledge::fileTypeState(kind, program, {any(4) ? entry : fledge::desktopEntry(kind, "/x/NemiStudio"), any(5) ? fledge::fileTypeXml(kind) : "",
                                                                 any(2) ? "80:t:*.nemi\n80:t:*.aiverse\n80:t:*.rtsproj\n" : "80:t:*.nemi\n",
                                                                 any(3) ? own : list, "/h/e", any(6) != 0});
        registered += state.registered;
        add(std::to_string(state.registered) + std::to_string(state.other) + state.detail);
        for (const std::string& w : fledge::fixedWords(made(marks, 24))) add(w), ++words;
    }
    std::printf("type of project files: %d registered, %zu words, %016llx\n", registered, words, static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == 0xaaf9d11dc1780188ull);
    return 0;
}
