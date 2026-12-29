#include "try_signals.h"
#include <string>
#include <cstdio>
#include <cstdlib>
#include <map>
std::string old_try(long);
int main(int c, char** v) { int bad = 0; long n = 0; std::map<std::string, long> seen; for (long s = atol(v[1]); s < atol(v[2]); ++s) { auto a = old_try(s); auto t = nemi_fdg_try_signals(s); std::string b(t.ptr, size_t(t.len)); if (a != b && ++bad < 4) { size_t i = 0; while (a[i] == b[i]) ++i; size_t k = i > 300 ? i - 300 : 0; printf("seed %ld\n%s\n=== OLD\n%s\n=== NEW\n%s\n", s, a.substr(k, i - k).c_str(), a.substr(i, 200).c_str(), b.substr(i, 200).c_str()); } for (size_t i = 0; i < a.size();) { size_t e = a.find('\n', i); if (e == a.npos) e = a.size(); ++n; auto l = a.substr(i, e - i); if (l.starts_with("define") || l.starts_with("edit") || l.starts_with("start") || l.starts_with("run") || l.starts_with("tell")) ++seen[l]; i = e + 1; } } for (auto& [k, x] : seen) printf("%s = %ld\n", k.c_str(), x); printf("%d different, %ld lines\n", bad, n); }
