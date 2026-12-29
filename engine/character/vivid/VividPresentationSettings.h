// VIVID project/presentation settings. Quality is NOT part of HumanDNA,
// gameplay ECS, network saves, or the Renderer3D backend implementation.
// Values are resolved before preparing a Model and retained by the host.
#pragma once
#include "HumanMaterials.h"
#include "HumanGroom.h"
#include "engine/data/Json.h"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>

namespace nemi::vivid {

struct VividPresentationSettings {
    HumanMaterialQuality materialQuality = HumanMaterialQuality::High;
    GroomQuality groomQuality = GroomQuality::High;

    // Reading and writing is Fledge: engine/fledge/people_show.fdg.
    static bool parseMaterialQuality(const std::string& value,HumanMaterialQuality& output) noexcept;
    static bool parseGroomQuality(const std::string& value,GroomQuality& output) noexcept;
    bool valid() const noexcept {
        return int(materialQuality)<=int(HumanMaterialQuality::High) && int(groomQuality)<=int(GroomQuality::High);
    }
    Json toJson() const;
    static VividPresentationSettings fromJson(const Json& data);
    static VividPresentationSettings loadFile(const std::string& path) {
        if(path.empty()) throw std::invalid_argument("VIVID empty presentation path");
        std::error_code ec;
        const auto bytes=std::filesystem::file_size(path,ec);
        if(ec || bytes>16384)
            throw std::runtime_error("VIVID missing or oversized presentation settings");
        return fromJson(Json::parseFile(path));
    }
    // Publish only after a fully validated write. Leave last-good file alone
    // if writing fails. Caller controls the path and the host's file policy.
    bool saveFile(const std::string& path,std::string* error=nullptr) const {
        try {
            if(path.empty())throw std::invalid_argument("VIVID empty presentation path");
            const auto text=toJson().dump(2);
            const auto temporary=path+".vivid.tmp";
            {
                std::ofstream out(temporary,std::ios::binary|std::ios::trunc);
                if(!out)throw std::runtime_error("VIVID presentation temp open failed");
                out.write(text.data(),std::streamsize(text.size()));
                out.flush();
                if(!out)throw std::runtime_error("VIVID presentation write failed");
            }
            std::error_code ec;
            std::filesystem::rename(temporary,path,ec);
            if(ec)throw std::runtime_error(
                "VIVID presentation atomic replacement failed: "+ec.message());
            if(error)error->clear();
            return true;
        } catch(const std::exception& e) {
            if(error)*error=e.what();
            return false;
        }
    }
};

} // namespace nemi::vivid
