// compiled twice: SIDE = old / neu
#include "engine/fledge/EffectFile.cpp"
#include "engine/data/Json.h"
#include <chrono>
struct Res{bool ok;std::vector<std::string> errors;std::string back;std::vector<uint8_t> bytes;double read,write,file;};
using Clock=std::chrono::steady_clock;
Res SIDE(const std::string&text,int reps){using namespace nemi;Res r{};Json j=Json::parse(text);fx::EffectDef d;
 auto t=Clock::now();for(int i=0;i<reps;++i){r.errors.clear();r.ok=fx::parseEffect(j,"fx/a.json",d,r.errors);}r.read=std::chrono::duration<double>(Clock::now()-t).count()/reps;
 t=Clock::now();{fx::EffectDef q;std::vector<std::string> e;FILEREAD;}r.file=std::chrono::duration<double>(Clock::now()-t).count();
 nemi::fledge::Writing w{{},true};nemi::fledge::one(w,d);r.bytes=w.bytes;
 t=Clock::now();std::string s;for(int i=0;i<reps;++i){auto o=fx::effectToJson(d);if(i==0)s=o.dump(-1);}r.write=std::chrono::duration<double>(Clock::now()-t).count()/reps;r.back=s;return r;}
