        auto view=Json::object();view.set("model",Json::string(viewPath));view.set("height",Json::number(1.8));
        auto def=Json::object();def.set("view",view);
        if(ws_.project.rules.findType(type)<0){
            def.set("name",Json::string(params.getStr("name").empty()?type:params.getStr("name")));
            auto move=Json::object();move.set("speed",Json::number(3.));def.set("move",move);
            auto health=Json::object();health.set("max",Json::number(100.));def.set("health",health);
        }
        auto value=Json::object();value.set(type,def);
        auto args=Json::object();args.set("path",Json::string("types"));args.set("value",value);
