// Web requests and downloads of Linux (engine/system/http/HttpNative.cpp, engine/system/fledge/http_curl.fdg) against a server of the test itself. `print`
// shows the text, `time` measures. Without libcurl on the computer nothing is tested.
#include "tests/fledge/web_server.h"
#include <filesystem>

int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "";
    const std::string at = "http://127.0.0.1:" + std::to_string(web::startServer());
    std::string error;
    if (!nemi::pack::fetchHttp("http://127.0.0.1:1/", (std::filesystem::temp_directory_path() / "nemi_http_none").string(), error)) return std::puts(error.c_str()), 0;
    if (mode == "time") return web::measure(at), 0;
    web::requests(at);
    web::downloads(at, (std::filesystem::temp_directory_path() / ("nemi_http_" + std::to_string(getpid()))).string());
    if (mode == "print") std::fwrite(web::g_said.data(), 1, web::g_said.size(), stdout);
    uint64_t sum = 0xcbf29ce484222325ull;
    for (const char c : web::g_said) sum = (sum ^ uint8_t(c)) * 0x100000001b3ull;
    std::fprintf(stderr, "sum 0x%llx\n", (unsigned long long)sum);
    std::fflush(nullptr);
    std::_Exit(sum != 0xbb06196a2f5f11d7ull);
}
