            if((params.has("direction")&&!params["direction"].isString())||
               (params.has("expectedToken")&&!params["expectedToken"].isString()))
                throw std::runtime_error("Invalid dependency page selection");
            const auto depth=read("depth",16,0,16),offset=read("offset",0,0,65536),limit=read("limit",50,1,100);
