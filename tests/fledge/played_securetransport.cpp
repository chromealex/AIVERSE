// Secure Transport and what it needs of CoreFoundation and Security, played with the OpenSSL of this computer for tests/fledge/apple_tls.cpp: real
// handshakes, and errors where the test asks for them. The declarations here are those of Apple and of OpenSSL, without their headers.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <dlfcn.h>
#include <string>
#include <vector>

#define API extern "C" __attribute__((visibility("default")))

namespace {

struct Thing {
    int count = 1;
    std::string bytes; // a text or a piece of data
    std::vector<Thing*> items;
    void* cert = nullptr; // X509
    // a connection
    void *setup = nullptr, *link = nullptr, *in = nullptr, *out = nullptr;
    int (*read)(void*, void*, size_t*) = nullptr;
    int (*write)(void*, const void*, size_t*) = nullptr;
    void* line = nullptr;
    std::string host;
    bool stops = false, asked = false, oldAllowed = true;
    // a trust
    Thing* anchors = nullptr;
    bool onlyAnchors = true;
};

int g_living, g_which, g_at, g_code;

template <class F> F find(const char* name) {
    static void* const library = [] {
        for (const char* n : {"libssl.so.3", "libssl.so.1.1", "libssl.so"})
            if (void* l = dlopen(n, RTLD_NOW)) return l;
        return static_cast<void*>(nullptr);
    }();
    return library ? reinterpret_cast<F>(dlsym(library, name)) : nullptr;
}
#define SSL(result, name, ...) (find<result (*)(...)>(#name)(__VA_ARGS__))

Thing* thing() {
    ++g_living;
    return new Thing;
}
void drop(Thing* t) {
    if (!t || --t->count > 0) return;
    for (Thing* i : t->items) drop(i);
    drop(t->anchors);
    if (t->cert) SSL(void, X509_free, t->cert);
    if (t->link) SSL(void, SSL_free, t->link);
    if (t->setup) SSL(void, SSL_CTX_free, t->setup);
    --g_living;
    delete t;
}
// the error that the test wants of this call, 0 for none
int wanted(int which) { return which == g_which && --g_at == 0 ? g_code : 0; }

void pull(Thing* c) { // as the real one: a head of five bytes, then the rest of the record
    char room[3000];
    for (size_t want = 5;; want = sizeof room) {
        size_t n = want;
        const int status = c->read(c->line, room, &n);
        if (n) SSL(int, BIO_write, c->in, room, int(n));
        if (status) return;
    }
}
void push(Thing* c) {
    char room[4000];
    for (int n; (n = SSL(int, BIO_read, c->out, room, int(sizeof room))) > 0;) {
        size_t size = size_t(n);
        c->write(c->line, room, &size);
    }
}
int status(Thing* c, int result) {
    const int e = SSL(int, SSL_get_error, c->link, result);
    SSL(void, ERR_clear_error, );
    return e == 2 ? -9803 : e == 6 ? -9805 : -9824;
}
bool trusted(Thing* c, Thing* anchors) {
    void* store = SSL(void*, X509_STORE_new, );
    if (anchors)
        for (Thing* a : anchors->items) SSL(int, X509_STORE_add_cert, store, a->cert);
    void* check = SSL(void*, X509_STORE_CTX_new, );
    void* cert = SSL(void*, SSL_get1_peer_certificate, c->link);
    SSL(int, X509_STORE_CTX_init, check, store, cert, static_cast<void*>(nullptr));
    SSL(int, X509_VERIFY_PARAM_set1_host, SSL(void*, X509_STORE_CTX_get0_param, check), c->host.c_str(), c->host.size());
    const bool ok = SSL(int, X509_verify_cert, check) == 1;
    SSL(void, X509_STORE_CTX_free, check);
    SSL(void, X509_STORE_free, store);
    SSL(void, X509_free, cert);
    SSL(void, ERR_clear_error, );
    return ok;
}

} // namespace

API const int64_t kCFTypeArrayCallBacks = 7;

// ---- for the test: call number `at` of a function gives `code`
API bool played_tls_here() { return find<void*>("SSL_get1_peer_certificate") != nullptr; }
API void played_tls_fail(int which, int at, int code) {
    g_which = which;
    g_at = at;
    g_code = code;
}
API int played_tls_living() { return g_living; }

// ---- CoreFoundation
API void CFRelease(Thing* t) { drop(t); }
API Thing* CFArrayCreateMutable(void*, long, const int64_t* back) { return back == &kCFTypeArrayCallBacks ? thing() : nullptr; }
API void CFArrayAppendValue(Thing* a, Thing* v) {
    ++v->count;
    a->items.push_back(v);
}
API long CFArrayGetCount(Thing* a) { return long(a->items.size()); }
API Thing* CFArrayGetValueAtIndex(Thing* a, long i) { return a->items[size_t(i)]; }
API Thing* CFStringCreateWithCString(void*, const char* s, uint32_t code) {
    if (code != 0x600) return nullptr;
    Thing* t = thing();
    t->bytes = s;
    return t;
}
API unsigned char CFStringGetCString(Thing* t, char* to, long room, uint32_t code) {
    if (code != 0x600 || long(t->bytes.size()) >= room) return 0;
    std::memcpy(to, t->bytes.c_str(), t->bytes.size() + 1);
    return 1;
}
API Thing* CFDataCreate(void*, const uint8_t* p, long n) {
    Thing* t = thing();
    t->bytes.assign(reinterpret_cast<const char*>(p), size_t(n));
    return t;
}

// ---- Security
API Thing* SecCertificateCreateWithData(void*, Thing* data) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(data->bytes.data());
    void* cert = SSL(void*, d2i_X509, static_cast<void*>(nullptr), &p, long(data->bytes.size()));
    SSL(void, ERR_clear_error, );
    if (!cert) return nullptr;
    Thing* t = thing();
    t->cert = cert;
    return t;
}
API int SecTrustSetAnchorCertificates(Thing* t, Thing* list) {
    drop(t->anchors);
    if (list) ++list->count;
    t->anchors = list;
    return 0;
}
API int SecTrustSetAnchorCertificatesOnly(Thing* t, unsigned char only) {
    t->onlyAnchors = only != 0;
    return 0;
}
API bool SecTrustEvaluateWithError(Thing* t, Thing** error) {
    if (!t->onlyAnchors && trusted(t->items[0], t->anchors)) return true;
    *error = thing();
    return false;
}

// ---- Secure Transport
API Thing* SSLCreateContext(void*, int side, int type) {
    if (wanted(1) || side != 1 || type != 0) return nullptr;
    Thing* c = thing();
    c->setup = SSL(void*, SSL_CTX_new, SSL(void*, TLS_client_method, ));
    SSL(long, SSL_CTX_ctrl, c->setup, 124, 0x303L, static_cast<void*>(nullptr)); // at most TLS 1.2
    c->link = SSL(void*, SSL_new, c->setup);
    c->in = SSL(void*, BIO_new, SSL(void*, BIO_s_mem, ));
    c->out = SSL(void*, BIO_new, SSL(void*, BIO_s_mem, ));
    for (void* b : {c->in, c->out}) SSL(long, BIO_ctrl, b, 130, -1L, static_cast<void*>(nullptr)); // empty means later
    SSL(void, SSL_set_bio, c->link, c->in, c->out);
    SSL(void, SSL_set_connect_state, c->link);
    return c;
}
API int SSLSetIOFuncs(Thing* c, int (*read)(void*, void*, size_t*), int (*write)(void*, const void*, size_t*)) {
    c->read = read;
    c->write = write;
    return 0;
}
API int SSLSetConnection(Thing* c, void* line) {
    c->line = line;
    return 0;
}
API int SSLSetPeerDomainName(Thing* c, const char* name, size_t n) {
    c->host.assign(name, n);
    SSL(long, SSL_ctrl, c->link, 55, 0L, c->host.data());
    return 0;
}
API int SSLSetProtocolVersionMin(Thing* c, int version) {
    c->oldAllowed = version != 8;
    return 0;
}
API int SSLSetSessionOption(Thing* c, int option, unsigned char on) {
    if (option == 0) c->stops = on != 0;
    return 0;
}
API int SSLSetALPNProtocols(Thing* c, Thing* list) {
    std::string wire;
    for (Thing* p : list->items) (wire += char(p->bytes.size())) += p->bytes;
    return SSL(int, SSL_set_alpn_protos, c->link, wire.data(), unsigned(wire.size()));
}
API int SSLCopyALPNProtocols(Thing* c, Thing** list) {
    const char* name = nullptr;
    unsigned n = 0;
    SSL(void, SSL_get0_alpn_selected, c->link, &name, &n);
    if (!n) return 0;
    Thing* t = thing();
    t->bytes.assign(name, n);
    *list = thing();
    (*list)->items.push_back(t);
    return 0;
}
API int SSLCopyPeerTrust(Thing* c, Thing** trust) {
    if (const int e = wanted(5)) return e;
    *trust = thing();
    ++c->count;
    (*trust)->items.push_back(c);
    return 0;
}
API int SSLHandshake(Thing* c) {
    if (c->oldAllowed) return -50;
    if (const int e = wanted(2)) return e;
    pull(c);
    const int done = SSL(int, SSL_do_handshake, c->link);
    const int e = done == 1 ? 0 : status(c, done);
    push(c);
    if (e || c->asked) return e;
    c->asked = true;
    return c->stops ? -9841 : trusted(c, nullptr) ? 0 : -9807;
}
API int SSLWrite(Thing* c, const void* p, size_t n, size_t* done) {
    if (const int e = wanted(3)) return e;
    const int most = int(std::min<size_t>(n, 20000)); // sometimes a part
    const int r = SSL(int, SSL_write, c->link, p, most);
    push(c);
    *done = r > 0 ? size_t(r) : 0;
    return r > 0 ? 0 : status(c, r);
}
API int SSLRead(Thing* c, void* to, size_t n, size_t* got) {
    if (const int e = wanted(4)) return e;
    pull(c);
    while (*got < n) { // as much as there is
        const int r = SSL(int, SSL_read, c->link, static_cast<char*>(to) + *got, int(n - *got));
        if (r <= 0) return status(c, r);
        *got += size_t(r);
    }
    return 0;
}
