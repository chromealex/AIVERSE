// HTTP(S) fetcher for macOS/iOS: NSURLSession data task streamed into the file (resume with Range).
#import <Foundation/Foundation.h>

#include <cstdio>
#include <memory>

#include "HttpRequest.h"
#include "ThreadDownload.h"

// Dedicated ephemeral session for constrained requests. The delegate receives
// decoded body chunks and refuses redirects before credentials can be forwarded.
@interface AiverseBoundedHttpDelegate : NSObject <NSURLSessionDataDelegate> {
@public
    aiverse::pack::HttpReply reply;
    std::function<void(aiverse::pack::HttpReply)> completion;
    std::size_t limit;
    BOOL forbidRedirects;
    BOOL exceeded;
}
@end

@implementation AiverseBoundedHttpDelegate
- (void)URLSession:(NSURLSession*)session task:(NSURLSessionTask*)task
    willPerformHTTPRedirection:(NSHTTPURLResponse*)response
    newRequest:(NSURLRequest*)request completionHandler:(void (^)(NSURLRequest*))handler {
    (void)session;(void)task;(void)response;
    handler(forbidRedirects ? nil : request);
}
- (void)URLSession:(NSURLSession*)session dataTask:(NSURLSessionDataTask*)task
    didReceiveResponse:(NSURLResponse*)response
    completionHandler:(void (^)(NSURLSessionResponseDisposition))handler {
    (void)session;(void)task;
    if(limit && response.expectedContentLength>=0 &&
       uint64_t(response.expectedContentLength)>limit) {
        exceeded=YES;handler(NSURLSessionResponseCancel);return;
    }
    if([response isKindOfClass:[NSHTTPURLResponse class]]) {
        NSHTTPURLResponse* h=(NSHTTPURLResponse*)response;
        reply.status=int(h.statusCode);
        for(id key in h.allHeaderFields) {
            id value=h.allHeaderFields[key];
            const char* k=[[key description] UTF8String];
            const char* v=[[value description] UTF8String];
            if(k&&v)reply.headers.emplace_back(k,v);
        }
    }
    handler(NSURLSessionResponseAllow);
}
- (void)URLSession:(NSURLSession*)session dataTask:(NSURLSessionDataTask*)task
    didReceiveData:(NSData*)data {
    (void)session;
    if(exceeded)return;
    if(limit && (reply.body.size()>limit || data.length>limit-reply.body.size())) {
        exceeded=YES;reply.body.clear();[task cancel];return;
    }
    try {reply.body.append(static_cast<const char*>(data.bytes),data.length);}
    catch(...) {exceeded=YES;reply.body.clear();[task cancel];}
}
- (void)URLSession:(NSURLSession*)session task:(NSURLSessionTask*)task
    didCompleteWithError:(NSError*)error {
    (void)task;
    if(exceeded||error) {
        reply=aiverse::pack::HttpReply{};
        reply.timeout=!exceeded&&error.code==NSURLErrorTimedOut;
        reply.error=exceeded?"response limit exceeded":"request failed";
    }
    auto cb=std::move(completion);
    [session finishTasksAndInvalidate];
    if(cb)cb(std::move(reply));
}
@end

namespace aiverse::pack {

std::unique_ptr<Download> fetchHttp(const std::string& url, const std::string& destPath, std::string& error) {
    NSURL* u = [NSURL URLWithString:[NSString stringWithUTF8String:url.c_str()]];
    if (!u) { error = "bad URL " + url; return nullptr; }
    auto dl = std::make_unique<ThreadDownload>();
    dl->run([u, destPath](ThreadDownload& d) {
        @autoreleasepool {
            uint64_t have = 0;
            if (std::FILE* f = std::fopen(destPath.c_str(), "rb")) { std::fseek(f, 0, SEEK_END); have = uint64_t(std::ftell(f)); std::fclose(f); }
            NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:u cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:60];
            if (have) [req setValue:[NSString stringWithFormat:@"bytes=%llu-", (unsigned long long)have] forHTTPHeaderField:@"Range"];
            dispatch_semaphore_t sem = dispatch_semaphore_create(0);
            __block NSURL* tmp = nil;
            __block NSInteger code = 0;
            __block NSString* err = nil;
            // downloadTask writes to a temp file without holding the chunk in memory.
            NSURLSessionDownloadTask* task = [[NSURLSession sharedSession] downloadTaskWithRequest:req
                completionHandler:^(NSURL* location, NSURLResponse* resp, NSError* e) {
                    if (e) err = e.localizedDescription;
                    code = [resp isKindOfClass:[NSHTTPURLResponse class]] ? ((NSHTTPURLResponse*)resp).statusCode : 0;
                    if (location) {   // must be moved before the handler returns
                        tmp = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:[[NSUUID UUID] UUIDString]]];
                        [[NSFileManager defaultManager] moveItemAtURL:location toURL:tmp error:nil];
                    }
                    dispatch_semaphore_signal(sem);
                }];
            [task resume];
            while (dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, 100 * NSEC_PER_MSEC)) != 0)
                d.bytes_ = have + uint64_t(task.countOfBytesReceived > 0 ? task.countOfBytesReceived : 0);
            if (err) { d.fail(err.UTF8String); return; }
            if (code == 416) { d.succeed(); return; }
            if (code != 200 && code != 206) { d.fail("HTTP " + std::to_string(long(code))); return; }
            if (code == 200) have = 0;
            std::FILE* out = std::fopen(destPath.c_str(), have ? "ab" : "wb");
            std::FILE* in = tmp ? std::fopen(tmp.fileSystemRepresentation, "rb") : nullptr;
            bool ok = out && in;
            char buf[1 << 16];
            for (size_t n; ok && (n = std::fread(buf, 1, sizeof buf, in)) > 0;) ok = std::fwrite(buf, 1, n, out) == n;
            if (in) std::fclose(in);
            if (out) std::fclose(out);
            if (tmp) [[NSFileManager defaultManager] removeItemAtURL:tmp error:nil];
            if (!ok) { d.fail("cannot write " + destPath); return; }
            d.succeed();
        }
    });
    return dl;
}

bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    NSURL* u = [NSURL URLWithString:[NSString stringWithUTF8String:call.url.c_str()]];
    if (!u) {
        HttpReply r;
        r.error = "bad URL " + call.url;
        done(std::move(r));
        return true;
    }
    NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:u cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                   timeoutInterval:double(call.timeoutMs) / 1000.0];
    req.HTTPMethod = [NSString stringWithUTF8String:call.method.c_str()];
    for (auto& [k, v] : call.headers)
        [req setValue:[NSString stringWithUTF8String:v.c_str()] forHTTPHeaderField:[NSString stringWithUTF8String:k.c_str()]];
    if (!call.body.empty()) req.HTTPBody = [NSData dataWithBytes:call.body.data() length:call.body.size()];
    if(call.forbidRedirects || call.maxReplyBytes) {
        AiverseBoundedHttpDelegate* delegate=[AiverseBoundedHttpDelegate new];
        delegate->completion=std::move(done);
        delegate->limit=call.maxReplyBytes;
        delegate->forbidRedirects=call.forbidRedirects;
        delegate->exceeded=NO;
        NSURLSessionConfiguration* config=[NSURLSessionConfiguration ephemeralSessionConfiguration];
        config.HTTPShouldSetCookies=NO;
        config.URLCredentialStorage=nil;
        config.URLCache=nil;
        config.timeoutIntervalForResource=double(call.timeoutMs)/1000.0;
        NSURLSession* session=[NSURLSession sessionWithConfiguration:config delegate:delegate delegateQueue:nil];
        [[session dataTaskWithRequest:req] resume];
        return true;
    }
    auto cb = std::make_shared<std::function<void(HttpReply)>>(std::move(done));
    NSURLSessionDataTask* task = [[NSURLSession sharedSession] dataTaskWithRequest:req
        completionHandler:^(NSData* data, NSURLResponse* resp, NSError* e) {
            HttpReply r;
            if (e) {
                r.timeout = e.code == NSURLErrorTimedOut;
                r.error = e.localizedDescription.UTF8String ? e.localizedDescription.UTF8String : "request failed";
            } else if ([resp isKindOfClass:[NSHTTPURLResponse class]]) {
                NSHTTPURLResponse* h = (NSHTTPURLResponse*)resp;
                r.status = int(h.statusCode);
                for (id key in h.allHeaderFields) {
                    id value = h.allHeaderFields[key];
                    r.headers.push_back({[[key description] UTF8String], [[value description] UTF8String]});
                }
                if (data) r.body.assign(static_cast<const char*>(data.bytes), data.length);
            }
            (*cb)(std::move(r));
        }];
    [task resume];
    return true;
}

void setAndroidJavaVm(void*) {}

} // namespace aiverse::pack
