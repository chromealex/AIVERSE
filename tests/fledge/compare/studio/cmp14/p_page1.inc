            const auto read=[&](const char* key,int64_t def,int64_t min,int64_t max){
                if(!params.has(key))return def;
                const auto v=params.getInt(key,-1);
                if(!params[key].isNumber()||params[key].numberLiteral()!=std::to_string(v)||v<min||v>max)
                    throw std::runtime_error("Invalid dependency page parameter");
                return v;
            };
