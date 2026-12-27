// Device verification host. Transfer recipe files into Documents and pass the
// normal renderbench arguments relative to that directory through devicectl.
#import <Foundation/Foundation.h>
#include "apps/renderbench/Bench.h"
#include <cstdlib>
#import <UIKit/UIKit.h>

int nemiMain(int argc, char** argv) {
    @autoreleasepool {
        NSURL* directory = [[[NSFileManager defaultManager]
            URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask] firstObject];
        std::filesystem::current_path(directory.fileSystemRepresentation);
        try {
            nemi::bench::Bench bench(nemi::bench::Options::parse(argc, argv));
            bench.ownsFrame = false;
            nemi::platform::AppConfig config;
            config.title = "Nemi Device Bench";
            config.width = bench.width;
            config.height = bench.height;
            nemi::platform::AppCallbacks callbacks;
            callbacks.init = [&](auto& device) {
                const CGRect pixels = UIScreen.mainScreen.nativeBounds;
                bench.report.set("panelWidth", nemi::Json::number(int64_t(pixels.size.width)));
                bench.report.set("panelHeight", nemi::Json::number(int64_t(pixels.size.height)));
                bench.report.set("drawableWidth", nemi::Json::number(int64_t(nemi::platform::framebufferWidth())));
                bench.report.set("drawableHeight", nemi::Json::number(int64_t(nemi::platform::framebufferHeight())));
                bench.drawableCaptureWidth = nemi::platform::framebufferWidth();
                bench.drawableCaptureHeight = nemi::platform::framebufferHeight();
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
                        bench.rows.at(count).set("submissionIntervalMs", nemi::Json::number(interval));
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
            nemi::platform::run(config, callbacks);
            return 0;
        } catch (const std::exception& e) {
            std::fprintf(stderr, "%s\n", e.what());
            return 1;
        }
    }
}
