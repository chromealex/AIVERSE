// Explicit native acceptance target for full and packaged GameCore archives.
// No local bot decisions, wall-clock inputs, or presentation dependencies.
#include "engine/game/GameCore.h"
#include "engine/game/Tiles.h"
#include "engine/game/Script.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/data/JsonCompose.h"
#include "engine/sim/Replay.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

using namespace aiverse;
namespace fs = std::filesystem;
namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
std::string read(const fs::path& path){
    std::ifstream in(path,std::ios::binary);
    require(bool(in),"cannot open input");
    return {std::istreambuf_iterator<char>(in),{}};
}
void write(const fs::path& path,const std::string& data){
    std::ofstream out(path,std::ios::binary);
    out.write(data.data(),static_cast<std::streamsize>(data.size()));
    require(bool(out),"cannot write artifact");
}
void step(Simulation& sim){
    const auto t=sim.tick();
    sim.step();
    require(sim.tick()==t+1,"simulation stalled");
}
std::unique_ptr<Simulation> make(const SimConfig& cfg,const Json& rules,const Json& map){
    auto sim=std::make_unique<Simulation>(cfg,std::make_unique<game::GameCore>());
    sim->setup(rules,map);
    require(sim->setupComplete(),"setup incomplete");
    for(const auto& seat:sim->players())require(seat.controller==SeatController::Human,"nonhuman seat");
    return sim;
}
}
int main(int argc,char** argv){
    try{
        require(argc==5||argc==6,"usage: parity PROJECT MAP_INDEX OUTPUT full|minimal [PEER_DIR]");
        const fs::path project=argv[1],out=argv[3];
        const std::string mode=argv[4];
        require(mode=="full"||mode=="minimal","invalid build mode");
        require(game::ComputerPlayer::builtinAvailable()==(mode=="full"),"wrong linked bot policy");
        const auto manifest=Json::parseFile((project/"game.json").string());
        const size_t index=std::stoul(argv[2]);
        require(index<manifest["maps"].size(),"map index out of range");
        const auto mapPath=project/manifest["maps"][index].getStr("file");
        const auto rulesPath=project/manifest.getStr("rules","rules.json");
        Json map=Json::parseFile(mapPath.string());
        Json rules=readComposedJson(rulesPath.string(),fileReader());
        std::string err;
        auto reader=[&](const std::string& path,std::string& data){
            std::ifstream f(project/path,std::ios::binary);
            if(!f)return false;
            data.assign(std::istreambuf_iterator<char>(f),{});
            return true;
        };
        if(!game::applyTilesToMap(map,reader,&err)||!game::embedScripts(rules,map,reader,&err))
            throw std::runtime_error(err);
        SimConfig cfg;cfg.seed=0x330;cfg.recordCommands=true;
        auto sim=make(cfg,rules,map);
        Entity unit=kNullEntity;Vec3 origin{};
        sim->world().each<game::Unit,Owner,Transform,game::Mobile>(
            [&](Entity e,game::Unit&,Owner& owner,Transform& transform,game::Mobile&){
                if(!unit.valid()&&owner.player==1){unit=e;origin=transform.pos;}
            });
        require(unit.valid(),"fixture has no player-one mobile unit");
        Command move;move.player=1;move.tick=3;move.seq=1;move.type=game::kCmdMove;
        move.units={unit};move.point=origin;move.point.x+=Fixed::fromInt(2);
        Command stop=move;stop.tick=25;stop.seq=2;stop.type=game::kCmdStop;
        sim->inject(move);sim->inject(stop);
        Replay replay;replay.module=sim->module().name();
        replay.rulesPath=rulesPath.string();replay.mapPath=mapPath.string();
        replay.dataHash=hashGameData(replay.rulesPath,replay.mapPath);
        replay.seed=cfg.seed;replay.tickRate=cfg.tickRate;replay.inputDelay=cfg.inputDelayTicks;
        replay.checksumInterval=1;
        fs::create_directories(out);
        std::string checkpoint;
        while(sim->tick()<120){
            step(*sim);
            replay.checksums.emplace_back(sim->tick(),sim->checksum());
            if(sim->tick()==60)checkpoint=sim->serialize();
        }
        replay.commands=sim->executedCommands();
        require(replay.commands.size()==2,"expected two recorded commands");
        replay.endTick=sim->tick();replay.finalChecksum=sim->checksum();
        require(!checkpoint.empty(),"empty checkpoint");
        const auto final=sim->serialize();
        require(!final.empty(),"empty final save");
        write(out/"checkpoint.bin",checkpoint);write(out/"final.bin",final);
        const auto encoded=replay.encode();require(!encoded.empty(),"empty replay");
        write(out/"match.rpl",encoded);
        auto verify=[&](const fs::path& dir){
            Replay other;
            if(!other.decode(read(dir/"match.rpl"),&err))throw std::runtime_error(err);
            require(other.seed==cfg.seed&&other.endTick==120&&other.checksums.size()==120,"replay metadata mismatch");
            require(other.commands==replay.commands&&other.dataHash==replay.dataHash,"replay input mismatch");
            auto fresh=make(cfg,rules,map);
            for(const auto& command:other.commands)fresh->inject(command);
            for(const auto& [tick,hash]:other.checksums){
                step(*fresh);require(fresh->tick()==tick&&fresh->checksum()==hash,"replay checksum mismatch");
            }
            require(fresh->checksum()==other.finalChecksum,"final replay mismatch");
            auto resumed=make(cfg,rules,map);
            if(!resumed->deserialize(read(dir/"checkpoint.bin"),&err))throw std::runtime_error(err);
            require(resumed->tick()==60&&resumed->checksum()==other.checksums[59].second,"restored checkpoint mismatch");
            while(resumed->tick()<other.endTick){
                step(*resumed);
                require(resumed->checksum()==other.checksums[resumed->tick()-1].second,"resumed checksum mismatch");
            }
            require(resumed->serialize()==read(dir/"final.bin"),"resumed final save differs");
        };
        verify(out);
        if(argc==6)verify(argv[5]);
        std::cout<<"PASS "<<mode<<" 120 ticks, two commands, replay and save restore"<<std::endl;
        return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<std::endl;return 1;}
}
