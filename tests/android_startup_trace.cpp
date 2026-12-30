#include "engine/platform/android/StartupTrace.h"
#include "tests/AlwaysCheck.h"
using namespace aiverse::platform::startup;
static int reports, previous;
static long long launch;
static void capture(const Mark& m, bool old, int reason) {
    if (old) {
        ++previous;
        AIVERSE_TEST_CHECK(m.stage == "screen_present" && m.screen == "intro");
        AIVERSE_TEST_CHECK(m.launch == launch && reason == 6);
    } else ++reports;
}
int main() {
    Trace a;
    a.file = "test-startup-" + std::to_string(getpid());
    a.enabled = true;
    launch = a.launch;
    a.mark("launch");
    AIVERSE_TEST_CHECK(reports == 0 && access(a.file.c_str(),F_OK) != 0);
    a.consent(capture);
    a.screen = "intro";
    a.awaitingRender = true;
    a.presented(); // Splash alone does not count as a presented screen.
    AIVERSE_TEST_CHECK(reports == 2);
    a.renderBegin();
    a.renderEnd(true);
    a.presented();
    a.presented();
    AIVERSE_TEST_CHECK(reports == 5 && previous == 0);
    Trace b;
    b.file = a.file;
    b.enabled = true;
    b.exitReason = [](int pid){return pid==getpid() ? 6 : 0;};
    b.consent(capture);
    b.consent(capture);
    AIVERSE_TEST_CHECK(previous == 1);
    b.consent(nullptr);
    b.mark("private");
    AIVERSE_TEST_CHECK(access(b.file.c_str(),F_OK) != 0 && reports == 5);
    b.consent(capture);
    AIVERSE_TEST_CHECK(previous == 1 && reports == 5);
    b.begin -= std::chrono::seconds(121);
    b.mark("late");
    AIVERSE_TEST_CHECK(reports == 5);
    AIVERSE_TEST_CHECK(!Trace::token("../private"));
}
