        const size_t count=zones.isArray()?zones.size():0;
        if(input.has("index")){
            const double index=input["index"].toDouble();
            if(!input["index"].isNumber() || !std::isfinite(index) || index!=std::floor(index) || index< -2 || index>=double(count))
                throw std::runtime_error("Unknown erosion zone");
            erosionHighlight_=int(index);
            erosionHighlightDocument_=document;
        }
        Json result=Json::object(),names=Json::array();
        for(size_t i=0;i<count;++i)names.push(Json::string(zones[i].getStr("id")));
        result.set("zones",std::move(names));
