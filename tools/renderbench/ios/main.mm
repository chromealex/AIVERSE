// Device verification host. Transfer recipe files into Documents and pass the
// normal renderbench arguments relative to that directory through devicectl.
#import <Foundation/Foundation.h>
#include "apps/renderbench/Bench.h"
#include <cstdlib>
#import <UIKit/UIKit.h>

int aiverseMain(int argc, char** argv) {
    @autoreleasepool {
        NSURL* directory = [[[NSFileManager defaultManager]
            URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask] firstObject];
        std::filesystem::current_path(directory.fileSystemRepresentation);
        try {
            aiverse::bench::Bench bench(aiverse::bench::Options::parse(argc, argv));
            bench.ownsFrame = false;
            aiverse::platform::AppConfig config;
            config.title = "AIVERSE Device Bench";
            config.width = bench.width;
            config.height = bench.height;
            aiverse::platform::AppCallbacks callbacks;
            callbacks.init = [&](auto& device) {
                const CGRect pixels = UIScreen.mainScreen.nativeBounds;
                bench.report.set("panelWidth", aiverse::Json::number(int64_t(pixels.size.width)));
                bench.report.set("panelHeight", aiverse::Json::number(int64_t(pixels.size.height)));
                bench.report.set("drawableWidth", aiverse::Json::number(int64_t(aiverse::platform::framebufferWidth())));
                bench.report.set("drawableHeight", aiverse::Json::number(int64_t(aiverse::platform::framebufferHeight())));
                bench.drawableCaptureWidth = aiverse::platform::framebufferWidth();
                bench.drawableCaptureHeight = aiverse::platform::framebufferHeight();
                bench.init(device);
            };
            using Clock = std::chrono::steady_clock;
            auto lastSubmission = Clock::time_point{};
            callbacks.frame = [&](auto& device, double) {
                const size_t count = bench.rows.size();
                const auto now = Clock::now();
                bench.draw(device);
                if (bench.rows.size() > count) {
                    if (lastSubmission != Clock::time_point{}) {
                        const double interval = std::chrono::duration<double, std::milli>(now-lastSubmission).count();
                        bench.rows.at(count).set("submissionIntervalMs", aiverse::Json::number(interval));
                    }
                    lastSubmission = now;
                }
            };
            callbacks.afterFrame = [&](auto& device) {
                if (bench.done) {
                    bench.shutdown(device);
                    std::exit(bench.failed ? 1 : 0);
                }
            };
            aiverse::platform::run(config, callbacks);
            return 0;
        } catch (const std::exception& e) {
            std::fprintf(stderr, "%s\n", e.what());
            return 1;
        }
    }
}
