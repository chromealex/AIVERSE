            auto next=sculpt_;
            if(params.has("enabled"))next.armed=params.getBool("enabled");
            if(params.has("radius")){const double r=params["radius"].toDouble(-1);if(!(r>=.01&&r<=1))throw std::invalid_argument("Brush radius must be 0.01..1");next.radius=float(r);}
            if(params.has("strength")){const double v=params["strength"].toDouble(-1);if(!(v>0&&v<=.25))throw std::invalid_argument("Brush strength must be 0..0.25");next.strength=float(v);}
            if(params.has("mode")){const auto m=params.getStr("mode");if(m!="push"&&m!="pull")throw std::invalid_argument("Brush mode is push or pull");next.pull=m=="pull";}
            if(params.has("symmetry"))next.symmetry=params.getBool("symmetry");
            if(next.armed && !face)
                throw std::runtime_error("Сначала выберите меши лица: «Лицо → Пропорции и импорт»");
