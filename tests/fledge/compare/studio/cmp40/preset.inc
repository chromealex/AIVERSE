HumanLookPreset HumanLookPreset::read(const Json& doc) {
    HumanLookPreset preset;
    if(doc["version"].isNumber() && doc["version"].toDouble()==2) {
        require(doc.isObject() && doc.members().size()==4 && doc.has("face") &&
                doc.has("look") && doc["modelGuid"].isString(),"Invalid model preset");
        preset.modelGuid=doc.getStr("modelGuid");
        require(preset.modelGuid.size()==32 &&
                preset.modelGuid.find_first_not_of("0123456789abcdefABCDEF")==std::string::npos,
                "Invalid preset model GUID");
        preset.face=doc["face"];
        if(!preset.face.isNull()) (void)HumanFaceShape::fromJson(preset.face);
        preset.look=doc["look"];
    } else preset.look=doc;
    const auto appearance=HumanAppearance::fromJson(preset.look);
    for(const auto& [material,role]:appearance.materials)
        if(preset.look["materials"].getStr(material)!=role)
            preset.look.member("materials").set(material,Json::string(role));
    return preset;
}
Json HumanLookPreset::document() const {
    if(modelGuid.empty()) {
        require(face.isNull(),"Face requires a source model");
        return look;
    }
    auto doc=Json::object();
    doc.set("version",Json::number(int64_t(2)));
    doc.set("look",look);
    doc.set("modelGuid",Json::string(modelGuid));
    doc.set("face",face);
    return doc;
}
Json HumanLookPreset::result(const std::string& name) const {
    auto out=Json::object();
    out.set("name",Json::string(name));
    out.set("look",look);
    if(!modelGuid.empty()) {
        out.set("modelGuid",Json::string(modelGuid));
        out.set("face",face);
    }
    return out;
}
