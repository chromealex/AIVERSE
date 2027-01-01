#include "NeuralVoice.h"

#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"
#include "engine/neural/NeuralSession.h"
#include "engine/neural/OnnxReader.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstring>
#include <unordered_map>

namespace nemi::audio::speech {

namespace fc = fledge::detail;
namespace {
static_assert(sizeof(VoiceSymbols::Row) == sizeof(VoiceSymbol) && offsetof(VoiceSymbols::Row, from) == offsetof(VoiceSymbol, from) && offsetof(VoiceSymbols::Row, count) == offsetof(VoiceSymbol, count));
static_assert(sizeof(Phone) == sizeof(SpeechPhone) && offsetof(Phone, word) == offsetof(SpeechPhone, word) && offsetof(Phone, ph) == offsetof(SpeechPhone, sound));

template <class List> fc::Items all(const List& list) { return fc::items(std::span(list)); }

int64_t packed(std::string_view symbol) {
    uint64_t v = 0;
    for (size_t i = 0; i < symbol.size() && i < 8; ++i) v |= uint64_t(uint8_t(symbol[i])) << (8 * i);
    return int64_t(v);
}

// The letters of a line; with a plan also which of them are English.
std::vector<VoiceLetter> lettersOf(std::span<const IpaToken> tokens, const Utterance* u = nullptr) {
    std::vector<VoiceLetter> out;
    out.reserve(tokens.size());
    for (const IpaToken& t : tokens) {
        bool english = false;
        if (u && t.phone >= 0 && size_t(t.phone) < u->phones.size()) {
            const int w = u->phones[size_t(t.phone)].word;
            english = w >= 0 && size_t(w) < u->words.size() && u->words[size_t(w)].lang == Lang::En;
        }
        out.push_back({packed(t.symbol), t.phone, english});
    }
    return out;
}

std::vector<NeuralId> numbered(std::span<const VoiceLetter> line, std::span<const IpaToken> tokens, const PiperConfig& cfg, std::vector<std::string>* missing) {
    std::vector<uint8_t> unknown(line.size());
    std::vector<NeuralId> out;
    {
        const fc::ThreadMemory memory;
        out = fc::copiedAs<NeuralId>((cfg.kokoro ? nemi_fdg_neural_kokoro : nemi_fdg_neural_piper)(fc::items(line), all(cfg.ids.rows), all(cfg.ids.numbers), all(unknown)));
    }
    if (missing && std::memchr(unknown.data(), 1, unknown.size())) for (size_t i = 0; i < unknown.size(); ++i)
        if (unknown[i] && std::find(missing->begin(), missing->end(), tokens[i].symbol) == missing->end()) missing->push_back(tokens[i].symbol);
    return out;
}

std::vector<int64_t> parted(const std::vector<NeuralId>& ids, std::vector<int>* owner, std::vector<int>* partner) {
    std::vector<int64_t> out;
    out.reserve(ids.size());
    if (owner) { owner->clear(); owner->reserve(ids.size()); }
    if (partner) { partner->clear(); partner->reserve(ids.size()); }
    for (const NeuralId& n : ids) {
        out.push_back(n.id);
        if (owner) owner->push_back(n.owner);
        if (partner) partner->push_back(n.partner);
    }
    return out;
}

void retimed(Utterance& u, std::span<const VoiceLetter> line, const std::vector<VoiceTime>& said, double total, int rate) {
    std::vector<float> words(u.words.size() * 2);
    {
        const fc::ThreadMemory memory;
        nemi_fdg_neural_retime(all(u.phones), fc::items(line), all(said), all(words), total, rate);
    }
    for (size_t w = 0; w < u.words.size(); ++w) if (words[2 * w] >= 0) { u.words[w].start = words[2 * w]; u.words[w].end = words[2 * w + 1]; }
    u.seconds = float(total / double(std::max(1, rate)));
}
} // namespace

std::span<const int64_t> VoiceSymbols::at(std::string_view symbol) const {
    const int64_t key = packed(symbol);
    const auto it = std::lower_bound(rows.begin(), rows.end(), key, [](const Row& r, int64_t k) { return r.letters < k; });
    if (it == rows.end() || it->letters != key) return {};
    return std::span(numbers).subspan(size_t(it->from), size_t(it->count));
}
void VoiceSymbols::erase(std::string_view symbol) {
    std::erase_if(rows, [key = packed(symbol)](const Row& r) { return r.letters == key; });
}

bool parsePiperConfig(const std::string& json, PiperConfig& out, std::string& error) {
    std::vector<uint8_t> bytes;
    {
        const fc::ThreadMemory memory;
        bytes = fc::copiedAs<uint8_t>(nemi_fdg_neural_file(fc::given(json)));
    }
    if (bytes.empty()) { error = "voice config: not a JSON text"; return false; }
    fledge::ReflectReader r{bytes.data(), bytes.size()};
    if (std::string fault = r.word(); !fault.empty()) { error = std::move(fault); return false; }
    out = PiperConfig{};
    out.kokoro = r.number<uint8_t>() != 0;
    for (int* i : {&out.sampleRate, &out.hop, &out.speakers}) r.number(*i);
    for (float* f : {&out.noiseScale, &out.lengthScale, &out.noiseW}) r.number(*f);
    out.espeakVoice = r.word();
    out.ids.rows.resize(r.count());
    for (auto& row : out.ids.rows) r.number(row.letters);
    r.count();
    for (auto& row : out.ids.rows) r.number(row.from);
    r.count();
    for (auto& row : out.ids.rows) r.number(row.count);
    out.ids.numbers.resize(r.count());
    for (auto& n : out.ids.numbers) r.number(n);
    return true;
}

std::vector<int64_t> piperIds(std::span<const IpaToken> tokens, const PiperConfig& cfg, std::vector<int>* owner,
                              std::vector<std::string>* missing) {
    return parted(numbered(lettersOf(tokens), tokens, cfg, missing), owner, nullptr);
}

std::vector<int64_t> kokoroIds(std::span<const IpaToken> tokens, const Utterance& u, const PiperConfig& cfg,
                               std::vector<int>* owner, std::vector<int>* partner, std::vector<std::string>* missing) {
    return parted(numbered(lettersOf(tokens, &u), tokens, cfg, missing), owner, partner);
}

void retimePlan(Utterance& u, std::span<const IpaToken> tokens, std::span<const double> begin, std::span<const double> end,
                double totalSamples, int sampleRate) {
    std::vector<VoiceTime> said;
    for (size_t t = 0; t < tokens.size() && t < begin.size() && t < end.size(); ++t) said.push_back({begin[t], end[t]});
    retimed(u, lettersOf(tokens), said, totalSamples, sampleRate);
}

NeuralVoice::NeuralVoice() = default;
NeuralVoice::~NeuralVoice() = default;

uint32_t NeuralVoice::plansMade() const { return session_ ? session_->plansMade() : 0; }
// Kokoro's ONNX export spells torch.angle(stft) as Where(re < 0, Where(im > 0, atan + pi, atan - pi), atan). For a bin
// whose imaginary part is exactly +0 (DC and Nyquist of a real signal) that gives -pi where torch.angle, and so the
// training, gives +pi; with an exact STFT the vocoder then sees a constant wrong phase and buzzes at sample rate / hop
// (4.8 kHz). im >= 0 restores torch.angle. Matched by shape, not by node names, so transplanted exports are covered.
int kokoroAngleFix(neural::NeuralModel& m) {
    int fixed = 0;
    std::unordered_map<std::string, size_t> producer;
    for (size_t i = 0; i < m.nodes.size(); ++i)
        for (const auto& o : m.nodes[i].outputs) producer[o] = i;
    auto from = [&](const std::string& name, std::string_view op) -> const neural::Node* {
        auto it = producer.find(name);
        return it != producer.end() && m.nodes[it->second].opType == op ? &m.nodes[it->second] : nullptr;
    };
    for (const auto& w : m.nodes) {
        if (w.opType != "Where" || w.inputs.size() != 3) continue;
        const neural::Node* add = from(w.inputs[1], "Add");
        const neural::Node* sub = from(w.inputs[2], "Sub");
        if (!add || !sub || add->inputs.empty() || sub->inputs.empty() || add->inputs[0] != sub->inputs[0]) continue;
        if (!from(add->inputs[0], "Atan")) continue;
        auto it = producer.find(w.inputs[0]);
        if (it != producer.end() && m.nodes[it->second].opType == "Greater") {
            m.nodes[it->second].opType = "GreaterOrEqual";
            ++fixed;
        }
    }
    return fixed;
}

bool NeuralVoice::loaded() const { return session_ != nullptr || model_ != nullptr; }

bool NeuralVoice::load(std::span<const uint8_t> onnx, const std::string& configJson, std::string& error, const NeuralVoiceOptions& o) {
    session_.reset();
    model_.reset();
    sessionLength_ = 0;
    durations_.clear();
    opt_ = o;
    opt_.maxIds = std::max(16, opt_.maxIds);
    if (!parsePiperConfig(configJson, cfg_, error)) return false;
    neural::NeuralModel m;
    if (!neural::loadOnnx(onnx, m, error)) return false;
    if (cfg_.kokoro) {
        model_.reset();
        sessionLength_ = 0;
        if (!m.input("input_ids") || !m.input("style") || !m.input("speed")) {
            error = "voice model: inputs input_ids / style / speed expected (Kokoro export)";
            return false;
        }
        bool hasWave = false;
        for (const auto& out : m.outputs) hasWave |= out.name == "waveform";
        if (!hasWave) { error = "voice model: no output 'waveform'"; return false; }
        // Per-id durations: the Clip right after the duration predictor's Round.
        std::string round;
        for (const auto& node : m.nodes)
            if (node.opType == "Round" && !node.outputs.empty()) round = node.outputs[0];
        for (const auto& node : m.nodes)
            if (!round.empty() && node.opType == "Clip" && !node.inputs.empty() && node.inputs[0] == round) durations_ = node.outputs[0];
        if (!durations_.empty()) {
            neural::ValueInfo vi;
            vi.name = durations_;
            vi.type = neural::DType::Float;
            vi.shape = {-1};
            m.outputs.push_back(vi);
        }
        kokoroAngleFix(m);
        model_ = std::make_shared<const neural::NeuralModel>(std::move(m));
        return true;
    }
    if (!m.input("input") || !m.input("input_lengths") || !m.input("scales")) {
        error = "voice model: inputs input / input_lengths / scales expected (Piper VITS export)";
        return false;
    }
    bool hasOutput = false;
    for (const auto& out : m.outputs) hasOutput |= out.name == "output";
    if (!hasOutput) { error = "voice model: no output 'output'"; return false; }
    hasSid_ = m.input("sid") != nullptr;
    // Per-id durations: the only Ceil of a Piper graph (piper_tts.patch_voice_with_alignment looks for the same).
    std::string ceil;
    int ceils = 0;
    for (const auto& node : m.nodes)
        if (node.opType == "Ceil" && !node.outputs.empty()) { ceil = node.outputs[0]; ++ceils; }
    if (ceils == 1) {
        bool already = false;
        for (const auto& out : m.outputs) already |= out.name == ceil;
        if (!already) {
            neural::ValueInfo vi;
            vi.name = ceil;
            vi.type = neural::DType::Float;
            vi.shape = {1, 1, -1};
            m.outputs.push_back(vi);
        }
        durations_ = ceil;
    }
    neural::SessionOptions so;
    so.workers = opt_.workers;
    so.seed = opt_.seed;
    so.maxPlans = std::max(1u, opt_.maxPlans);
    so.inputShapes = {{"input", {1, opt_.maxIds}}, {"input_lengths", {1}}, {"scales", {3}}};
    if (hasSid_) so.inputShapes.push_back({"sid", {1}});
    auto s = std::make_unique<neural::NeuralSession>();
    if (!s->create(m, so, error)) { error = "voice model: " + error; durations_.clear(); return false; }
    session_ = std::move(s);
    return true;
}

bool NeuralVoice::runIds(const std::vector<int64_t>& ids, float lengthScale, int speaker, std::vector<float>& pcm,
                         std::vector<float>& widths, std::string& error) {
    auto in = session_->input("input");
    std::fill(in.begin(), in.end(), 0.f);
    for (size_t i = 0; i < ids.size() && i < in.size(); ++i) in[i] = float(ids[i]);
    session_->input("input_lengths")[0] = float(std::min(ids.size(), in.size()));
    auto sc = session_->input("scales");
    sc[0] = cfg_.noiseScale;
    sc[1] = lengthScale;
    sc[2] = cfg_.noiseW;
    if (hasSid_) session_->input("sid")[0] = float(std::clamp(speaker, 0, cfg_.speakers - 1));
    if (!session_->run()) { error = "voice model: " + session_->lastError(); return false; }
    auto y = session_->output("output");
    pcm.assign(y.begin(), y.end());
    widths.clear();
    if (!durations_.empty()) {
        auto w = session_->output(durations_);
        widths.assign(w.begin(), w.begin() + std::min(w.size(), ids.size()));
    }
    return true;
}

bool NeuralVoice::runKokoro(const std::vector<int64_t>& ids, std::span<const float> style, float speed, std::vector<float>& pcm,
                           std::vector<float>& widths, std::string& error) {
    const int64_t n = int64_t(ids.size());
    if (!session_ || sessionLength_ != n) {
        neural::SessionOptions so;
        so.workers = opt_.workers;
        so.seed = opt_.seed;
        so.maxPlans = 1;
        so.inputShapes = {{"input_ids", {1, n}}, {"style", {1, 256}}, {"speed", {1}}};
        auto s = std::make_unique<neural::NeuralSession>();
        session_.reset();   // one plan (a copy of the weights) at a time
        if (!s->create(model_, so, error)) { error = "voice model: " + error; return false; }
        session_ = std::move(s);
        sessionLength_ = n;
    }
    auto in = session_->input("input_ids");
    for (size_t i = 0; i < ids.size() && i < in.size(); ++i) in[i] = float(ids[i]);
    // Style row by symbol count (ids without the two pads), as Kokoro's reference pipeline picks it.
    const size_t rows = style.size() / 256, row = std::min(rows - 1, size_t(std::max<int64_t>(0, n - 3)));
    auto st = session_->input("style");
    std::copy(style.begin() + std::ptrdiff_t(row * 256), style.begin() + std::ptrdiff_t(row * 256 + 256), st.begin());
    session_->input("speed")[0] = speed;
    if (!session_->run()) { error = "voice model: " + session_->lastError(); return false; }
    auto y = session_->output("waveform");
    pcm.assign(y.begin(), y.end());
    widths.clear();
    if (!durations_.empty()) {
        auto w = session_->output(durations_);
        widths.assign(w.begin(), w.begin() + std::min(w.size(), ids.size()));
    }
    return true;
}

bool NeuralVoice::speak(std::string_view text, const Voice& v, const SpeakOptions& o, int speaker, SpeechAudio& out, std::string& error,
                        std::span<const float> style) {
    const auto t0 = std::chrono::steady_clock::now();
    out = SpeechAudio{};
    missing_.clear();
    if (!loaded()) { error = "voice not loaded"; return false; }
    if (cfg_.kokoro && style.size() < 256) { error = "Kokoro voice: no style pack (voices/<name>.bin)"; return false; }
    Utterance u = plan(text, v, o);
    const std::vector<IpaToken> tokens = ipaTokens(u, text);
    out.sampleRate = cfg_.sampleRate;
    const std::vector<VoiceLetter> line = lettersOf(tokens, &u);
    std::vector<VoiceTime> said(tokens.size(), VoiceTime{-1, -1});
    const float lengthScale = cfg_.lengthScale / std::clamp(v.rate, 0.25f, 4.f);
    // Pieces that fit the id capacity.
    for (size_t first = 0; first < tokens.size();) {
        if (tokens[first].symbol == " ") { ++first; continue; }
        const size_t last = size_t(nemi_fdg_neural_piece(all(line), all(cfg_.ids.rows), int(first), opt_.maxIds, cfg_.kokoro));
        const auto numbers = numbered(std::span(line).subspan(first, last - first), std::span(tokens).subspan(first, last - first), cfg_, &missing_);
        const auto ids = parted(numbers, nullptr, nullptr);
        std::vector<float> pcm, widths;
        if (cfg_.kokoro ? !runKokoro(ids, style, std::clamp(v.rate, 0.25f, 4.f), pcm, widths, error)
                        : !runIds(ids, lengthScale, speaker, pcm, widths, error))
            return false;
        nemi_fdg_neural_times(all(numbers), all(widths), int64_t(out.pcm.size()), int64_t(pcm.size()), int(first), int(last), all(said));
        out.pcm.insert(out.pcm.end(), pcm.begin(), pcm.end());
        first = last;
    }
    nemi_fdg_neural_level(all(out.pcm), v.volume);
    retimed(u, line, said, double(out.pcm.size()), out.sampleRate);
    out.utterance = std::move(u);
    out.visemes = visemeKeys(out.utterance);
    lastSeconds_ = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    return true;
}

} // namespace nemi::audio::speech
