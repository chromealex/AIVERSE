#pragma once
#include "engine/mechanics/Namespace.h"
// Pre-match lobby: players gather until `fillPlayers` joined or `maxWaitTicks` passed with at least
// `minPlayers`; then a countdown of `countdownTicks` runs and the match starts. If the count drops below
// minPlayers during the countdown it is cancelled. The owner adds bots to fill empty seats on Start when
// it wants full matches (botFill tells how many). Join / leave validation stays with the session owner.
#include "engine/mechanics/laststanding/Common.h"
namespace nemi::lib::mechanics {
struct LastStandingLobbyDef{uint32_t minPlayers=2,fillPlayers=100,maxPlayers=100,maxWaitTicks=1800,countdownTicks=300;bool fillWithBots=true;};
enum class LastStandingLobbyStage:uint8_t{Gathering,Countdown,Started};
struct LastStandingLobbyState{LastStandingLobbyStage stage=LastStandingLobbyStage::Gathering;uint32_t opened=0,countdownFrom=0,lastTick=0;bool initialized=false;bool operator==(const LastStandingLobbyState&)const=default;};
enum class LastStandingLobbyEventKind:uint8_t{CountdownStarted,CountdownCancelled,Started};
struct LastStandingLobbyEvent{LastStandingLobbyEventKind kind{};uint32_t players=0,botFill=0;bool operator==(const LastStandingLobbyEvent&)const=default;};
using LastStandingLobbyEvents=std::vector<LastStandingLobbyEvent>;
bool valid(const LastStandingLobbyDef& d);
bool valid(const LastStandingLobbyState& s);
inline uint32_t lastStandingLobbyTicksLeft(const LastStandingLobbyDef& d,const LastStandingLobbyState& s,uint32_t tick){auto end=s.countdownFrom+d.countdownTicks;return s.stage==LastStandingLobbyStage::Countdown&&end>tick?end-tick:0;}
std::optional<LastStandingLobbyEvents> stepLastStandingLobby(const LastStandingLobbyDef& d,LastStandingLobbyState& state,uint32_t players,uint32_t tick);
}
