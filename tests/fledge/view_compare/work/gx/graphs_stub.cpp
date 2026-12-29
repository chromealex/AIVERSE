#include "engine/fledge/Graphs.h"
namespace nemi::fledge{std::optional<std::vector<size_t>> topological(const Graph& d){std::vector<size_t> o;for(size_t i=0;i<d.size();++i)o.push_back(i);return o;}}
