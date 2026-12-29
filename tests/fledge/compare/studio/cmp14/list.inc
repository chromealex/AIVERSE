        auto result=Json::object();auto ext=Json::array();
        for(const auto& c:doc["clips"].items())if(c.has("file")){auto e=Json::object();e.set("name",c["name"]);e.set("file",c["file"]);ext.push(e);}
        result.set("external",ext);