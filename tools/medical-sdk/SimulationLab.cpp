#include "FacilityFlow.h"
#include "PatientFields.h"
#include "engine/core/Hash.h"
#include <algorithm>
#include <set>

namespace aiverse::medical {
using namespace fields;
using namespace facility;
namespace {
// Exchange room programmes, keeping each physical bay, its door geometry
// and clearances fixed. Staff, equipment and itineraries follow room IDs.
Json variants(const Json& doc,const Stream& stream){
    auto layouts=Json::array();
    const auto& base=doc["layout"];
    Layout original(base);
    const int destination=original.room(Json::string(stream.destination));
    layouts.push(base);
    for(int i=0;i<int(original.rooms.size())&&layouts.size()<10;++i){
        const auto& target=original.rooms[i];
        if(i==destination||target.id==stream.origin||target.id==stream.exit)continue;
        auto layout=base;
        auto& rooms=layout.member("rooms");
        for(const auto* field:{"id","name"})std::swap(rooms.at(i).member(field),rooms.at(destination).member(field));
        for(auto& e:layout.member("edges").itemsMut())for(const auto* key:{"from","to"}){
            auto id=e.getStr(key);
            if(id==target.id)e.set(key,Json::string(stream.destination));
            else if(id==stream.destination)e.set(key,Json::string(target.id));
        }
        layout.set("name",Json::string("Service at "+target.name));
        layouts.push(std::move(layout));
    }
    return layouts;
}
}
Json compareHospitals(const Json& doc,int repeats){
    require(repeats>=1&&repeats<=12,"Expected 1 to 12 paired repetitions");
    auto settings=doc["flow"];
    Stream initial(settings);
    auto layouts=doc.has("layouts")?doc["layouts"]:variants(doc,initial);
    int size=count(layouts,2,16);
    require(int64_t(size)*repeats*int64_t(initial.arrivals.size())*(initial.horizon+1)<=12000000,
            "Reduce layout count, arrivals, duration or repetitions");
    std::vector<Json> runs(size,Json::array());
    std::vector<std::vector<int64_t>> heat(size);
    std::vector<int64_t> waits(size),finished(size),admitted(size),blocked(size);
    std::vector<std::vector<int>> peaks(size);
    auto streams=Json::array();
    for(int r=0;r<repeats;++r){
        int64_t seed=(doc["flow"].getInt("seed")+r)%2147483648LL;
        settings.set("seed",num(seed));
        const Stream stream(settings);
        auto journal=stream.journal();Hasher h;h.str(journal.dump(-1));
        auto input=Json::object();input.set("seed",num(seed));
        auto fingerprint=Json::string(std::to_string(h.value()));
        input.set("input",fingerprint);input.set("arrivals",std::move(journal));streams.push(std::move(input));
        for(int i=0;i<size;++i){
            auto report=simulate(layouts[i],stream,0,false).report;
            waits[i]+=report.getInt("waitTicks");finished[i]+=report.getInt("finished");
            blocked[i]+=report.getInt("blocked");admitted[i]+=report.getInt("admitted");
            peaks[i].push_back(int(report.getInt("maxQueue")));
            heat[i].resize(report["rooms"].size());
            for(size_t j=0;j<heat[i].size();++j)heat[i][j]+=report["rooms"][j].getInt("personTicks");
            report.erase("rooms");report.erase("resources");report.set("seed",num(seed));report.set("input",fingerprint);
            runs[i].push(std::move(report));
        }
    }
    auto rows=Json::array();
    for(int i=0;i<size;++i){
        auto row=Json::object();row.set("name",Json::string(label(layouts[i]["name"],160)));
        row.set("layout",layouts[i]);row.set("runs",std::move(runs[i]));
        row.set("meanWait",admitted[i]?Json::number(double(waits[i])/admitted[i],3):Json());
        row.set("meanFinished",Json::number(double(finished[i])/repeats,3));
        row.set("meanBlocked",Json::number(double(blocked[i])/repeats,3));
        std::sort(peaks[i].begin(),peaks[i].end());
        row.set("p95Queue",num(peaks[i][(95*repeats+99)/100-1]));
        auto bins=Json::array();for(auto v:heat[i])bins.push(num(v));
        row.set("personTicks",std::move(bins));rows.push(std::move(row));
    }
    auto result=Json::object();result.set("streams",std::move(streams));result.set("layouts",std::move(rows));return result;
}
}
