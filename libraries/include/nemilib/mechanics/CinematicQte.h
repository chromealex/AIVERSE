#pragma once
#include "engine/mechanics/Namespace.h"
// Quick-time events judged on authoritative input ticks (never on device/audio time). Kinds: Press (a timing
// window [open, close] in ticks after the prompt, optional perfect sub-window; an early press fails), Mash
// (count presses before close), Hold (press before close, keep it down for `hold` ticks) and Sequence (ordered
// buttons, each with its own window counted from the previous success). Difficulty and accessibility scale the
// windows/counts/hold symmetrically in integer milli; autoSucceed resolves at the prompt. Results are authoritative.
#include "engine/mechanics/fledge/Cinema.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr uint32_t kQteMaxTicks=100000,kQteMaxCount=1000;
inline constexpr std::size_t kQteMaxSteps=32;
inline constexpr int64_t kQteMinScale=100,kQteMaxScale=10000;
enum class QteKind:uint8_t {Press,Mash,Hold,Sequence};
enum class QteOutcome:uint8_t {None,Success,Perfect,Fail,AutoSuccess,Skipped};
inline bool qteSucceeded(QteOutcome o){return o==QteOutcome::Success||o==QteOutcome::Perfect||o==QteOutcome::AutoSuccess;}
struct QteStep {int64_t button=0;uint32_t window=30;};
// at: scene position (domain steps) where the prompt holds the timeline. onSuccess/onFail: sync point id to branch
// to (0 = continue after the QTE); failAborts ends the scene on failure instead.
struct QteDef {
    int64_t id=0;uint32_t at=0;QteKind kind=QteKind::Press;int64_t button=0;
    uint32_t open=1,close=30,perfectOpen=0,perfectClose=0,count=1,hold=0;std::vector<QteStep> steps;
    bool strict=false;int64_t onSuccess=0,onFail=0;bool failAborts=false;
};
// windowScaleMilli: difficulty (750 hard, 1000 normal, 1500 easy); accessibleWindowMilli: accessibility extension
// multiplied on top (1000 = off, 2000 = double windows); mash/hold scale required count / hold length.
struct QteOptions {int64_t windowScaleMilli=1000,accessibleWindowMilli=1000,mashScaleMilli=1000,holdScaleMilli=1000;bool autoSucceed=false;};
struct QteInput {uint32_t tick=0;int64_t button=0;bool down=true;}; // authoritative input tick of the press/release
struct QteProgress {
    int64_t qte=0;uint32_t start=0,base=0,open=0,close=0,perfectOpen=0,perfectClose=0,count=0,hold=0,step=0,pressed=0,heldAt=0;
    int64_t windowMilli=1000;bool holding=false;
};
namespace detail_qte {
static_assert(sizeof(QteStep)==16&&sizeof(QteInput)==24); // read where they lie
template<class T> std::span<const int64_t> words(std::span<const T> v){return {reinterpret_cast<const int64_t*>(v.data()),v.size()*(sizeof(T)/8)};}
inline std::array<int64_t,5> row(const QteOptions& o){return {o.windowScaleMilli,o.accessibleWindowMilli,o.mashScaleMilli,o.holdScaleMilli,o.autoSucceed};}
inline std::array<int64_t,16> row(const QteDef& q,std::size_t from=0){
    return {q.id,q.at,int64_t(q.kind),q.button,q.open,q.close,q.perfectOpen,q.perfectClose,q.count,q.hold,q.strict,q.onSuccess,q.onFail,q.failAborts,int64_t(from),int64_t(q.steps.size())};
}
inline std::array<int64_t,14> row(const QteProgress& p){return {p.qte,p.start,p.base,p.open,p.close,p.perfectOpen,p.perfectClose,p.count,p.hold,p.step,p.pressed,p.heldAt,p.windowMilli,p.holding};}
inline QteProgress progress(const int64_t* n){
    auto u=[&](int i){return uint32_t(n[i]);};
    return {n[0],u(1),u(2),u(3),u(4),u(5),u(6),u(7),u(8),u(9),u(10),u(11),n[12],n[13]!=0};
}
}
inline bool valid(const QteOptions& o){return fledge::soundKeyOptions(detail_qte::row(o));}
// Empty when valid; otherwise "field: reason" (callers prefix the path).
inline std::string qteError(const QteDef& q){return fledge::keysFault(detail_qte::row(q),detail_qte::words(std::span<const QteStep>(q.steps)));}
inline bool valid(const QteDef& q){return qteError(q).empty();}
// Scale an inclusive window [open, close] around its centre; the result stays >= 1 tick wide and opens at >= 1.
inline std::pair<uint32_t,uint32_t> scaleQteWindow(uint32_t open,uint32_t close,int64_t milli){return fledge::keysWindow(open,close,milli);}
inline int64_t qteWindowMilli(const QteOptions& o){return o.windowScaleMilli*o.accessibleWindowMilli/1000;}
inline QteProgress startQte(const QteDef& q,const QteOptions& o,uint32_t tick){
    std::array<int64_t,14> p;fledge::startKeys(detail_qte::row(q),detail_qte::words(std::span<const QteStep>(q.steps)),detail_qte::row(o),tick,p);return detail_qte::progress(p.data());
}
// Pending judgement: inputs must be sorted by tick; only ticks in (start, tick] count. Returns None while open.
inline QteOutcome judgeQte(const QteDef& q,QteProgress& p,std::span<const QteInput> inputs,uint32_t tick){
    auto row=detail_qte::row(p);const auto out=QteOutcome(fledge::judgeKeys(detail_qte::row(q),detail_qte::words(std::span<const QteStep>(q.steps)),row,detail_qte::words(inputs),tick));
    p=detail_qte::progress(row.data());return out;
}
// Pausing shifts every tick-anchored field so a paused prompt keeps its remaining window.
inline void shiftQte(QteProgress& p,uint32_t delta){p.start+=delta;p.base+=delta;if(p.holding)p.heldAt+=delta;}
inline bool valid(const QteProgress& p){return fledge::soundKeys(detail_qte::row(p));}
}
