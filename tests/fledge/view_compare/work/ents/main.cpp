#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <chrono>
long old_run(int, std::string&, bool); long new_run(int, std::string&, bool);
int main(int c, char** v) {
    if (!strcmp(v[1], "big")) { for (auto f : {old_run, new_run}) { std::string l; auto t = std::chrono::steady_clock::now(); f(1, l, true); printf("%.1f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count()); } return 0; }
    int bad = 0; std::map<std::string, long> seen; long lines = 0;
    for (int s = atoi(v[1]); s < atoi(v[2]); ++s) {
        std::string a, b; old_run(s, a, false); new_run(s, b, false);
        if (a != b && ++bad < 4) { size_t i = 0; while (i < a.size() && i < b.size() && a[i] == b[i]) ++i; size_t j = a.rfind('\n', i ? i - 1 : 0); j = j == std::string::npos ? 0 : j; size_t k = j > 300 ? j - 300 : 0; printf("seed %d\n%s\n== OLD\n%s\n== NEW\n%s\n", s, a.substr(k, j - k).c_str(), a.substr(j, 300).c_str(), b.substr(j, 300).c_str()); }
        for (size_t i = 0; i < a.size();) { size_t e = a.find('\n', i); std::string l = a.substr(i, e - i); std::string w = l.substr(0, l.find(' ')); if (w == "cue") w += l.substr(l.find(' ', 5), 2); if (l.rfind("read 0", 0) == 0) { w = l.substr(0, 7); size_t q = l.find(": "); w += q == std::string::npos ? l.substr(7, 40) : l.substr(q, 22); } ++seen[w]; ++lines; i = e + 1; }
    }
    if (c > 3) for (auto& [k, n] : seen) printf("%s=%ld; ", k.c_str(), n);
    printf("\n%d different, %ld lines\n", bad, lines);
}
