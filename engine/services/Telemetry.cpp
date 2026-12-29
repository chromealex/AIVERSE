#include "Telemetry.h"

#include "engine/fledge/Call.h"
#include "engine/platform/Plugins.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>
#include <system_error>

#ifndef NEMI_ENGINE_VERSION
#define NEMI_ENGINE_VERSION "dev"
#endif

namespace nemi::telemetry {
namespace fs = std::filesystem;
using namespace fledge::detail;

namespace {
struct State {
    std::string dir;
    bool loaded = false, optedIn = false, asked = false;
};
State& S() { static State s; return s; }

bool readFile(const fs::path& p, std::string& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    std::ostringstream ss;
    ss << f.rdbuf();
    out = ss.str();
    return true;
}
bool writeFile(const fs::path& p, const std::string& data) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    const fs::path tmp = p.string() + ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f) return false;
        f.write(data.data(), std::streamsize(data.size()));
        if (!f) return false;
    }
    fs::rename(tmp, p, ec);
    return !ec;
}
void loadConsent() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.optedIn = s.asked = false;
    if (s.dir.empty()) return;
    std::string text;
    if (!readFile(fs::path(s.dir) / "consent.json", text)) return;
    const SmallMemory memory;
    const int answer = nemi_fdg_session_consent(given(text));
    s.asked = answer > 0;
    s.optedIn = answer > 1;
}
template <class Array> Items of(Array& numbers) { return items(std::span(numbers)); }
std::string randomId() {
    std::random_device rd;
    std::mt19937_64 gen((uint64_t(rd()) << 32) ^ rd());
    char buf[17];
    std::snprintf(buf, sizeof buf, "%016llx", static_cast<unsigned long long>(gen()));
    return buf;
}
}  // namespace

// --- config ----------------------------------------------------------------------------------------------------
bool Config::endpointAllowed(const std::string& url) { return sendAllowed(url); }

Config Config::parse(const std::string& sectionJson) {
    Config c;
    {
        const SmallMemory memory;
        const auto told = texts(nemi_fdg_session_settings(given(sectionJson)));
        c.endpoint = told[0];
        c.key = told[1];
        c.intervalSec = std::strtod(told[2].c_str(), nullptr);
        if (!told[3].empty()) std::fprintf(stderr, "[telemetry] endpoint refused (use https://, http:// only for localhost)\n");
    }
    return c;
}

Config Config::fromGame() {
    Config c = parse(plugins::gameSection("telemetry"));
    if (const char* e = std::getenv("NEMI_TELEMETRY_ENDPOINT"); e && *e) {
        if (endpointAllowed(e)) c.endpoint = e;
        else std::fprintf(stderr, "[telemetry] NEMI_TELEMETRY_ENDPOINT refused (use https://, http:// only for localhost)\n");
    }
    if (const char* e = std::getenv("NEMI_TELEMETRY_INTERVAL"); e && *e) c.intervalSec = nemi_fdg_session_seconds(std::atof(e), 1.0);
    return c;
}

// --- consent ---------------------------------------------------------------------------------------------------
void setStorageDir(const std::string& dir) {
    State& s = S();
    if (s.dir == dir) return;
    s.dir = dir;
    s.loaded = false;
}
const std::string& storageDir() { return S().dir; }
bool available() { return Config::fromGame().enabled(); }
bool optedIn() { loadConsent(); return S().optedIn; }
bool asked() { loadConsent(); return S().asked; }

void setOptIn(bool on) {
    loadConsent();
    State& s = S();
    s.optedIn = on;
    s.asked = true;
    if (s.dir.empty()) return;
    {
        const SmallMemory memory;
        writeFile(fs::path(s.dir) / "consent.json", text(nemi_fdg_session_consent_file(on)));
    }
    if (!on) {   // withdrawing consent removes everything collected and not yet sent
        std::error_code ec;
        fs::remove_all(fs::path(s.dir) / "queue", ec);
        fs::remove(fs::path(s.dir) / kCrashFileName, ec);
    }
}

void resetForTests() { S() = State{}; }

// --- session ---------------------------------------------------------------------------------------------------
Session::Session(Config cfg, BuildInfo build, DeviceInfo device, Sender send)
    : cfg_(std::move(cfg)), build_(std::move(build)), device_(std::move(device)), send_(std::move(send)), id_(randomId()) {
    if (build_.engine.empty()) build_.engine = NEMI_ENGINE_VERSION;
    nemi_fdg_session_start(of(row_));
    // continue numbering after what an earlier run left in the queue, so names stay in send order
    const auto files = queuedFiles();
    const SmallMemory memory;
    fileSeq_ = uint32_t(nemi_fdg_session_last_number(GivenTexts(files)));
}

Session::~Session() = default;

bool Session::active() const { return cfg_.enabled() && !storageDir().empty() && optedIn(); }

std::string Session::queueDir() const { return (fs::path(storageDir()) / "queue").string(); }

void Session::frame(double intervalMs) {
    if (active()) nemi_fdg_session_frame(of(row_), of(steps_), intervalMs);
}

void Session::closeInterval(double nowSec) {
    if (nemi_fdg_session_close(of(row_), nowSec)) enqueue(intervalJson(id_, ++seq_, build_, device_, steps_, row_), "interval");
    nemi_fdg_session_renew(of(row_), of(steps_), nowSec);
}

void Session::update(double nowSec, const std::function<VitalsSample()>& sample) {
    if (!active()) return nemi_fdg_session_rest(of(row_));
    if (nemi_fdg_session_wants_look(of(row_), nowSec)) {
        const VitalsSample v = sample ? sample() : VitalsSample{};
        nemi_fdg_session_look(of(row_), nowSec, v.rssMiB, v.availMiB, int(v.thermal));
        lastThermal_ = v.thermal;
        throttledNow_ = row_[kSlowed] > 0;
    }
    if (nemi_fdg_session_is_over(of(row_), nowSec, cfg_.intervalSec)) closeInterval(nowSec);
    pump(nowSec);
}

void Session::addCrash(const CrashRecord& crash) {
    if (!active()) return;
    enqueue(crashJson(crash, build_, device_), "crash");
}

void Session::flush(double nowSec) {
    if (!active()) return;
    closeInterval(nowSec);
    nemi_fdg_session_hurry(of(row_)); // send now even if a failure set a back-off
    pump(nowSec);
}

void Session::enqueue(const std::string& body, const char* kind) {
    std::string name;
    {
        const SmallMemory memory;
        name = text(nemi_fdg_session_file_name(++fileSeq_, given(kind)));
    }
    writeFile(fs::path(queueDir()) / name, body);
    const auto files = queuedFiles();
    const std::string sending = inFlight_ ? inFlight_->file : "";
    const SmallMemory memory;
    for (const auto& old : texts(nemi_fdg_session_surplus(GivenTexts(files), int(cfg_.maxQueueFiles), given(sending)))) {
        std::error_code ec;
        fs::remove(fs::path(queueDir()) / old, ec);
    }
}

std::vector<std::string> Session::queuedFiles() const {
    std::vector<std::string> names;
    if (storageDir().empty()) return names;
    std::error_code ec;
    for (fs::directory_iterator it(queueDir(), ec), end; !ec && it != end; it.increment(ec))
        if (it->is_regular_file(ec)) names.push_back(it->path().filename().string());
    if (names.empty()) return names;
    const SmallMemory memory;
    return texts(nemi_fdg_session_queue(GivenTexts(names)));
}

void Session::pump(double nowSec) {
    if (inFlight_) {
        const int status = inFlight_->status.load(std::memory_order_acquire);
        if (status < 0) return;   // still running
        const int end = nemi_fdg_session_answered(of(row_), status, nowSec); // 0 keep, 1 taken, 2 refused
        std::error_code ec;
        if (end) fs::remove(fs::path(queueDir()) / inFlight_->file, ec);
        if (end == 2) std::fprintf(stderr, "[telemetry] server rejected a report (HTTP %d); dropped\n", status);
        inFlight_.reset();
    }
    if (!send_ || !nemi_fdg_session_may_post(of(row_), nowSec)) return;
    const auto files = queuedFiles();
    if (files.empty()) return;
    std::string body;
    if (!readFile(fs::path(queueDir()) / files.front(), body)) return;
    auto job = std::make_shared<InFlight>();
    job->file = files.front();
    std::vector<std::pair<std::string, std::string>> headers = {{"Content-Type", "application/json"}};
    if (!cfg_.key.empty()) headers.emplace_back("X-Aiverse-Telemetry-Key", cfg_.key);
    nemi_fdg_session_posted(of(row_), nowSec);
    inFlight_ = job;
    if (!send_(cfg_.endpoint, headers, body, [job](int status) { job->status.store(std::max(0, status), std::memory_order_release); })) {
        inFlight_.reset();   // no HTTP stack in this build: keep the files, try again much later
        nemi_fdg_session_cannot_post(of(row_));
    }
}

SessionStatus Session::status() const {
    SessionStatus s;
    s.active = active();
    s.session = id_;
    s.sentReports = uint32_t(row_[kSent]);
    s.failedSends = uint32_t(row_[kFailed]);
    s.queued = uint32_t(queuedFiles().size());
    s.lastStatus = int(row_[kAnswer]);
    s.frames = uint64_t(row_[kFrames]);
    return s;
}

std::string Session::intervalPreview() const {
    auto row = row_;
    nemi_fdg_session_close(of(row), row_[kLooked]);
    return intervalJson(id_, seq_ + 1, build_, device_, steps_, row);
}

std::string Session::statusJson() const {
    const std::array<bool, 4> flags{cfg_.enabled(), optedIn(), asked(), active()};
    const int queued = int(queuedFiles().size());
    const SmallMemory memory;
    return text(nemi_fdg_session_status(given(id_), of(flags), queued, cfg_.intervalSec, of(row_), of(steps_)));
}

}  // namespace nemi::telemetry
