// Programs that a build needs (tools/nemibuild/fledge/BuildTools.h). nemi_tests has a whole made-up home folder.
#include "tools/nemibuild/fledge/BuildTools.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
using namespace nemi::fledge;
namespace fs = std::filesystem;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
static void touch(const fs::path& p, const std::string& text = "") {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << text;
}
static std::string utf8(const fs::path& p) {
    const auto s = p.u8string();
    return {s.begin(), s.end()};
}

int main() {
    const fs::path home = fs::temp_directory_path() / u8"nemi_build_tools_тест";
    std::error_code ec;
    fs::remove_all(home, ec);
    ToolMachine m{"windows", utf8(home), {}, false, false, {}};
    check(checkTools(m, "psp", "").note == "неизвестная платформа: psp", "an unknown target");
    check(!checkTools(m, "ios", "").supported && checkTools(m, "ios", "").needs.empty(), "only on a Mac");

    const fs::path own = home / ".nemi" / "toolchains";
    fs::create_directories(home / ".aiverse" / "toolchains");
    check(ownToolFolder(m) == utf8(home / ".aiverse" / "toolchains"), "the folder of the earlier name");
    touch(own / "py" / "Scripts" / "cmake.exe");
    check(ownToolFolder(m) == utf8(own), "the folder of our own");
    m.vars["PATH"] = utf8(home / "WindowsApps") + ";;" + utf8(home / "bin");
    touch(home / "WindowsApps" / "python.exe");
    check(findTool(m, "python").empty(), "python of the Store");
    touch(home / "bin" / "python.bat");
    check(findTool(m, "python") == utf8(home / "bin" / "python.bat") && findToolIn(m, utf8(home / "WindowsApps"), "python") != "", "by its ending");

    auto st = checkTools(m, "web", "");
    check(st.needs.size() == 4 && st.needs[0].found && st.needs[0].path == utf8(own / "py" / "Scripts" / "cmake.exe"), "CMake");
    check(!st.needs[2].found && st.needs[2].automatic && st.document.find("\"missing\":[\"emsdk\"]") != std::string::npos, "no Emscripten");
    check(st.bins.size() == 2 && st.env.empty() && st.table.find("[НЕТ]  Emscripten") != std::string::npos, "folders and the table");
    const fs::path sdk = own / "emsdk";
    touch(sdk / ".emscripten");
    touch(sdk / "upstream" / "emscripten" / "emcc.bat");
    touch(sdk / "upstream" / "emscripten" / "emscripten-version.txt", "\"3.1.39\"\r\n");
    check(!checkTools(m, "web", "").needs[2].found, "too old");
    touch(sdk / "upstream" / "emscripten" / "emscripten-version.txt", "\"3.1.40\"\r\n");
    for (const char* version : {"9.1.0", "20.18.0"}) fs::create_directories(sdk / "node" / version);
    st = checkTools(m, "web", "");
    check(st.needs[2].version == "3.1.40" && st.env.size() == 2 && st.env[0].second == utf8(sdk), "Emscripten");
    check(st.bins.size() == 5 && st.bins[4] == utf8(sdk / "node" / "20.18.0" / "bin"), "the newest node");

    touch(home / "jdk" / "release", "JAVA_VERSION=\"21.0.1\"\n");
    touch(home / "jdk" / "bin" / "java");
    check(checkTools(m, "android", utf8(home / "jdk" / "bin" / "java")).needs[0].version == "21", "a JDK behind a link");
    check(javaVersion("JAVA_VERSION=\"1.8.0_392\"") == 8 && javaVersion("") == 0, "versions of Java");
    fs::remove_all(home, ec);
    if (!failed) std::puts("ok");
    return failed != 0;
}
