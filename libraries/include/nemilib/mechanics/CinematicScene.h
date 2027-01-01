#pragma once
#include "engine/mechanics/Namespace.h"
// Cinematic scene flow (authoritative): scene timelines of timed cues on tracks, sync points that wait for
// host-reported facts (dialogue line finished, animation marker reached, participants in position) with timeouts,
// QTE stops with success/fail branches, interaction staging (marks, move-to-mark with timeout and teleport
// fallback, per-actor input lock) and checkpoint requests around scenes. Authoritative: timeline position, cue
// emission, wait/QTE outcomes, staging status, input locks and time-scale requests. Host/presentation: audio and
// animation playback progress, camera, navigation; they are inputs reported with authoritative ticks only and can
// never stall the simulation (every wait has a timeout). Positions are domain steps of the scene's time domain.
#include "CinematicTime.h"
#include "CinematicQte.h"
#include "engine/core/Fixed.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr uint32_t kSceneMaxLength=10000000,kSceneMaxTimeout=1000000;
inline constexpr std::size_t kSceneMaxCues=4096,kSceneMaxStops=256,kSceneMaxActors=64,kSceneMaxWaits=32,kSceneMaxScenes=4096,
    kSceneMaxQueue=8,kSceneMaxInput=4096,kSceneMaxPresets=256;
inline constexpr Real kSceneCoordLimit=Real::fromInt(100000);

// ---- Immutable definitions (see CinematicData.h for JSON). IDs are stable positive integers.
// Dialogue/Animation/Camera/Sound: presentation cues (ref = line / clip / shot / sound id); Event: gameplay event
// id; TimeScale: ref = time preset id (request tagged with the scene id); Move: actor walks to mark `ref`;
// InputLock/InputRelease: actor's input. Move/InputLock/InputRelease are always essential.
enum class CueKind:uint8_t {Dialogue,Animation,Camera,Sound,Event,TimeScale,Move,InputLock,InputRelease};
struct CueDef {int64_t id=0,track=1;uint32_t at=0;CueKind kind=CueKind::Event;int64_t ref=0,actor=0;uint32_t duration=0;bool essential=false;};
inline bool cueEssential(const CueDef& c){return c.essential||c.kind==CueKind::Move||c.kind==CueKind::InputLock||c.kind==CueKind::InputRelease;}
inline bool cueReportable(CueKind k){return k==CueKind::Dialogue||k==CueKind::Animation;}
enum class WaitKind:uint8_t {LineFinished,Marker,InPosition};
// LineFinished: dialogue/animation cue reported finished. Marker: animation cue reported marker (or finished).
// InPosition: listed participants (empty = all) reached their mark or were teleported.
struct WaitDef {WaitKind kind=WaitKind::LineFinished;int64_t cue=0,marker=0;std::vector<int64_t> participants;};
struct SyncDef {int64_t id=0;uint32_t at=0,timeout=300;bool checkpoint=false;std::vector<WaitDef> waits;};
struct MarkDef {int64_t id=0;Vec3 position{};Real tolerance=Real::fromRatio(1,2);};
enum class StagingFallback:uint8_t {Teleport,Proceed,Abort};
struct ParticipantDef {int64_t id=0,mark=0;bool lockInput=false;uint32_t timeout=180;StagingFallback fallback=StagingFallback::Teleport;};
// domain 0 = the timeline advances one step per authoritative tick. Cues sorted by (at, track, id); syncs and
// qtes by (at, id). trigger: narrative cue id (CueRequest::cueId) that starts this scene, 0 = none.
struct SceneDef {
    int64_t id=0,version=1,trigger=0,domain=kDomainCinematic;uint32_t length=0;bool skippable=true,checkpointBefore=false,checkpointAfter=false;
    std::map<int64_t,MarkDef> marks;std::map<int64_t,ParticipantDef> participants;std::vector<CueDef> cues;std::vector<SyncDef> syncs;std::vector<QteDef> qtes;
};
struct TimePreset {int64_t id=0;TimeRequest request;}; // request.tag is replaced by the scene id
struct SceneLibrary {TimeConfig time=defaultTimeConfig();std::map<int64_t,TimePreset> presets;std::map<int64_t,SceneDef> scenes;std::map<int64_t,int64_t> triggers;};
inline void indexTriggers(SceneLibrary& lib){lib.triggers.clear();for(const auto& [id,s]:lib.scenes)if(s.trigger)lib.triggers[s.trigger]=id;}

struct SceneStop {uint32_t at=0;bool qte=false;std::size_t index=0;int64_t id=0;};
// Sync points and QTEs in timeline order: (at, sync before qte, id).
inline std::vector<SceneStop> sceneStops(const SceneDef& d); // of a sound scene
inline const CueDef* findCue(const SceneDef& d,int64_t id){for(const auto& c:d.cues)if(c.id==id)return &c;return nullptr;}
inline const SyncDef* findSync(const SceneDef& d,int64_t id){for(const auto& s:d.syncs)if(s.id==id)return &s;return nullptr;}
inline bool sceneBounded(Vec3 p){auto m=kSceneCoordLimit;return p.x>= -m&&p.x<=m&&p.y>= -m&&p.y<=m&&p.z>= -m&&p.z<=m;}

namespace detail_scene {
static_assert(sizeof(CueDef)==48&&offsetof(CueDef,kind)==20&&offsetof(CueDef,essential)==44&&sizeof(QteStep)==16); // cues are read where they lie
// The scene as scene_rules.fdg reads it.
inline fledge::SceneSheet<Real> sheet(const SceneDef& d,fledge::LifeRoom& room,fledge::LifePlaces<Real>& places){
    fledge::SceneSheet<Real> out(room,places);
    out.head={d.id,d.version,d.trigger,d.domain,d.length,d.skippable,d.checkpointBefore,d.checkpointAfter};
    out.cues=detail_time::words(d.cues);
    for(const auto& s:d.syncs){
        fledge::rowAdd(out.syncs,s.id,s.at,s.timeout,s.checkpoint,out.waits.size(),s.waits.size());
        for(const auto& w:s.waits){fledge::rowAdd(out.waits,w.kind,w.cue,w.marker,out.listed.size(),w.participants.size());out.listed.insert(out.listed.end(),w.participants.begin(),w.participants.end());}
    }
    for(const auto& q:d.qtes){
        const auto row=detail_qte::row(q,out.steps.size());out.keys.insert(out.keys.end(),row.begin(),row.end());
        const auto steps=detail_time::words(q.steps);out.steps.insert(out.steps.end(),steps.begin(),steps.end());
    }
    for(const auto& [id,m]:d.marks){fledge::rowAdd(out.marks,id,m.id);fledge::rowAdd(out.places,m.position.x,m.position.y,m.position.z,m.tolerance);}
    for(const auto& [id,p]:d.participants)fledge::rowAdd(out.actors,id,p.id,p.mark,p.lockInput,p.timeout,p.fallback);
    return out;
}
// The clocks and presets of a library.
struct Book {
    fledge::LifeRoom room;fledge::LifeRow &clocks,&presets;
    explicit Book(const SceneLibrary& lib):clocks(room.row()),presets(room.row()){
        detail_time::domainRows(lib.time,clocks);
        for(const auto& [id,p]:lib.presets){
            const auto& r=p.request;
            fledge::rowAdd(presets,id,p.id,r.tag,r.domain,r.scale.num,r.scale.den,int64_t(uint64_t(uint32_t(r.priority))|uint64_t(r.duration)<<32),r.blend);
        }
    }
};
}
// Empty when valid; otherwise the first problem as "cinematic.<path>: reason".
inline std::string sceneDefError(const SceneLibrary& lib,const SceneDef& d){
    const detail_scene::Book book(lib);fledge::LifeRoom room;fledge::LifePlaces<Real> places;
    return fledge::sceneFault<Real>(detail_scene::sheet(d,room,places),book.clocks,book.presets);
}
namespace detail_scene {
// The first fault of the library, "" if it is sound.
inline std::string fault(const SceneLibrary& lib,const Book& book){
    if(auto e=fledge::sceneRulesFault(book.clocks,book.presets,int64_t(lib.scenes.size()));!e.empty())return e;
    std::map<int64_t,int64_t> triggers;
    for(const auto& [id,s]:lib.scenes){
        if(s.id!=id)return "cinematic.scene "+std::to_string(id)+": id must match its key";
        fledge::LifeRoom room;fledge::LifePlaces<Real> places;
        if(auto e=fledge::sceneFault<Real>(sheet(s,room,places),book.clocks,book.presets);!e.empty())return e;
        if(s.trigger&&!triggers.emplace(s.trigger,id).second)return "cinematic.scene "+std::to_string(id)+".trigger: cue "+std::to_string(s.trigger)+" already starts another scene";
    }
    return triggers==lib.triggers?"":"cinematic.triggers: out of date (call indexTriggers)";
}
}
inline std::string sceneLibraryError(const SceneLibrary& lib){return detail_scene::fault(lib,detail_scene::Book(lib));}
inline bool valid(const SceneLibrary& lib){return sceneLibraryError(lib).empty();}
// Bridge for narrative CueRequest{cueId,...}: the scene a cue id starts, 0 when none.
inline int64_t sceneForCue(const SceneLibrary& lib,int64_t cueId){auto it=lib.triggers.find(cueId);return it==lib.triggers.end()?0:it->second;}

// ---- Runner state (authoritative; persist with CinematicPersistence.h).
enum class ScenePhase:uint8_t {Idle,Pending,Staging,Playing,Waiting,Qte};
enum class SceneOutcome:uint8_t {None,Completed,Skipped,Aborted};
enum class StageStatus:uint8_t {Idle,Moving,InPosition,Teleported,Late};
struct ParticipantState {int64_t entity=0,mark=0;StageStatus status=StageStatus::Idle;uint32_t deadline=0;bool locked=false;};
struct CueRecord {uint32_t emittedAt=0;int64_t finishedAt=-1;bool skipped=false;std::vector<int64_t> markers;};
using SceneBindings=std::vector<std::pair<int64_t,int64_t>>; // (participant, entity)
struct QueuedScene {int64_t scene=0;SceneBindings bindings;};
struct SceneState {
    int64_t scene=0,version=0;ScenePhase phase=ScenePhase::Idle;bool paused=false,skippedScene=false;
    uint32_t position=0,cursor=0,nextStop=0,lastSync=0,triggeredAt=0,stopAt=0,deadline=0; // lastSync: stop index + 1 of the last sync reached
    std::vector<int64_t> essentialDone;std::map<int64_t,CueRecord> cues;std::map<int64_t,ParticipantState> participants;
    QteProgress qte;std::map<int64_t,QteOutcome> results;std::vector<QueuedScene> queue;QteOptions options;
    uint64_t lastCommand=0;uint32_t lastTick=0;bool initialized=false;int64_t lastScene=0;SceneOutcome lastOutcome=SceneOutcome::None;
};
// TriggerScene/TriggerCue: value = scene id / narrative cue id (queued while another scene runs). Skip: to the next
// sync point (or the end). SkipScene: to the end. Seek: value = position (forward requires skippable).
// ResumeCheckpoint: after loading a save, rewind to the last sync point reached and replay presentation cues.
enum class SceneCommandKind:uint8_t {TriggerScene,TriggerCue,Pause,Unpause,Skip,SkipScene,Seek,Abort,ResumeCheckpoint};
struct SceneCommand {uint64_t seq=0;SceneCommandKind kind=SceneCommandKind::TriggerScene;int64_t value=0;SceneBindings bindings;};
struct LineReport {int64_t cue=0;uint32_t tick=0;};              // dialogue line / animation clip finished at tick
struct MarkerReport {int64_t cue=0,marker=0;uint32_t tick=0;};   // animation marker reached at tick
struct ParticipantPose {int64_t participant=0;Vec3 position{};};
struct SceneInput {
    std::vector<SceneCommand> commands;std::vector<LineReport> finished;std::vector<MarkerReport> markers;
    std::vector<ParticipantPose> poses;std::vector<int64_t> arrived;std::vector<QteInput> qte;
    std::map<int64_t,uint64_t> domainSteps;std::optional<QteOptions> options;
};
enum class SceneEventKind:uint8_t {
    Triggered,Queued,TriggerIgnored,CommandIgnored,ReportIgnored,SnapshotRequested,Started,MoveToMark,InPosition,TeleportRequested,
    StagingLate,InputLocked,InputReleased,Cue,SyncReached,SyncReleased,QtePrompt,QteResolved,Branch,Paused,Unpaused,Skipped,Seeked,
    Resumed,Finished,Aborted
};
// SnapshotRequested value: 0 before the scene (state is Pending), 1 at a checkpoint sync point, 2 after the scene.
// Cue: id cue, ref cue ref, actor participant, value CueKind, flags 1 = emitted while skipping (essential cue).
// SyncReleased value 1 = timed out. QteResolved value = QteOutcome. Finished value = SceneOutcome.
struct SceneEvent {SceneEventKind kind=SceneEventKind::Cue;int64_t scene=0,id=0,ref=0,actor=0,entity=0,value=0;uint8_t flags=0;};
// timeAdd/timeCancelTags go into the next TimeInput (one tick latency, explicit and deterministic).
struct SceneReport {std::vector<SceneEvent> events;std::vector<TimeRequest> timeAdd;std::vector<int64_t> timeCancelTags;uint32_t cuesSkipped=0;};
inline std::map<int64_t,uint64_t> sceneDomainSteps(const TimeReport& r){std::map<int64_t,uint64_t> out;for(const auto& d:r.domains)out[d.domain]=d.steps;return out;}
inline SceneCommand cueTrigger(uint64_t seq,int64_t cueId,SceneBindings bindings={}){return {seq,SceneCommandKind::TriggerCue,cueId,std::move(bindings)};}
inline bool sceneActive(const SceneState& s){return s.phase!=ScenePhase::Idle;}
inline bool inputLocked(const SceneState& s,int64_t participant){auto it=s.participants.find(participant);return it!=s.participants.end()&&it->second.locked;}
inline std::vector<int64_t> lockedEntities(const SceneState& s){std::vector<int64_t> out;for(const auto& [id,p]:s.participants)if(p.locked)out.push_back(p.entity?p.entity:id);std::sort(out.begin(),out.end());return out;}
inline QteOutcome qteResult(const SceneState& s,int64_t qte){auto it=s.results.find(qte);return it==s.results.end()?QteOutcome::None:it->second;}

inline std::vector<SceneStop> sceneStops(const SceneDef& d){
    fledge::LifeRoom room;fledge::LifePlaces<Real> places;std::vector<SceneStop> out;
    for(const auto& r:fledge::sceneStops(detail_scene::sheet(d,room,places)))out.push_back({uint32_t(r[0]),r[1]!=0,std::size_t(r[2]),r[3]});
    return out;
}
namespace detail_scene {
// The state as scene_runs.fdg reads and writes it. `other` gives the row of a scene that waits.
template<class Other> void write(const SceneState& s,fledge::SceneRows& to,Other&& other){
    const auto options=detail_qte::row(s.options);const auto keys=detail_qte::row(s.qte);
    to.state={s.scene,s.version,int64_t(s.phase),s.paused,s.skippedScene,s.position,s.cursor,s.nextStop,s.lastSync,s.triggeredAt,s.stopAt,s.deadline,int64_t(s.lastCommand),
        s.lastTick,s.initialized,s.lastScene,int64_t(s.lastOutcome)};
    std::copy(options.begin(),options.end(),to.state.begin()+17);std::copy(keys.begin(),keys.end(),to.state.begin()+22);
    to.done=s.essentialDone;
    for(const auto& [id,r]:s.cues){fledge::rowAdd(to.records,id,r.emittedAt,r.finishedAt,r.skipped);for(auto m:r.markers)fledge::rowAdd(to.markers,id,m);}
    for(const auto& [id,p]:s.participants)fledge::rowAdd(to.people,id,p.entity,p.mark,p.status,p.deadline,p.locked);
    for(const auto& [id,o]:s.results)fledge::rowAdd(to.results,id,o);
    for(const auto& q:s.queue){fledge::rowAdd(to.queue,q.scene,other(q.scene),to.ties.size(),q.bindings.size());for(auto [p,e]:q.bindings)fledge::rowAdd(to.ties,p,e);}
}
}
inline bool validBindings(const SceneBindings& b){
    fledge::LifeRoom room;auto& ties=room.row();for(auto [p,e]:b)fledge::rowAdd(ties,p,e);return fledge::soundSceneTies(ties);
}
inline bool valid(const ParticipantState& p){return fledge::soundScenePerson(std::array<int64_t,6>{1,p.entity,p.mark,int64_t(p.status),p.deadline,p.locked});}
inline bool valid(const CueRecord& r){
    fledge::LifeRoom room;auto& markers=room.row();for(auto m:r.markers)fledge::rowAdd(markers,1,m);return fledge::soundSceneRecord(r.finishedAt,markers);
}
inline bool valid(const SceneState& s){
    fledge::LifeRoom room;fledge::SceneRows rows(room);detail_scene::write(s,rows,[](int64_t){return 0;});return fledge::soundScene(rows);
}
inline bool compatible(const SceneLibrary& lib,const SceneState& s){
    if(!valid(lib)||!valid(s))return false;
    auto it=lib.scenes.find(s.scene);if(s.scene&&it==lib.scenes.end())return false;
    static const SceneDef none;fledge::LifeRoom room;fledge::LifePlaces<Real> places;fledge::SceneRows rows(room);
    detail_scene::write(s,rows,[&](int64_t scene){return lib.scenes.contains(scene)?0:-1;});
    return fledge::sceneFits<Real>(rows,detail_scene::sheet(s.scene?it->second:none,room,places));
}
}
