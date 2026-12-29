#include "engine/grpc/Tls.h"
#include <chrono>
#include <cstdio>
#include <cstring>
using namespace nemi::grpc::detail;
#define API extern "C" __attribute__((visibility("default")))
typedef int (*R)(void*, void*, size_t*); typedef int (*W)(void*, const void*, size_t*);
R r; W w; void* line;
API const int64_t kCFTypeArrayCallBacks = 7;
API void CFRelease(void*) {}
API void* CFArrayCreateMutable(void*, long, void*) { return &line; }
API void CFArrayAppendValue(void*, void*) {}
API long CFArrayGetCount(void*) { return 0; }
API void* CFArrayGetValueAtIndex(void*, long) { return 0; }
API void* CFStringCreateWithCString(void*, const char*, int) { return &line; }
API int CFStringGetCString(void*, char*, long, int) { return 0; }
API void* CFDataCreate(void*, void*, long) { return &line; }
API void* SecCertificateCreateWithData(void*, void*) { return 0; }
API int SecTrustSetAnchorCertificates(void*, void*) { return 0; }
API int SecTrustSetAnchorCertificatesOnly(void*, int) { return 0; }
API bool SecTrustEvaluateWithError(void*, void*) { return true; }
API void* SSLCreateContext(void*, int, int) { return &r; }
API int SSLSetIOFuncs(void*, R a, W b) { r = a; w = b; return 0; }
API int SSLSetConnection(void*, void* l) { line = l; return 0; }
API int SSLSetPeerDomainName(void*, void*, size_t) { return 0; }
API int SSLSetProtocolVersionMin(void*, int) { return 0; }
API int SSLSetSessionOption(void*, int, int) { return 0; }
API int SSLSetALPNProtocols(void*, void*) { return 0; }
API int SSLCopyALPNProtocols(void*, void**) { return 0; }
API int SSLCopyPeerTrust(void*, void**) { return -1; }
API int SSLHandshake(void*) { return 0; }
API int SSLWrite(void*, const void* p, size_t n, size_t* done) { *done = n; return w(line, p, &n); }
API int SSLRead(void*, void* to, size_t n, size_t* got) { *got = n; return r(line, to, got); }
int main() {
    std::string error; auto c = createTlsClient({}, "localhost", {"h2"}, &error);
    static uint8_t data[8000];
    for (int size : {0, 200, 8000}) { double best = 1e9;
        for (int t = 0; t < 30; ++t) { auto a = std::chrono::steady_clock::now(); std::string o, p;
            for (int i = 0; i < 2000; ++i) { if (size) c->putCipher(data, size), c->writePlain(data, size); c->step(); c->takeCipher(o); c->readPlain(p); if (p.size() > 1000000) o.clear(), p.clear(); }
            best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / 2000); }
        std::printf("%d: %.0f ns\n", size, best); }
}
