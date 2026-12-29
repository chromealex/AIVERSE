            auto& list=doc.member("clips").itemsMut();const auto before=list.size();
            std::erase_if(list,[&](const Json& c){return c.getStr("name")==params.getStr("name")&&c.has("file");});
            if(list.size()==before)throw std::runtime_error("Нет такого внешнего клипа");
