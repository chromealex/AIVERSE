// Production GLSL for experimental mobile optics and GPU fixture.
#pragma once
#define AIVERSE_GLSL_NEREID_FOAM_LOD \
    "#if defined(AIVERSE_MOBILE_SINGLE_COMPARE) && defined(AIVERSE_NEREID_OPTICS_LOD) && !defined(AIVERSE_NEREID_FOAM_LOD_DISABLED)\n" \
    "// One noise lattice cell per unit q; authored scale is in the footprint.\n" \
    "float nereidRapidBandWeight(float cellsPerPixel){\n" \
    "    return 1.0-smoothstep(0.35,1.1,cellsPerPixel);\n" \
    "}\n" \
    "vec4 nereidRapidBandWeights(float cellsPerPixel){\n" \
    "    return vec4(nereidRapidBandWeight(cellsPerPixel*0.23),\n" \
    "                nereidRapidBandWeight(cellsPerPixel),\n" \
    "                nereidRapidBandWeight(cellsPerPixel*1.855),\n" \
    "                nereidRapidBandWeight(cellsPerPixel*3.360));\n" \
    "}\n" \
    "// Approximate mean nonlinear coverage of an unresolved single phase.\n" \
    "// Local two-phase correlations can change this mean.\n" \
    "float nereidRapidMeanCoverage(float detail){\n" \
    "    return detail>1.5?0.16:(detail>0.5?0.18:0.22);\n" \
    "}\n" \
    "float nereidRapidFieldFiltered(vec2 transported,vec2 flow,float scale,float detail,vec4 weights){\n" \
    "    if(weights.y<=0.0)return 0.5;\n" \
    "    vec2 dir=flow/max(length(flow),.001);\n" \
    "    vec2 q=transported*scale*1.3;\n" \
    "    float warp=0.5;\n" \
    "    if(weights.x>0.0){\n" \
    "        warp=nereidNoise(q*.23+vec2(13.7,-5.1));\n" \
    "        if(weights.x<1.0)warp=mix(0.5,warp,weights.x);\n" \
    "    }\n" \
    "    q+=vec2(warp*1.8,warp*.7);\n" \
    "    float field=.5*(nereidNoise(q-dir*1.2)+nereidNoise(q+dir*1.2));\n" \
    "    if(weights.y<1.0)field=mix(0.5,field,weights.y);\n" \
    "    if(detail>.5){\n" \
    "        float band=0.5;\n" \
    "        if(weights.z>0.0){\n" \
    "            band=nereidNoise(vec2(q.x*1.73-q.y*.67,q.x*.67+q.y*1.73)+17.3);\n" \
    "            if(weights.z<1.0)band=mix(0.5,band,weights.z);\n" \
    "        }\n" \
    "        field=field*.65+.35*band;\n" \
    "    }\n" \
    "    if(detail>1.5){\n" \
    "        float band=0.5;\n" \
    "        if(weights.w>0.0){\n" \
    "            band=nereidNoise(vec2(q.x*3.11+q.y*1.27,-q.x*1.27+q.y*3.11)-9.2);\n" \
    "            if(weights.w<1.0)band=mix(0.5,band,weights.w);\n" \
    "        }\n" \
    "        field=field*.8+.2*band;\n" \
    "    }\n" \
    "    return field;\n" \
    "}\n" \
    "#endif\n"
