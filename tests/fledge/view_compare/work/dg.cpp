#include <string>
#include <vector>
#include <cstdio>
#include <fstream>
#include <cstdint>
struct Res{bool ok;std::vector<std::string> errors;std::string back;std::vector<uint8_t> bytes;double read,write,file;};
Res old_side(const std::string&,int);
static uint32_t digest(const std::string& t){uint32_t h=2166136261u;for(char c:t)h=(h^uint8_t(c))*16777619u;return h;}
int main(){std::ifstream f("t.txt");std::string l;while(getline(f,l)){auto o=old_side(l,1);std::string a;for(auto&e:o.errors){a+=e.replace(0,9,"a")+"\n";}printf("%08x\n%s%08x\n",digest(o.back),a.c_str(),digest(a));}}
