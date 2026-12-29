// Optional Basis Universal / UASTC transcoding bridge for KTX2 containers.
// The actual codec must be provided by the host application. This boundary
// validates both the source header/index and the resulting mip/face layout.
#pragma once
#include "TextureAsset.h"
#include <functional>
#include <string>
#include <string_view>

namespace nemi::render {

using Ktx2Transcoder = std::function<bool(std::string_view encoded,
                                         CompressedImage& decoded,
                                         std::string& error)>;

// What the head of a file says, checked with the places of its levels. The code is engine/fledge/ktx2_check.fdg.
struct Ktx2Head {
    int width = 0, height = 0, depth = 1, layers = 1, faces = 1;
    int mips = 0;
    bool oneD = false, volume = false, basis = false;
};
bool inspectKtx2(std::string_view file, Ktx2Head& out, std::string& error);

// Whether every level has exactly the bytes of its layers, faces and slices, so that all of it can go to the graphics card.
bool validateTranscodedImage(const CompressedImage& image, std::string& err);

inline bool parseKtx2WithTranscoder(std::string_view encoded,
                                    const Ktx2Transcoder& transcoder,
                                    CompressedImage& out, std::string& error) {
    out={};error.clear();
    Ktx2Head source;
    if(!inspectKtx2(encoded,source,error))return false;
    if(!source.basis) {
        if(!parseKtx2(std::string(encoded),out,error))return false;
        if(!validateTranscodedImage(out,error)){out={};return false;}
        return true;
    }
    if(!transcoder) {
        error="KTX2 BasisLZ/UASTC codec not installed";
        return false;
    }
    try {
        if(!transcoder(encoded,out,error)){
            out={};
            if(error.empty())error="KTX2 BasisLZ/UASTC transcoding failed";
            return false;
        }
    } catch (...) {
        out={};
        error="KTX2 transcoder threw an exception";
        return false;
    }
    // A pluggable transcoder must not reinterpret the source dimensionality,
    // lose authored mip levels or omit array/cube faces.
    if(out.width!=source.width || out.height!=source.height ||
       out.depth!=source.depth || out.arrayLayers!=source.layers ||
       out.faces!=source.faces || out.oneDimensional!=source.oneD ||
       out.threeDimensional!=source.volume ||
       out.levels.size()!=size_t(source.mips) ||
       !validateTranscodedImage(out,error)) {
        out={};
        if(error.empty()) error="KTX2 transcoder changed the source topology";
        return false;
    }
    error.clear();
    return true;
}

inline gfx::TextureHandle uploadKtx2WithTranscoder(
        gfx::Device& device, std::string_view encoded,
        const Ktx2Transcoder& codec, const TextureUploadOptions& options,
        std::string& error) {
    CompressedImage decoded;
    if(!parseKtx2WithTranscoder(encoded,codec,decoded,error))return {};
    return uploadContainerTexture(device,decoded,options,error);
}

} // namespace nemi::render
