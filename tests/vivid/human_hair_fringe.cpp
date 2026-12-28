// VIVID MetaHuman shading round (museum vivid3): hair-card fringes, the skin diffusion profile in the
// appearance path, card texture inspection, the model shader's GLSL/MSL parity for the new lobes, and the
// alive idle face (natural blinks, lid rest, mild expressions, determinism, smoothness).
#include "engine/character/vivid/HumanHairFringe.h"
#include "engine/character/vivid/HumanAppearance.h"
#include "engine/character/vivid/HumanIdleFace.h"
#include "engine/character/vivid/HumanMouth.h"
#include "engine/render/GpuMaterialState.h"
#include "tests/render/ModelVariants.h"
#include "engine/render/MaterialSubsurface.h"
#include "engine/render/SubsurfaceShaders.h"
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>
using namespace nemi;
using namespace nemi::vivid;
namespace {
void req(bool ok, const char* what) { if (!ok) throw std::runtime_error(what); }

render::Model cardModel() {
    render::Model m;
    for (int i = 0; i < 8; ++i) { render::ModelVertex v; v.pos = {float(i & 1), float(i >> 1), 0}; m.vertices.push_back(v); }
    m.indices = {0, 1, 2, 1, 3, 2, 4, 5, 6, 5, 7, 6};
    render::Material skin; skin.name = "head_skin";
    render::Material hair; hair.name = "Hair_Cards"; hair.alpha = render::AlphaMode::Mask; hair.alphaCutoff = 0.4f; hair.shading = render::ShadingModel::Hair;
    m.materials = {skin, hair};
    render::MeshDef mesh; mesh.name = "mesh";
    render::Primitive a; a.firstIndex = 0; a.indexCount = 6; a.firstVertex = 0; a.vertexCount = 4; a.material = 0;
    render::Primitive b; b.firstIndex = 6; b.indexCount = 6; b.firstVertex = 4; b.vertexCount = 4; b.material = 1; b.morphTargets = 2;
    b.morphDeltas.assign(2 * 4 * 6, 0.0f);
    mesh.primitives = {a, b};
    m.meshes.push_back(mesh);
    render::Node n; n.name = "root"; n.mesh = 0; m.nodes.push_back(n);
    m.finalize();
    return m;
}

void fringes() {
    auto m = cardModel();
    const auto isCard = [](const render::Material& x) { return x.name == "Hair_Cards"; };
    req(addHumanHairFringes(m, isCard) == 1, "one fringe twin per card primitive");
    req(addHumanHairFringes(m, isCard) == 0, "fringes are not doubled");
    const auto& prims = m.meshes[0].primitives;
    req(prims.size() == 3 && m.materials.size() == 3, "twin and its material appended");
    const auto& twin = prims[2];
    req(twin.firstIndex == 6 && twin.indexCount == 6 && twin.firstVertex == 4 && twin.vertexCount == 4, "twin shares the card's span");
    req(twin.morphAliasMesh == 0 && twin.morphAliasPrimitive == 1 && twin.morphDeltas.empty(), "twin borrows the morph texels");
    req(isHumanHairFringe(m.materials[2]) && m.materials[2].baseColor.w == 0, "fringe hidden until armed");

    auto materials = m.materials;
    materials[1].baseColor = {0.2f, 0.1f, 0.05f, 1};
    req(syncHumanHairFringes(materials) == 1, "fringe armed from an alpha-tested source");
    const auto& f = materials[2];
    req(f.coverageFringe && f.alpha == render::AlphaMode::Blend && f.alphaCutoff == 0.4f && !f.castShadow && f.transparent,
        "fringe: blended, cutoff of its twin, no shadow");
    req(f.baseColor.x == 0.2f && f.shading == render::ShadingModel::Hair, "fringe follows the look of its source");
    auto fitted = materials;
    fitted[1].name = "Hair";
    fitted[2].name = "Hair#vivid-fringe";
    fitted[1].humanProfile = {.25f,.43f};
    for (int i=0; i<2; ++i) {
        req(syncHumanHairFringes(fitted,HairCardLayout::FittedQuarterAtlas)==1, "paired fitted cards");
        req(fitted[1].humanProfile.x==6.25f && fitted[2].humanProfile.x==6.25f &&
            fitted[1].humanProfile.y==.43f && fitted[2].coverageFringe, "footprint profile on both passes");
    }
    syncHumanHairFringes(fitted);
    req(fitted[1].humanProfile.x==.25f, "authored layout restores shine");
    fitted[1].humanProfile.x=2.25f;
    syncHumanHairFringes(fitted,HairCardLayout::FittedQuarterAtlas);
    req(fitted[2].humanProfile.x==2.25f, "procedural strips preserve coverage mode");
    fitted[1].humanProfile.x=.25f;
    fitted[1].alpha=render::AlphaMode::Blend;
    syncHumanHairFringes(fitted,HairCardLayout::FittedQuarterAtlas);
    req(fitted[1].humanProfile.x==.25f && !fitted[2].coverageFringe, "unpaired source stays unfiltered");
    // The GPU material state must tell the twins apart (a fringe never batches with its source).
    auto plain = f; plain.coverageFringe = false;
    req(render::gpuMaterialStateHash(m, f) != render::gpuMaterialStateHash(m, plain), "coverageFringe in the material hash");

    materials[1].alpha = render::AlphaMode::Blend;   // no edge to soften: invisible fringe
    req(syncHumanHairFringes(materials) == 0 && !materials[2].coverageFringe && materials[2].baseColor.w == 0, "blended source: fringe off");
}

void cardTextures() {
    render::Model m;
    render::Image opaque; opaque.width = opaque.height = 1; opaque.rgba = {255, 255, 255, 255};
    render::Image atlas; atlas.width = 4; atlas.height = 1; atlas.rgba = {0, 90, 10, 0, 255, 200, 250, 255, 128, 120, 3, 128, 0, 30, 70, 0};
    render::Image coverage; coverage.width = 2; coverage.height = 1; coverage.rgba = {40, 30, 20, 0, 40, 30, 20, 255};
    m.images = {opaque, atlas, coverage};
    render::Material a; a.baseTex = 0; render::Material b; b.baseTex = 1; render::Material c; c.baseTex = 2; render::Material none;
    const auto ta = inspectHumanCardTexture(m, a), tb = inspectHumanCardTexture(m, b), tc = inspectHumanCardTexture(m, c), tn = inspectHumanCardTexture(m, none);
    req(ta.known && ta.opaque && !ta.attributeAtlas, "1x1 white lash image is opaque");
    req(tb.known && !tb.opaque && tb.attributeAtlas, "R = A coverage atlas detected");
    req(tc.known && !tc.opaque && !tc.attributeAtlas, "plain RGBA coverage is not an attribute atlas");
    req(!tn.known, "no texture: unknown");
}

void skinProfile() {
    render::Model m;
    render::Material s; s.name = "face_skin"; render::Material l; l.name = "lashes"; l.alpha = render::AlphaMode::Mask;
    m.materials = {s, l};
    HumanAppearance look; look.materials["face_skin"] = "skin"; look.materials["lashes"] = "lashes";
    applyHumanAppearance(m, look);
    const auto& skin = m.materials[0];
    req(skin.shading == render::ShadingModel::Skin, "MetaHuman skin role uses the VIVID skin BRDF");
    const auto& b = skin.subsurface;
    req(b.mode == render::SubsurfaceMode::Volume && render::subsurfaceShaderActive(skin), "skin scatters through the universal subsurface block");
    req(std::fabs(b.mfp.x - 0.0012f) < 1e-6f && b.mfp.x > b.mfp.y && b.mfp.y > b.mfp.z && b.mfp.z > 0, "mean free path in metres, red > green > blue");
    req(b.thickness > 0.005f && b.thickness < 0.05f && b.strength > 0.3f && b.localLights, "transmission depth, strength, lamps");
    HumanAppearance dark = look; dark.values["skin.melanin"] = 1;
    render::Model m2; m2.materials = {s, l}; applyHumanAppearance(m2, dark);
    req(m2.materials[0].subsurface.mfp.z < b.mfp.z && m2.materials[0].subsurface.mfp.x == b.mfp.x, "melanin shortens the blue path only");
    const auto& lash = m.materials[1];
    req(lash.shading == render::ShadingModel::Hair && lash.alpha == render::AlphaMode::Mask && lash.humanProfile.x < 1.5f, "lashes: hair lobes, alpha-tested core");
    HumanAppearance procedural = look; procedural.values["lashes.procedural"] = 1;
    render::Model m3; m3.materials = {s, l}; applyHumanAppearance(m3, procedural);
    req(m3.materials[1].humanProfile.x > 3.5f, "procedural lashes flag (+4)");
}

void shaderParity() {
    render::ModelVariant person;
    person.normalMap = person.skinned = true;
    const auto plain = test::chosen(person);
    const std::string glsl = test::terms(plain.fragment), msl = test::terms(plain.metal);
    // Strand light and shine, cards that keep their share of a pixel, how strands differ, one bright lamp behind the cornea, veins, oil on the skin.
    for (const char* key : {"hair_shine", "hair_light", "hair_cover", "0.060625/max", "0.42+0.58*smoothstep0.12,0.62", "key_light", "gathered", "0.86,0.42,0.38",
                            "0.15+0.35*clamp", "material.misc.x<0.0"}) {
        req(test::has(glsl, key), "GLSL model shader lacks a VIVID term");
        req(test::has(msl, key), "MSL model shader lacks a VIVID term (GLSL/MSL out of step)");
    }
    // Skin with a block of its own for what is under it scatters there and nowhere else.
    person.subsurface = true;
    const auto inner = test::chosen(person);
    for (const auto& [with, without] : {std::pair{test::terms(test::body(inner.fragment)), test::terms(test::body(plain.fragment))},
                                       std::pair{test::terms(test::body(inner.metal)), test::terms(test::body(plain.metal))}}) {
        req(test::has(with, "=through") && test::has(with, "from_lamps") && !test::has(without, "from_lamps"), "skin does not use the subsurface block");
        req(test::has(without, "0.65,0.19,0.12") && !test::has(with, "0.65,0.19,0.12"), "skin scatters twice");
    }
}

void mouth() {
    auto m = cardModel();
    m.materials[1].name = "head_teeth_shader"; m.materials[1].alpha = render::AlphaMode::Opaque; m.materials[1].roughness = 0.2f;
    for (int i = 4; i < 8; ++i) m.vertices[std::size_t(i)].pos.z = -0.01f * float(i - 4);   // incisor at z 0, back -3 cm
    const int n = occludeHumanMouth(m, [](const render::Material& x) { return x.name.find("teeth") != std::string::npos; });
    req(n == 4, "teeth vertices occluded");
    const auto ao = [&](int i) { return float(m.vertices[std::size_t(i)].color >> 24) / 255.0f; };
    req((m.vertices[7].color & 0xffu) < (m.vertices[4].color & 0xffu), "direct light darkened toward the back");
    req(ao(4) > 0.5f && ao(4) < 0.6f && ao(7) < ao(5) && ao(7) < 0.3f, "cavity occlusion: front shaded, back dark");
    req(m.vertices[0].color == 0xffffffffu, "skin vertices untouched");
    const auto& t = m.materials[1];
    req(t.vertexOcclusion && t.roughness >= 0.45f && t.baseColor.z < t.baseColor.x, "teeth: AO, ivory, rougher");
}

void idleAlive() {
    HumanIdleFaceSettings s; s.seed = 11; s.expressions = true; s.expressionPeriod = 22; s.expressionIntensity = 0.3f;
    s.subtle = true; s.microMotion = 1; s.lidRest = 0.12f;
    req(s.valid(), "museum settings valid");
    FaceController a, b;
    int blinks = 0; bool closed = false; float lastBlink = -10, minGap = 100, wide = 0, brow = 0, minLid = 1, maxStep = 0;
    FaceFrame prev{};
    for (int f = 0; f < 90 * 60; ++f) {
        const float t = float(f) / 60.0f;
        req(humanIdleFace(a, t, s) && humanIdleFace(b, t, s), "idle refused");
        a.snap(); b.snap();
        for (std::size_t k = 0; k < kChannelCount; ++k) req(a.frame().values[k] == b.frame().values[k], "alive idle not deterministic");
        const float lid = a.frame().value(Channel::EyeBlinkLeft);
        minLid = std::min(minLid, lid);
        if (!closed && lid > 0.9f) { ++blinks; minGap = std::min(minGap, t - lastBlink); lastBlink = t; closed = true; }
        if (lid < 0.5f) closed = false;
        wide = std::max(wide, a.frame().value(Channel::EyeWideLeft));
        brow = std::max(brow, a.frame().value(Channel::BrowInnerUp));
        if (f > 0)
            for (Channel c : {Channel::BrowInnerUp, Channel::MouthSmileLeft, Channel::MouthPressLeft, Channel::CheekSquintLeft})
                maxStep = std::max(maxStep, std::fabs(a.frame().value(c) - prev.value(c)));
        prev = a.frame();
    }
    std::printf("alive idle: %d blinks / 90 s, min gap %.2f s, lid rest %.3f, eyeWide max %.3f, browInnerUp max %.3f, drift step max %.4f\n",
                blinks, double(minGap), double(minLid), double(wide), double(brow), double(maxStep));
    req(blinks >= 12 && blinks <= 45, "natural blink rate (8-30 per minute)");
    req(minGap > 0.3f, "blinks separated (double blinks 0.36 s apart)");
    req(minLid >= 0.11f, "relaxed upper lid: no wide-open stare");
    req(wide < 0.02f, "subtle museum faces never widen the eyes");
    req(brow > 0.02f && brow < 0.35f, "brow drift present and small");
    req(maxStep < 0.02f, "idle drift is smooth frame to frame");
    // The original idle is unchanged when the alive options are off.
    HumanIdleFaceSettings old; old.seed = 11;
    FaceController c; req(humanIdleFace(c, 1.7f, old), "old idle"); c.snap();
    req(std::fabs(c.frame().value(Channel::EyeBlinkLeft) - humanIdleBlink(1.7f + humanIdleHash(11, 991u) * 6.0f)) < 1e-6f &&
        c.frame().value(Channel::BrowInnerUp) == 0, "legacy blink timing kept");
    HumanIdleFaceSettings bad = s; bad.lidRest = 0.9f; req(!bad.valid(), "lid rest bounded");
}
} // namespace

int main() {
    try {
        fringes(); cardTextures(); skinProfile(); shaderParity(); mouth(); idleAlive();
    } catch (const std::exception& ex) {
        std::fprintf(stderr, "vivid_human_hair_fringe FAILED: %s\n", ex.what());
        return 1;
    }
    std::puts("vivid_human_hair_fringe: ok");
    return 0;
}
