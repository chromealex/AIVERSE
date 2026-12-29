#include "engine/pack/FileCopy.h"
#include "AudioPack.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>

#include <ogg/ogg.h>
#include <vorbis/vorbisenc.h>

#include "apps/editor/fledge/AudioBank.h"
#include "apps/editor/fledge/GameFiles.h"
#include "engine/audio/Audio.h"
#include "engine/data/Json.h"

namespace fs = std::filesystem;

namespace nemi::audiopack {

namespace {

constexpr const char* kCodecNames[] = {"keep", "pcm", "adpcm", "vorbis"};

uint32_t fnv(const std::string& s) {
    uint32_t h = 2166136261u;
    for (unsigned char c : s) { h ^= c; h *= 16777619u; }
    return h;
}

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
    out = Output{};
    auto fail = [&](const std::string& m) { if (error) *error = m; return false; };
    const std::string text = bank.dump(-1);
    fledge::AudioPlan plan;
    try {
        plan = fledge::audioPlan(text, {int(st.sounds), int(st.music), st.soundQuality, st.musicQuality, st.maxRate, st.monoSounds,
                                        st.longSound, st.reencodeLossy});
    } catch (const std::runtime_error& e) {
        return fail(e.what());
    }
    out.report.warnings = std::move(plan.warnings);

    std::set<std::string> taken(plan.paths.begin(), plan.paths.end()); // every path of the result
    std::map<std::string, std::string> renamed;
    for (size_t n = 0; n < plan.paths.size(); ++n) {
        const std::string& path = plan.paths[n];
        const fledge::AudioFile& j = plan.files[n];
        std::string bytes;
        if (!read(path, bytes)) { out.report.warnings.push_back("file not found '" + path + "'"); continue; }
        Report::Item item{path, path, "keep", bytes.size(), bytes.size()};
        Codec codec = Codec(j.codec);
        float quality = j.quality;
        const int channels = j.mono ? 1 : 0;
        audio::Clip clip;
        std::string why;
        if (codec != Codec::Keep && (st.reencodeLossy || j.forced || !fledge::isLossyAudio(path, bytes))) {
            if (!audio::decodeClipAs(bytes, channels, 0, clip, why)) {
                out.report.warnings.push_back("'" + path + "': " + why + " — kept as is");
                codec = Codec::Keep;
            } else {
                if (!j.music && clip.seconds() > st.longSound) { codec = Codec(j.longCodec); quality = j.longQuality; }
                if (st.maxRate > 0 && clip.sampleRate > st.maxRate && !audio::decodeClipAs(bytes, channels, st.maxRate, clip, why))
                    return fail("'" + path + "': resampling failed: " + why);
            }
        } else {
            codec = Codec::Keep;
        }
        std::string encoded;
        switch (codec) {
        case Codec::Keep: break;
        case Codec::Pcm: encoded = encodeWav(clip.pcm, clip.channels, clip.sampleRate); break;
        case Codec::Adpcm: encoded = encodeAdpcm(clip.pcm, clip.channels, clip.sampleRate, j.repeats || j.music); break;
        case Codec::Vorbis:
            if (!encodeVorbis(clip.pcm, clip.channels, clip.sampleRate, quality, fnv(path), encoded, &why)) return fail("'" + path + "': " + why);
            break;
        }
        if (codec != Codec::Keep && encoded.size() < bytes.size()) {
            item.to = fledge::audioFileName(path, int(codec), false);
            if (item.to != path && taken.count(item.to)) item.to = fledge::audioFileName(path, int(codec), true);
            taken.insert(item.to);
            item.codec = fledge::audioLabel(int(codec), quality, clip.channels == 1 && j.mono,
                                            st.maxRate > 0 && clip.sampleRate == st.maxRate ? clip.sampleRate : 0);
            item.after = encoded.size();
            out.files[item.to] = std::move(encoded);
            if (item.to != path) { renamed[path] = item.to; out.replaced.push_back(path); }
        } else if (codec != Codec::Keep) {
            item.codec = "keep (меньше не стало)";
        }
        out.report.items.push_back(item);
    }
    out.audioJson = fledge::bankWithNames(text, renamed);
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
