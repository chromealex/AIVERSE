            if(!values.isObject() || values.members().empty())throw std::runtime_error("Missing property values");
            if(values.members().size()>64)throw std::runtime_error("Too many properties");
            std::vector<std::string> targets;
            if(params["entityIds"].isArray()){for(const auto& v:params["entityIds"].items())if(v.isString())targets.push_back(v.str());}
            else targets.push_back(params.getStr("entityId"));
            if(targets.empty() || targets.size()>10000)throw std::runtime_error("Invalid entity list");
