#include "engine/pack/FileCopy.h"
#include "AudioPack.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

#include <ogg/ogg.h>
#include <vorbis/vorbisenc.h>

#include "apps/editor/fledge/AudioBank.h"
#include "apps/editor/fledge/Call.h"
#include "apps/editor/fledge/GameFiles.h"
#include "engine/audio/Audio.h"
#include "engine/data/Json.h"

namespace fs = std::filesystem;

namespace nemi::audiopack {

namespace {

constexpr const char* kCodecNames[] = {"keep", "pcm", "adpcm", "vorbis"};

uint32_t fnv(std::string_view s) {
    uint32_t h = 2166136261u;
    for (unsigned char c : s) { h ^= c; h *= 16777619u; }
    return h;
}

// The file that audio_files.fdg works on.
struct Host {
    const FileReader& read;
    Output& out;
    std::string bytes{}, encoded{}, wrong{};
    audio::Clip clip{};
    std::vector<uint64_t> sizes{}; // before and after, for each sound
    static Host& of(void* c) { return *static_cast<Host*>(c); }
};

} // namespace

const char* codecName(Codec c) { return kCodecNames[int(c)]; }

bool codecFromName(const std::string& s, Codec& out) {
    const int found = fledge::audioCodec(s);
    if (found >= 0) out = Codec(found);
    return found >= 0;
}

std::string profileForTarget(const std::string& target) {
    if (target == "ios" || target == "android") return "mobile";
    if (target == "web") return "web";
    return "desktop";
}

// ---------------------------------------------------------------- encoders

std::string encodeAdpcm(const std::vector<int16_t>& pcm, int channels, int rate, bool loop) {
    return fledge::adpcmFile(pcm, std::clamp(channels, 1, 2), rate, loop);
}

bool encodeVorbis(const std::vector<int16_t>& pcm, int channels, int rate, float quality, uint32_t serial, std::string& out, std::string* error) {
    out.clear();
    const int ch = std::clamp(channels, 1, 2);
    vorbis_info vi;
    vorbis_info_init(&vi);
    if (vorbis_encode_init_vbr(&vi, ch, rate, std::clamp(quality, -0.1f, 1.0f)) != 0) {
        vorbis_info_clear(&vi);
        if (error) *error = "vorbis: unsupported format (" + std::to_string(ch) + " ch, " + std::to_string(rate) + " Hz)";
        return false;
    }
    vorbis_comment vc;
    vorbis_comment_init(&vc);
    vorbis_comment_add_tag(&vc, "ENCODER", "nemi_audiopack");
    vorbis_dsp_state vd;
    vorbis_block vb;
    vorbis_analysis_init(&vd, &vi);
    vorbis_block_init(&vd, &vb);
    ogg_stream_state os;
    ogg_stream_init(&os, int(serial & 0x7FFFFFFF));   // fixed serial: reproducible files
    ogg_page og;
    ogg_packet op, hdr, comm, code;
    auto writePage = [&] {
        out.append(reinterpret_cast<const char*>(og.header), size_t(og.header_len));
        out.append(reinterpret_cast<const char*>(og.body), size_t(og.body_len));
    };
    vorbis_analysis_headerout(&vd, &vc, &hdr, &comm, &code);
    ogg_stream_packetin(&os, &hdr);
    ogg_stream_packetin(&os, &comm);
    ogg_stream_packetin(&os, &code);
    while (ogg_stream_flush(&os, &og)) writePage();

    auto drain = [&] {
        while (vorbis_analysis_blockout(&vd, &vb) == 1) {
            vorbis_analysis(&vb, nullptr);
            vorbis_bitrate_addblock(&vb);
            while (vorbis_bitrate_flushpacket(&vd, &op)) {
                ogg_stream_packetin(&os, &op);
                while (ogg_stream_pageout(&os, &og)) writePage();
            }
        }
    };
    const size_t frames = pcm.size() / size_t(ch);
    for (size_t f = 0; f < frames;) {
        const int n = int(std::min<size_t>(4096, frames - f));
        float** buf = vorbis_analysis_buffer(&vd, n);
        for (int c = 0; c < ch; ++c)
            for (int i = 0; i < n; ++i) buf[c][i] = float(pcm[(f + size_t(i)) * size_t(ch) + size_t(c)]) / 32768.0f;
        vorbis_analysis_wrote(&vd, n);
        drain();
        f += size_t(n);
    }
    vorbis_analysis_wrote(&vd, 0);   // end of stream
    drain();
    while (ogg_stream_flush(&os, &og)) writePage();

    ogg_stream_clear(&os);
    vorbis_block_clear(&vb);
    vorbis_dsp_clear(&vd);
    vorbis_comment_clear(&vc);
    vorbis_info_clear(&vi);
    return true;
}

// ---------------------------------------------------------------- the bank

bool settingsFor(const Json& bank, const std::string& profile, Settings& s, std::string* error) {
    s = Settings{};
    try {
        const auto c = fledge::audioChoice(bank.dump(-1), profile);
        s = {Codec(c.sounds), Codec(c.music), c.soundQuality, c.musicQuality, c.maxRate, c.mono == 1, c.longSound, c.lossy == 1};
        return true;
    } catch (const std::runtime_error& e) {
        if (error) *error = e.what();
        return false;
    }
}

uint64_t Report::before() const { uint64_t n = 0; for (auto& i : items) n += i.before; return n; }
uint64_t Report::after() const { uint64_t n = 0; for (auto& i : items) n += i.after; return n; }

std::string Report::text() const {
    fledge::AudioReport r;
    for (auto& i : items) {
        r.from.push_back(i.from);
        r.to.push_back(i.to);
        r.labels.push_back(i.codec);
        r.sizes.push_back(int64_t(i.before));
        r.sizes.push_back(int64_t(i.after));
    }
    r.warnings = warnings;
    return fledge::audioReport(r);
}

bool convert(const Json& bank, const FileReader& read, const Settings& st, Output& out, std::string* error) {
    using namespace fledge::detail;
    out = Output{};
    Host host{read, out};
    const std::string text = bank.dump(-1);
    const fledge::AudioChoice choice{int(st.sounds), int(st.music), st.soundQuality, st.musicQuality, st.maxRate, st.monoSounds, st.longSound, st.reencodeLossy};
    const EditorMemory memory;
    fl_arr_str made{};
    const int failed = nemi_editor_fdg_audio_encode(
        given(text), value(choice),
        {[](void* c, fl_str path) {
            Host& h = Host::of(c);
            h.bytes.clear();
            return h.read(fledge::detail::text(path), h.bytes) ? int64_t(h.bytes.size()) : int64_t(-1);
        }, &host},
        {[](void* c) { return given(std::string_view(Host::of(c).bytes).substr(0, 4)); }, &host},
        {[](void* c, int32_t channels, int32_t rate) {
            Host& h = Host::of(c);
            h.wrong.clear();
            if (!audio::decodeClipAs(h.bytes, channels, rate, h.clip, h.wrong) && h.wrong.empty()) h.wrong = "cannot decode";
            return given(h.wrong);
        }, &host},
        {[](void* c, int32_t what) {
            const audio::Clip& clip = Host::of(c).clip;
            return what == 0 ? int32_t(clip.channels) : what == 1 ? int32_t(clip.sampleRate) : int32_t(clip.pcm.size());
        }, &host},
        {[](void* c) -> void* { return Host::of(c).clip.pcm.data(); }, &host},
        {[](void* c, fl_str path, float quality) {
            Host& h = Host::of(c);
            const uint32_t serial = fnv(fledge::detail::text(path));
            return encodeVorbis(h.clip.pcm, h.clip.channels, h.clip.sampleRate, quality, serial, h.encoded, &h.wrong) ? int64_t(h.encoded.size()) : int64_t(-1);
        }, &host},
        {[](void* c, fl_str bytes) { Host::of(c).encoded = fledge::detail::text(bytes); }, &host},
        {[](void* c) { return given(Host::of(c).wrong); }, &host},
        {[](void* c, fl_str name) { Host::of(c).out.files[fledge::detail::text(name)] = std::move(Host::of(c).encoded); }, &host},
        {[](void* c, int64_t before, int64_t after) { for (const int64_t n : {before, after}) Host::of(c).sizes.push_back(uint64_t(n)); }, &host}, &made);
    if (failed) {
        if (error) *error = nemi_editor_fdg_error();
        return false;
    }
    const auto all = texts(made);
    auto at = all.begin() + 2;
    for (size_t i = 0; i < std::stoul(all.at(0)); ++i, at += 3) out.report.items.push_back({at[0], at[1], at[2], host.sizes[2 * i], host.sizes[2 * i + 1]});
    const auto bankAt = at + std::stol(all.at(1));
    out.replaced.assign(at, bankAt);
    out.audioJson = *bankAt;
    out.report.warnings.assign(bankAt + 1, all.end());
    return true;
}

namespace {
// File by file instead of fs::copy(recursive): libstdc++ on Windows (MinGW) fails with "File
// exists" when copying a directory into an existing one, which every staging does.
bool copyTree(const fs::path& from, const fs::path& to, std::error_code& ec) {
    fs::create_directories(to, ec);
    if (ec) return false;
    for (auto it = fs::recursive_directory_iterator(from, fs::directory_options::skip_permission_denied, ec);
         !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        const fs::path rel = it->path().lexically_relative(from);
        // project outputs and editor state live inside the project (Builds/ holds this very staging dir)
        const std::string top = rel.begin() == rel.end() ? std::string() : rel.begin()->string();
        if (top == "Builds" || top == "dist" || top == "logs" || top == "Logs" || top == ".nemi" || top == ".aiverse") {
            if (it->is_directory(ec)) it.disable_recursion_pending();
            continue;
        }
        const fs::path out = to / rel;
        if (it->is_directory(ec)) fs::create_directories(out, ec);
        else if (it->is_regular_file(ec)) nemi::pack::copyFileReplace(it->path(), out, ec);
        if (ec) return false;
    }
    return !ec;
}
} // namespace

bool stageGame(const std::string& projectDir, const std::string& stagingDir, const std::string& profile, Report& report, std::string* error) {
    report = Report{};
    std::error_code ec;
    const fs::path src = fs::absolute(projectDir), dst = stagingDir;
    fs::remove_all(dst, ec);
    ec.clear();
    if (!copyTree(src, dst, ec)) { if (error) *error = "audio: cannot copy " + src.string() + ": " + ec.message(); return false; }

    auto readFile = [&](const fs::path& p, std::string& out) {
        std::ifstream f(p, std::ios::binary);
        if (!f) return false;
        std::stringstream ss;
        ss << f.rdbuf();
        out = ss.str();
        return true;
    };
    std::string text;
    Json manifest;
    try {
        if (readFile(src / "game.json", text)) manifest = Json::parse(text);
    } catch (const std::exception&) {} // the game's own loader reports a broken manifest
    const std::string bankName = manifest.getStr("audio", "audio.json");
    if (!readFile(src / bankName, text)) return true;   // no sound: nothing to do
    try {
        Json bank = Json::parse(text);
        Settings st;
        if (!settingsFor(bank, profile, st, error)) return false;
        if (st.sounds == Codec::Keep && st.music == Codec::Keep && st.maxRate == 0) return true;
        // content paths only: nothing outside the game folder can be pulled into a build
        const fs::path root = fs::weakly_canonical(src);
        auto read = [&](const std::string& rel, std::string& out) {
            const fs::path p = fs::weakly_canonical(root / rel);
            const auto r = std::mismatch(root.begin(), root.end(), p.begin());
            return r.first == root.end() && readFile(p, out);
        };
        Output o;
        if (!convert(bank, read, st, o, error)) return false;
        for (auto& r : o.replaced) fs::remove(dst / r, ec);
        for (auto& [path, bytes] : o.files) {
            fs::create_directories((dst / path).parent_path(), ec);
            std::ofstream f(dst / path, std::ios::binary);
            f << bytes;
            if (!f) { if (error) *error = "audio: cannot write " + (dst / path).string(); return false; }
        }
        std::ofstream f(dst / bankName, std::ios::binary);
        f << o.audioJson;
        report = std::move(o.report);
    } catch (const std::exception& e) {
        if (error) *error = "audio: " + bankName + ": " + e.what();
        return false;
    }
    return true;
}

} // namespace nemi::audiopack
