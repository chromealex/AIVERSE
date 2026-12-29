// The engine's server in the settings of AI clients (AgentSettings.h).
#include "apps/editor/fledge/AgentSettings.h"
#include "tests/TestCheck.h"
#include <stdexcept>
using namespace nemi::fledge;

int main() {
    const std::vector<std::string> args{"--engine", "a\"b"};
    const AgentServer server{"nemi", "/bin/nemimcp", args};
    const std::string entry = agentEntryJson(server, "  ");
    NEMI_TEST_CHECK(entry == "{\n    \"command\": \"/bin/nemimcp\",\n    \"args\": [\"--engine\", \"a\\\"b\"]\n  }");

    std::string json = "{\"n\": 1.50, // mine\n \"mcpServers\": {\"x\": {}}}";
    setAgentEntry(json, "nemi", entry);
    NEMI_TEST_CHECK(json.starts_with("{\"n\": 1.50, // mine\n \"mcpServers\": {\n    \"nemi\": {"));
    NEMI_TEST_CHECK(agentCommand(json, "nemi") == "/bin/nemimcp");
    NEMI_TEST_CHECK(agentCommand(json, "x") == "?" && agentCommand(json, "y").empty());
    setAgentEntry(json, "nemi", "");
    NEMI_TEST_CHECK(json == "{\"n\": 1.50, // mine\n \"mcpServers\": {\n    \"x\": {}}}");
    bool refused = false;
    std::string broken = "{\"a\": ";
    try { setAgentEntry(broken, "nemi", entry); } catch (const std::runtime_error&) { refused = true; }
    NEMI_TEST_CHECK(refused && broken == "{\"a\": ");

    std::string toml = "[a]\nb = 1\n[c]\n";
    NEMI_TEST_CHECK(agentSection(toml, server) == AgentSection::None);
    setAgentSection(toml, server, false);
    NEMI_TEST_CHECK(toml == "[a]\nb = 1\n[c]\n\n[mcp_servers.nemi]\ncommand = \"/bin/nemimcp\"\nargs = [\"--engine\", \"a\\\"b\"]\n");
    NEMI_TEST_CHECK(agentSection(toml, server) == AgentSection::Same);
    NEMI_TEST_CHECK(agentSection(toml, {"nemi", "/other", args}) == AgentSection::Other);
    setAgentSection(toml, server, true);
    NEMI_TEST_CHECK(toml == "[a]\nb = 1\n[c]\n\n");
}
