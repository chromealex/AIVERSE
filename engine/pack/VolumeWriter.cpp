#include "VolumeWriter.h"
#include "VolumeFormat.h"
#include <cstring>

namespace aiverse::volume {
pack::PackWriter buildPack(const Field& field) {
    field.validate();
    auto layout=field.layout;
    const size_t stride=layout.stride();
    pack::PackWriter writer;
    auto add=[&](const std::string& path,std::string bytes) {
        std::string error;
        if (!writer.addData(path,std::move(bytes),&error)) throw std::runtime_error(error);
    };
    std::string index;
    Archive archive(&index);
    detail::index(archive,layout);
    add(detail::manifest,std::move(index));
    for (uint32_t frame=0;frame<layout.frames;++frame) {
        const auto* src=field.bytes.data()+frame*layout.frameBytes();
        for (uint32_t level=0;level<layout.levels();++level) {
            const Size s=layout.dimensions(level);
            for (uint32_t z=0;z<s.z;z+=blockEdge)
                for (uint32_t y=0;y<s.y;y+=blockEdge)
                    for (uint32_t x=0;x<s.x;x+=blockEdge) {
                        Block key{frame,level,x/blockEdge,y/blockEdge,z/blockEdge};
                        const auto extent=key.extent(layout);
                        std::string data(size_t(extent.count()*stride),'\0');
                        char* dst=data.data();
                        for (uint32_t k=0;k<extent.z;++k)
                            for (uint32_t j=0;j<extent.y;++j) {
                                auto offset=detail::position(layout.size,x<<level,(y+j)<<level,(z+k)<<level);
                                if (!level) {
                                    std::memcpy(dst,src+offset*stride,extent.x*stride);
                                    dst+=extent.x*stride;
                                } else {
                                    for (uint32_t i=0;i<extent.x;++i) {
                                        std::memcpy(dst,src+(offset+(i<<level))*stride,stride);
                                        dst+=stride;
                                    }
                                }
                            }
                        add(key.path(),std::move(data));
                    }
        }
    }
    return writer;
}
} // namespace aiverse::volume
