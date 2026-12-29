#include "McpInstall.h"
#include "ShellCommand.h"
#include "apps/editor/fledge/AgentSettings.h"
#include "engine/pack/FileCopy.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

bool readText(const fs::path& p, std::string& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    std::stringstream ss; ss << f.rdbuf();
    out = ss.str();
    return true;
}

bool writeText(const fs::path& p, const std::string& text, std::string* error) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    if (fs::exists(p, ec)) nemi::pack::copyFileReplace(p, fs::path(p.string() + ".bak"), ec);
    const fs::path tmp = p.string() + ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary);
        if (!f) { if (error) *error = "не удалось записать " + p.string(); return false; }
        f << text;
    }
    fs::rename(tmp, p, ec);
    if (ec) { if (error) *error = "не удалось записать " + p.string() + ": " + ec.message(); return false; }
    return true;
}

std::string home() {
    if (const char* h = std::getenv("HOME"); h && *h) return h;
    if (const char* h = std::getenv("USERPROFILE"); h && *h) return h;
    return {};
}

std::string claudeDesktopConfig() {
#if defined(_WIN32)
    const char* a = std::getenv("APPDATA");
    return a ? (fs::path(a) / "Claude" / "claude_desktop_config.json").string() : std::string();
#elif defined(__APPLE__)
    return (fs::path(home()) / "Library" / "Application Support" / "Claude" / "claude_desktop_config.json").string();
#else
    return (fs::path(home()) / ".config" / "Claude" / "claude_desktop_config.json").string();
#endif
}

bool haveCommand(const char* name) {
#if defined(_WIN32)
    std::string cmd = std::string("where ") + name + " >NUL 2>&1";
#else
    std::string cmd = std::string("command -v ") + name + " >/dev/null 2>&1";
#endif
    return shellRun(cmd) == 0;
}

std::string shellArg(const std::string& a) {
#if defined(_WIN32)
    return "\"" + a + "\"";
#else
    std::string o = "'";
    for (char c : a) { if (c == '\'') o += "'\\''"; else o += c; }
    return o + "'";
#endif
}

struct Client { const char* id; const char* name; enum Kind { Json, Toml, ClaudeCode } kind; };
const Client kClients[] = {
    {"claude-code", "Claude Code", Client::ClaudeCode},
    {"claude-desktop", "Claude Desktop", Client::Json},
    {"cursor", "Cursor", Client::Json},
    {"windsurf", "Windsurf", Client::Json},
    {"codex", "Codex CLI", Client::Toml},
    {"project", "Проект (.mcp.json в папке движка)", Client::Json},
};

std::string configOf(const std::string& id, const std::string& engineDir) {
    const fs::path h = home();
    if (id == "claude-code") return (h / ".claude.json").string();
    if (id == "claude-desktop") return claudeDesktopConfig();
    if (id == "cursor") return (h / ".cursor" / "mcp.json").string();
    if (id == "windsurf") return (h / ".codeium" / "windsurf" / "mcp_config.json").string();
    if (id == "codex") return (h / ".codex" / "config.toml").string();
    if (id == "project") return (fs::path(engineDir) / ".mcp.json").string();
    return {};
}

fledge::AgentServer server(const McpServerSpec& spec) { return {spec.name, spec.command, spec.args}; }

} // namespace

std::string mcpEntryJson(const McpServerSpec& spec, const char* indent) { return fledge::agentEntryJson(server(spec), indent); }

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
    std::vector<McpClientInfo> out;
    for (const Client& c : kClients) {
        McpClientInfo info{c.id, c.name, configOf(c.id, engineDir)};
        std::error_code ec;
        const fs::path cfg = info.configPath;
        info.present = c.kind == Client::ClaudeCode ? (haveCommand("claude") || fs::exists(cfg, ec))
                     : std::string(c.id) == "project" ? true
                     : fs::exists(cfg.parent_path(), ec);
        std::string text;
        if (readText(cfg, text)) {
            if (c.kind == Client::Toml) {
                const auto section = fledge::agentSection(text, server(spec));
                info.installed = section != fledge::AgentSection::None;
                info.upToDate = section == fledge::AgentSection::Same;
            } else {
                const std::string cmd = fledge::agentCommand(text, spec.name);
                info.installed = !cmd.empty();
                info.upToDate = cmd == spec.command;
            }
        }
        out.push_back(info);
    }
    return out;
}

static bool apply(const std::string& clientId, const McpServerSpec& spec, const std::string& engineDir, bool remove, std::string* error) {
    const Client* client = nullptr;
    for (const Client& c : kClients) if (clientId == c.id) client = &c;
    if (!client) { if (error) *error = "неизвестный клиент '" + clientId + "'"; return false; }
    if (!remove) {
        std::error_code ec;
        if (spec.command.empty() || !fs::exists(spec.command, ec)) { if (error) *error = "не найден nemimcp рядом с редактором (" + spec.command + "): соберите цель nemimcp"; return false; }
    }
    if (client->kind == Client::ClaudeCode && haveCommand("claude")) {
        // the official way: the CLI owns its config file
        const int removed = shellRun(("claude mcp remove --scope user " + shellArg(spec.name) + " >" +
#if defined(_WIN32)
                     "NUL 2>&1"
#else
                     "/dev/null 2>&1"
#endif
                     ));
        (void)removed;   // "not found" is fine
        if (remove) return true;
        std::string cmd = "claude mcp add --scope user " + shellArg(spec.name) + " -- " + shellArg(spec.command);
        for (auto& a : spec.args) cmd += " " + shellArg(a);
        if (shellRun(cmd) == 0) return true;
        // fall through to the file edit
    }
    const fs::path cfg = configOf(clientId, engineDir);
    std::string text;
    readText(cfg, text);
    if (client->kind == Client::Toml) {
        if (remove && fledge::agentSection(text, server(spec)) == fledge::AgentSection::None) return true;
        fledge::setAgentSection(text, server(spec), remove);
    } else if (!mcpPatchJson(text, spec.name, remove ? std::string() : mcpEntryJson(spec), error)) {
        if (error) *error = cfg.string() + ": " + *error;
        return false;
    }
    return writeText(cfg, text, error);
}

bool mcpInstall(const std::string& clientId, const McpServerSpec& spec, const std::string& engineDir, std::string* error) {
    return apply(clientId, spec, engineDir, false, error);
}

bool mcpUninstall(const std::string& clientId, const McpServerSpec& spec, const std::string& engineDir, std::string* error) {
    return apply(clientId, spec, engineDir, true, error);
}

} // namespace nemi::editor
