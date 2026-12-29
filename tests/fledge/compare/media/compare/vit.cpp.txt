#include "engine/platform/DeviceVitals.h"
#include <chrono>
#include <cstdio>
namespace nemi::platform::detail { int heatLevel(int, bool) { return 0; } double memoryLine(const std::string& t, const std::string& n) { auto p = t.find(n + ":"); if (p == t.npos) return -1; double v = 0; for (; t[p] != '\n'; ++p) if (t[p] >= '0' && t[p] <= '9') v = v * 10 + t[p] - '0'; return v / 1024; } }
int main() { using namespace nemi::platform; auto d = deviceDescription(); auto m = memoryVitals(); printf("%s|%s|%d|%lld rss %.2f avail %.0f\n", d.os.c_str(), d.model.c_str(), d.cpuCores, (long long)d.ramMiB, m.rssMiB, m.availMiB); auto t = std::chrono::steady_clock::now(); for (int i = 0; i < 2000; ++i) memoryVitals(); printf("%.1f us\n", std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / 2000); }
