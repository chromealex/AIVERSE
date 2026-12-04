// HTTP(S) fetcher for the web build: the browser's fetch() through emscripten_fetch (no threads:
// callbacks arrive on the main loop). The chunk lands in the in-memory file system; persistence
// across sessions comes from the browser's HTTP cache.
#include <emscripten/fetch.h>
#include <emscripten.h>
#include <cstdint>
#include <limits>

#include <cstdio>
#include <string>

#include <memory>
#include <vector>

#include "../Chunks.h"
#include "HttpRequest.h"

namespace aiverse::pack {

namespace {
class WebDownload final : public Download {
public:
    std::string dest, err;
    bool finished = false, good = false;
    uint64_t got = 0;
    bool done() const override { return finished; }
    bool ok() const override { return good; }
    uint64_t bytes() const override { return got; }
    std::string error() const override { return err; }
    ~WebDownload() override { if (fetch && !finished) emscripten_fetch_close(fetch); }
    emscripten_fetch_t* fetch = nullptr;
};

void onSuccess(emscripten_fetch_t* f) {
    auto* d = static_cast<WebDownload*>(f->userData);
    std::FILE* out = std::fopen(d->dest.c_str(), "wb");
    d->good = out && std::fwrite(f->data, 1, size_t(f->numBytes), out) == size_t(f->numBytes);
    if (out) std::fclose(out);
    if (!d->good) d->err = "cannot write " + d->dest;
    d->got = f->numBytes;
    d->finished = true;
    d->fetch = nullptr;
    emscripten_fetch_close(f);
}
void onError(emscripten_fetch_t* f) {
    auto* d = static_cast<WebDownload*>(f->userData);
    d->err = "HTTP " + std::to_string(f->status);
    d->finished = true;
    d->fetch = nullptr;
    emscripten_fetch_close(f);
}
void onProgress(emscripten_fetch_t* f) { static_cast<WebDownload*>(f->userData)->got = f->dataOffset + f->numBytes; }
} // namespace

std::unique_ptr<Download> fetchHttp(const std::string& url, const std::string& destPath, std::string&) {
    auto d = std::make_unique<WebDownload>();
    d->dest = destPath;
    emscripten_fetch_attr_t a;
    emscripten_fetch_attr_init(&a);
    std::snprintf(a.requestMethod, sizeof a.requestMethod, "GET");
    a.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    a.onsuccess = onSuccess;
    a.onerror = onError;
    a.onprogress = onProgress;
    a.userData = d.get();
    d->fetch = emscripten_fetch(&a, url.c_str());
    return d;
}

void setAndroidJavaVm(void*) {}

} // namespace aiverse::pack

// Constrained requests use the browser's streaming Fetch API. Emscripten's
// original fetch wrapper cannot guarantee redirect:error or a pre-allocation
// byte limit. Copy every WASM-backed input synchronously before awaiting.
EM_JS(void, aiverseBoundedWebRequest, (uintptr_t opaque,const char* url,const char* method,
        const char* const* headers,const char* body,unsigned bodySize,unsigned limit,
        unsigned timeoutMs,int refuseRedirect), {
    const complete=(status, bytes, timedOut, headerText)=>{
        let ptr=0, hp=0;
        try {
            if(bytes && bytes.length) {
                ptr=_malloc(bytes.length);
                if(!ptr)throw new Error("allocation");
                HEAPU8.set(bytes,ptr);
            }
            if(headerText) {
                const n=lengthBytesUTF8(headerText)+1;
                hp=_malloc(n);
                if(!hp)throw new Error("allocation");
                stringToUTF8(headerText,hp,n);
            }
        } catch(e) {
            if(ptr)_free(ptr);
            if(hp)_free(hp);
            ptr=0;hp=0;status=0;bytes=null;
        }
        try {
            _aiverseWebHttpComplete(opaque,status,ptr,bytes?bytes.length:0,timedOut?1:0,hp);
        } finally {
            if(ptr)_free(ptr);
            if(hp)_free(hp);
        }
    };
    (async()=>{
        const controller=new AbortController();
        let timedOut=false;
        const timer=setTimeout(()=>{timedOut=true;controller.abort();},timeoutMs);
        let reader=null, status=0, bytes=null, headerText="";
        try {
            const target=UTF8ToString(url), verb=UTF8ToString(method), h=new Headers();
            for(let i=0;;i+=2) {
                const key=HEAPU32[(headers>>2)+i];
                if(!key)break;
                h.append(UTF8ToString(key),UTF8ToString(HEAPU32[(headers>>2)+i+1]));
            }
            const data=bodySize?HEAPU8.slice(body,body+bodySize):undefined;
            const response=await fetch(target,{method:verb,headers:h,body:data,
                signal:controller.signal,redirect:refuseRedirect?"error":"follow",
                credentials:"omit",cache:"no-store"});
            const length=response.headers.get("content-length");
            if(limit && length!==null && Number(length)>limit)throw new Error("limit");
            if(!response.body) {
                if(verb!=="HEAD" && response.status!==204 && response.status!==304)
                    throw new Error("stream unavailable");
                bytes=new Uint8Array(0);
            } else {
                reader=response.body.getReader();
                const chunks=[];
                let total=0;
                for(;;) {
                    const value=await reader.read();
                    if(value.done)break;
                    const chunk=value.value;
                    if(!chunk || (limit && chunk.byteLength>limit-total))
                        throw new Error("limit");
                    total+=chunk.byteLength;
                    chunks.push(chunk);
                }
                bytes=new Uint8Array(total);
                let at=0;
                for(const chunk of chunks){bytes.set(chunk,at);at+=chunk.byteLength;}
            }
            status=response.status;
            response.headers.forEach((v,k)=>{headerText+=k+": "+v+"\\r\\n";});
        } catch(e) {
            if(reader){try{await reader.cancel();}catch(_){}}
            controller.abort();status=0;bytes=null;headerText="";
        } finally {clearTimeout(timer);}
        complete(status,bytes,timedOut,headerText);
    })();
});

namespace aiverse::pack {

namespace {
struct BoundedWebCall { std::function<void(HttpReply)> done; };
}
extern "C" EMSCRIPTEN_KEEPALIVE void aiverseWebHttpComplete(uintptr_t opaque,int status,
        const char* bytes,unsigned size,int timedOut,const char* headers) {
    std::unique_ptr<BoundedWebCall> call(reinterpret_cast<BoundedWebCall*>(opaque));
    HttpReply r;r.status=status;r.timeout=timedOut!=0;
    try {
        if(status && bytes && size)r.body.assign(bytes,size);
        if(status && headers)parseHeaderBlock(headers,r.headers);
        if(!status)r.error="constrained browser request refused or unavailable";
    }catch(...){r=HttpReply{};r.error="response allocation failed";}
    call->done(std::move(r));
}
namespace {
struct WebCall {
    std::function<void(HttpReply)> done;
    std::vector<std::string> headerStore;
    std::vector<const char*> headerPtrs;
    std::string body;
};
void finishCall(emscripten_fetch_t* f, bool ok) {
    std::unique_ptr<WebCall> c(static_cast<WebCall*>(f->userData));
    HttpReply r;
    r.status = int(f->status);
    if (r.status == 0) { r.error = ok ? "no response" : "network error (CORS, offline or timeout)"; r.timeout = !ok && f->readyState == 4 && f->status == 0; }
    if (f->data && f->numBytes) r.body.assign(f->data, size_t(f->numBytes));
    const size_t hl = emscripten_fetch_get_response_headers_length(f);
    if (hl) {
        std::string raw(hl + 1, '\0');
        emscripten_fetch_get_response_headers(f, raw.data(), raw.size());
        raw.resize(hl);
        parseHeaderBlock(raw, r.headers);
    }
    emscripten_fetch_close(f);
    c->done(std::move(r));
}
void callOk(emscripten_fetch_t* f) { finishCall(f, true); }
void callErr(emscripten_fetch_t* f) { finishCall(f, f->status != 0); }   // HTTP errors still carry a status
} // namespace

bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    if(call.forbidRedirects || call.maxReplyBytes) {
        if(!call.maxReplyBytes || call.maxReplyBytes>std::numeric_limits<unsigned>::max() ||
           call.body.size()>std::numeric_limits<unsigned>::max())return false;
        std::vector<const char*> headers;
        for(const auto& [k,v]:call.headers){headers.push_back(k.c_str());headers.push_back(v.c_str());}
        headers.push_back(nullptr);
        auto state=std::make_unique<BoundedWebCall>();state->done=std::move(done);
        aiverseBoundedWebRequest(reinterpret_cast<uintptr_t>(state.release()),call.url.c_str(),
            call.method.c_str(),headers.data(),call.body.data(),unsigned(call.body.size()),
            unsigned(call.maxReplyBytes),call.timeoutMs,call.forbidRedirects?1:0);
        return true;
    }
    auto c = std::make_unique<WebCall>();
    c->done = std::move(done);
    c->body = call.body;
    for (auto& [k, v] : call.headers) { c->headerStore.push_back(k); c->headerStore.push_back(v); }
    for (auto& s : c->headerStore) c->headerPtrs.push_back(s.c_str());
    c->headerPtrs.push_back(nullptr);
    emscripten_fetch_attr_t a;
    emscripten_fetch_attr_init(&a);
    std::snprintf(a.requestMethod, sizeof a.requestMethod, "%s", call.method.c_str());
    a.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    a.requestHeaders = c->headerPtrs.data();
    if (!c->body.empty()) { a.requestData = c->body.data(); a.requestDataSize = c->body.size(); }
    a.timeoutMSecs = call.timeoutMs;
    a.onsuccess = callOk;
    a.onerror = callErr;
    a.userData = c.release();
    emscripten_fetch(&a, call.url.c_str());
    return true;
}

} // namespace aiverse::pack
