// Web requests and downloads of Android (engine/system/http/HttpAndroid.cpp, engine/system/fledge/http_java.fdg) on the Java of this computer against a
// server of the test itself. The sum is that of the C++ with JNI that the Fledge code took the place of. `print` shows the text, `time` measures.
#include "tests/fledge/java/Machine.h"
#include "tests/fledge/web_server.h"

namespace {
namespace pack = nemi::pack;
constexpr uint64_t kWant = 0xa4e35d7f2190d6a2ull;

void more(const std::string& at) {
    pack::HttpCall c;
    c.url = at + "/echo";
    c.method = "BREW";   // Java knows no such thing
    const auto tell = [](const char* what, const pack::HttpReply& r) {
        web::say(std::string(what) + ": " + std::to_string(r.status) + " '" + r.body + "' " + std::to_string(r.headers.size()) + " '" + r.error + "' " + std::to_string(r.timeout));
    };
    tell("method", web::ask(c));
    c.method = "GET";
    c.url = "nonsense://x";
    tell("scheme", web::ask(c));
    c.url = at + "/slow", c.timeoutMs = 200, c.forbidRedirects = true;
    tell("slow", web::ask(c));
    c.url = at + "/long", c.timeoutMs = 5000;
    const auto r = web::ask(c);
    web::say("long " + std::to_string(r.status) + " " + std::to_string(pack::headerValue(r.headers, "x-long").size()));
    for (const size_t most : {4u, 5u, 65536u, 300000u, 299999u}) {
        c.url = at + (most < 10 ? "/slow" : "/big"), c.maxReplyBytes = most - (most < 10);
        const auto b = web::ask(c);
        web::say("most " + std::to_string(most) + " " + std::to_string(b.status) + " " + std::to_string(b.body.size()) + " " + std::to_string(b.headers.empty()) + " " + b.error);
    }
}
} // namespace

int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "";
    java::Machine java;
    if (pack::httpRequest({}, nullptr)) return 1;   // before Java is known
    if (!java.start()) return std::puts("no Java here: nothing tested"), 0;
    pack::setAndroidJavaVm(java.vm());
    const std::string at = "http://127.0.0.1:" + std::to_string(web::startServer());
    if (mode == "time") return web::measure(at), 0;
    web::g_exact = true;
    web::requests(at);
    web::downloads(at, (std::filesystem::temp_directory_path() / ("nemi_http_" + std::to_string(getpid()))).string());
    more(at);
    if (mode == "print") std::fputs(web::g_said.c_str(), stdout);
    uint64_t sum = 0xcbf29ce484222325ull;
    for (const char c : web::g_said) sum = (sum ^ uint8_t(c)) * 0x100000001b3ull;
    std::fprintf(stderr, "sum 0x%llx\n", (unsigned long long)sum);
    std::fflush(nullptr);
    std::_Exit(sum != kWant);   // the threads of the server go on
}
