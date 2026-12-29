#define main tg_main
#include "tests/fledge/texture_graphs.cpp"
#undef main
std::string someGraph(int seed,std::string& own){ state=uint64_t(seed)*7919+11; const bool f=chance(30),e=chance(40); auto w=writeGraph(f,e,8+int(below(17))); own=w.overrides; return w.text; }
nemi::render::texture_graph::Program someProgram(const std::string& t,const std::string& own){ return compiled({t,own}); }
