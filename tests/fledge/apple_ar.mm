// Augmented reality of iOS (engine/platform/apple/fledge/apple/ar.fdg) on a Mac: this test plays ARKit with random frames, and what the engine gets
// from them and asks for is the same as with the Objective-C++ of before 6.0.0 (played_arkit.h). `--print` shows it, `--time` measures a frame.
#include "engine/xr/ArNativeBackend.h"
#if __has_include("engine/platform/apple/fledge/generated/nemi_apple_fdg.h")
#include "engine/platform/apple/fledge/generated/nemi_apple_fdg.h"
#endif
#include "tests/fledge/played_arkit.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>

using namespace nemi::xr;

namespace {
std::mt19937 g_random(7);
std::string g_said;
int g_seen = 0;      // which kinds of depth the device has: 0 none, 1 raw, 2 smooth
int g_alive = 0;     // frames
__weak ARSession* g_session;
UIWindowScene* g_scene;

float any(float a, float b) { return a + (b - a) * float(g_random() >> 8) / float(1 << 24); }
int pick(int n) { return int(g_random() % unsigned(n)); }

template <class... T>
void say(const char* form, T... a) {
    char line[400];
    std::snprintf(line, sizeof line, form, a...);
    g_said += line;
    g_said += '\n';
}
std::string text(const simd_float4x4& m) {
    std::string s;
    char one[24];
    for (int i = 0; i < 16; ++i) std::snprintf(one, sizeof one, " %.6g", double(m.columns[i / 4][i % 4])), s += one;
    return s;
}
simd_float4x4 place() {
    simd_quatf q = simd_normalize(simd_quaternion(any(-1, 1), any(-1, 1), any(-1, 1), any(0.1f, 1)));
    simd_float4x4 m = simd_matrix4x4(q);
    m.columns[3] = simd_make_float4(any(-5, 5), any(-2, 2), any(-5, 5), 1);
    return m;
}
CVPixelBufferRef picture(OSType format, int w, int h) {
    CVPixelBufferRef p = nullptr;
    CVPixelBufferCreate(nullptr, size_t(w), size_t(h), format, nullptr, &p);
    CVPixelBufferLockBaseAddress(p, 0);
    const int planes = int(CVPixelBufferGetPlaneCount(p));
    for (int k = 0; k < (planes ? planes : 1); ++k) {
        auto* at = static_cast<uint8_t*>(planes ? CVPixelBufferGetBaseAddressOfPlane(p, size_t(k)) : CVPixelBufferGetBaseAddress(p));
        const size_t line = planes ? CVPixelBufferGetBytesPerRowOfPlane(p, size_t(k)) : CVPixelBufferGetBytesPerRow(p);
        const size_t lines = planes ? CVPixelBufferGetHeightOfPlane(p, size_t(k)) : size_t(h);
        for (size_t i = 0; i < line * lines; ++i) at[i] = uint8_t(g_random());
        if (format == kCVPixelFormatType_DepthFloat32)
            for (size_t y = 0; y < lines; ++y)
                for (int x = 0; x < w; ++x) reinterpret_cast<float*>(at + y * line)[x] = any(0, 6);
    }
    CVPixelBufferUnlockBaseAddress(p, 0);
    return p;
}
} // namespace

@implementation UIScene
@end
@implementation UIWindowScene
@end
@implementation UIApplication
+ (UIApplication*)sharedApplication {
    static UIApplication* one = [UIApplication new];
    return one;
}
@end
@implementation UIScreen
+ (UIScreen*)mainScreen {
    static UIScreen* one = [UIScreen new];
    return one;
}
- (CGRect)bounds { return CGRectMake(0, 0, 393, 852); }
@end
@implementation ARWorldTrackingConfiguration
+ (BOOL)isSupported { return g_seen >= 0; }
+ (BOOL)supportsFrameSemantics:(ARFrameSemantics)s { return s == ARFrameSemanticSceneDepth ? g_seen > 0 : g_seen > 1; }
@end
@implementation ARAnchor {
    NSUUID* _identifier;
}
- (instancetype)initWithTransform:(simd_float4x4)t {
    if ((self = [super init])) _transform = t, _identifier = [NSUUID new];
    return self;
}
- (NSUUID*)identifier { return _identifier; }
@end
@interface TrackedAnchor : ARAnchor <ARTrackable> {
@public
    BOOL tracked;
}
@end
@implementation TrackedAnchor
- (BOOL)isTracked { return tracked; }
@end
@implementation ARPlaneExtent
@end
@implementation ARPlaneGeometry {
@public
    simd_float3 points[100];
    NSUInteger count;
}
- (NSUInteger)boundaryVertexCount { return count; }
- (const simd_float3*)boundaryVertices { return points; }
@end
@implementation ARPlaneAnchor
@end
@implementation ARCamera
- (simd_float4x4)projectionMatrixForOrientation:(UIInterfaceOrientation)o viewportSize:(CGSize)s zNear:(CGFloat)n zFar:(CGFloat)f {
    simd_float4x4 m{};
    m.columns[0][0] = float(1.7 * s.height / s.width) + float(o) * 0.01f;
    m.columns[1][1] = 1.7f;
    m.columns[2][0] = 0.02f * float(o);
    m.columns[2][1] = -0.03f;
    m.columns[2][2] = float((f + n) / (n - f));
    m.columns[2][3] = -1;
    m.columns[3][2] = float(2 * f * n / (n - f));
    return m;
}
@end
@implementation ARLightEstimate
@end
@implementation ARDepthData
- (void)dealloc {
    CVPixelBufferRelease(_depthMap);
    CVPixelBufferRelease(_confidenceMap);
}
@end
@implementation ARFrame
- (instancetype)init {
    ++g_alive;
    return [super init];
}
- (void)dealloc {
    CVPixelBufferRelease(_capturedImage);
    --g_alive;
}
- (CGAffineTransform)displayTransformForOrientation:(UIInterfaceOrientation)o viewportSize:(CGSize)s {
    const double a = 0.3 * double(o), k = s.width / s.height;
    return CGAffineTransformMake(cos(a) * k, sin(a), -sin(a), cos(a) / k, 0.1 * double(o), 0.2);
}
@end
@implementation ARSession {
@public
    NSMutableArray<ARAnchor*>* ours;
}
- (void)runWithConfiguration:(ARWorldTrackingConfiguration*)c options:(ARSessionRunOptions)options {
    g_session = self;
    ours = [NSMutableArray array];
    say("run planes %lu light %d depth %lu options %lu", (unsigned long)c.planeDetection, int(c.lightEstimationEnabled), (unsigned long)c.frameSemantics,
        (unsigned long)options);
}
- (void)pause { say("pause"); }
- (void)addAnchor:(ARAnchor*)anchor {
    say("add%s", text(anchor.transform).c_str());
    [ours addObject:anchor];
}
- (void)removeAnchor:(ARAnchor*)anchor {
    say("remove %d", int([ours indexOfObject:anchor]));
    [ours removeObject:anchor];
}
- (void)dealloc { g_said += "session gone\n"; }
@end

namespace {
ARPlaneAnchor* plane() {
    ARPlaneAnchor* p = [[ARPlaneAnchor alloc] initWithTransform:place()];
    p.alignment = ARPlaneAnchorAlignment(pick(2));
    p.classification = ARPlaneClassification(pick(5));
    p.center = simd_make_float3(any(-1, 1), any(-0.1f, 0.1f), any(-1, 1));
    p.extent = simd_make_float3(9, 9, 9);   // the old way to ask, which new systems do not get
    p.planeExtent = [ARPlaneExtent new];
    p.planeExtent.width = any(0.1f, 4);
    p.planeExtent.height = any(0.1f, 4);
    p.geometry = [ARPlaneGeometry new];
    const int n = pick(9) ? pick(20) : 80;
    p.geometry->count = NSUInteger(n);
    const float way = pick(2) ? 1 : -1;
    for (int i = 0; i < n; ++i) p.geometry->points[i] = simd_make_float3(cosf(way * 6.28f * i / n) * 2, 0, sinf(way * 6.28f * i / n));
    return p;
}

void pose(const char* what, const XrPose& p) {
    say("%s %.6g %.6g %.6g, %.6g %.6g %.6g %.6g, %d", what, p.position.x, p.position.y, p.position.z, p.orientation.x, p.orientation.y, p.orientation.z,
        p.orientation.w, int(p.valid));
}
void way(const ArUvTransform& t) { say(" way %.6g %.6g %.6g %.6g %.6g %.6g", t.a, t.b, t.c, t.d, t.tx, t.ty); }
unsigned long long sum(const void* p, size_t n) {
    unsigned long long h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const unsigned char*>(p)[i]) * 1099511628211ull;
    return h;
}

void show(const ArFrame& f) {
    say("frame %.3f tracking %d", f.time, int(f.tracking));
    pose("camera", f.camera);
    say(" lens %.6g %.6g %.6g %.6g", f.fov.left, f.fov.right, f.fov.up, f.fov.down);
    for (const auto& p : f.planes) {
        say("plane %llu kind %d %d extent %.6g %.6g points %d of %llx", (unsigned long long)p.id, int(p.kind), int(p.tracking), p.extentX, p.extentZ,
            int(p.polygon.size()), sum(p.polygon.data(), p.polygon.size() * sizeof(ArVec2)));
        pose(" at", p.pose);
    }
    for (const auto& a : f.anchors) {
        say("anchor %llu tracking %d", (unsigned long long)a.id, int(a.tracking));
        pose(" at", a.pose);
    }
    say("light %.6g %.6g %.6g %.6g", f.light.intensity, f.light.colour[0], f.light.colour[1], f.light.colour[2]);
}

void images(ArBackend& b) {
    ArCameraImage c;
    ArDepthImage d;
    const bool gave = b.calls->images(*b.native, &c, nullptr), deep = b.calls->images(*b.native, nullptr, &d);
    say("picture %d %d x %d of %llx %llx at %.3f", int(gave), c.width, c.height, sum(c.luma.data(), c.luma.size()), sum(c.chroma.data(), c.chroma.size()), c.time);
    if (gave) way(c.viewToImage);
    say("depth %d", int(deep));
    if (!deep) return;
    say(" %d x %d of %llx, sure %d of %llx at %.3f", d.width, d.height, sum(d.metres.data(), d.metres.size() * 4), int(d.confidence.size()),
        sum(d.confidence.data(), d.confidence.size()), d.time);
    way(d.viewToDepth);
}

ARFrame* fresh(double time, NSMutableArray<ARAnchor*>* planes, NSArray<ARAnchor*>* ours) {
    ARFrame* f = [ARFrame new];
    f.timestamp = time;
    f.camera = [ARCamera new];
    f.camera.transform = place();
    f.camera.trackingState = ARTrackingState(pick(3));
    if (pick(3) == 0) [planes addObject:plane()];
    if (pick(6) == 0 && planes.count) [planes removeObjectAtIndex:NSUInteger(pick(int(planes.count)))];
    NSMutableArray* all = [planes mutableCopy];
    for (ARAnchor* a in ours) {
        a.transform = place();
        [all insertObject:a atIndex:NSUInteger(pick(int(all.count) + 1))];
    }
    f.anchors = all;
    if (pick(4)) {
        f.lightEstimate = [ARLightEstimate new];
        f.lightEstimate.ambientIntensity = any(100, 2000);
        f.lightEstimate.ambientColorTemperature = any(2000, 9000);
    }
    if (pick(5)) f.capturedImage = picture(kCVPixelFormatType_420YpCbCr8BiPlanarFullRange, 2 * (40 + pick(30)), 2 * (20 + pick(30)));
    if (g_seen) {
        ARDepthData* d = [ARDepthData new];
        const int w = 20 + pick(9), h = 12 + pick(9);
        d.depthMap = picture(pick(8) ? kCVPixelFormatType_DepthFloat32 : kCVPixelFormatType_DepthFloat16, w, h);
        if (pick(4)) d.confidenceMap = picture(kCVPixelFormatType_OneComponent8, pick(5) ? w : w + 1, h);
        if (g_seen > 1 && pick(3)) f.smoothedSceneDepth = d;
        else f.sceneDepth = d;
    }
    return f;
}

bool begin(ArBackend& b, bool h, bool v, bool light, bool depth) {
    ArSessionConfig c;
    c.planesHorizontal = h, c.planesVertical = v, c.lightEstimate = light, c.depth = depth;
    std::string error;
    const bool ok = b.calls->start(*b.native, c, error);
    say("start %d '%s'", int(ok), error.c_str());
    return ok;
}

void run() {
    std::string why;
    g_seen = -1;
    const auto none = makeNativeArBackend(&why);
    say("without ARKit %d '%s'", int(none != nullptr), why.c_str());
    g_seen = 0;
    auto b = makeNativeArBackend();
    say("name %s", b->label.c_str());
    ArFrame f;
    say("before the start %d %llu", int(b->calls->poll(*b->native, 0, f)), (unsigned long long)b->calls->createAnchor(*b->native, {}, 0));
    for (int round = 0; round < 6; ++round) @autoreleasepool {
        g_seen = round % 3;
        if (round % 2) nativeArSetDisplay(*b, 0, 1200 + round, 700);
        begin(*b, round != 1, round != 2, round != 3, round != 4);
        images(*b);
        say("no frame yet %d", int(b->calls->poll(*b->native, 1, f)));
        NSMutableArray* planes = [NSMutableArray array];
        std::uint64_t made[40];
        int count = 0;
        for (int i = 0; i < 40; ++i) @autoreleasepool {
            g_scene.interfaceOrientation = UIInterfaceOrientation(1 + pick(4));
            if (pick(4) == 0) made[count++] = b->calls->createAnchor(*b->native, {{any(-1, 1), 2, 3}, {0, 0.6f, 0, 0.8f}, true}, 0);
            if (count && pick(6) == 0) b->calls->destroyAnchor(*b->native, made[pick(count)]);
            ARSession* s = g_session;
            NSMutableArray* ours = [s->ours mutableCopy];
            if (pick(3) == 0) [ours addObject:[[ARAnchor alloc] initWithTransform:place()]];   // of somebody else
            s.currentFrame = fresh(10 * round + i + 1, planes, ours);
            const bool got = b->calls->poll(*b->native, i * 0.1, f);
            say("poll %d", int(got));
            show(f);
            say("again %d", int(b->calls->poll(*b->native, i * 0.1, f)));
            if (pick(2)) images(*b);
        }
        if (round == 3) b->calls->stop(*b->native);
    }
    b.reset();
    say("frames left %d", g_alive);
}

void measure() {
    auto b = makeNativeArBackend();
    begin(*b, true, true, true, false);
    NSMutableArray* planes = [NSMutableArray array];
    for (int i = 0; i < 20; ++i) [planes addObject:plane()];
    for (int i = 0; i < 4; ++i) b->calls->createAnchor(*b->native, {{1, 2, 3}, {}, true}, 0);
    ARSession* s = g_session;
    ARFrame* two[2] = {fresh(1, planes, s->ours), fresh(2, planes, s->ours)};
    ArFrame f;
    double best = 1e9;
    for (int k = 0; k < 20; ++k) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < 500; ++i) @autoreleasepool {
            s.currentFrame = two[i & 1];
            b->calls->poll(*b->native, i, f);
        }
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / 500);
    }
    std::printf("a frame with %d planes and %d anchors: %.2f us\n", int(f.planes.size()), int(f.anchors.size()), best);
}

// The text of the Objective-C++ of before 6.0.0; 0 until it was taken on a Mac
constexpr unsigned long long kSum = 0xab76f1b73ec191c4;
} // namespace

// A turn of a program is within a call of the library, where the memory of further calls does not end by itself.
bool sameInTurn() {
#if __has_include("engine/platform/apple/fledge/generated/nemi_apple_fdg.h")
    const std::string alone = std::move(g_said);
    g_said.clear();
    g_random.seed(7);
    g_seen = 0;
    nemi_apple_fdg_plugin_event((__bridge void*)@"", (__bridge void*)@"", (__bridge void*)@{}, {[](void*, fl_str, fl_str, fl_str) { run(); }, nullptr});
    const bool same = g_said == alone;
    if (!same) std::fprintf(stderr, "within a turn: another text, its end is %s", g_said.substr(g_said.rfind('\n', g_said.size() - 2) + 1).c_str());
    g_said = alone;
    return same;
#else
    return true;
#endif
}

int main(int argc, char** argv) {
    bool same = false;
    @autoreleasepool {
        g_scene = [UIWindowScene new];
        UIApplication.sharedApplication.connectedScenes = [NSSet setWithObject:g_scene];
        g_scene.interfaceOrientation = UIInterfaceOrientationPortrait;
        if (argc > 1 && !std::strcmp(argv[1], "--time")) {
            measure();
            return 0;
        }
        run();
        same = sameInTurn();
    }
    if (argc > 1 && !std::strcmp(argv[1], "--print")) std::fputs(g_said.c_str(), stdout);
    const unsigned long long s = sum(g_said.data(), g_said.size());
    std::fprintf(stderr, "sum 0x%llx, %zu bytes\n", s, g_said.size());
    return same && s == kSum ? 0 : 1;
}
