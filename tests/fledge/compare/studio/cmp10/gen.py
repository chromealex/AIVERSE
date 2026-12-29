import re
def part(s,a,b,inc=False):
    i=s.index(a);j=s.index(b,i+len(a));return s[i:j]
W='$NEMI_TREE/apps/studio-native/'
o=open('$NEMI_COMPARE/sess_before.cpp').read();n=open(W+'StudioSession.cpp').read()
hist=open('$NEMI_COMPARE/StudioHistoryCoordinator.h').read()
def common(s,old):
    t=part(s,'Json StudioSession::agentLinkedCall(','// Agent link, protocol 2')
    if old: t+=part(s,'Json StudioSession::agentBatchPreview(bool redo) const{','void StudioSession::applyAgentBatch(')+part(s,'Json StudioSession::agentHistoryLink(Json c) const{','static std::string readWizardDocument(')
    else: t+=part(s,'Json StudioSession::agentHistoryFacts(','void StudioSession::applyAgentBatch(')
    shot=part(s,'            const auto window=args.getStr("window"' if old else '            std::string window;\n','            agentShots_.push_back(')
    t+='''Json StudioSession::shot(const Json& args){sent.clear();for(int once=0;once<1;++once){
'''+shot+'''            sent="ok "+window+" "+(window=="game"?args.getStr("device"):"");}return str(sent);}
'''
    after=part(s,'        const std::string policy=studioAgentHistoryPolicy(name);' if old else '        const bool ownerChanged=ws_.map.historyMark()!=before||ws_.project.documentHistory.version()!=projectBefore||assetHistory_.version()!=assetBefore;\n        Json facts','        agentServer_.send(m.client,reply(id,result).dump(-1));\n    }\n    reapPreviewClients')
    t+='''Json StudioSession::after(const std::string& name,const Json& args,const Json& result,bool sameMap,bool dirty,bool wasDirty,std::vector<std::pair<std::string,std::string>> links,uint64_t before,uint64_t projectBefore,uint64_t assetBefore){
bool changed=false;const bool failed=result.has("error");agentChanges_=Json::array();agentHistoryUnsafe_=agentBatchFenced_=false;
'''+after+'''Json out=Json::array();out.push(Json::fromBool(changed));out.push(Json::fromBool(agentHistoryUnsafe_));out.push(Json::fromBool(agentBatchFenced_));out.push(agentChanges_);return out;}
'''
    start=part(s,'        // nemimcp of this build, pointed','        if(!agentRun_.start(')
    t+='''Json StudioSession::start(const std::string& client,bool wizard,const std::string& prompt,const std::filesystem::path& dir){namespace fs=std::filesystem;Json asked=Json::object();asked.set("wizard",Json::fromBool(wizard));asked.set("prompt",str(prompt));asked.set("project",str(ws_.project.dir));
'''+start+'''
Json out=Json::array();for(const auto& f:{configFile,taskFile}){std::ifstream in(f,std::ios::binary);out.push(str(std::string(std::istreambuf_iterator<char>(in),{})));}out.push(str(%s));return out;}
'''%('extra' if old else 'start.getStr("extra")')
    return t
stub=open('stub.h').read()
def ns(name,s,old):
    body='namespace '+name+'{using namespace base;\n'
    if old:
        body+=part(open('$NEMI_COMPARE/StudioAgentHistoryPolicy.h').read(),'inline bool studioScene','\n}\n}')+'\n}\n'
        body+=part(hist,'struct HistoryBatchStep','class HistoryFileBatch')
    else:
        p=open(W+'StudioAgentHistoryPolicy.h').read();body+=part(p,'inline Json agentPolicyStep','\n}\n',True)+'\n}\ninline bool studioSceneViewAgentOperation(const std::string& op){return agentPolicyStep("looks_at_scene",op).boolean();}inline std::string studioAgentHistoryPolicy(const std::string& op){return agentPolicyStep("policy",op).str();}\nJson agentStep(const char* name, const Json& params) { return fledge::editorStep("agent_session", name, params)["result"]; }\n'
    body+='struct StudioSession:Stub{Json agentBatchPreview(bool)const;Json agentBatchPreviews()const;Json agentHistoryLink(Json)const;Json agentHistoryFacts(Json)const;Json agentHistoryLinks(Json)const;Json agentLinkedCall(const std::string&,const Json&);Json shot(const Json&);Json start(const std::string&,bool,const std::string&,const std::filesystem::path&);Json after(const std::string&,const Json&,const Json&,bool,bool,bool,std::vector<std::pair<std::string,std::string>>,uint64_t,uint64_t,uint64_t);};\n'
    return body+common(s,old)+'}\n'
main=open('main.inc').read()
open('cmp.cpp','w').write(stub+ns('was',o,True)+ns('now',n,False)+main)
