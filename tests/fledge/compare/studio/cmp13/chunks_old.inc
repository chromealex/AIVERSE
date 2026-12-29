    lightingStatus_+=" · far forest proxies "+std::to_string(drawn)+" · resident chunks "+std::to_string(drawCells.size())+"/"+std::to_string(requested.size());
    if(pendingProxies)lightingStatus_+=" · temporary proxies "+std::to_string(pendingProxies);
    lightingStatus_+=" · frustum rejected "+std::to_string(frustumRejected)+" · horizon rejected "+std::to_string(horizonRejected)+" · budget rejected "+std::to_string(budgetRejected)+" · estimated GPU KiB "+std::to_string(residentBytes/1024);
    if(pending)lightingStatus_+=" · pending far chunks "+std::to_string(pending);
