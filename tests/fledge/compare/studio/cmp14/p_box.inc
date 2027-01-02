                    if(componentId=="OrientedBoxCollider"){
                        editOrientedCollider(box,values);
                        continue;
                    }
                    if(box.has("yaw") ||
                       box["min"].size()!=3 || box["max"].size()!=3)
                        throw std::runtime_error("Select an editable axis-aligned box.");
                    for(const auto& [key,value]:values.members()){
                        if(key=="ledge"){
                            if(value.type()!=Json::Type::Bool)throw std::runtime_error("Expected a ledge checkbox value.");
                            if(values.getBool("ledge"))box.set("ledge",value);
                            else box.erase("ledge");
                            continue;
                        }
                        const auto axis=key.size()==4?std::string_view("XYZ").find(key.back()):std::string_view::npos;
                        const auto bound=key.substr(0,3);
                        if((bound!="min" && bound!="max") || axis==std::string_view::npos || !value.isNumber())
                            throw std::runtime_error("Invalid collider coordinate.");
                        box.member(bound).at(axis)=value;
                    }
                    for(size_t axis=0;axis<3;++axis)
                        if(box["min"][axis].toDouble()>=box["max"][axis].toDouble())
                            throw std::runtime_error("Each minimum must be less than its maximum.");
                