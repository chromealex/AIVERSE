// Fixed CPU mesh or cutout sprite, shared by the baker and the normal model draw path.
// Build before upload. No GPU readback or references to live editor objects.
#pragma once
#include "CapturedBake.h"
#include "../render/LightmapUv.h"
#include "../render/Renderer3D.h"
#include <stdexcept>

namespace aiverse::bake {
struct StaticSurface {
    std::string id;
    render::MeshBuilder mesh;
    std::vector<float2> uv2;
    std::vector<float2> uv;
    int width = 0, height = 0;
    std::vector<uint8_t> rgba;
    float cutoff = 0.5f;

    static StaticSurface sprite(std::string id, const float3 (&corners)[4], int width, int height,
                                std::vector<uint8_t> pixels) {
        StaticSurface s;
        s.id = std::move(id);
        s.width = width; s.height = height; s.rgba = std::move(pixels);
        const auto normal = render::normalize(render::cross(corners[1]-corners[0],corners[2]-corners[0]));
        for (const auto& p : corners) s.mesh.addVertex(p,normal,0xffffffffu);
        s.mesh.addTriangle(0,1,2); s.mesh.addTriangle(0,2,3);
        s.uv = s.uv2 = {{0,0},{1,0},{1,1},{0,1}};
        return s;
    }
    std::string path() const { return "surface:" + id; }
    std::unique_ptr<render::Model> model() const {
        if (id.empty() || mesh.empty() || uv2.size()!=mesh.vertexCount() ||
            (!uv.empty() && uv.size()!=uv2.size())) throw std::invalid_argument("Invalid static lightmap mesh");
        for (auto index : mesh.indices()) if (index >= uv2.size()) throw std::invalid_argument("Invalid surface index");
        for (auto p : uv2) if (!(p.x>=0 && p.x<=1 && p.y>=0 && p.y<=1))
            throw std::invalid_argument("Static lightmap UV outside [0,1]");
        render::Material material;
        if (!rgba.empty() || width || height) {
            if (width<1 || height<1 || width>8192 || height>8192 || rgba.size()!=size_t(width)*height*4 ||
                uv.empty() || !(cutoff>=0 && cutoff<=1)) throw std::invalid_argument("Invalid cutout texture");
            material.doubleSided=true; material.alpha=render::AlphaMode::Mask;
            material.alphaCutoff=cutoff; material.baseTex=0;
        }
        auto result=render::modelFromParts(path(),{{id,&mesh,material,mat4{}}});
        if (!rgba.empty()) {
            auto& image=result->images.emplace_back();
            image.width=width; image.height=height; image.rgba=rgba; image.name=path();
        }
        for (size_t i=0;i<uv2.size();++i) {
            render::setLightmapUv(result->vertices[i],uv2[i]);
            if (!uv.empty()) result->vertices[i].uv=uv[i];
        }
        result->meshes[0].primitives[0].lightmapUv=true;
        return result;
    }
    void capture(CapturedBake& target, const mat4& world = {}) const {
        CapturedBake::Draw draw;
        draw.path=path(); draw.nodeWorld={world,world}; draw.still={1,1};
        target.draws.push_back(std::move(draw));
        target.surfaces.try_emplace(path(),std::make_shared<const StaticSurface>(*this));
    }
};
} // namespace aiverse::bake
