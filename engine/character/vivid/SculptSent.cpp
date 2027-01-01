// Whether what the graphics card found is what the author sees; the work is done in engine/fledge/sculpt_sent.fdg.
#include "DeformedSculptPick.h"
#include "SculptGpuColorPixelOracle.h"
#include "SculptGpuPickContract.h"
#include "SculptGpuPickEligibility.h"
#include "SculptGpuRendererMaskSources.h"
#include "engine/render/PoseCalls.h"

#include <algorithm>
#include <bit>

namespace nemi::vivid {
using namespace fledge::detail;
using render::Renderer3D;
namespace {
// Names that live as long as the program, by the numbers of an enum.
template <std::size_t N, class Name> const char* lasting(std::size_t which, const Name& name, const char* unknown) {
    static const std::vector<std::string> names = [&] {
        const ThreadMemory memory;
        std::vector<std::string> out;
        for (std::size_t i = 0; i < N; ++i) out.push_back(text(name(i)));
        return out;
    }();
    return which < N ? names[which].c_str() : unknown;
}

struct Orders {
    std::vector<::SculptOrder> list;
    std::vector<render::mat4> at;

    void add(const Renderer3D::ModelViewPrimitive& p, bool good) {
        ::SculptOrder o{};
        o.draw = std::int64_t(p.drawInvocation);
        o.node = int(p.nodeIndex), o.mesh = int(p.meshIndex), o.part = int(p.primitiveIndex);
        o.first = int(p.firstIndex), o.count = int(p.indexCount);
        o.stream = int(p.vertexOverride.id), o.vertices = int(p.vertexOverrideCount);
        o.picture = int(p.maskBaseTexture.id);
        o.kind = int(p.skinning) | int(p.baked) << 1 | int(p.customGpuStream) << 2 | int(p.maskedMaterial) << 3 | int(p.maskVertexColors) << 4;
        o.good = good;
        o.alpha = p.maskAlpha, o.cutoff = p.maskCutoff;
        o.left = p.maskUvOffset.x, o.top = p.maskUvOffset.y, o.wide = p.maskUvScale.x, o.high = p.maskUvScale.y, o.turn = p.maskUvRotation;
        list.push_back(o), at.push_back(p.world);
    }
};
Orders staged(const Renderer3D::ModelViewProvenance& view, const render::Model& source) {
    Orders out;
    for (const auto& p : view.primitives) out.add(p, p.model == &source && p.colourCandidate && p.visible);
    return out;
}

::SculptAsk row(const SculptGpuPickRequest& r) {
    ::SculptAsk a{};
    a.generation = std::int64_t(r.generation), a.revision = std::int64_t(r.modelRevision), a.frame = std::int64_t(r.frameSerial);
    a.mesh = std::int64_t(r.meshId);
    a.width = r.width, a.height = r.height, a.x = r.x, a.y = r.y;
    return a;
}
int word(const std::array<std::uint8_t, 4>& c) {
    return int(std::uint32_t(c[0]) | std::uint32_t(c[1]) << 8 | std::uint32_t(c[2]) << 16 | std::uint32_t(c[3]) << 24);
}
} // namespace

const char* sculptGpuSubmittedViewReasonText(SculptGpuSubmittedViewReason reason) noexcept {
    return lasting<6>(std::size_t(reason), [](std::size_t i) { return nemi_fdg_sculpt_sent_text(::SentAs(i)); }, "unknown renderer submission");
}

SculptGpuSubmittedViewCheck validateSculptGpuSubmittedView(const Renderer3D::ModelViewProvenance& view, const Renderer3D::ModelSubmissionProvenance& submitted,
                                                           const render::Model& source, std::size_t selectedMesh, std::uint64_t expectedFrame) {
    using Reason = SculptGpuSubmittedViewReason;
    SculptGpuSubmittedViewCheck out;
    if (!expectedFrame || view.frameSerial != expectedFrame || submitted.frameSerial != expectedFrame) return out.reason = Reason::WrongFrame, out;
    if (!submitted.mainPassEncoded) return out;
    out.reason = Reason::Incomplete;
    if (!view.complete || !view.hasModel || submitted.truncated || selectedMesh >= source.meshes.size() ||
        submitted.commands.size() != view.primitives.size()) return out;
    const Orders asked = staged(view, source);
    Orders sent;
    for (const auto& c : submitted.commands) {
        const auto& q = c.source;
        sent.add(q, c.phase == 1u && c.kind == Renderer3D::ModelSubmissionKind::Direct && c.pipeline.valid() && q.model == &source && !q.batched &&
                        !q.gpuLodConditional && !q.lodFade && !q.alternativeMeshLod && !q.shaderVertexOffset && !q.translucent && q.colourCandidate);
    }
    std::int32_t checked[1] = {0};
    const SmallMemory memory;
    out.reason = Reason(nemi_fdg_sculpt_sent(items(std::span(asked.list)), items(std::span(asked.at)), items(std::span(sent.list)),
                                             items(std::span(sent.at)), int(selectedMesh), items(std::span(checked))));
    out.accepted = out.reason == Reason::Accepted;
    out.checkedPrimitives = std::size_t(checked[0]);
    return out;
}

bool sculptGpuPairedRendererViewsAccepted(const Renderer3D::ModelViewProvenance& selectedView, const Renderer3D::ModelSubmissionProvenance& selectedEncoded,
                                          const render::Model& selectedModel, std::size_t selectedMesh, const Renderer3D::ModelViewProvenance& blockerView,
                                          const Renderer3D::ModelSubmissionProvenance& blockerEncoded, const render::Model& blockerModel,
                                          std::size_t blockerMesh, std::uint64_t frame) {
    if (&selectedModel == &blockerModel || !validateSculptGpuSubmittedView(selectedView, selectedEncoded, selectedModel, selectedMesh, frame).accepted ||
        !validateSculptGpuSubmittedView(blockerView, blockerEncoded, blockerModel, blockerMesh, frame).accepted) return false;
    const auto stream = [](const Renderer3D::ModelViewProvenance& view, const render::Model& model, std::size_t mesh) {
        const auto orders = staged(view, model);
        return nemi_fdg_sculpt_stream(items(std::span(orders.list)), int(mesh));
    };
    const int a = stream(selectedView, selectedModel, selectedMesh), b = stream(blockerView, blockerModel, blockerMesh);
    return a && b && a != b;
}

bool prepareSculptGpuRendererMaskOccluder(const Renderer3D::ModelViewProvenance& view, const Renderer3D::ModelSubmissionProvenance& submitted,
                                          const SculptGpuMaskSceneCandidate& candidate, std::uint64_t frame, gfx::BufferHandle selectedGpuBuffer,
                                          SculptGpuVertexSource& output) {
    if (!candidate.model || !selectedGpuBuffer.valid() || candidate.mesh >= candidate.model->meshes.size() ||
        candidate.nodeWorld.size() != candidate.model->nodes.size() ||
        !validateSculptGpuSubmittedView(view, submitted, *candidate.model, candidate.mesh, frame).accepted) return false;
    const std::size_t vertices = candidate.model->vertices.size();
    const Orders orders = staged(view, *candidate.model);
    const int at = nemi_fdg_sculpt_blocker(items(std::span(orders.list)), items(std::span(orders.at)), int(candidate.mesh), int(vertices),
                                           int(selectedGpuBuffer.id));
    if (at < 0) return false;
    const auto& first = view.primitives[std::size_t(at)];
    SculptGpuVertexSource made;
    if (!prepareSculptGpuVertexSource(*candidate.model, candidate.mesh, candidate.nodeWorld, first.world, first.vertexOverride, first.vertexOverrideCount,
                                      {}, vertices, made) ||
        !sculptGpuMaskedOccluderInputsValid(made, selectedGpuBuffer)) return false;
    ::SculptOrder holes{};
    const auto& u = made.maskUniform;
    holes.kind = made.params.skinned != 0u;
    holes.picture = int(made.maskBaseTexture.id);
    holes.alpha = u.alpha[0], holes.cutoff = u.alpha[1];
    holes.left = u.uv0[0], holes.top = u.uv0[1], holes.wide = u.uv0[2], holes.high = u.uv0[3], holes.turn = u.uv1[0];
    if (!nemi_fdg_sculpt_same_holes(holes, orders.list[std::size_t(at)])) return false;
    output = std::move(made);
    return true;
}

SculptGpuPickEligibility sculptGpuPickEligibility(const render::Model& model, std::size_t selectedMesh) noexcept {
    const SmallMemory memory;
    std::vector<int> meshes;
    std::vector<std::uint8_t> coarse;
    for (const auto& node : model.nodes) meshes.push_back(node.mesh);
    for (const auto& mesh : model.meshes) coarse.push_back(!mesh.lods.empty());
    return SculptGpuPickEligibility(
        nemi_fdg_sculpt_pickable(render::whole(meshes), items(std::span(coarse)), int(std::min(selectedMesh, model.meshes.size()))));
}
const char* sculptGpuPickEligibilityReason(SculptGpuPickEligibility value) noexcept {
    return lasting<6>(std::size_t(value), [](std::size_t i) { return nemi_fdg_sculpt_pickable_text(::PickedAs(i)); }, "unknown model geometry policy");
}

SculptGpuColorPixelResult compareSculptGpuColorIdCoverage(const std::array<std::uint8_t, 4>& screenRgba, const std::array<std::uint8_t, 4>& triangleIdRgba,
                                                          const std::array<std::uint8_t, 3>& sceneClearRgb, int clearDistanceThreshold) noexcept {
    SculptGpuColorPixelResult out;
    std::int32_t apart[1] = {0};
    const int as = nemi_fdg_sculpt_covers(word(screenRgba), word(triangleIdRgba), word({sceneClearRgb[0], sceneClearRgb[1], sceneClearRgb[2], 0}),
                                          clearDistanceThreshold, items(std::span(apart)));
    out.verdict = SculptGpuColorPixelResult::Verdict(as);
    out.distanceFromClear = apart[0];
    out.triangleIdVisible = clearDistanceThreshold >= 0 && clearDistanceThreshold <= 765 && word(triangleIdRgba) != 0;
    return out;
}
SculptGpuDepthComparison compareSculptGpuDepthPixels(float sceneDepth01, float idDepth01, float tolerance) noexcept {
    const float apart = nemi_fdg_sculpt_depths(sceneDepth01, idDepth01, tolerance);
    return apart < 0 ? SculptGpuDepthComparison{} : SculptGpuDepthComparison{true, apart <= tolerance, apart};
}

std::array<std::uint8_t, 4> packSculptTriangleId(std::uint32_t triangleOrdinal) noexcept {
    const auto v = std::uint32_t(nemi_fdg_sculpt_colour(int(triangleOrdinal)));
    return {std::uint8_t(v), std::uint8_t(v >> 8), std::uint8_t(v >> 16), std::uint8_t(v >> 24)};
}
bool unpackSculptTriangleId(const std::array<std::uint8_t, 4>& rgba, std::uint32_t& ordinal) noexcept {
    const int triangle = nemi_fdg_sculpt_triangle(word(rgba));
    if (triangle >= 0) ordinal = std::uint32_t(triangle);
    return triangle >= 0;
}
bool SculptGpuPickRequest::valid() const noexcept { return nemi_fdg_sculpt_ask_valid(row(*this)); }

bool SculptGpuPickProtocol::consume(const SculptGpuPickRequest& captured, const SculptGpuPickPixel& sample, std::uint64_t currentModelRevision,
                                    std::uint64_t completedFrame, std::uint32_t currentWidth, std::uint32_t currentHeight,
                                    std::uint32_t& triangleOrdinal) noexcept {
    if (!pending_) return false;
    const int triangle = nemi_fdg_sculpt_answer(row(*pending_), row(captured), std::int64_t(currentModelRevision), completedFrame, currentWidth,
                                                currentHeight, word(sample.idRgba), sample.depth01, sample.depthAvailable);
    if (triangle == -2) return false; // invalid/stale responses never consume new request
    pending_.reset(); // a real reply (even a miss) completes this click
    if (triangle >= 0) triangleOrdinal = std::uint32_t(triangle);
    return triangle >= 0;
}

bool buildSculptSourceVertexMap(std::size_t modelVertices, std::size_t sourceVertices, std::span<const SkinSeamSplit::Clone> clones,
                                std::vector<std::uint32_t>& output) {
    if (modelVertices > 1000000u || sourceVertices > modelVertices) return false;
    std::vector<std::uint32_t> from, to, made(modelVertices);
    for (const auto& c : clones) from.push_back(c.source), to.push_back(c.target);
    const SmallMemory memory;
    if (!nemi_fdg_sculpt_sources(int(modelVertices), int(sourceVertices), items(std::span(from)), items(std::span(to)), items(std::span(made)))) return false;
    output = std::move(made);
    return true;
}
} // namespace nemi::vivid
