#define main rg_main
#include "tests/fledge/relief_graphs.cpp"
#undef main
std::string someRelief(int seed){ state=uint64_t(seed)*7919+13; return writeGraph().text; }
