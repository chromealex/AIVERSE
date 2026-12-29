static Json oldTextures(const Dev* device_) {
    static const char* formats[]={"RGBA8","R8","Depth","RGBA32F","ETC2_RGB8","ETC2_RGBA8","BC1","BC3","BC7","ASTC_4x4","ASTC_6x6",
        "RGBA8_sRGB","RGBA16F","BC4","BC5","EAC_R11","RG8","R16F","RG16F","R32F","RG32F","BC6H_UFloat","BC6H_SFloat",
        "BC1_sRGB","BC3_sRGB","BC7_sRGB","ETC2_RGB8_sRGB","ETC2_RGBA8_sRGB","ASTC_4x4_sRGB","ASTC_6x6_sRGB"};
    Json list=Json::array();
    size_t total=0;
    for(const auto& t:device_->textureResources()){
        Json o=Json::object();
        const size_t f=size_t(t.format);
        static constexpr const char* dimensions[]={"1D","2D","3D","2D Array","Cube","Cube Array"};
        const size_t dimension=size_t(t.dimension);
        o.set("dimension",Json::string(dimension<std::size(dimensions)?dimensions[dimension]:"Unknown"));
        o.set("id",Json::number(int64_t(t.handle.id)));
        o.set("format",Json::string(f<sizeof(formats)/sizeof(formats[0])?formats[f]:"?"));
        o.set("width",Json::number(int64_t(t.width)));o.set("height",Json::number(int64_t(t.height)));
        o.set("depth",Json::number(int64_t(t.depth)));o.set("layers",Json::number(int64_t(t.arrayLayers)));
        o.set("mips",Json::number(int64_t(t.mipLevels)));o.set("samples",Json::number(int64_t(t.sampleCount)));
        o.set("renderTarget",Json::fromBool(t.renderTarget));o.set("bytes",Json::number(int64_t(t.estimatedBytes)));
        total+=t.estimatedBytes;
        list.push(std::move(o));
    }
    Json out=Json::object();
    out.set("textures",list);out.set("totalBytes",Json::number(int64_t(total)));
    return out;
}
