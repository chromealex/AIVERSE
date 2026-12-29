#include "engine/platform/Platform.h"
#include <cstdio>
#include <cstdlib>
namespace nemi::platform { bool readContentFile(const std::string& n, std::string& o){ const char* d=getenv("MOCK_CONTENT"); if(!d)return false; FILE*f=fopen((std::string(d)+"/"+n).c_str(),"rb"); if(!f)return false; o.clear(); char b[999]; size_t k; while((k=fread(b,1,999,f))>0)o.append(b,k); fclose(f); return true; } }
