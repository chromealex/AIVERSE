// Included inside the native MACRO material fixture namespace. Exercise the
// public glTF importer and the ordinary colour and D32 attachments.
void particleMixCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
                      const std::filesystem::path& folder){
    constexpr int side=256;
    constexpr float halfHeight=.0128f;
    const Camera close=cameraAt(0,0,halfHeight);
    auto render=[&](const std::string& name,const Camera& cam,const char* pose){
        std::vector<std::string> warnings;
        auto model=loadModel((folder/(name+".gltf")).string(),[](const std::string& path,std::string& bytes){
            std::ifstream f(path,std::ios::binary);
            if(!f)return false;
            bytes.assign(std::istreambuf_iterator<char>(f),{});return f.good()||f.eof();
        },&warnings);
        for(const auto& warning:warnings)std::fprintf(stderr,"%s\n",warning.c_str());
        require(model&&warnings.empty()&&model->materials.size()>=2,"two authored glTF materials");
        require(uploadModel(dev,*model),"uploaded particle mixture");
        const auto label=name+"-"+pose;
        auto result=captureView(dev,renderer,prisma,*model,nullptr,cam,side,side,701,false,0,
                                label.c_str(),folder,true);
        require(dev.waitForResourceIdle(),"finished particle mixture readback");
        releaseModel(dev,*model);
        return result;
    };
    auto blue=[](const Capture& c,size_t p){
        const auto* rgb=c.hdr.pixels.data()+p*8;
        return decodeHalf(rgb+4)>decodeHalf(rgb);
    };
    auto blueShare=[&](const Capture& c){
        size_t count=0;for(size_t p=0;p<c.pixels();++p)count+=blue(c,p);
        return double(count)/c.pixels();
    };
    const auto a=render("direct-a",close,"close"),b=render("direct-b",close,"close");
    require(a.detailDraws[3]&&b.detailDraws[3],"standalone references use real metric relief");
    require(blueShare(a)<.01&&blueShare(b)>.99,"independently distinguishable pigments");
    require(a.depth!=b.depth,"independently distinguishable granular depth");
    const auto far=cameraAt(0,0,.64f);
    const auto aFar=render("direct-a",far,"far"),bFar=render("direct-b",far,"far");
    std::ofstream metrics(folder/"particle-mix.csv");
    metrics<<"fraction,blueAreaFraction,nearEndpointFraction,farFittedFraction,farMeanErrorOverContrast\n";
    double priorFar=-1;
    for(int percent:{0,25,50,75,100}){
        const auto name="mix-"+std::to_string(percent);
        const auto nearResult=render(name,close,"close"),farResult=render(name,far,"far");
        const double share=blueShare(nearResult),expected=percent*.01;
        if(percent==0||percent==100){
            equalCapture(nearResult,percent==0?a:b,"pure endpoint matches standalone HDR and D32");
            equalCapture(farResult,percent==0?aFar:bFar,"pure distant endpoint matches standalone HDR and D32");
        }
        require(std::abs(share-expected)<.09,"resolved native population follows authored fraction");
        // Dominant blue is an observable but depends on pigment brightness.
        // Project each resolved pixel on its own independent pure-material colours
        // to estimate second-material coverage including partially covered edges.
        double nearCoverage=0;
        for(size_t p=0;p<nearResult.pixels();++p){
            double projection=0,norm=0;
            for(int ch=0;ch<3;++ch){
                const auto offset=p*8+ch*2;
                const double primary=decodeHalf(a.hdr.pixels.data()+offset);
                const double delta=decodeHalf(b.hdr.pixels.data()+offset)-primary;
                projection+=(decodeHalf(nearResult.hdr.pixels.data()+offset)-primary)*delta;
                norm+=delta*delta;
            }
            require(norm>0.0,"different endpoint spectra at every resolved point");
            nearCoverage+=std::clamp(projection/norm,0.,1.);
        }
        nearCoverage/=nearResult.pixels();
        require(std::abs(nearCoverage-expected)<.06,"resolved spectral coverage follows authored fraction");
        double farError=0,farContrast=0,projection=0,norm=0;
        for(size_t p=0;p<farResult.pixels();++p)for(int ch:{0,2}){
            const auto offset=p*8+ch*2;
            const double aValue=decodeHalf(aFar.hdr.pixels.data()+offset);
            const double bValue=decodeHalf(bFar.hdr.pixels.data()+offset);
            const double actual=decodeHalf(farResult.hdr.pixels.data()+offset);
            farError+=std::abs(actual-((1.-expected)*aValue+expected*bValue));
            farContrast+=std::abs(aValue-bValue);
            projection+=(actual-aValue)*(bValue-aValue);
            norm+=(bValue-aValue)*(bValue-aValue);
        }
        require(norm>0&&farContrast>0,"distinct unresolved references");
        const double farShare=projection/norm;
        metrics<<expected<<','<<share<<','<<nearCoverage<<','<<farShare<<','<<farError/farContrast<<std::endl;
        std::printf("[particle-mix] fraction=%.2f measured=%.4f nearFitted=%.5f farFitted=%.5f error=%.5f\n",
                    expected,share,nearCoverage,farShare,farError/farContrast);
        require(std::abs(farShare-expected)<.04,"unresolved linear HDR proportion follows authored fraction");
        require(farError<.15*farContrast,"unresolved coverage approaches linear mixture of the shaded endpoints");
        require(farShare>priorFar+.025,"unresolved mixture increases monotonically");
        priorFar=farShare;
        if(percent!=50)continue;
        require(nearResult.depth!=a.depth&&nearResult.depth!=b.depth,"interior mixture changes both actual relief controls");
        // A 1.2 km orthographic depth range cannot resolve all micrometre
        // differences. Use a tight perspective frustum. The .35 mm smallest grain
        // spans over 8 pixels here, exercising fully resolved grain assignment.
        Camera depthCamera=close;depthCamera.ortho=false;depthCamera.distance=.015f;
        depthCamera.fovY=.70f;depthCamera.zNear=.006f;depthCamera.zFar=.15f;
        const auto flat=render("support-flat",depthCamera,"site");
        const auto zero=render("support-zero",depthCamera,"site");
        require(flat.depth==zero.depth,"zero normal scale preserves flat physical support");
        const auto plus=render("support-plus",depthCamera,"site");
        const auto minus=render("support-minus",depthCamera,"site");
        const auto mirrored=render("support-mirrored",depthCamera,"site");
        const auto rotated=render("support-rotated",depthCamera,"site");
        size_t changed=0,mirrorMatch=0,clockwise=0,counterClockwise=0;
        for(int y=0;y<side;++y)for(int x=0;x<side;++x){
            const auto idx=size_t(y)*side+x;
            const float ref=plus.depthAt(idx),eps=4*(std::nextafter(ref,1.f)-ref);
            changed+=std::abs(ref-minus.depthAt(idx))>8*eps;
            mirrorMatch+=std::abs(ref-mirrored.depthAt(size_t(y)*side+side-1-x))<=eps;
            clockwise+=std::abs(ref-rotated.depthAt(size_t(x)*side+side-1-y))<=eps;
            counterClockwise+=std::abs(ref-rotated.depthAt(size_t(side-1-x)*side+y))<=eps;
        }
        std::printf("[support] changed=%zu mirror=%zu rotations=%zu/%zu of %zu\n",
                    changed,mirrorMatch,clockwise,counterClockwise,plus.pixels());
        require(changed>plus.pixels()/10,"opposite material normals alter native grain D32 at identical height");
        require(mirrorMatch>.95*plus.pixels()&&std::max(clockwise,counterClockwise)>.95*plus.pixels(),
                "tilted depth follows UV rotation and mirrored chart");
        const auto depthA=render("direct-a",depthCamera,"relief");
        const auto depthB=render("direct-b",depthCamera,"relief");
        const auto depthMix=render(name,depthCamera,"relief");
        size_t distinctCore=0,matchingDepth=0;
        for(size_t p=0;p<depthMix.pixels();++p){
            const auto offset=p*8;
            const auto& choice=blue(depthMix,p)?depthB:depthA;
            const auto& other=blue(depthMix,p)?depthA:depthB;
            const float selected=choice.depthAt(p);
            if(std::abs(selected-other.depthAt(p))<8*(std::nextafter(selected,1.f)-selected))continue;
            double error=0,contrast=0;
            for(int ch=0;ch<3;++ch){
                const double pure=decodeHalf(choice.hdr.pixels.data()+offset+2*ch);
                error+=std::abs(pure-decodeHalf(depthMix.hdr.pixels.data()+offset+2*ch));
                contrast+=std::abs(pure-decodeHalf(other.hdr.pixels.data()+offset+2*ch));
            }
            if(error>=.001*contrast)continue; // exclude partially covered boundaries
            ++distinctCore;
            matchingDepth+=std::abs(selected-depthMix.depthAt(p))<=2*(std::nextafter(selected,1.f)-selected);
        }
        std::printf("[particle-mix] selected relief D32 agreement %zu/%zu\n",matchingDepth,distinctCore);
        require(distinctCore>depthMix.pixels()/10&&matchingDepth>.98*distinctCore,
                "resolved pigment interiors use the corresponding material's actual depth");
        const auto seeded=render("mix-seed",close,"close");
        size_t reassigned=0;
        for(size_t p=0;p<seeded.pixels();++p)reassigned+=blue(seeded,p)!=blue(nearResult,p);
        require(reassigned>seeded.pixels()*.25&&reassigned<seeded.pixels()*.75,
                "changing only the seed changes the resolved particle distribution");
        require(std::abs(blueShare(seeded)-.5)<.09,"a new seed preserves the requested population");
        equalCapture(farResult,render("mix-seed",far,"far"),"fully unresolved result is independent of seed");
        std::printf("[particle-mix] changed seed reassigned %.5f of the resolved pixels\n",
                    double(reassigned)/seeded.pixels());
        constexpr int shift=7;
        const auto moved=render(name,cameraAt(shift*(2*halfHeight/side),0,halfHeight),"shift");
        size_t drift=0;
        for(int y=0;y<side;++y)for(int x=0;x<side-shift;++x)
            drift+=blue(nearResult,size_t(y)*side+x+shift)!=blue(moved,size_t(y)*side+x);
        std::printf("[particle-mix] reprojected ID disagreement %.6f\n",double(drift)/(side*(side-shift)));
        require(drift<side*(side-shift)/50,"particle material anchored to surface during lateral translation");
        equalCapture(nearResult,render(name,close,"return"),"exact material and depth on zoom and motion return");
    }
    const auto gradient=render("gradient",cameraAt(0,0,.64f),"gradient");
    auto edgeChroma=[&](int left){
        double sum=0;for(int y=0;y<side;++y)for(int x=left;x<left+32;++x){
            const auto* v=gradient.hdr.pixels.data()+(size_t(y)*side+x)*8;
            const float r=decodeHalf(v),b=decodeHalf(v+4);sum+=b/std::max(r+b,1e-6f);
        }
        return sum/(side*32);
    };
    require(edgeChroma(side-32)>edgeChroma(0)+.20,"vertex alpha drives spatial material fraction");
    const auto plainA=render("plain-a",close,"close"),plainB=render("plain-b",close,"close");
    const auto plainMixed=render("plain-50",close,"close");
    const double plainShare=blueShare(plainMixed);
    require(!plainMixed.detailDraws[3]&&blueShare(plainA)<.01&&blueShare(plainB)>.99&&
            plainShare>.40&&plainShare<.60,"ordinary opaque PBR materials mix on the metric UV chart");
    require(plainA.depth==plainB.depth&&plainA.depth==plainMixed.depth,
            "mixing flat ordinary PBR surfaces preserves exact native depth");
    const auto plainFarA=render("plain-a",far,"far"),plainFarB=render("plain-b",far,"far");
    const auto plainFarMix=render("plain-50",far,"far");
    double ordinaryError=0,ordinaryContrast=0;
    for(size_t p=0;p<plainFarMix.pixels();++p)for(int ch=0;ch<3;++ch){
        const auto offset=p*8+2*ch;
        const double aValue=decodeHalf(plainFarA.hdr.pixels.data()+offset);
        const double bValue=decodeHalf(plainFarB.hdr.pixels.data()+offset);
        ordinaryError+=std::abs(decodeHalf(plainFarMix.hdr.pixels.data()+offset)-.5*(aValue+bValue));
        ordinaryContrast+=std::abs(bValue-aValue);
    }
    require(ordinaryContrast>0&&ordinaryError/ordinaryContrast<.05,
            "ordinary unresolved PBR mixtures preserve the linear mean of the independent shaded responses");
    std::printf("[particle-mix] ordinary PBR near population %.5f far error/contrast %.5f\n",
                plainShare,ordinaryError/ordinaryContrast);
    require(bool(metrics),"particle mix metrics written");
    std::puts("[particle-mix] PASS independent PBR pigments, endpoints, relief, motion, and zoom");
}
