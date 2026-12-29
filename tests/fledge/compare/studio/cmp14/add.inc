            if(name.empty()||name.size()>64)throw std::invalid_argument("Имя клипа: 1..64 символа");
            if(doc["clips"].size()>=64)throw std::runtime_error("Не больше 64 клипов");
            for(const auto& c:doc["clips"].items())if(c.getStr("name")==name)throw std::runtime_error("Клип «"+name+"» уже есть");
            auto c=Json::object();c.set("name",Json::string(name));
c.set("file",params["beside"]);            if(!params.getStr("clip").empty())c.set("clip",Json::string(params.getStr("clip")));
            doc.member("clips").push(c);