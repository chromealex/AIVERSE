// Toolchain detection (see Toolchains.h) is written in Fledge: tools/nemibuild/fledge/toolchains.fdg.
#include "tools/nemibuild/Toolchains.h"
#include "tools/nemibuild/ToolchainUtil.h"

#include <cstdio>
#include <cstdlib>

namespace nemi::build {

using namespace tc;

// ------------------------------------------------------------------ environment
std::string ToolEnv::var(const std::string& name) const {
    if (auto it = vars.find(name); it != vars.end()) return it->second;
    if (!inherit) return {};
    const char* v = std::getenv(name.c_str());
    return v ? v : "";
}

ToolEnv ToolEnv::current() {
    ToolEnv e;
#if defined(_WIN32)
    e.host = "windows";
#elif defined(__APPLE__)
    e.host = "macos";
#else
    e.host = "linux";
#endif
    std::string h = e.var("HOME");
    if (h.empty()) h = e.var("USERPROFILE");
    e.home = h;
    if (e.host != "windows")
        e.systemDirs = {"/opt/homebrew/bin", "/usr/local/bin", "/usr/bin", "/bin", "/opt/local/bin", "/snap/bin", "/Applications/CMake.app/Contents/bin"};
    return e;
}

namespace tc {

std::string utf8(const fs::path& p) {
    const auto s = p.u8string();
    return {s.begin(), s.end()};
}
fs::path pathOf(const std::string& s) { return std::u8string(s.begin(), s.end()); }

std::string capture(const std::string& cmd) {
#if defined(_WIN32)
    FILE* p = _popen(sysCmd(cmd + " 2>&1").c_str(), "r");
#else
    FILE* p = popen((cmd + " 2>&1").c_str(), "r");
#endif
    if (!p) return {};
    std::string out;
    char buf[512];
    while (std::fgets(buf, sizeof buf, p)) out += buf;
#if defined(_WIN32)
    _pclose(p);
#else
    pclose(p);
#endif
    return out;
}

} // namespace tc

// ------------------------------------------------------------------ search
fledge::ToolMachine tc::machine(const ToolEnv& env) {
    fledge::ToolMachine m{env.host, utf8(env.home), {}, env.inherit, env.probe, {}};
    for (const auto& [name, value] : env.vars) m.vars[name] = utf8(value);
    for (const auto& dir : env.systemDirs) m.systemDirs.push_back(utf8(dir));
    return m;
}

std::string tc::javaBehind(const ToolEnv& env) {
    std::error_code ec;
    const fs::path real = fs::canonical(findExecutable("java", env), ec);
    return ec ? std::string() : utf8(real);
}

fs::path toolchainsDir(const ToolEnv& env) { return pathOf(fledge::ownToolFolder(machine(env))); }
fs::path findExecutable(const std::string& name, const ToolEnv& env) { return pathOf(fledge::findTool(machine(env), name)); }

int javaMajorFromRelease(const std::string& text) { return fledge::javaVersion(text); }

ToolchainStatus checkToolchain(const std::string& target, const ToolEnv& env) {
    auto found = fledge::checkTools(machine(env), target, target == "android" ? javaBehind(env) : "");
    ToolchainStatus st;
    st.target = target;
    st.host = env.host;
    st.hostSupported = found.supported;
    st.hostNote = std::move(found.note);
    st.document = std::move(found.document);
    st.text = std::move(found.table);
    for (auto& n : found.needs)
        st.reqs.push_back({std::move(n.id), std::move(n.name), n.required, n.found, n.automatic, std::move(n.path), std::move(n.version),
                           std::move(n.detail), std::move(n.install), std::move(n.size), std::move(n.manual)});
    for (const auto& dir : found.bins) st.binDirs.push_back(pathOf(dir));
    for (auto& [name, value] : found.env) st.env[name] = std::move(value);
    return st;
}

// ------------------------------------------------------------------ status
std::vector<std::string> ToolchainStatus::missing() const {
    std::vector<std::string> m;
    for (auto& r : reqs) if (r.required && !r.found) m.push_back(r.id);
    return m;
}
const Requirement* ToolchainStatus::find(const std::string& id) const {
    for (auto& r : reqs) if (r.id == id) return &r;
    return nullptr;
}
Json ToolchainStatus::toJson() const { return Json::parse(document); }
std::string ToolchainStatus::table() const { return text; }

std::string machineLine(const ToolchainStatus& st) {
    std::string s = "NEMI_MISSING_TOOLCHAIN " + st.target + ":";
    auto m = st.missing();
    for (size_t i = 0; i < m.size(); ++i) s += (i ? "," : " ") + m[i];
    return s;
}

void tc::setEnvVar(const std::string& k, const std::string& v) {
#if defined(_WIN32)
    _putenv_s(k.c_str(), v.c_str());
#else
    setenv(k.c_str(), v.c_str(), 1);
#endif
}

void applyToolchainEnv(const ToolchainStatus& st) {
    const std::string sep = ToolEnv::current().host == "windows" ? ";" : ":";
    const std::string path = ToolEnv::current().var("PATH");
    std::string pre;
    for (auto& d : st.binDirs) {
        if (std::error_code ec; !fs::exists(d, ec)) continue;
        std::string s = d.string();
        if ((sep + path + sep).find(sep + s + sep) != std::string::npos) continue;
        pre += s + sep;
    }
    if (!pre.empty()) setEnvVar("PATH", pre + path);
    for (auto& [k, v] : st.env) setEnvVar(k, pathOf(v).string());
}

} // namespace nemi::build
