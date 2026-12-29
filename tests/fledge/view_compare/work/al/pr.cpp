#include <string>
#include <cstdio>
#include <cstdlib>
std::string oldS(unsigned,int),newS(unsigned,int);double oldT(int),newT(int);
int main(int c,char**v){puts((v[2][0]=='o'?oldS:newS)(atoi(v[1]),40).c_str());}
