// The host of apps/editor/fledge/agent_clients.fdg: where the user's folders are, and the command of Claude Code.
#include "McpInstall.h"
#include "ShellCommand.h"
#include "apps/editor/fledge/AgentSettings.h"
#include "apps/editor/fledge/EditorOps.h"
#include "NativeBuild.h"
#include <cstdlib>
#include <stdexcept>

namespace nemi::editor {

namespace {

std::string home() {
    if (const char* h = std::getenv("HOME"); h && *h) return h;
    if (const char* h = std::getenv("USERPROFILE"); h && *h) return h;
    return {};
}

bool haveClaude() {
#if defined(_WIN32)
    return shellRun("where claude >NUL 2>&1") == 0;
#else
    return shellRun("command -v claude >/dev/null 2>&1") == 0;
#endif
}

Json facts(const McpServerSpec& spec, const std::string& engineDir) {
    const char* appdata = std::getenv("APPDATA");
    Json out = Json::object(), args = Json::array();
    for (const auto& a : spec.args) args.push(Json::string(a));
    out.set("host", Json::string(nativeHost()));
    out.set("home", Json::string(home()));
    out.set("appdata", Json::string(appdata ? appdata : ""));
    out.set("engine", Json::string(engineDir));
    out.set("name", Json::string(spec.name));
    out.set("command", Json::string(spec.command));
    out.set("args", std::move(args));
    return out;
}

Json step(const char* name, const Json& params) { return fledge::editorStep("agent_clients", name, params)["result"]; }

} // namespace

std::string mcpEntryJson(const McpServerSpec& spec, const char* indent) { return fledge::agentEntryJson({spec.name, spec.command, spec.args}, indent); }

bool mcpPatchJson(std::string& text, const std::string& name, const std::string& entryJson, std::string* error) {
    try {
        fledge::setAgentEntry(text, name, entryJson);
        return true;
    } catch (const std::runtime_error& e) {
        if (error) *error = e.what();
        return false;
    }
}

std::vector<McpClientInfo> mcpClients(const McpServerSpec& spec, const std::string& engineDir) {
    Json asked = facts(spec, engineDir);
    asked.set("claude", Json::fromBool(haveClaude()));
    std::vector<McpClientInfo> out;
    const Json all = step("list", asked);
    for (const Json& c : all.items())
        out.push_back({c.getStr("id"), c.getStr("name"), c.getStr("config"), c.getBool("present"), c.getBool("installed"), c.getBool("current")});
    return out;
}

static bool apply(const std::string& clientId, const McpServerSpec& spec, const std::string& engineDir, bool remove, std::string* error) {
    try {
        Json asked = facts(spec, engineDir);
        asked.set("id", Json::string(clientId));
        asked.set("remove", Json::fromBool(remove));
        const Json lines = step("commands", asked);
        if (lines.size() && haveClaude()) {
            (void)shellRun(lines[size_t(0)].str());   // "not found" is fine
            if (remove || shellRun(lines[size_t(1)].str()) == 0) return true;
        }
        step("edit", asked);
        return true;
    } catch (const std::exception& e) {
        if (error) *error = e.what();
        return false;
    }
}

bool mcpInstall(const std::string& clientId, const McpServerSpec& spec, const std::string& engineDir, std::string* error) {
    return apply(clientId, spec, engineDir, false, error);
}

bool mcpUninstall(const std::string& clientId, const McpServerSpec& spec, const std::string& engineDir, std::string* error) {
    return apply(clientId, spec, engineDir, true, error);
}

} // namespace nemi::editor
