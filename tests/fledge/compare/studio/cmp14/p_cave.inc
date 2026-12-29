            const auto& b=input["budgets"];
            if(!b.isObject())throw std::invalid_argument("Caverns budgets object");
            const auto bytes=[&](const char* key){
                const auto& v=b[key];const auto n=v.toDouble();
                if(!v.isNumber()||!std::isfinite(n)||std::trunc(n)!=n||n<4||n>2147483648.||int64_t(n)%4)
                    throw std::invalid_argument(std::string("Caverns invalid byte budget: ")+key);
                return size_t(n);
            };
            budget={bytes("perSourceBytes"),bytes("perShardBytes"),bytes("deviceBytes"),
                    bytes("perSourceUploadBytes"),bytes("perShardUploadBytes"),bytes("deviceUploadBytes"),true};
            if(budget.perSourceBytes>budget.perShardBytes||budget.perShardBytes>budget.deviceBytes||
               budget.perSourceUploadBytes>budget.perShardUploadBytes||budget.perShardUploadBytes>budget.deviceUploadBytes)
                throw std::invalid_argument("Caverns budgets must ascend source/shard/device");
