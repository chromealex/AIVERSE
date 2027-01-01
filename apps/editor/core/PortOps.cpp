#include "PortOps.h"
#include "ShellCommand.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <stdexcept>

namespace nemi::editor {
namespace {
std::string quote(const std::string& value) {
    if (value.find_first_of("\r\n") != std::string::npos) throw std::runtime_error("newline in command argument");
#if defined(_WIN32)
    // cmd.exe expands percent and delayed variables even inside quoted arguments.
    if (value.find_first_of("\"%!\r\n") != std::string::npos) throw std::runtime_error("unsupported shell characters in path");
    return "\"" + value + "\"";
#else
    std::string out = "'";
    for (char c : value) out += c == '\'' ? "'\\''" : std::string(1, c);
    return out + "'";
#endif
}
}

Json runProjectPort(const std::string& engineDir, const std::string& operation, const Json& p) {
    const std::string path = p.getStr("path");
    if (path.empty()) throw std::runtime_error("path is required");
    if (operation != "scan" && operation != "import" && operation != "report" && operation != "item" && operation != "resolve")
        throw std::runtime_error("unknown project import operation");
    const auto script = std::filesystem::path(engineDir) / "tools/importers/port/nemi_port.py";
    if (!std::filesystem::exists(script)) throw std::runtime_error("nemi_port.py not found in engine directory");
    const char* python = std::getenv("NEMI_PYTHON");
#if defined(_WIN32)
    if (!python) python = "python";
#else
    if (!python) python = "python3";
#endif
    std::string cmd = quote(python) + " " + quote(script.string()) + " " + operation + " " + quote(path);
    for (const char* key : {"out", "id", "how", "reason", "mapping", "mode"})
        if (p.has(key)) cmd += std::string(" --") + key + " " + quote(p.getStr(key));
    if (p.has("scale")) cmd += " --scale " + quote(p["scale"].dump());
    cmd += " 2>&1";
#if defined(_WIN32)
    // cmd.exe /c strips the first and last quote of a line that starts with one ("python" "x.py" ... "path"):
    // wrap the whole line once more so the quoted program and arguments survive
    cmd = "\"" + cmd + "\"";
    FILE* pipe = shellOpen(cmd);
#else
    FILE* pipe = popen(cmd.c_str(), "r");
#endif
    if (!pipe) throw std::runtime_error("cannot launch Python importer");
    std::string output;
    char buffer[4096];
    while (size_t n = std::fread(buffer, 1, sizeof buffer, pipe)) output.append(buffer, n);
#if defined(_WIN32)
    int result = shellClose(pipe);
#else
    int result = pclose(pipe);
#endif
    Json report;
    try { report = Json::parse(output); }
    catch (const std::exception&) { throw std::runtime_error("invalid importer response: " + output.substr(0, 3000)); }
    if (result && !report.has("ok")) throw std::runtime_error("importer failed: " + output.substr(0, 3000));
    return report;
}
}
