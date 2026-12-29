#pragma once
#include "Core/DataModelHandle.h"
extern std::string gFile; extern bool gHas; extern double gNow;
namespace Rml {
struct StringIteratorU8 { const char*p,*e; StringIteratorU8(const char* b,const char* c,const char* d):p(c),e(d){} explicit operator bool()const{return p<e;} static int n(unsigned char c){return c<0x80?1:c<0xE0?2:c<0xF0?3:4;} char32_t operator*()const{unsigned char c=*p;int k=n(c);char32_t v=k==1?c:c&(0xFF>>(k+1));for(int i=1;i<k;++i)v=v<<6|(p[i]&63);return v;} void operator++(){p+=n(*p);} };
struct StringUtilities { static std::string ToUTF8(char32_t c){std::string s;if(c<0x80)s+=char(c);else if(c<0x800){s+=char(0xC0|c>>6);s+=char(0x80|(c&63));}else if(c<0x10000){s+=char(0xE0|c>>12);s+=char(0x80|(c>>6&63));s+=char(0x80|(c&63));}else{s+=char(0xF0|c>>18);s+=char(0x80|(c>>12&63));s+=char(0x80|(c>>6&63));s+=char(0x80|(c&63));}return s;} };
struct Log{enum{LT_ERROR};template<class...A>static void Message(A...){}};
struct File{bool LoadFile(const char*,std::string&t){if(gHas)t=gFile;return gHas;}}; inline File* GetFileInterface(){static File f;return &f;}
struct Sys{double GetElapsedTime(){return gNow;}}; inline Sys* GetSystemInterface(){static Sys s;return &s;}
}
