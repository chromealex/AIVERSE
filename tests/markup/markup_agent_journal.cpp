#include "apps/studio-native/StudioMarkupAgentJournal.h"
#include <chrono>
#include <cstdlib>
#include <iostream>
using aiverse::studio::StudioMarkupAgentJournal;
using State=StudioMarkupAgentJournal::State;
namespace fs=std::filesystem;
static unsigned count=0;
static void check(bool ok){if(!ok){std::cerr<<"MARKUP agent journal check "<<count+1<<" failed\n";std::abort();}++count;}
template<class F>static void rejects(F&& f){bool rejected=false;try{f();}catch(const std::runtime_error&){rejected=true;}check(rejected);}
int main(){
    const auto dir=fs::temp_directory_path()/("aiverse-markup-runs-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    check(fs::create_directory(dir));
    struct Cleanup{fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}}cleanup{dir};
    StudioMarkupAgentJournal store(dir);
    const std::string feedback(64,'a'),other(64,'b'),first(32,'1'),second(32,'2'),third(32,'3');
    const StudioMarkupAgentJournal::Run run{first,feedback,"codex"};
    check(StudioMarkupAgentJournal::decode(StudioMarkupAgentJournal::encode(run)).feedback==feedback);
    rejects([&]{(void)StudioMarkupAgentJournal::decode("bad");});
    rejects([&]{(void)StudioMarkupAgentJournal::decode(StudioMarkupAgentJournal::encode(run)+"tail");});
    rejects([&]{(void)StudioMarkupAgentJournal::encode({first,feedback,"unknown"});});
    check(store.list(feedback).empty());
    store.begin(run);check(store.load(first).state==State::Prepared);
    rejects([&]{store.begin(run);});
    store.transition(first,State::Submitted);check(store.load(first).state==State::Submitted);
    rejects([&]{store.transition(first,State::Refused);});
    store.transition(first,State::Exited,0);check(store.load(first).state==State::Exited);
    rejects([&]{store.transition(first,State::Submitted);});
    store.begin({second,feedback,"claude-code"});
    store.transition(second,State::Refused);check(store.load(second).state==State::Refused);
    store.begin({third,other,"codex"});
    store.transition(third,State::Exited,7);check(store.load(third).exitCode==7);
    StudioMarkupAgentJournal reopened(dir);
    check(reopened.list(feedback).size()==2);
    check(reopened.list(other).size()==1);
    check(reopened.load(first).exitCode==0);
    rejects([&]{(void)reopened.load("../outside");});
    rejects([&]{(void)reopened.list("invalid");});
    rejects([&]{(void)StudioMarkupAgentJournal::encode({first,feedback,"codex",State::Submitted,7});});
    {std::ofstream f(dir/(third+".run"),std::ios::binary|std::ios::app);f<<"damage";}
    rejects([&]{(void)reopened.load(third);});
    std::cout<<"MARKUP agent journal: "<<count<<" checks passed\n";
}
