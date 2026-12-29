#include <cstdio>
#include <iostream>
#include <string>
#define D(n) extern "C"{const char* n##_field(const char*);const char* n##_gas(const char*);const char* n##_graph(const char*);const char* n##_preset(const char*);}
D(old) D(new)
int main(){std::string l;while(std::getline(std::cin,l)){char k=l[0];const char*t=l.c_str()+1;puts(k=='f'?old_field(t):k=='g'?old_gas(t):k=='v'?old_graph(t):old_preset(t));puts(k=='f'?new_field(t):k=='g'?new_gas(t):k=='v'?new_graph(t):new_preset(t));}}
