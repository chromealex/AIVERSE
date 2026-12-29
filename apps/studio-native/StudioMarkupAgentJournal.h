#pragma once
// Durable local correlation records, not an agent runner or task authority.
#include "apps/editor/fledge/AgentRuns.h"
#include "apps/studio-native/StudioMarkupAgentRequest.h"
#include "engine/platform/StagedWrite.h"
#include "engine/markup/MarkupFrameKey.h"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <string_view>
#include <filesystem>
#include <fstream>
#include <random>
#include <vector>

namespace nemi::studio {
class StudioMarkupAgentJournal {
public:
    enum class State { Prepared, Submitted, Refused, Exited };
    enum class Verdict { Pass, Fail, Unresolved };
    enum class Retention { Run, Reference, Verdict, Receipt };
    struct Recheck {
        std::string captureId;
        Verdict verdict=Verdict::Unresolved;
        bool nativeFresh=false;
        friend bool operator==(const Recheck&,const Recheck&)=default;
    };
    struct FreshCapture {
        std::string captureId;
        markup::FrameKey frame{};
        friend bool operator==(const FreshCapture&,const FreshCapture&)=default;
    };
    struct Run {
        std::string id,feedback,client;
        State state=State::Prepared;
        int exitCode=0; // meaningful only for Exited
        // Explicit local user assertions; never inferred from agent output.
        std::vector<std::string> references{};
        std::vector<Recheck> rechecks{};
        std::vector<FreshCapture> freshCaptures{};
        friend bool operator==(const Run&,const Run&)=default;
    };
    // What a record may hold and what may be added to it or taken away: apps/editor/fledge/agent_runs.fdg.
    static constexpr std::size_t MaxRuns=128,MaxReferences=8,MaxRechecks=8,MaxFreshCaptures=8,MaxRecordBytes=4608;
    static constexpr std::string_view ReferenceProvenance="user-confirmed";
    explicit StudioMarkupAgentJournal(std::filesystem::path dir):dir_(std::move(dir)){}
    static bool validRunId(std::string_view s) {return fledge::isAgentRun(s);}
    static const char* stateName(State s) noexcept {
        switch(s){
        case State::Prepared:return "prepared";
        case State::Submitted:return "submitted";
        case State::Refused:return "refused";
        case State::Exited:return "exited";
        }
        return "invalid";
    }
    static std::string referenceKind(std::string_view url) {return fledge::agentLinkKind(url);}
    static std::string_view verdictName(Verdict v) noexcept {
        switch(v){
        case Verdict::Pass:return "pass";
        case Verdict::Fail:return "fail";
        case Verdict::Unresolved:return "unresolved";
        }
        return {};
    }
    static Verdict parseVerdict(std::string_view value) {
        if(value=="pass")return Verdict::Pass;
        if(value=="fail")return Verdict::Fail;
        if(value=="unresolved")return Verdict::Unresolved;
        throw std::runtime_error("Invalid MARKUP visual verdict");
    }
    static bool hasFreshCapture(const Run& r,std::string_view id) noexcept {
        return std::any_of(r.freshCaptures.begin(),r.freshCaptures.end(),[&](const auto& c){return c.captureId==id;});
    }
    static std::string frameStamp(markup::FrameKey key) {
        if(!key.valid())throw std::runtime_error("Invalid MARKUP fresh frame");
        return stampOf(key);
    }
    static std::string stampOf(const markup::FrameKey& key) {
        return std::to_string(key.epoch)+":"+std::to_string(key.serial)+":"+
            std::to_string(key.width)+":"+std::to_string(key.height);
    }
    static markup::FrameKey parseFrameStamp(std::string_view stamp) {
        if(!fledge::isAgentFrame(stamp))throw std::runtime_error("Invalid MARKUP fresh frame stamp");
        markup::FrameKey frame{};
        const char* at=stamp.data();
        const char* const end=at+stamp.size();
        const auto number=[&](auto& value){at=std::from_chars(at,end,value).ptr+1;};
        number(frame.epoch);number(frame.serial);number(frame.width);number(frame.height);
        return frame;
    }
    static bool valid(const Run& r) {return fledge::agentRunValid(texts(r));}
    static std::string encode(const Run& r) {return fledge::encodeAgentRun(texts(r));}
    static Run decode(std::string_view s) {return run(fledge::decodeAgentRun(s));}
    static std::string newId() {
        std::random_device random;
        if(!(random.entropy()>0))throw std::runtime_error("Native MARKUP run identity unavailable");
        constexpr char hex[]="0123456789abcdef";
        std::uniform_int_distribution<unsigned int> nibble(0,15);
        std::string id;id.reserve(32);
        for(unsigned i=0;i<32;++i)id+=hex[nibble(random)];
        return id;
    }
    void begin(const Run& r) {
        if(!valid(r)||r.state!=State::Prepared)throw std::runtime_error("Invalid MARKUP run admission");
        if(inventory().size()>=MaxRuns)throw std::runtime_error("MARKUP agent run journal is full");
        std::error_code ec;
        const auto status=std::filesystem::symlink_status(dir_/(r.id+".run"),ec);
        if((ec&&ec!=std::errc::no_such_file_or_directory)||std::filesystem::exists(status))
            throw std::runtime_error("MARKUP run identity already exists");
        publish(r);
    }
    Run load(const std::string& id) const {
        if(!validRunId(id)||!platform::plainDirectory(dir_))throw std::runtime_error("Invalid MARKUP run identity");
        const auto path=dir_/(id+".run");
        std::error_code ec;
        const auto status=std::filesystem::symlink_status(path,ec);
        if(ec||!std::filesystem::is_regular_file(status)||std::filesystem::is_symlink(status))
            throw std::runtime_error("MARKUP run unavailable");
        const auto size=std::filesystem::file_size(path,ec);
        if(ec||!size||size>MaxRecordBytes)throw std::runtime_error("Invalid MARKUP run size");
        std::ifstream in(path,std::ios::binary);
        std::string bytes(static_cast<std::size_t>(size),'\0');
        if(!in.read(bytes.data(),static_cast<std::streamsize>(size))||
           in.peek()!=std::char_traits<char>::eof()||in.bad())throw std::runtime_error("MARKUP run read failed");
        auto r=decode(bytes);
        if(r.id!=id)throw std::runtime_error("MARKUP run identity mismatch");
        return r;
    }
    void transition(const std::string& id,State state,int exitCode=0) {
        auto r=load(id);
        if(!fledge::agentRunMayBecome(stateName(r.state),stateName(state)))throw std::runtime_error("MARKUP run transition refused");
        r.state=state;r.exitCode=exitCode;publish(r);
    }
    // The native caller is responsible for obtaining explicit user confirmation.
    // Scope is checked again here; an unrelated run cannot be linked by ID alone.
    bool addReference(const std::string& id,std::string_view feedback,const std::string& url) {
        return add(id,feedback,{"link",url});
    }
    // Only the native post-exit capture/save receipt path may call this.
    bool recordFreshCapture(const std::string& id,std::string_view feedback,const FreshCapture& capture) {
        return add(id,feedback,{"picture",capture.captureId,stampOf(capture.frame)});
    }
    // Only the native reviewed archive path may call this after validating both records.
    bool addRecheck(const std::string& id,std::string_view feedback,const Recheck& check) {
        return add(id,feedback,{"verdict",check.captureId,verdictName(check.verdict),check.nativeFresh?"fresh":""});
    }
    // A native confirmation must name the exact current snapshot. Never cascade
    // from one image to a different run, or silently remove a receipt's verdict.
    static std::optional<Run> retentionCandidate(const Run& snapshot,Retention kind,
                                                  std::string_view target,std::string_view protectedRun) {
        if(!valid(snapshot)||snapshot.id==protectedRun)
            throw std::runtime_error("MARKUP run is active or unavailable for removal");
        if(kind==Retention::Run){
            if(!target.empty())throw std::runtime_error("Unexpected MARKUP run removal target");
            return {};
        }
        const auto what=kind==Retention::Reference?"link":kind==Retention::Verdict?"verdict":"picture";
        return run(fledge::agentRunWithout(texts(snapshot),{what,target}));
    }
    void applyRetention(const Run& expected,Retention kind,std::string_view target,std::string_view protectedRun) {
        const auto current=load(expected.id);
        if(current!=expected)throw std::runtime_error("MARKUP run changed during confirmation; refresh and review again");
        auto candidate=retentionCandidate(current,kind,target,protectedRun);
        if(candidate){publish(*candidate);return;}
        std::error_code ec;
        const auto path=dir_/(current.id+".run");
        const auto status=std::filesystem::symlink_status(path,ec);
        if(ec||!std::filesystem::is_regular_file(status)||std::filesystem::is_symlink(status)||
           !std::filesystem::remove(path,ec)||ec)throw std::runtime_error("Cannot remove MARKUP run");
    }
    std::vector<Run> listAll() const {
        auto files=inventory();
        std::sort(files.begin(),files.end(),[](const File& a,const File& b){
            return a.time!=b.time?a.time>b.time:a.id<b.id;
        });
        std::vector<Run> out;
        for(const auto& file:files)out.push_back(load(file.id));
        return out;
    }
    std::vector<Run> list(std::string_view feedback) const {
        if(!markupAgentRecordId(feedback))throw std::runtime_error("Invalid MARKUP feedback identity");
        auto all=listAll();
        all.erase(std::remove_if(all.begin(),all.end(),[&](const auto& r){return r.feedback!=feedback;}),all.end());
        return all;
    }
    // Scan the whole bounded journal, including runs whose source was deleted
    // by an older binary. Fail closed if any record is damaged.
    std::vector<std::string> dependentRuns(std::string_view archiveId) const {
        if(!markupAgentRecordId(archiveId))throw std::runtime_error("Invalid MARKUP archive identity");
        std::vector<std::string> ids;
        for(const auto& r:listAll()){
            if(r.feedback==archiveId||hasFreshCapture(r,archiveId)||
               std::any_of(r.rechecks.begin(),r.rechecks.end(),[&](const auto& c){return c.captureId==archiveId;}))
                ids.push_back(r.id);
        }
        return ids;
    }
private:
    static fledge::AgentRun texts(const Run& r) {
        fledge::AgentRun out{{r.id,r.feedback,r.client,stateName(r.state),std::to_string(r.exitCode)},r.references,{}};
        for(const auto& c:r.freshCaptures){out.captures.push_back(c.captureId);out.captures.push_back(stampOf(c.frame));}
        for(const auto& c:r.rechecks){
            out.checks.push_back(c.captureId);out.checks.emplace_back(verdictName(c.verdict));out.checks.push_back(c.nativeFresh?"fresh":"");
        }
        return out;
    }
    static Run run(const fledge::AgentRun& t) {
        Run r{t.head[0],t.head[1],t.head[2],State::Prepared,std::stoi(t.head[4]),t.references};
        for(const State s:{State::Submitted,State::Refused,State::Exited})if(t.head[3]==stateName(s))r.state=s;
        for(std::size_t i=0;i<t.captures.size();i+=2)r.freshCaptures.push_back({t.captures[i],parseFrameStamp(t.captures[i+1])});
        for(std::size_t i=0;i<t.checks.size();i+=3)r.rechecks.push_back({t.checks[i],parseVerdict(t.checks[i+1]),!t.checks[i+2].empty()});
        return r;
    }
    bool add(const std::string& id,std::string_view feedback,const fledge::AgentRunPart& part) {
        fledge::checkAgentRunPart(feedback,part);
        auto held=texts(load(id));
        if(!fledge::addToAgentRun(held,feedback,part))return false;
        publish(run(held));
        return true;
    }
    struct File {std::string id;std::filesystem::file_time_type time;};
    std::filesystem::path dir_;
    void publish(const Run& r) {
        platform::stagedWrite(dir_,r.id+".run",r.id+".pending",encode(r),"MARKUP agent run");
    }
    std::vector<File> inventory() const {
        if(!platform::plainDirectory(dir_))throw std::runtime_error("MARKUP agent journal unavailable");
        std::error_code ec;
        std::vector<File> out;
        std::size_t scanned=0;
        for(std::filesystem::directory_iterator it(dir_,ec),end;!ec&&it!=end;it.increment(ec)){
            if(++scanned>2*MaxRuns)throw std::runtime_error("MARKUP agent journal directory limit exceeded");
            const auto path=it->path();
            if(path.extension()!=".run")continue;
            const auto id=path.stem().string();
            const auto status=it->symlink_status(ec);
            if(ec)break;
            if(!validRunId(id)||!std::filesystem::is_regular_file(status)||std::filesystem::is_symlink(status))
                throw std::runtime_error("Invalid MARKUP run file");
            if(out.size()>=MaxRuns)throw std::runtime_error("MARKUP agent journal limit exceeded");
            const auto time=it->last_write_time(ec);
            if(ec)break;
            out.push_back({id,time});
        }
        if(ec)throw std::runtime_error("Cannot read MARKUP agent journal");
        return out;
    }
};
} // namespace nemi::studio
