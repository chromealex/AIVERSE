#version 300 es
precision highp float;

// ---- subsurface block (SubsurfaceShaders.h): c0 color.rgb strength, c1 tint.rgb wrap,
// c2 thickness/mfp.rgb thickness, c3 thin*255 falloff g ior, c4 backlight source channel flags
struct AiverseSss { vec4 c0; vec4 c1; vec4 c2; vec4 c3; vec4 c4; };
// Light that crossed the material towards the viewer: tint * phase * Fresnel loss.
vec3 aiverseSssThrough(AiverseSss s, vec3 L, vec3 V, float ndv) {
    vec3 through = s.c1.rgb;
    float g = s.c3.z;
    if (g != 0.0) {
        float c = dot(-L, V);
        float k = 1.0 + g * g - 2.0 * g * c;
        through *= min((1.0 - g * g) / (k * sqrt(k)), 16.0);
    }
    if (s.c3.w > 1.0001) {
        float f0 = (s.c3.w - 1.0) / (s.c3.w + 1.0); f0 *= f0;
        through *= 1.0 - (f0 + (1.0 - f0) * pow(1.0 - clamp(ndv, 0.0, 1.0), 5.0));
    }
    return through;
}
// Backlight lobe towards the far side of the light direction L.
float aiverseSssBack(AiverseSss s, vec3 n, vec3 L) {
    float wrap = clamp(s.c1.w, 0.0, 1.0);
    return pow(max(dot(-n, L), 0.0), s.c3.y > 0.0 ? s.c3.y : mix(8.0, 2.0, wrap));
}
// Sun scatter (before diffuse * color * sun): wrapped diffuse past the terminator (shadowed by sh) plus the
// backlight attenuated by `transmission` (volume path) and `through`.
vec3 aiverseSssSunScatter(AiverseSss s, vec3 n, vec3 L, float ndl, float sh, float back, vec3 transmission, vec3 through) {
    float wrap = clamp(s.c1.w, 0.0, 1.0);
    float wrapped = max((dot(n, L) + wrap) / (1.0 + wrap), 0.0);
    return (max(wrapped - ndl, 0.0) * sh + back * s.c4.x * transmission * through) * s.c0.w;
}
// Far-side response to one local light direction L (thin split + backlight lobe through `depth`).
vec3 aiverseSssLobe(AiverseSss s, vec3 n, vec3 L, vec3 V, float thin, float depth, vec3 color) {
    float backNdl = max(-dot(n, L), 0.0);
    if (backNdl <= 0.0) return vec3(0.0);
    vec3 through = aiverseSssThrough(s, L, V, max(dot(n, V), 1e-4));
    vec3 r = vec3(thin * backNdl);
    if (s.c0.w > 0.0) {
        float back = aiverseSssBack(s, n, L);
        vec3 transmission = s.c2.w > 0.0 ? exp(-s.c2.rgb * depth / s.c2.w) : vec3(1.0);
        r += color * (back * s.c4.x * s.c0.w) * transmission;
    }
    return r * through;
}
bool aiverseSssActive(AiverseSss s) { return s.c0.w > 0.0 || s.c3.x > 0.0; }
float aiverseSssThin(AiverseSss s, float metallic) { return clamp(s.c3.x / 255.0, 0.0, 1.0) * (1.0 - metallic); }
// Terms the block ADDS to an ordinary diffuse surface lit by the sun when no sun shadow map is available
// (ray-traced hits): thin split of the sun, wrap + backlight with the constant path thickness / 2, ambient of the
// far hemisphere. visFront / visBack: sun visibility of the lit / far side; ambBack: ambient around -n.
vec3 aiverseSssSunAmbient(AiverseSss s, vec3 diff, float metallic, vec3 n, vec3 V, vec3 L, vec3 sun,
                          float visFront, float visBack, vec3 amb, vec3 ambBack, float occlusion) {
    float thin = aiverseSssThin(s, metallic);
    float ndl = max(dot(n, L), 0.0), backNdl = max(-dot(n, L), 0.0), ndv = max(dot(n, V), 1e-4);
    vec3 through = aiverseSssThrough(s, L, V, ndv);
    vec3 col = diff * sun * (thin * (backNdl * visBack * through - vec3(ndl * visFront)));
    if (s.c0.w > 0.0) {
        float back = aiverseSssBack(s, n, L);
        vec3 transmission = s.c2.w > 0.0 ? exp(-s.c2.rgb * 0.5) : vec3(1.0);
        vec3 scatter = aiverseSssSunScatter(s, n, L, ndl, visFront, back * visBack, transmission, through);
        col += diff * s.c0.rgb * sun * scatter * (mod(s.c4.w, 8.0) >= 4.0 ? occlusion : 1.0);
    }
    if (thin > 0.0 && mod(s.c4.w, 4.0) >= 2.0) col += diff * thin * (ambBack * through - amb) * occlusion;
    return col;
}

const AiverseSss sss = AiverseSss(vec4(0.649999976,0.800000012,0.270000011,0.090000004),vec4(1.000000000,1.000000000,0.720000029,0.200000003),vec4(1.333333254,0.959999919,2.000000000,0.000000000),vec4(148.000000000,0.000000000,0.349999994,1.399999976),vec4(0.460000008,1.000000000,0.000000000,3.000000000));
uniform sampler2D pigment;
uniform sampler2D normals;
uniform sampler2D thicknessMap;
uniform float angle;
uniform bool enabled;
uniform vec2 chartScale;
in vec2 pos;
out vec4 fragColor;
void main(){
    vec2 uv=pos*chartScale+0.5;
    if(any(lessThan(uv,vec2(0)))||any(greaterThan(uv,vec2(1)))) discard;
    vec4 leaf=texture(pigment,uv);
    if(leaf.a<0.5) discard;
    vec3 n=normalize(texture(normals,uv).xyz*2.0-1.0);
    vec3 L=vec3(sin(angle),0.0,cos(angle)), V=vec3(0,0,1);
    vec3 sun=vec3(1.0,.95,.85)*2.8;
    float ndv=max(dot(n,V),0.0001),ndl=max(dot(n,L),0.0),backNdl=max(-dot(n,L),0.0),sh=1.0;
    float thin=enabled?aiverseSssThin(sss,0.0):0.0;
    float sss_thickness=texture(thicknessMap,uv).r;
    vec4 m_sss4=sss.c4,m_sss2=sss.c2;
    vec3 direct=sun*ndl;
    vec3 sss_through = aiverseSssThrough(sss, L, V, ndv);
    if (m_sss4.y > 0.5 && m_sss2.w == 0.0) sss_through *= exp(-m_sss2.rgb * clamp(sss_thickness, 0.0, 1.0));
    if(thin>0.0) direct = sun * ((1.0-thin)*ndl+thin*backNdl*sss_through) * sh;

    vec3 scatter=enabled?aiverseSssSunScatter(sss,n,L,ndl,sh,aiverseSssBack(sss,n,L),vec3(1),sss_through):vec3(0);
    vec3 col=pow(leaf.rgb,vec3(2.2))*(vec3(.16)+direct+sun*sss.c0.rgb*scatter);
    fragColor=vec4(pow(clamp(col,0.0,1.0),vec3(1.0/2.2)),1);
}
