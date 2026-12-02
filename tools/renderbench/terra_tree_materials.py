"""Metric botanical charts used by TerraWeave's renderbench canopy meshes."""
from dataclasses import dataclass
from pathlib import Path

import numpy as np
from PIL import Image

from macro_tree_materials import BARK_TILE, _pack_textures, _read, _resize, build_tree_materials


@dataclass(frozen=True)
class TreeProfile:
    width: float
    length: float
    petiole: float
    bark: str
    foliage: str
    pigment: tuple
    needle: bool = False

    @property
    def collar_v(self):
        return self.petiole / (self.length + self.petiole)


TREE_PROFILES = {
    "spruce": TreeProfile(.0012, .018, .0006, "spruce_bark", "spruce_leaves", (.18,.36,.25), True),
    "pine": TreeProfile(.0015, .065, .0015, "pine_bark", "pine_leaves", (.23,.39,.24), True),
    "fir": TreeProfile(.002, .026, .0008, "spruce_bark", "spruce_leaves", (.17,.34,.23), True),
    "larch": TreeProfile(.001, .025, .0005, "pine_bark", "pine_leaves", (.39,.55,.21), True),
    "oak": TreeProfile(.062, .105, .009, "oak_bark", "oak_leaves", (.34,.46,.17)),
    "birch": TreeProfile(.040, .055, .016, "birch_bark", "birch_leaves", (.34,.51,.18)),
    "maple": TreeProfile(.095, .085, .045, "oak_bark", "maple_leaves", (.32,.48,.20)),
    "apple": TreeProfile(.036, .072, .012, "oak_bark", "apple_leaves", (.35,.48,.17)),
    "willow": TreeProfile(.016, .088, .005, "oak_bark", "willow_leaves", (.36,.50,.29)),
    "poplar": TreeProfile(.062, .072, .034, "birch_bark", "shrub_leaves", (.27,.44,.20)),
}


def leaf_half_width(species, v):
    """Blade half-width in chart U, with V measured from collar to tip."""
    p = TREE_PROFILES[species]
    v = np.clip(np.asarray(v), 0., 1.)
    if species == "apple":
        from terra_apple_geometry import leaf_half_width as apple_half_width
        return apple_half_width(v)
    if p.needle:
        # Flat blunt fir, short four-sided spruce and longer tapered needles.
        tip = {"fir": .055, "spruce": .23, "larch": .20, "pine": .13}[species]
        width = .48*np.minimum(1,v/.08)**.40*np.minimum(1,(1-v)/tip)**.65
    elif species == "oak":
        width = np.interp(v,[0,.09,.38,.72,.90,1],[0,.12,.34,.50,.33,0])
        width *= .73 + .27*(.5+.5*np.cos(2*np.pi*(3.7*v+.14*v*v)))**.9
    elif species == "maple":
        width = np.interp(v,[0,.09,.18,.27,.39,.56,.64,.78,.85,1],
                            [0,.28,.42,.26,.50,.23,.31,.12,.14,0])
    elif species == "birch":
        width = np.interp(v,[0,.12,.26,.60,.84,1],[0,.36,.49,.30,.13,0])
    elif species == "poplar":
        width = np.interp(v,[0,.13,.31,.70,1],[0,.44,.49,.22,0])
    else:
        width = .48*np.maximum(0,np.sin(np.pi*v))**.81*(1.09-.18*v)
    if species in ("birch","willow","poplar","maple"):
        width *= 1-.038*np.mod(v*29,1)
    return width


def _relief(height, tile, bound):
    h = np.rint(255*np.clip(.5+.5*height/bound,0,1))/255
    z = (2*h-1)*bound
    slope = [(np.roll(z,1,k)-np.roll(z,-1,k))*z.shape[k]/(2*s)
             for k,s in [(1,tile[0]),(0,tile[1])]]
    normal = np.stack((*slope,np.ones_like(z)),axis=-1)
    return h, .5+.5*normal/np.linalg.norm(normal,axis=-1,keepdims=True)


def _blade(species, variant):
    p = TREE_PROFILES[species]
    axis = (np.arange(512,dtype=np.float32)+.5)/512
    u, chart = np.meshgrid(axis,axis)
    v = np.clip((chart-p.collar_v)/(1-p.collar_v),0,1)
    across = np.abs(u-.5)/np.maximum(.008,leaf_half_width(species,v))
    x = (u-.5)*p.width
    rng = np.random.default_rng(1439 + 17*list(TREE_PROFILES).index(species) + variant)
    def noise(h,w):
        return _resize(rng.random((h,w),dtype=np.float32),512)-.5
    patches = noise(10,8)
    fine = noise(180,120)
    if p.needle:
        # Parallel stomatal rows and wax separated by a longitudinal ridge.
        ribs = np.exp(-(x/(.085*p.width))**2)
        band = np.exp(-((np.abs(x)/p.width-.21)/.063)**2)
        pores = np.clip(noise(270,15)+.48,0,1)*band
        tissue = .24+.45*ribs+.16*band+.07*fine
        pigment = .88+.18*patches+.09*fine+.23*band-.18*pores
        thickness = .44+.40*ribs+.05*patches
        bound = .000060
    else:
        ribs = np.exp(-(x/(.00007+.00032*(1-v)))**2)*(1-.55*v)
        if species == "maple":
            # Lateral primary ribs fan out from the petiole.
            for du,dv in ((.49,.39),(.41,.18),(.30,.64)):
                t = np.abs(u-.5)/du
                path = (v-dv*t)*p.length
                ribs = np.maximum(ribs,np.exp(-(path/.00046)**2)*np.clip(1-t,0,1)**.4)
        number = {"birch":8,"oak":6,"maple":9,"willow":16,"poplar":8}[species]
        for j in range(number):
            root = .055 + .83*j/number
            end = root + (.15 if species!="willow" else .075)*(1-.5*root)
            path = v-root-(end-root)*np.minimum(across,1)**.77
            ribs = np.maximum(ribs,.66*np.exp(-(path*p.length/.00023)**2)
                              *np.clip(1-across,0,1)**.35)
        tissue = .21+.57*ribs+.12*patches+.09*fine
        pigment = .98+.21*patches+.09*fine+.11*ribs
        thickness = .24+.61*ribs+.09*patches
        bound = .00024
    age = (1.,1.10,.88)[variant]
    color = np.clip(pigment[...,None]*np.asarray(p.pigment)*[1.04,age,.96],0,1)
    blend = np.clip((chart-p.collar_v)/.023,0,1)
    base = np.asarray(p.pigment)*[1.13,1.04,.89]
    color = base + (color-base)*blend[...,None]
    height = bound*(.10+(tissue-.10)*blend)
    rough = .49+.14*patches+.05*fine
    thickness = .68+(thickness-.68)*blend
    return color, rough, height, thickness, bound


def build_terra_tree_materials(out, tex, species, *, vegetation_root=None):
    """Register bark and three opaque botanical foliage charts in native group order."""
    p = TREE_PROFILES[species]
    if species == "apple":
        return build_tree_materials(out,tex,vegetation_root=vegetation_root)
    source = _pack_textures(vegetation_root)
    dest = Path(out)/"textures"
    dest.mkdir(parents=True,exist_ok=True)

    def save(name, field):
        path = dest/("terra_"+species+"_"+name+".png")
        Image.fromarray(np.uint8(np.rint(255*np.clip(field,0,1)))).save(path)
        return tex("textures/"+path.name)

    def material(label, color, orm, height, tile, bound, thickness=None):
        h,n = _relief(height,tile,bound)
        leaf = thickness is not None
        name = "Terra "+species+" "+label.replace("_"," ")
        macro = dict(version=1, mode="normalHeight", maxDetail=3, tileMetres=list(tile),
                     maxDisplacementMetres=bound,heightTexture=save(label+"_height",h))
        result = dict(name=name, doubleSided=False,alphaMode="OPAQUE",
                      pbrMetallicRoughness=dict(baseColorTexture=save(label+"_basecolor",color),
                          metallicRoughnessTexture=save(label+"_orm",orm),metallicFactor=0,roughnessFactor=1),
                      normalTexture=save(label+"_normal",n),extras=dict(aiverseMacro=macro))
        if leaf:
            macro["fineRelief"] = dict(subdivisionsU=2,subdivisionsV=2,amplitudeMetres=.000001,twoSided=True)
            result["extras"]["aiverseSubsurface"] = dict(preset="foliage",mode="thin",
                thinTransmission=.32 if p.needle else .58,strength=.09,wrap=.20,backlight=.46,
                mfp=[.00018,.00025,.00012],color=[.65,.80,.27],thickness=bound,
                thicknessChannel="r",thicknessTexture=save(label+"_thickness",thickness))
        else:
            result["occlusionTexture"] = result["pbrMetallicRoughness"]["metallicRoughnessTexture"]
        return result

    # Start from the registered species bark instead of reusing apple pigment.
    color = _read(source,p.bark+"_basecolor")[...,:3]
    orm = _read(source,p.bark+"_orm")[...,:3]
    field = _resize(_read(source,p.bark+"_height").astype(np.float32),512)
    bound = {"oak_bark":.0005,"birch_bark":.00023,"pine_bark":.00065,"spruce_bark":.00045}[p.bark]
    bark = material("bark",color,orm,(field-.38)*1.5*bound,BARK_TILE,bound)
    tile = (p.width,p.length+p.petiole)
    leaves = []
    for i,label in enumerate(("leaf_lamina","leaf_sunlit_growth","leaf_mature")):
        color,rough,height,thickness,bound = _blade(species,i)
        orm = np.stack((np.ones_like(rough),rough,np.zeros_like(rough)),axis=-1)
        leaves.append(material(label,color,orm,height,tile,bound,thickness))
    return (bark,*leaves)

def build_terra_sprig_material(out,tex,species,*,vegetation_root=None):
    """Use Terra's own opacity and pigment atlas with its native spray UVs."""
    source=_pack_textures(vegetation_root)
    prefix=TREE_PROFILES[species].foliage
    image=Image.open(source/(prefix+"_basecolor.png")).convert("RGBA")
    image.putalpha(Image.open(source/(prefix+"_opacity.png")).convert("L"))
    name=f"textures/terra-{species}-sprays.png"
    image.save(out/name)
    return dict(name="Terra_"+species+"_Sprays",alphaMode="MASK",alphaCutoff=.35,doubleSided=True,
                pbrMetallicRoughness=dict(baseColorTexture=tex(name),metallicFactor=0,roughnessFactor=.87))
