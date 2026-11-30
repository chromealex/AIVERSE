#pragma once
#include "../../platform/Platform.h"
#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include <CommonCrypto/CommonDigest.h>
#include <cstdlib>
#include <cctype>
#include <cstdio>
#include <atomic>
#include <memory>
#include <cstdio>
#include <map>
#include <string>
#include <mutex>
#include <dispatch/dispatch.h>

namespace aiverse::gfx {
// Build-time capture and packaged Metal IR / GPU binaries. No render-thread pool mutation here.
class MetalShaderAssets {
    id<MTLDevice> device_;
    id<MTLBinaryArchive> archive_;
    std::map<std::string,id<MTLLibrary>> libraries_;
    std::string capture_, archiveOutput_;
    bool enabled_=true, strict_=false;
    size_t hits_=0, misses_=0, pipelines_=0;
    std::shared_ptr<std::atomic<size_t>> failures_=std::make_shared<std::atomic<size_t>>(0);
    static NSString* ns(const std::string& s) { return [NSString stringWithUTF8String:s.c_str()]; }
    // Packaged artifacts: engine/metal/<name> through the content reader, or AIVERSE_METAL_LIBRARIES=<dir>
    // (<dir>/<name>; a host whose content root changes between loading and frames, e.g. renderbench's scene).
    static bool readArtifact(const std::string& name,std::string& bytes) {
        if(const char* dir=std::getenv("AIVERSE_METAL_LIBRARIES");dir&&*dir) {
            if(FILE* f=std::fopen((std::string(dir)+"/"+name).c_str(),"rb")) {
                std::fseek(f,0,SEEK_END);const long n=std::ftell(f);std::fseek(f,0,SEEK_SET);
                bytes.resize(n>0?size_t(n):0);const bool ok=n>0&&std::fread(bytes.data(),1,bytes.size(),f)==bytes.size();
                std::fclose(f);if(ok)return true;
            }
        }
        return platform::readContentFile("engine/metal/"+name,bytes);
    }
public:
    [[noreturn]] static void requiredFailure(const char* message) {
        std::fprintf(stderr,"[metal-assets] required artifact failed: %s\n",message);
        std::fflush(stderr);
        std::_Exit(3); // build verification only: never render a partly invalid pipeline set
    }
    static std::string digest(const std::string& bytes) {
        unsigned char hash[CC_SHA256_DIGEST_LENGTH];
        CC_SHA256(bytes.data(),CC_LONG(bytes.size()),hash);
        std::string key; key.reserve(64);
        for(auto c:hash){key+="0123456789abcdef"[c>>4];key+="0123456789abcdef"[c&15];}
        return key;
    }
    explicit MetalShaderAssets(id<MTLDevice> device):device_(device) {
        if(auto* p=std::getenv("AIVERSE_METAL_SOURCE_CAPTURE"))capture_=p;
        if(auto* p=std::getenv("AIVERSE_METAL_ARCHIVE_CAPTURE"))archiveOutput_=p;
        if(auto* p=std::getenv("AIVERSE_METAL_PRECOMPILED"))enabled_=std::string(p)!="off";
        strict_=std::getenv("AIVERSE_METAL_REQUIRE_PRECOMPILED")!=nullptr;
        if(@available(macOS 11.0,iOS 14.0,*)) {
            MTLBinaryArchiveDescriptor* desc=[MTLBinaryArchiveDescriptor new];
            bool load=!archiveOutput_.empty();
            if(!load && enabled_) {
                std::string bytes;
                if(readArtifact("pipelines.metallib",bytes)) {
                    // Archive API requires a native URL; content may come from a resource pack.
                    NSString* path=[NSTemporaryDirectory() stringByAppendingPathComponent:ns("aiverse-metal-"+digest(bytes)+".metallib")];
                    if(![[NSFileManager defaultManager] fileExistsAtPath:path])
                        [[NSData dataWithBytes:bytes.data() length:bytes.size()] writeToFile:path atomically:YES];
                    desc.url=[NSURL fileURLWithPath:path];load=true;
                }
            }
            if(load) {
                NSError* error=nil;archive_=[device_ newBinaryArchiveWithDescriptor:desc error:&error];
                if(!archive_)std::fprintf(stderr,"[metal-assets] archive unavailable: %s\n",error.localizedDescription.UTF8String);
            }
        }
        if(strict_ && !archive_) requiredFailure("pipeline archive missing or incompatible");
        if(!archive_ && archiveOutput_.empty() && !strict_)openRuntimeCache();
    }
    // ---- Runtime pipeline cache (no packaged pipelines.metallib, opt-in AIVERSE_METAL_SHADER_CACHE=<dir>): a
    // per-device / per-OS binary archive in that directory. Every render pipeline
    // is created with it attached (a hit skips the GPU back-end compile); pipelines are added to it on a
    // background queue AFTER the frame thread created them (first launch pays nothing extra on its thread),
    // and the archive is written when that queue goes idle and at shutdown. An unreadable / incompatible
    // archive (new OS, driver) is replaced by an empty one.
    std::string runtimeCachePath_;
    dispatch_queue_t cacheQueue_=nullptr;
    std::shared_ptr<std::atomic<int>> cachePending_=std::make_shared<std::atomic<int>>(0);
    std::shared_ptr<std::atomic<int>> cacheAdded_=std::make_shared<std::atomic<int>>(0);
    std::shared_ptr<std::mutex> cacheWrite_=std::make_shared<std::mutex>();
    bool runtimeCacheLoaded_=false;
    void openRuntimeCache() {
        if(@available(macOS 11.0,iOS 14.0,*)) {
            std::string dir;
            // Opt-in (AIVERSE_METAL_SHADER_CACHE=<dir>): on the queue Mac (macOS 15.6, M3 Ultra) serializing the archive
            // fails ("missing 'vertex' stage in pipeline no. N") and the background additions compete with the
            // startup compiles; packaged libraries (museum_prepare.py) are the default path.
            if(const char* e=std::getenv("AIVERSE_METAL_SHADER_CACHE")){if(std::string(e)=="off")return;dir=e;}
            if(dir.empty())return;
            [[NSFileManager defaultManager] createDirectoryAtPath:ns(dir) withIntermediateDirectories:YES attributes:nil error:nil];
            std::string tag=std::string(device_.name.UTF8String)+"-"+std::string([NSProcessInfo processInfo].operatingSystemVersionString.UTF8String);
            for(auto& c:tag)if(!std::isalnum(static_cast<unsigned char>(c)))c='_';
            runtimeCachePath_=dir+"/pipelines-"+tag+".binarchive";
            NSError* error=nil;
            MTLBinaryArchiveDescriptor* desc=[MTLBinaryArchiveDescriptor new];
            if([[NSFileManager defaultManager] fileExistsAtPath:ns(runtimeCachePath_)]) {
                desc.url=[NSURL fileURLWithPath:ns(runtimeCachePath_)];
                archive_=[device_ newBinaryArchiveWithDescriptor:desc error:&error];
                runtimeCacheLoaded_=archive_!=nil;
                if(!archive_){std::fprintf(stderr,"[metal-assets] runtime pipeline cache unreadable, rebuilt: %s\n",error.localizedDescription.UTF8String);
                    [[NSFileManager defaultManager] removeItemAtPath:ns(runtimeCachePath_) error:nil];}
            }
            if(!archive_){desc.url=nil;error=nil;archive_=[device_ newBinaryArchiveWithDescriptor:desc error:&error];}
            if(!archive_){runtimeCachePath_.clear();return;}
            cacheQueue_=dispatch_queue_create("aiverse.metal.pipeline-cache",dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL,QOS_CLASS_UTILITY,0));
            std::fprintf(stderr,"[metal-assets] runtime pipeline cache %s: %s\n",runtimeCacheLoaded_?"loaded":"new",runtimeCachePath_.c_str());
        }
    }
    static void writeRuntimeCache(id<MTLBinaryArchive> archive,const std::string& path,std::mutex& lock) {
        if(@available(macOS 11.0,iOS 14.0,*)) {
            std::lock_guard<std::mutex> guard(lock);
            const std::string tmp=path+".tmp";
            NSError* error=nil;
            if(![archive serializeToURL:[NSURL fileURLWithPath:ns(tmp)] error:&error]) {
                static std::atomic<int> reported{0};   // once per process: every later write fails the same way
                if(reported.fetch_add(1)==0)std::fprintf(stderr,"[metal-assets] runtime pipeline cache write failed: %s\n",error.localizedDescription.UTF8String);
                return;
            }
            std::rename(tmp.c_str(),path.c_str());
        }
    }
    // After the caller created the pipeline from `desc`: record it in the runtime cache in the background.
    void remember(MTLRenderPipelineDescriptor* desc) {
        // A descriptor without a vertex function makes the whole archive fail to serialize ("missing 'vertex'
        // stage in pipeline no. N", queue Mac 2026-11-30): such pipelines are not cached.
        if(!cacheQueue_||!desc||!desc.vertexFunction||!desc.fragmentFunction||desc.supportIndirectCommandBuffers)return;   // also depth-only / ICB
        if(@available(macOS 11.0,iOS 14.0,*)) {
            MTLRenderPipelineDescriptor* copy=[desc copy];
            copy.binaryArchives=nil;
            id<MTLBinaryArchive> archive=archive_;const std::string path=runtimeCachePath_;
            auto pending=cachePending_;auto added=cacheAdded_;auto lock=cacheWrite_;
            pending->fetch_add(1);
            dispatch_async(cacheQueue_,^{
                NSError* error=nil;
                if([archive addRenderPipelineFunctionsWithDescriptor:copy error:&error])added->fetch_add(1);
                if(pending->fetch_sub(1)==1 && added->exchange(0)>0)writeRuntimeCache(archive,path,*lock);
            });
        }
    }
    ~MetalShaderAssets() {
        if(cacheQueue_) {   // finish the background additions (bounded wait), then write once more
            dispatch_semaphore_t done=dispatch_semaphore_create(0);
            dispatch_async(cacheQueue_,^{dispatch_semaphore_signal(done);});
            dispatch_semaphore_wait(done,dispatch_time(DISPATCH_TIME_NOW,int64_t(10)*NSEC_PER_SEC));
            if(cacheAdded_->exchange(0)>0)writeRuntimeCache(archive_,runtimeCachePath_,*cacheWrite_);
        }
        if(@available(macOS 11.0,iOS 14.0,*)) if(archive_ && !archiveOutput_.empty()) {
            NSError* error=nil;
            if(![archive_ serializeToURL:[NSURL fileURLWithPath:ns(archiveOutput_)] error:&error])
                std::fprintf(stderr,"[metal-assets] archive export failed: %s\n",error.localizedDescription.UTF8String);
        }
        std::fprintf(stderr,"[metal-assets] libraries=%zu sourceMisses=%zu pipelines=%zu pipelineFailures=%zu archive=%d strict=%d runtimeCache=%s\n",hits_,misses_,pipelines_,failures_->load(),archive_?1:0,strict_?1:0,
                     runtimeCachePath_.empty()?"off":runtimeCacheLoaded_?"loaded":"new");
    }
    auto failureCounter() const { return failures_; }
    bool strict() const { return strict_; }
    MTLPipelineOption options() const { return strict_ && archiveOutput_.empty() ? MTLPipelineOptionFailOnBinaryArchiveMiss : MTLPipelineOptionNone; }
    id<MTLLibrary> library(const std::string& source) {
        const auto key=digest(source);
        if(!capture_.empty()) {
            const auto path=capture_+"/"+key+".metal";
            [[NSData dataWithBytes:source.data() length:source.size()] writeToFile:ns(path) atomically:YES];
        }
        auto found=libraries_.find(key);if(found!=libraries_.end())return found->second;
        id<MTLLibrary> library=nil;
        std::string bytes;
        if(enabled_ && readArtifact(key+".metallib",bytes)) {
            // DEFAULT copies the bytes; the content reader's buffer can be released afterwards.
            dispatch_data_t data=dispatch_data_create(bytes.data(),bytes.size(),nullptr,DISPATCH_DATA_DESTRUCTOR_DEFAULT);
            NSError* error=nil;library=[device_ newLibraryWithData:data error:&error];
            if(!library)std::fprintf(stderr,"[metal-assets] invalid library %s: %s\n",key.c_str(),error.localizedDescription.UTF8String);
        }
        if(library)++hits_;
        else {++misses_;if(strict_)std::fprintf(stderr,"[metal-assets] required library missing: %s\n",key.c_str());}
        if(!library && strict_)requiredFailure("shader library missing or invalid");
        libraries_[key]=library;return library;
    }
    void prepare(MTLRenderPipelineDescriptor* desc) {
        ++pipelines_;
        if(@available(macOS 11.0,iOS 14.0,*)) if(archive_) {
            if(!archiveOutput_.empty()) {
                NSError* error=nil;
                if(![archive_ addRenderPipelineFunctionsWithDescriptor:desc error:&error])
                    std::fprintf(stderr,"[metal-assets] archive capture failed: %s\n",error.localizedDescription.UTF8String);
            }
            desc.binaryArchives=@[archive_];
        }
    }
};
}
