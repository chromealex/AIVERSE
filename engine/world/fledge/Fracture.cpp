// The C++ side of engine/fledge/supports.fdg.
#include "engine/world/FractureEcs.h"
#include "engine/core/Columns.h"
#include "engine/fledge/Call.h"

namespace nemi::fracture {
using namespace fledge::detail;
namespace {
static_assert(sizeof(Member)==sizeof(::ShatterMember)&&sizeof(Bond)==sizeof(::ShatterBond)&&sizeof(Collapse)==sizeof(::ShatterNote));
static_assert(offsetof(Member,detached)==offsetof(::ShatterMember,detached)&&offsetof(Bond,enabled)==offsetof(::ShatterBond,enabled)&&
              offsetof(Collapse,delivery)==offsetof(::ShatterNote,delivery));
template<class T> Items rows(Pool<T>* pool){return items(pool?pool->values():std::span<T>());}
template<class T> Items rows(const Pool<T>* pool){return items(pool?pool->values():std::span<const T>());}
template<class T> Items all(std::vector<T>& v){return items(std::span(v));}
} // namespace

std::uint64_t collapseEventKey(Entity e,std::uint32_t tick){return nemi_fdg_support_key(value(e),tick);}

bool advance(World& world,std::uint32_t tick,SupportCache& cache,lib::SupportGraphActivity* activity){
    const World& read=world;
    if(read.countExisting<Member>()>kMaxMembers||read.countExisting<Bond>()>kMaxBonds)return false;
    const std::size_t n=read.countExisting<Member>();
    if(cache.memberIds.size()!=n){
        cache.graph.reset();
        cache.memberIds.assign(n,-1);
    }
    auto& graph=cache.graph.rows();
    graph.prepare(n,read.countExisting<Bond>());
    std::int32_t work[3]{};
    std::vector<std::int32_t> loose,noted;
    {
        const auto* members=world.readColumn<Member>();
        const auto* bonds=world.readColumn<Bond>();
        const ThreadMemory memory;
        loose=copiedAs<std::int32_t>(nemi_fdg_support_loose(fledge::slots(members),fledge::owners(members),rows(members),fledge::owners(bonds),rows(bonds),
            all(cache.memberIds),all(graph.edges),all(graph.labels),items(std::span(graph.count)),items(std::span(work))));
    }
    if(activity)*activity={std::size_t(work[0]),std::size_t(work[1]),std::size_t(work[2])};
    // Stable structures do not detach pools that are shared with a snapshot.
    if(loose.empty())return true;
    auto* members=world.writeColumn<Member>();
    const auto* told=world.readColumn<Collapse>();
    if(told)for(const auto row:loose){
        const auto e=members->entityAt(std::size_t(row));
        if(told->has(e.index))noted.push_back(std::int32_t(told->slots()[e.index]));
    }
    auto* falls=noted.empty()?nullptr:world.writeColumn<Collapse>();
    {
        const ThreadMemory memory;
        nemi_fdg_support_loosen(fledge::owners(members),rows(members),fledge::slots(falls),rows(falls),items(std::span(loose)),tick);
    }
    world.columnTouched<Member>(loose);
    if(falls)world.columnTouched<Collapse>(noted);
    return true;
}
} // namespace nemi::fracture
