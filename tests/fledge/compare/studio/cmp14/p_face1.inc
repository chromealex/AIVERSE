        std::map<std::string,float> defaults;
        std::map<std::string,std::array<float,3>> vectors;
        for(const auto& morph:draft["morphs"].items()) {
            const std::string name=morph.getStr("parameter");
            defaults.try_emplace(name,0.f);
        }
        for(const auto& op:draft["rig"].items()) {
            const auto name=op.getStr("weightParameter");
            if(!name.empty())defaults.try_emplace(name,1.f);
            for(const char* key:{"target","pole","translationParameter",
                                 "rotationParameter","scaleParameter"}) {
                const auto param=op.getStr(key);
                if(!param.empty())vectors.try_emplace(param,
                    std::array<float,3>{0.f,0.f,0.f});
            }
        }
        for(const auto& item:vectors)
            if(defaults.contains(item.first))
                throw std::invalid_argument("Facial input declared as both scalar and vector: "+item.first);
