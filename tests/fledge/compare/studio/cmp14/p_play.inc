        for(const char* flag:{"positions","amounts","removeDead"})
            if(params[flag].type()!=Json::Type::Bool)throw std::runtime_error("Invalid play review options");
        
        Json p=Json::object(),r=Json::object();
        if(states.has("spawn")) {
            if(!params.getBool("actorSpawn") || params.getBool("positions") ||
               params.getBool("amounts") || params.getBool("removeDead"))
                throw std::runtime_error("Choose only the local player spawn for an actor map");
            p.set("actorSpawn",states["spawn"]);
        } else if(params.getBool("actorSpawn")) {
            throw std::runtime_error("Spawn review requires an actor map");
        }
        p.set("entities",states["entities"]);p.set("positions",params["positions"]);
        p.set("amounts",params["amounts"]);p.set("removeDead",params["removeDead"]);