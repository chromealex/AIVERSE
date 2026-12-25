// Messages of the authority session (Session.cpp, Commander.cpp). Internal to this directory.
#pragma once
#include "Session.h"
#include "engine/core/Archive.h"
#include <string>

namespace aiverse::net::authority::wire {
constexpr uint32_t kMagic=0x46505331;
// 6..11 are a commander's (Commander.h). Hello and CommanderHello carry the content id.
enum class Message:uint8_t { Hello=1,Input=2,Snapshot=3,SnapshotDelta=4,WorldHello=5,
    CommanderHello=6,Match=7,MatchPart=8,Frames=9,Order=10,Confirm=11 };
inline Bytes bytes(const std::string& s){return Bytes(s.begin(),s.end());}
inline std::string string(const Bytes& b){return std::string(b.begin(),b.end());}
inline void header(Archive& a,Message& type) {uint32_t m=kMagic,v=kProtocol;a(m,v,type);if(m!=kMagic||v!=kProtocol)a.fail();}
constexpr size_t kHeaderBytes=9;
}
