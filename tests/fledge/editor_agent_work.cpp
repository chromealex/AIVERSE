// The task of the wizard's agent and what its program writes (apps/editor/fledge/AgentWork.h).
#include "apps/editor/fledge/AgentWork.h"
#include <cstdio>
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}

int main() {
    const auto task = agentTask({"Луна", "/g", "skirmish", "", "", {"ru", "en"}});
    check(task.find("# Задание: игра «Луна» точно") == 0 && task.find("из шаблона `skirmish`") != std::string::npos, "title and template");
    check(task.find("на всех языках игры (ru, en).\n7. ") != std::string::npos && task.find("{register: true}") != std::string::npos, "languages");
    check(task.find("Пожелания к мете") == std::string::npos && task.find("на основе шаблона и названия «Луна»)\n") != std::string::npos, "nothing asked");
    check(agentTask({"", "", "", "мой\nтекст", "магазин", {}}).find("магазин\n\n## Описание игры (как дал пользователь)\n\nмой\nтекст\n") != std::string::npos, "texts of the user");

    auto news = agentSaid("claude-code", R"({"type":"assistant","session_id":"s1","message":{"content":[
        {"type":"text","text":"a\nb"},{"type":"text","text":""},{"type":"tool_use","name":"mcp__nemi__rules_set","input":{"x":1}}]}})");
    check(news.size() == 3 && news[0].kind == AgentNews::Session && news[1].text == "a b" && news[2].kind == AgentNews::Tool && news[2].text == "→ rules_set {\"x\": 1}", "a message");
    news = agentSaid("claude-code", R"({"type":"result","result":"нет","is_error":true})");
    check(news.size() == 2 && news[0].kind == AgentNews::Result && news[0].text == "нет" && news[1].text == "ошибка агента: нет", "the end");
    news = agentSaid("codex", R"({"type":"item.completed","item":{"type":"agent_message","text":"ok"}})");
    check(news.size() == 2 && news[0].kind == AgentNews::Say && news[1].kind == AgentNews::Result, "Codex");
    check(agentSaid("codex", R"({"type":"turn.failed","error":{"message":"m"}})")[0].text == "ошибка агента: m", "a failure");
    check(agentSaid("claude-code", "").empty() && agentSaid("claude-code", "{broken")[0].text == "{broken", "no document");
    std::string longer;
    for (int i = 0; i < 200; ++i) longer += "я";
    check(agentSaid("codex", longer)[0].text == longer.substr(0, 300) + "…", "a long line");
    if (!failed) std::puts("ok");
    return failed != 0;
}
