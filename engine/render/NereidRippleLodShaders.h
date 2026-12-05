// Production GLSL for opt-in mobile ripple filtering.
#pragma once
#define AIVERSE_GLSL_NEREID_RIPPLE_LOD \
    "#if defined(AIVERSE_MOBILE_SINGLE_COMPARE) && defined(AIVERSE_NEREID_OPTICS_LOD) && !defined(AIVERSE_NEREID_RIPPLE_LOD_DISABLED)\n" \
    "// Approximate radial Gaussian pixel filter. Not exact two-dimensional integration.\n" \
    "float nereidRippleVisibility(float footprint,float radius){\n" \
    "    return 1.0-smoothstep(1.0,4.0,footprint/max(radius+0.5,0.5));\n" \
    "}\n" \
    "vec2 nereidRippleFilter(float radial,float footprint,float visibility){\n" \
    "    // Pixel box variance is footprint^2 / 12; original Gaussian variance is 1/4.\n" \
    "    float varianceRatio=1.0+footprint*footprint/3.0;\n" \
    "    float envelope=visibility*inversesqrt(varianceRatio)*exp(-2.0*radial*radial/varianceRatio);\n" \
    "    return vec2(envelope,envelope/varianceRatio);\n" \
    "}\n" \
    "#endif\n"
