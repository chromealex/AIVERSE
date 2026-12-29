    if(fallback)lightingStatus_+=" · prototype fallback "+std::to_string(fallback);
    if(!fadingProxies.empty())lightingStatus_+=" · LOD blends "+std::to_string(fadingProxies.size());
    lightingStatus_+=" · live forest meshes "+std::to_string(rendered);
    if(missing)lightingStatus_+=" · missing live models "+std::to_string(missing);
