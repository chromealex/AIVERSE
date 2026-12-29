// The C++ side of engine/fledge/graph_play.fdg: owns what draws the particles and calls it, names and settings.
#include "EmitterRows.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fx/SpectraGraphRuntime.h"
#include "engine/fx/SpectraVolumeGraph.h"
#include <map>
#include <new>

namespace nemi::spectra {
using namespace fledge::detail;

namespace {
// The questions ASK_ of graph_play.fdg in their order, and what they are about.
enum PlayAsk {
    PlayAsk_SAY, PlayAsk_ADD, PlayAsk_FAULT, PlayAsk_CARD_FAULT, PlayAsk_CPU_FAULT, PlayAsk_CAN, PlayAsk_CARD, PlayAsk_CPU, PlayAsk_WORLD, PlayAsk_PARAM,
    PlayAsk_SAMPLE, PlayAsk_PLAY, PlayAsk_KILL, PlayAsk_PARAM_OF
};
enum PlayCard {
    PlayCard_START, PlayCard_END, PlayCard_BACKEND, PlayCard_READY, PlayCard_ACTIVE, PlayCard_BURST, PlayCard_VIEW, PlayCard_STEP, PlayCard_STEP_GAS,
    PlayCard_DRAW, PlayCard_SEED, PlayCard_LOOK_SEED, PlayCard_CLEAR
};
enum PlayCpu { PlayCpu_START, PlayCpu_END, PlayCpu_VIEW, PlayCpu_STEP, PlayCpu_DRAW, PlayCpu_SEED, PlayCpu_CLEAR, PlayCpu_DEFINE };
enum StartFlag { StartFlag_FITS = 1, StartFlag_QUALITY = 2, StartFlag_ONLY_CARD = 4 };

float number(int64_t bits) { return std::bit_cast<float>(int32_t(uint32_t(bits))); }
int64_t given(float x, bool forAll) { return int64_t(forAll) << 32 | uint32_t(fx::rows::bits(x)); }
} // namespace

struct GraphRuntime::State {
    explicit State(GraphRuntime& g) : own(g), host{&answer, nullptr, this} {
        if (!memory) throw std::bad_alloc();
        const fx::rows::Inside inside(memory);
        play = nemi_fdg_graph_play(&host);
    }
    ~State() { nemi_fdg_memory_free(memory); }

    static int64_t answer(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
        return static_cast<State*>(door->self)->of(what, a, b, more);
    }

    int64_t of(int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
        switch (what) {
            case PlayAsk_SAY: return own.reason_ = more->text[0], 1;
            case PlayAsk_ADD: return own.reason_ += more->text[0], 1;
            case PlayAsk_FAULT: return own.reason_ = eligible->reason, 1;
            case PlayAsk_CARD_FAULT: return own.reason_ = (a ? own.reason_ : std::string()) + own.gpu_.reason(), 1;
            case PlayAsk_CPU_FAULT: return own.reason_ += own.cpu_.lastError(), 1;
            case PlayAsk_CAN: return device && supportsSpectraCompute(*device, options->gpuOwnedAllocation);
            case PlayAsk_CARD: return card(int(a), uint32_t(b));
            case PlayAsk_CPU: return cpu(int(a), uint32_t(b));
            case PlayAsk_WORLD: {
                if (!a) return shared->ready();
                const int id = shared->defineEffect(*effect);
                if (id < 0) own.reason_ = shared->error();
                return id;
            }
            case PlayAsk_PARAM: return own.gpu_.setProgramParameter(uint32_t(b & 7), number(b >> 32), b >> 8 & 1);
            case PlayAsk_SAMPLE: {
                const auto& from = std::next(own.dataBindings_.begin(), a)->second;
                float value = 0;
                if (!own.dataRegistry_ || !own.dataRegistry_->sample(from.provider, from.channel, position, value)) return 0;
                return given(value, true);
            }
            case PlayAsk_PLAY: {
                std::array<float, 8> values;
                std::copy_n(static_cast<const float*>(more->data), 8, values.begin());
                return a == InWorld ? own.sharedWorld_->playWithProgramParameters(int(b), position, direction, 1.f, tint, values).id
                                    : own.cpu_.playWithProgramParameters(int(b), position, direction, 1.f, tint, values).id;
            }
            case PlayAsk_KILL:
                if (a == InWorld) own.sharedWorld_->kill({uint32_t(b)});
                else own.cpu_.kill({uint32_t(b)});
                return 1;
            case PlayAsk_PARAM_OF: {
                const fx::FxHandle handle{uint32_t(a >> 2)};
                return (a & 3) == InWorld ? own.sharedWorld_->setProgramParameter(handle, uint32_t(b & 7), number(b >> 32), true)
                                          : own.cpu_.setProgramParameter(handle, uint32_t(b & 7), number(b >> 32), true);
            }
        }
        return 0;
    }

    int64_t card(int what, uint32_t seed) {
        auto& gpu = own.gpu_;
        switch (what) {
            case PlayCard_START: return gpu.init(device, eligible->gpu);
            case PlayCard_END: return gpu.shutdown(), 1;
            case PlayCard_BACKEND: return int64_t(gpu.backend());
            case PlayCard_READY: return gpu.ready();
            case PlayCard_ACTIVE: return gpu.gpuActive();
            case PlayCard_BURST: return gpu.burstAt(position, direction, tint);
            case PlayCard_VIEW: return gpu.setView(*view), 1;
            case PlayCard_STEP: return gpu.step(dt);
            case PlayCard_STEP_GAS: return gpu.stepWithVolume(dt, *gas, drag) && gpu.depositIntoVolume(*gas, deposit, dt);
            case PlayCard_DRAW: return gpu.draw(*fog), 1;
            case PlayCard_SEED: return gpu.resetGpuAllocationSeed(seed);
            case PlayCard_LOOK_SEED: return gpu.resetGpuShaderSeed(seed);
            case PlayCard_CLEAR: return gpu.clear(), 1;
        }
        return 0;
    }

    int64_t cpu(int what, uint32_t seed) {
        auto& particles = own.cpu_;
        switch (what) {
            case PlayCpu_START:
                particles.setTextureLoader(options->textureLoader);
                particles.setQuality(options->quality);
                return particles.init(device);
            case PlayCpu_DEFINE: return particles.define("__spectrafx_graph_instance", *effect);
            case PlayCpu_END: particles.shutdown(); break;
            case PlayCpu_VIEW: particles.setView(*view); break;
            case PlayCpu_STEP: particles.update(dt); break;
            case PlayCpu_DRAW:
                if (renderer) particles.renderScene(*renderer, *fog);
                else particles.render(*fog);
                break;
            case PlayCpu_SEED: particles.resetDeterministicSeed(seed); break;
            case PlayCpu_CLEAR: particles.clear(); break;
        }
        return 1;
    }

    GraphRuntime& own;
    fledge::AskDoor host;
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_graph_play({})) play{};
    // Of this call
    gfx::Device* device = nullptr;
    const GraphRuntimeOptions* options = nullptr;
    const GraphGpuEligibility* eligible = nullptr;
    const fx::EffectDef* effect = nullptr;
    BatchWorld* shared = nullptr;
    fx::float3 position{}, direction{};
    fx::float4 tint{};
    const fx::SpectraFxView* view = nullptr;
    const fx::FxFog* fog = nullptr;
    render::Renderer3D* renderer = nullptr;
    volume::GpuGasGrid* gas = nullptr;
    render::float3 deposit{};
    float dt = 0, drag = 0;
};

GraphRuntime::GraphRuntime() : state_(std::make_unique<State>(*this)) { now_ = reinterpret_cast<const int64_t*>(call(PlayDo_FACTS)); }
GraphRuntime::~GraphRuntime() { shutdown(); }

int64_t GraphRuntime::call(int what, int64_t a, int64_t b, const void* at, std::string_view text) {
    const fx::rows::Inside inside(state_->memory);
    if (!text.empty()) a = int64_t(text.size());
    return state_->play.fn(state_->play.ctx, PlayDo(what), a, b, const_cast<void*>(at), const_cast<char*>(text.data()));
}
bool GraphRuntime::refuse(std::string why) {
    reason_ = std::move(why);
    return false;
}

void GraphRuntime::shutdown() {
    call(PlayDo_END);
    restoreIdentity_.clear();
    namedParams_.clear();
    dataBindings_.clear();
    dataRegistry_ = nullptr;
    sharedWorld_ = nullptr;
    reason_.clear();
    errors_.clear();
}

bool GraphRuntime::initEffect(BatchWorld& shared, const fx::EffectDef& effect, const GraphRuntimeOptions& options) {
    shutdown();
    state_->shared = &shared;
    state_->effect = &effect;
    if (!call(PlayDo_START_SHARED, int64_t(options.preference))) return false;
    sharedWorld_ = &shared;
    return true;
}

bool GraphRuntime::initEffect(gfx::Device* device, const fx::EffectDef& effect, const GraphRuntimeOptions& options) {
    shutdown();
    const auto eligible = inspectGraphGpuEligibility(effect, options);
    state_->device = device;
    state_->options = &options;
    state_->eligible = &eligible;
    state_->effect = &effect;
    const int64_t has = (eligible.eligible ? StartFlag_FITS : 0) | (options.quality >= fx::FxQuality::Medium ? StartFlag_QUALITY : 0) |
                        (options.volumeMaterial.enabled ? StartFlag_ONLY_CARD : 0);
    return call(PlayDo_START, int64_t(options.preference), has);
}

bool GraphRuntime::readNames(const Json& graph, InstanceParameterTable& names, DataInterfaceBindings& sources) {
    if (graph.getInt("version") != 2 || (loadInstanceParameterTable(graph["instanceParameters"], names, errors_) &&
                                         loadDataInterfaceBindings(graph["dataInterfaces"], names, sources, errors_)))
        return true;
    return refuse(errors_.empty() ? "invalid graph runtime bindings" : errors_.front());
}

bool GraphRuntime::useNames(InstanceParameterTable names, DataInterfaceBindings sources) {
    namedParams_ = std::move(names);
    dataBindings_ = std::move(sources);
    std::string text;
    std::vector<float> rows;
    for (const auto& [name, p] : namedParams_) {
        (text += name) += '\n';
        rows.insert(rows.end(), {float(p.slot), p.minimum, p.maximum});
    }
    if (!text.empty()) call(PlayDo_NAMES, 0, 0, rows.data(), text);
    rows = dataInterfaceRows(dataBindings_, namedParams_);
    for (const auto& [name, binding] : dataBindings_) rows.push_back(float(std::distance(namedParams_.begin(), namedParams_.find(name))));
    if (!dataBindings_.empty()) call(PlayDo_SOURCES, int64_t(dataBindings_.size()), 0, rows.data());
    for (const auto& [name, p] : namedParams_)
        if (!setProgramParameter(p.slot, p.initial, false)) return false;
    return true;
}

bool GraphRuntime::initGraph(BatchWorld& shared, const Json& graph, const Json& overrides, const GraphRuntimeOptions& options) {
    shutdown();
    InstanceParameterTable names;
    DataInterfaceBindings sources;
    if (!readNames(graph, names, sources)) return false;
    fx::EffectDef compiled;
    if (!fx::compileSpectraGraph(graph, overrides, compiled, errors_, options.sdfReader))
        return refuse(errors_.empty() ? "SpectraFX graph compile failed" : errors_.front());
    return initEffect(shared, compiled, options) && useNames(std::move(names), std::move(sources));
}

bool GraphRuntime::initGraph(gfx::Device* device, const Json& graph, const Json& overrides, const GraphRuntimeOptions& options) {
    shutdown();
    InstanceParameterTable names;
    DataInterfaceBindings sources;
    if (!readNames(graph, names, sources)) return false;
    // Each file is read once; it is part of what the graph is.
    std::map<std::string, std::string> files;
    fx::SdfResourceReader reader;
    if (options.sdfReader) reader = [&](const std::string& path, std::string& bytes) {
        if (const auto known = files.find(path); known != files.end()) {
            bytes = known->second;
            return true;
        }
        if (!options.sdfReader(path, bytes) || bytes.size() > fx::kSdfBinaryMaxBytes) return false;
        files.emplace(path, bytes);
        return true;
    };
    volume::PresentationGraph parts;
    if (!volume::compilePresentationGraph(graph, overrides, parts, errors_, reader)) return refuse("SpectraFX graph compilation failed");
    if (parts.volume || parts.functionalVolume) return refuse("A graph with volumes is not only particles");
    const auto& effect = parts.particleEffect;
    const auto& cloud = parts.particleMaterial;
    const bool serves = effect.emitters.size() == 1 && ((options.gpuProgram && !effect.emitters[0].particleProgram.isNull()) ||
                                                        (options.gpuMaterial && !effect.emitters[0].shaderGraph.isNull()));
    GraphRuntimeOptions actual = options;
    actual.volumeMaterial = cloud;
    {
        const SmallMemory memory;
        const int choice = nemi_fdg_graph_choice(int32_t(options.preference), cloud.enabled, !names.empty(), serves);
        if (choice < 0) return refuse(text(nemi_fdg_graph_choice_fault(choice)));
        actual.preference = ComputePreference(choice);
    }
    if (!initEffect(device, effect, actual)) return false;

    // Which checkpoints belong to it: the graph as it is written, with changes, files and settings for the card.
    int64_t sum = -1;
    if (cloud.texture) {
        std::string bytes;
        if (!encodeParticleVolumeTexture(*cloud.texture, bytes)) {
            shutdown();
            return refuse("Invalid particle volume texture");
        }
        sum = 0; // the file ends with its checksum
        for (size_t i = 1; i <= 4; ++i) sum = sum << 8 | uint8_t(bytes[bytes.size() - i]);
    }
    std::vector<float> look;
    if (cloud.enabled)
        look = {cloud.density, cloud.emission, float(cloud.steps), float(uint32_t(cloud.shape)), cloud.axes.x, cloud.axes.y, cloud.axes.z, cloud.noiseFrequency,
                cloud.noiseStrength, float(cloud.noiseOctaves), float(cloud.shadowSteps), cloud.shadowStrength, cloud.anisotropy, cloud.ambient,
                cloud.directIntensity, float(cloud.depthAware), float(cloud.sortBackToFront), float(cloud.adaptiveLod), float(cloud.minimumSteps),
                cloud.lodSmallPixels, cloud.lodFullPixels, float(cloud.sparseTexture)};
    constexpr int32_t kWhole = 1 << 2 | 1 << 3 | 1 << 9 | 1 << 10 | 1 << 15 | 1 << 16 | 1 << 17 | 1 << 18 | 1 << 21;
    std::string all;
    for (const auto& [path, bytes] : files) (all += path) += bytes;
    const std::array<int64_t, 5> flags{actual.capacity, int64_t(actual.quality), actual.gpuProgram, actual.gpuMaterial, actual.gpuBirthRandom};
    const std::string written = graph.dump(-1), changes = overrides.dump(-1);
    {
        const SmallMemory memory;
        restoreIdentity_ = text(nemi_fdg_graph_fingerprint(fledge::detail::given(written), fledge::detail::given(changes),
                                                           items(std::span(flags)), actual.gpuOwnedAllocation, items(std::span(look)), kWhole, sum,
                                                           {reinterpret_cast<uint8_t*>(all.data()), int64_t(all.size())}));
    }
    return useNames(std::move(names), std::move(sources));
}

bool GraphRuntime::setProgramParameter(uint32_t slot, float value, bool affectExisting) {
    return call(PlayDo_PARAM, slot, given(value, affectExisting));
}
bool GraphRuntime::setNamedProgramParameter(const std::string& name, float value, bool affectExisting) {
    return call(PlayDo_NAMED, 0, given(value, affectExisting), nullptr, name);
}
bool GraphRuntime::burstAt(fx::float3 position, fx::float3 direction, fx::float4 tint) {
    state_->position = position;
    state_->direction = direction;
    state_->tint = tint;
    return call(PlayDo_BURST);
}
void GraphRuntime::setView(const fx::SpectraFxView& view) {
    state_->view = &view;
    call(PlayDo_VIEW);
}
bool GraphRuntime::step(float dt) {
    state_->dt = dt;
    return call(PlayDo_STEP);
}
bool GraphRuntime::stepWithVolume(float dt, volume::GpuGasGrid& gas, float drag, render::float3 deposit) {
    state_->dt = dt;
    state_->gas = &gas;
    state_->drag = drag;
    state_->deposit = deposit;
    return call(PlayDo_STEP_GAS);
}
void GraphRuntime::draw(const fx::FxFog& fog, render::Renderer3D* renderer) {
    state_->fog = &fog;
    state_->renderer = renderer;
    call(PlayDo_DRAW);
}
void GraphRuntime::clear() { call(PlayDo_CLEAR); }
bool GraphRuntime::resetDeterministicSeed(uint32_t seed) { return call(PlayDo_SEED, seed); }
bool GraphRuntime::resetGpuAllocationSeed(uint32_t seed) { return call(PlayDo_CARD_PLACES, seed); }
bool GraphRuntime::resetGpuShaderSeed(uint32_t seed) { return call(PlayDo_CARD_LOOKS, seed); }

} // namespace nemi::spectra
