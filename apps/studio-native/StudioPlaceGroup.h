#pragma once
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#ifndef _WIN32
#include <sys/stat.h>
#endif

namespace aiverse::studio {
// GPU-TWIN: exempt — native process ownership and local control-file I/O.
class StudioPlaceGroup {
public:
    using Exit = std::function<std::optional<int>()>;
    using Path = std::filesystem::path;
    StudioPlaceGroup() = default;
    StudioPlaceGroup(const StudioPlaceGroup&) = delete;
    ~StudioPlaceGroup() { shutdown(); }

    static Path executable(const Path& directory) {
#ifdef _WIN32
        return directory/"aiverse_place.exe";
#else
        return directory/"aiverse_place";
#endif
    }

    static Path fromUtf8(const std::string& value) {
        return Path(std::u8string(value.begin(),value.end()));
    }

    // Return only direct, regular scene files. Resolve launch requests against
    // this same list so a bridge caller cannot supply a path to the player.
    static std::vector<std::string> scenes(const Path& project) {
        namespace fs=std::filesystem;
        std::vector<std::string> names;
        std::error_code ec;
        const auto dir=project/"place";
        if(!project.is_absolute() || !fs::is_directory(fs::symlink_status(dir,ec)))return names;
        const auto base=fs::canonical(project,ec);
        if(ec || fs::canonical(dir,ec)!=base/"place" || ec)return names;
        for(fs::directory_iterator it(dir,ec),end;!ec&&it!=end;it.increment(ec)){
            const auto& file=it->path();
            std::error_code error;
            if(file.extension()!=".json" || !fs::is_regular_file(it->symlink_status(error)))continue;
            if(fs::canonical(file,error)!=base/"place"/file.filename() || error)continue;
            names.push_back(utf8(file.filename()));
        }
        std::sort(names.begin(),names.end());
        return names;
    }

    const std::string& sceneName() const { return sceneName_; }
    const std::string& sourceLifetime() const { return sourceLifetime_; }

    template<class Launch>
    void start(const Path& binary,double now,Launch launch,const Path& project={},
               const std::string& name={},const std::string& lifetime={}) {
        if(exit_)throw std::runtime_error("A local multiplayer group is already active.");
        Path scene=binary.parent_path()/"scene.json";
        if(!name.empty()){
            const auto available=scenes(project);
            if(lifetime.empty()||!std::binary_search(available.begin(),available.end(),name))
                throw std::runtime_error("Place scene unavailable. Choose a scene in the current project.");
            scene=project/"place"/fromUtf8(name);
        }
        std::error_code ec;
        if(!binary.is_absolute()||!std::filesystem::is_regular_file(binary,ec)||!std::filesystem::is_regular_file(scene,ec))
            throw std::runtime_error("Install the Place sample and player with Studio.");
        control_=makeDirectory();
        try {
            exit_=launch(binary,std::vector<std::string>{"studio","--scene",utf8(scene),"--control",utf8(control_)});
            if(!exit_)throw std::runtime_error("Missing Place process handle.");
        }catch(...){
            cleanup();
            throw std::runtime_error("Could not start the local multiplayer group.");
        }
        sceneName_=name;
        sourceLifetime_=name.empty()?std::string{}:lifetime;
        ++generation_;
        state_="starting";
        error_.clear();
        port_=0;
        deadline_=now+60;
        nextPoll_=now;
    }

    void stop(const std::string& id) {
        if(id!=generation())throw std::runtime_error("The multiplayer group changed. Refresh its status.");
        if(!exit_)return;
        if(!requestStop())throw std::runtime_error("Could not signal the local multiplayer group.");
    }

    void reconnect(const std::string& id,double now) {
        if(id!=generation()||state_!="ready")throw std::runtime_error("Wait for both Place clients before reconnecting.");
        if(!(std::ofstream(control_/"reconnect")<<"reconnect\n").flush())
            throw std::runtime_error("Could not request the second client reconnect.");
        state_="reconnecting";
        port_=0;
        deadline_=now+60;
    }

    void shutdown() noexcept {
        if(exit_)requestStop();
    }

    void tick(double now) {
        if(!exit_||now<nextPoll_)return;
        nextPoll_=now+.25;
        std::error_code ec;
        if(std::filesystem::is_regular_file(control_/"error",ec)){
            // Never forward process text or private filesystem paths to the UI.
            error_="The Place session failed. Check player installation and network availability.";
            requestStop();
        }
        if(auto code=exit_()){
            if(error_.empty()&&(*code!=0||state_!="stopping"))error_="The Place session ended unexpectedly.";
            state_=error_.empty()?"idle":"failed";
            exit_={};
            port_=0;
            cleanup();
            return;
        }
        if(state_!="starting"&&state_!="reconnecting")return;
        if(now>=deadline_){
            error_="Timed out waiting for both clients to join.";
            requestStop();
            return;
        }
        if(state_=="reconnecting"&&std::filesystem::exists(control_/"reconnect",ec))return;
        std::ifstream ready(control_/"ready");
        unsigned port=0;
        if(ready>>port && port>0 && port<=65535 && (ready>>std::ws).eof()){
            port_=port;
            state_="ready";
        }
    }

    const std::string& state() const { return state_; }
    const std::string& error() const { return error_; }
    unsigned port() const { return port_; }
    std::string generation() const { return std::to_string(generation_); }

private:
    static std::string utf8(const Path& path) {
        auto bytes=path.u8string();
        return {bytes.begin(),bytes.end()};
    }
    static Path makeDirectory() {
        std::error_code ec;
        auto root=std::filesystem::temp_directory_path(ec);
        if(!ec&&root.is_absolute()){
            std::random_device random;
            for(int i=0;i<8;++i){
                auto path=root/("aiverse-place-"+std::to_string(random())+"-"+std::to_string(random()));
#ifdef _WIN32
                if(std::filesystem::create_directory(path,ec))return path;
#else
                if(::mkdir(path.c_str(),0700)==0)return path;
#endif
            }
        }
        throw std::runtime_error("Could not create a private multiplayer control directory.");
    }
    bool requestStop() noexcept {
        try {
            if(state_=="stopping")return true;
            if(!(std::ofstream(control_/"stop")<<"stop\n").flush())return false;
            state_="stopping";
            return true;
        }catch(...){return false;}
    }
    void cleanup() {
        std::error_code ec;
        for(auto name:{"ready","error","stop","reconnect"})std::filesystem::remove(control_/name,ec);
        std::filesystem::remove(control_,ec);
        control_.clear();
    }
    std::string sceneName_,sourceLifetime_;
    Path control_;
    Exit exit_;
    unsigned generation_=0,port_=0;
    double deadline_=0,nextPoll_=0;
    std::string state_="idle",error_;
};
}
