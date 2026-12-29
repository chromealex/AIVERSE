#include <string>
#include <iostream>
void run_old(const std::string&,const std::string&);void run_new(const std::string&,const std::string&);extern "C" const char* new_preset(const char*);
void run_old();void run_new();int main(){std::string f=new_preset("fire"),g;std::getline(std::cin,g,char(0));run_old(f,g);run_new(f,g);run_old();run_new();}
