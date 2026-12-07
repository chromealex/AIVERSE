#pragma once
// Durable local correlation records, not an agent runner or task authority.
#include "apps/studio-native/StudioMarkupAgentRequest.h"
#include "engine/platform/StagedWrite.h"
#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <random>
#include <vector>

namespace aiverse::studio {
class StudioMarkupAgentJournal {
public:
    enum class State { Prepared, Submitted, Refused, Exited };
    struct Run {
        std::string id,feedback,client;
        State state=State::Prepared;
        int exitCode=0; // meaningful only for Exited
    };
    static constexpr std::size_t MaxRuns=128,MaxRecordBytes=256;
    explicit StudioMarkupAgentJournal(std::filesystem::path dir):dir_(std::move(dir)){}
    static bool validRunId(std::string_view s) noexcept {
        return s.size()==32&&s.find_first_not_of("0123456789abcdef")==std::string_view::npos;
    }
    static const char* stateName(State s) noexcept {
        switch(s){
        case State::Prepared:return "prepared";
        case State::Submitted:return "submitted";
        case State::Refused:return "refused";
        case State::Exited:return "exited";
        }
        return "invalid";
    }
    static bool valid(const Run& r) noexcept {
        return validRunId(r.id)&&markupAgentRecordId(r.feedback)&&
            (r.client=="codex"||r.client=="claude-code")&&
            (r.state==State::Exited||((r.state==State::Prepared||r.state==State::Submitted||
                r.state==State::Refused)&&r.exitCode==0));
    }
    static bool canTransition(State from,State to) noexcept {
        return (from==State::Prepared&&(to==State::Submitted||to==State::Refused||to==State::Exited))||
            (from==State::Submitted&&to==State::Exited);
    }
    static std::string encode(const Run& r) {
        if(!valid(r))throw std::runtime_error("Invalid MARKUP agent run");
        return "AIVMARKRUN1\n"+r.id+"\n"+r.feedback+"\n"+r.client+"\n"+stateName(r.state)+"\n"+
            std::to_string(r.exitCode)+"\n";
    }
    static Run decode(std::string_view s) {
        if(s.size()>MaxRecordBytes)throw std::runtime_error("Invalid MARKUP run size");
        auto line=[&]{
            const auto end=s.find('\n');
            if(end==std::string_view::npos)throw std::runtime_error("Invalid MARKUP run record");
            auto part=s.substr(0,end);s.remove_prefix(end+1);return part;
        };
        if(line()!="AIVMARKRUN1")throw std::runtime_error("Unknown MARKUP run format");
        Run r{std::string(line()),std::string(line()),std::string(line())};
        const auto state=line();
        if(state=="submitted")r.state=State::Submitted;
        else if(state=="refused")r.state=State::Refused;
        else if(state=="exited")r.state=State::Exited;
        else if(state!="prepared")throw std::runtime_error("Invalid MARKUP run state");
        const auto code=line();
        auto parsed=std::from_chars(code.data(),code.data()+code.size(),r.exitCode);
        if(!s.empty()||parsed.ec!=std::errc{}||parsed.ptr!=code.data()+code.size()||
           std::to_string(r.exitCode)!=code||!valid(r))throw std::runtime_error("Invalid MARKUP run record");
        return r;
    }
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
        if(!canTransition(r.state,state))throw std::runtime_error("MARKUP run transition refused");
        r.state=state;r.exitCode=exitCode;publish(r);
    }
    std::vector<Run> list(std::string_view feedback) const {
        if(!markupAgentRecordId(feedback))throw std::runtime_error("Invalid MARKUP feedback identity");
        auto files=inventory();
        std::sort(files.begin(),files.end(),[](const File& a,const File& b){
            return a.time!=b.time?a.time>b.time:a.id<b.id;
        });
        std::vector<Run> out;
        for(const auto& file:files){
            auto r=load(file.id);
            if(r.feedback==feedback)out.push_back(std::move(r));
        }
        return out;
    }
private:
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
} // namespace aiverse::studio
