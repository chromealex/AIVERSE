#include "BuildTools.h"
#include "engine/fledge/Call.h"
#include <filesystem>

// In a namespace of its own: other libraries can have a struct with the same name.
namespace nemi_build_c {
#include "generated/nemi_build_fdg.h"
}
using namespace nemi_build_c;

namespace nemi::fledge {
using namespace detail;

namespace {
struct BuildMemory {
    ~BuildMemory() { nemi_build_fdg_thread_end(); }
};
struct Given {
    GivenTexts names, values, system;
    fl_str mark;
    int flags;
    Given(const ToolMachine& m) : system(m.systemDirs), flags((m.inherit ? 1 : 0) | (m.probe ? 2 : 0)) {
        for (const auto& [name, value] : m.vars) names.list.push_back(given(name)), values.list.push_back(given(value));
        mark = given(std::filesystem::path::preferred_separator == '/' ? "/" : "\\");
    }
};
} // namespace

std::string ownToolFolder(const ToolMachine& m) {
    Given g(m);
    const BuildMemory memory;
    return text(nemi_build_fdg_tools_folder(given(m.host), given(m.home), g.names, g.values, g.flags, g.system, g.mark));
}

std::string findToolIn(const ToolMachine& m, const std::string& dir, const std::string& name) {
    Given g(m);
    const BuildMemory memory;
    return text(nemi_build_fdg_tools_program(given(m.host), given(m.home), g.names, g.values, g.flags, g.system, g.mark, given(dir), given(name)));
}
std::string findTool(const ToolMachine& m, const std::string& name) { return findToolIn(m, "", name); }

ToolStatus checkTools(const ToolMachine& m, const std::string& target, const std::string& java) {
    Given g(m);
    const BuildMemory memory;
    auto all = texts(nemi_build_fdg_tools_check(given(m.host), given(m.home), g.names, g.values, g.flags, g.system, g.mark, given(java), given(target)));
    size_t at = 0;
    const auto next = [&] { return std::move(all.at(at++)); };
    ToolStatus out;
    out.document = next();
    out.table = next();
    out.supported = !next().empty();
    out.note = next();
    out.needs.resize(size_t(std::stoi(next())));
    out.bins.resize(size_t(std::stoi(next())));
    for (ToolNeed& n : out.needs) {
        n.id = next();
        n.name = next();
        const std::string flags = next();
        n.required = flags.find('r') != std::string::npos;
        n.found = flags.find('f') != std::string::npos;
        n.automatic = flags.find('a') != std::string::npos;
        for (std::string* s : {&n.path, &n.version, &n.detail, &n.install, &n.size, &n.manual}) *s = next();
    }
    for (std::string& s : out.bins) s = next();
    while (at < all.size()) {
        std::string name = next();
        out.env.emplace_back(std::move(name), next());
    }
    return out;
}

int javaVersion(const std::string& release) {
    const BuildMemory memory;
    return nemi_build_fdg_tools_java(given(release));
}

} // namespace nemi::fledge
