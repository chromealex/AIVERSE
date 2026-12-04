// Shared production/fixture GLSL for the opt-in wake quadrature candidate.
#pragma once
#define AIVERSE_GLSL_NEREID_WAKE_BUDGET \
    "#if defined(AIVERSE_MOBILE_SINGLE_COMPARE) && defined(AIVERSE_NEREID_OPTICS_LOD) && !defined(AIVERSE_NEREID_WAKE_BUDGET_DISABLED)\n" \
    "vec2 nereidWakeBudgetBlend(float footprint,int count){\n" \
    "    return vec2(count>4?smoothstep(0.4,0.8,footprint):0.0,\n" \
    "                count==16?smoothstep(0.8,1.2,footprint):0.0);\n" \
    "}\n" \
    "float nereidWakeTapWeight(int tap,int count,vec2 blend){\n" \
    "    if(count<=4 || blend.x<=0.0)return 1.0;\n" \
    "    // Preserve both endpoints. Each pair contributes two units.\n" \
    "    bool halfKeep=tap==count-1 || ((tap%2)==0 && tap!=count-2);\n" \
    "    float weight=mix(1.0,halfKeep?2.0:0.0,blend.x);\n" \
    "    if(count==16 && blend.y>0.0){\n" \
    "        // Each group of four contributes four units; subset of half taps.\n" \
    "        bool quarterKeep=tap==count-1 || ((tap%4)==0 && tap!=count-4);\n" \
    "        weight=mix(weight,quarterKeep?4.0:0.0,blend.y);\n" \
    "    }\n" \
    "    return weight;\n" \
    "}\n" \
    "#endif\n"
