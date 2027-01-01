#include "tools/nemibuild/Notices.h"
#include "tools/nemibuild/fledge/PluginFiles.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
namespace fs = std::filesystem;
using namespace nemi::build;
using nemi::fledge::preparePlugins;
static void write(const fs::path& p, const std::string& s) { fs::create_directories(p.parent_path()); std::ofstream(p) << s; }
static std::string read(const fs::path& p) { std::ifstream f(p); std::stringstream s; s << f.rdbuf(); return s.str(); }
int main(int argc, char** argv) {
    assert(argc == 3);
    const fs::path engine = argv[1], project = argv[2], out = project / "Builds";
    write(project / "fonts/OFL.txt", "font license\n");
    write(project / "native/vendor/LICENSE", "native library license\n");
    write(project / "models/LICENSE_asset.txt", "model license\n");
    write(out / "old/LICENSE", "must not leak\n");
    collectProjectNotices(project, out, out / "project-notices.txt");
    const auto assets = read(out / "project-notices.txt");
    assert(assets.find("model license") != std::string::npos);
    assert(assets.find("font license") != std::string::npos);
    assert(assets.find("native library license") != std::string::npos);
    assert(assets.find("must not leak") == std::string::npos);
    write(project / "plugins/test/plugin.json", R"({"android":{"dependencies":["test:sdk:1"]},"web":{"scripts":["https://example.invalid/sdk.js"]}})");
    bool failed = false;
    try { preparePlugins(engine, project, R"({"plugins":{"test":{}}})", "android", "", out); } catch (const std::runtime_error&) { failed = true; }
    assert(failed);
    write(project / "licenses/sdk.txt", "SDK and transitive dependency licenses\n");
    preparePlugins(engine, project, R"({"plugins":{"test":{"notices":["licenses/sdk.txt"]}}})", "android", "", out);
    assert(read(out / "plugin-notices.txt").find("SDK and transitive") != std::string::npos);
    assert(read(out / "plugins.cmake").find("NEMI_PLUGIN_NOTICES") != std::string::npos);
    failed = false;
    try { preparePlugins(engine, project, R"({"plugins":{"test":{"notices":["missing.txt"]}}})", "android", "", out); } catch (const std::runtime_error&) { failed = true; }
    assert(failed);
    preparePlugins(engine, project, "{}", "android", "", out);
    assert(read(out / "plugin-notices.txt").find("SDK and transitive") == std::string::npos);
    // Platform-specific configuration, override and unsupported platform isolation.
    preparePlugins(engine, project, R"({"plugins":{"test":{"notices":{"android":["licenses/sdk.txt"],"web":["missing.txt"]}}}})", "android", "test", out);
    preparePlugins(engine, project, R"({"plugins":{"test":{}}})", "linux", "test", out);
    std::cout << "plugin and project notices OK\n";
}
