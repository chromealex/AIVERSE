#pragma once
#include "engine/mechanics/Namespace.h"
// quest-journal: quests as data with stages, counted objectives (optional ones too), branches chosen by the player or
// by world facts, prerequisites, time limits, failure, abandon/restart rules, a tracked quest and a bounded journal of
// entries for the UI ("quest started", "stage reached", "objective 3/5", "completed", "failed"). The owner reports
// game events as (key, amount) pairs - kills of a species, items collected, places reached, dialogue lines - and the
// policy advances every active quest that listens to them in ascending quest id. Versioned definitions migrate saved
// progress: stages are matched by id, counters of removed objectives are dropped, a missing stage falls back to
// `fallbackStage`. Pair with narrative-graphs (dialogue, facts) and objectives (map markers). Record kind 207.
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Society.h"
namespace nemi::lib::mechanics {
struct QuestObjective {int64_t id=0,eventKey=0,target=1;bool optional=false;};
struct QuestBranch {int64_t choice=0,nextStage=0;};          // nextStage 0 = complete the quest
struct QuestStage {int64_t id=0;std::vector<QuestObjective> objectives;std::vector<QuestBranch> branches;int64_t nextStage=0;   // used when there are no branches
    uint32_t timeLimitTicks=0;};                             // 0 = no limit; expiry fails the quest
struct QuestDef {int64_t id=0;uint32_t version=1;std::vector<QuestStage> stages;std::vector<int64_t> prerequisites;bool repeatable=false,canAbandon=true;int64_t fallbackStage=0;};
using QuestDefs=std::map<int64_t,QuestDef>;
enum class QuestStatus:uint8_t {Active,Completed,Failed,Abandoned};
struct QuestProgress {QuestStatus status=QuestStatus::Active;int64_t stage=0;uint32_t version=1,stageStart=0,completions=0;std::map<int64_t,int64_t> counters;};
enum class JournalKind:uint8_t {Started,StageReached,ObjectiveProgress,ObjectiveDone,Completed,Failed,Abandoned,Migrated};
struct JournalEntry {uint32_t tick=0;int64_t quest=0,stage=0,objective=0,value=0;JournalKind kind{};};
struct QuestLog {std::map<int64_t,QuestProgress> quests;std::vector<JournalEntry> journal;int64_t tracked=0;uint32_t lastTick=0;bool initialized=false;};
enum class QuestCommandKind:uint8_t {Start,Abandon,Fail,Choose,Track};
struct QuestCommand {QuestCommandKind kind{};int64_t quest=0,choice=0;};
struct QuestEvent {int64_t key=0,amount=1;};
inline constexpr std::size_t kJournalMax=512;

inline const QuestStage* findStage(const QuestDef& q,int64_t id){for(auto& s:q.stages)if(s.id==id)return &s;return nullptr;}
namespace detail_quests {
inline void put(fledge::QuestBook& b,int64_t key,const QuestDef& q){
    const auto stage=int64_t(b.stages.size()/7),before=int64_t(b.before.size());auto* w=fledge::rowEnd(b.stages,7*q.stages.size());
    for(const auto& s:q.stages){const auto goal=int64_t(b.goals.size()/4),branch=int64_t(b.branches.size()/2);
        auto* to=fledge::rowEnd(b.goals,4*s.objectives.size());for(const auto& o:s.objectives)fledge::rowWrite(to,o.id,o.eventKey,o.target,o.optional);
        to=fledge::rowEnd(b.branches,2*s.branches.size());for(const auto& x:s.branches)fledge::rowWrite(to,x.choice,x.nextStage);
        fledge::rowWrite(w,s.id,goal,int64_t(b.goals.size()/4),branch,int64_t(b.branches.size()/2),s.nextStage,s.timeLimitTicks);}
    b.before.insert(b.before.end(),q.prerequisites.begin(),q.prerequisites.end());
    fledge::rowAdd(b.quests,q.id,q.version,stage,int64_t(b.stages.size()/7),before,int64_t(b.before.size()),q.repeatable,q.canAbandon,q.fallbackStage,key!=q.id);
}
inline fledge::QuestBook book(fledge::LifeRoom& room,const QuestDefs& d){fledge::QuestBook b(room);for(const auto& [id,q]:d)put(b,id,q);return b;}
inline void progress(fledge::LifeRow& now,fledge::LifeRow& counts,const QuestLog& log){
    auto* w=fledge::rowEnd(now,8*log.quests.size());
    for(const auto& [id,p]:log.quests){const auto from=int64_t(counts.size()/2);auto* to=fledge::rowEnd(counts,2*p.counters.size());for(const auto& [goal,many]:p.counters)fledge::rowWrite(to,goal,many);
        fledge::rowWrite(w,id,int64_t(p.status),p.stage,p.version,p.stageStart,p.completions,from,int64_t(counts.size()/2));}
}
// The rows back into the log; gives the notes.
inline std::vector<JournalEntry> keep(QuestLog& log,fledge::SocietyRow& out,const std::array<int32_t,3>& sizes,uint32_t tick){
    const auto now=out.part(std::size_t(sizes[0])),counts=out.part(std::size_t(sizes[1])),told=out.rest();auto it=log.quests.begin();
    for(std::size_t i=0;i<now.size();i+=8){const auto* w=&now[i];if(it==log.quests.end()||it->first!=w[0])it=log.quests.emplace_hint(it,w[0],QuestProgress{});
        auto& p=it->second;p.status=QuestStatus(w[1]);p.stage=w[2];p.version=uint32_t(w[3]);p.stageStart=uint32_t(w[4]);p.completions=uint32_t(w[5]);auto c=p.counters.begin();
        for(auto k=w[6];k<w[7];++k){const auto* x=&counts[std::size_t(2*k)];while(c!=p.counters.end()&&c->first<x[0])c=p.counters.erase(c);if(c!=p.counters.end()&&c->first==x[0]){c->second=x[1];++c;}else p.counters.emplace_hint(c,x[0],x[1]);}
        p.counters.erase(c,p.counters.end());++it;}
    std::vector<JournalEntry> notes;notes.reserve(told.size()/5);for(std::size_t i=0;i<told.size();i+=5)notes.push_back({tick,told[i],told[i+1],told[i+2],told[i+3],JournalKind(told[i+4])});
    log.journal.insert(log.journal.end(),notes.begin(),notes.end());if(log.journal.size()>kJournalMax)log.journal.erase(log.journal.begin(),log.journal.end()-std::ptrdiff_t(kJournalMax));
    return notes;
}
}
inline bool valid(const QuestDef& q){fledge::LifeRoom room;fledge::QuestBook b(room);detail_quests::put(b,q.id,q);return fledge::soundQuest(b);}
inline bool valid(const QuestDefs& d){fledge::LifeRoom room;return fledge::soundQuests(detail_quests::book(room,d));}

// The rules are in engine/fledge/quests.fdg.
inline std::optional<std::vector<JournalEntry>> stepQuests(const QuestDefs& defs,QuestLog& log,uint32_t tick,std::span<const QuestCommand> commands,std::span<const QuestEvent> events){
    if(!policyTickOk(log.initialized,log.lastTick,tick)||commands.size()>kPolicyMaxCommands||events.size()>kPolicyMaxCommands)return std::nullopt;
    fledge::LifeRoom room;const auto book=detail_quests::book(room,defs);auto &now=room.row(),&counts=room.row(),&orders=room.row(),&happened=room.row();detail_quests::progress(now,counts,log);
    {auto* w=fledge::rowEnd(orders,3*commands.size());for(const auto& c:commands)fledge::rowWrite(w,int64_t(c.kind),c.quest,c.choice);w=fledge::rowEnd(happened,2*events.size());for(const auto& e:events)fledge::rowWrite(w,e.key,e.amount);}
    fledge::SocietyRow out;std::array<int32_t,3> sizes{};auto tracked=log.tracked;
    if(!fledge::stepQuestRows(book,now,counts,tracked,tick,orders,happened,out,sizes))return std::nullopt;
    log.tracked=tracked;log.lastTick=tick;log.initialized=true;return detail_quests::keep(log,out,sizes,tick);
}
// Bring saved progress to the current definitions (call after loading, before the first step).
inline bool migrateQuests(const QuestDefs& defs,QuestLog& log,uint32_t tick){
    fledge::LifeRoom room;const auto book=detail_quests::book(room,defs);auto &now=room.row(),&counts=room.row();detail_quests::progress(now,counts,log);
    fledge::SocietyRow out;std::array<int32_t,3> sizes{};if(!fledge::migrateQuestRows(book,now,counts,tick,out,sizes))return false;
    detail_quests::keep(log,out,sizes,tick);return true;
}
inline void io(Archive& a,QuestProgress& p){a(p.status,p.stage,p.version,p.stageStart,p.completions,p.counters);}
inline void io(Archive& a,JournalEntry& e){a(e.tick,e.quest,e.stage,e.objective,e.value,e.kind);}
inline void io(Archive& a,QuestLog& l){a(l.quests,l.journal,l.tracked,l.lastTick,l.initialized);}
inline uint16_t stateKind(const QuestLog&){return 207;}
inline bool valid(const QuestLog& l){if(!policyPositiveKeys(l.quests)||l.journal.size()>kJournalMax||(l.tracked&&!l.quests.contains(l.tracked)))return false;
    for(auto& [q,p]:l.quests)if(uint8_t(p.status)>3||p.stage<=0||p.version==0)return false;return true;}
}
