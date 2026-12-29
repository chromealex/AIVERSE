        const std::string type=params.getStr("type");
        if(type.empty()||type.size()>48||!std::all_of(type.begin(),type.end(),[](unsigned char c){return std::isalnum(c)||c=='_';})||std::isdigit((unsigned char)type[0]))
            throw std::invalid_argument("Имя типа: латиница, цифры и _ (до 48 символов)");
        const std::string asset=params.getStr("path");
        namespace fs=std::filesystem;
        const fs::path relative(asset);
        if(asset.empty()||relative.is_absolute()||asset.find("..")!=std::string::npos||(relative.extension()!=".glb"&&relative.extension()!=".gltf"))
            throw std::invalid_argument("Нужна модель персонажа .glb из content");
