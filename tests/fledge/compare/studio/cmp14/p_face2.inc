        if(!values.isObject() || values.size()>256 ||
           (!vectors.isNull() && !vectors.isObject()) ||
           vectors.size()>256)
            throw std::invalid_argument("Facial inputs must be bounded typed objects");
        auto candidate=values_;
        auto vectorCandidate=vectors_;
        for(const auto& [name,value]:values.members()) {
            const auto it=candidate.find(name);
            if(it==candidate.end() || !value.isNumber())
                throw std::invalid_argument("Unknown/non-numeric facial input: "+name);
            const double number=value.toDouble();
            if(!std::isfinite(number) || number<0. || number>1.)
                throw std::invalid_argument("Facial preview input must be 0..1");
            it->second=float(number);
        }
        for(const auto& [name,entry]:vectors.members()) {
            auto it=vectorCandidate.find(name);
            if(it==vectorCandidate.end() || !entry.isArray() ||
               entry.size()!=3)
                throw std::invalid_argument("Unknown/non-vector facial IK input: "+name);
            std::array<float,3> next{};
            for(size_t axis=0;axis<3;++axis) {
                const auto& coord=entry[axis];
                if(!coord.isNumber() || !std::isfinite(coord.toDouble()) ||
                   std::abs(coord.toDouble())>1000000.)
                    throw std::invalid_argument("Nonfinite/out-of-range facial IK vector");
                next[axis]=float(coord.toDouble());
            }
            it->second=next;
        }
        values_=std::move(candidate);
        vectors_=std::move(vectorCandidate);
