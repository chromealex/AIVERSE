// What an operation of the agent may change: apps/editor/fledge/agent_session.fdg.
#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include <string>
namespace nemi::studio {
inline Json agentPolicyStep(const char* name,const std::string& op){
    Json asked=Json::object();asked.set("op",Json::string(op));
    return fledge::editorStep("agent_session",name,asked)["result"];
}
inline bool studioSceneViewAgentOperation(const std::string& op){return agentPolicyStep("looks_at_scene",op).boolean();}
inline std::string studioAgentHistoryPolicy(const std::string& op){return agentPolicyStep("policy",op).str();}
}
