"""Metric botanical charts used by TerraWeave's renderbench canopy meshes."""
from dataclasses import dataclass
from pathlib import Path

import numpy as np
from PIL import Image

from terra_bark_material import build_bark
from macro_tree_materials import _pack_textures, _read, _resize, build_tree_materials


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
    "fir": TreeProfile(.002, .026, .0008, "spruce_bark", "spruce_leaves", (.23,.44,.29), True),
    "larch": TreeProfile(.001, .025, .0005, "pine_bark", "pine_leaves", (.43,.62,.22), True),
    "oak": TreeProfile(.062, .105, .009, "oak_bark", "oak_leaves", (.34,.46,.17)),
    "birch": TreeProfile(.040, .055, .016, "birch_bark", "birch_leaves", (.42,.56,.18)),
    "maple": TreeProfile(.095, .085, .045, "oak_bark", "maple_leaves", (.32,.48,.20)),
    "apple": TreeProfile(.036, .072, .012, "oak_bark", "apple_leaves", (.35,.48,.17)),
    "willow": TreeProfile(.016, .088, .005, "oak_bark", "willow_leaves", (.38,.54,.18)),
    "poplar": TreeProfile(.062, .072, .034, "birch_bark", "shrub_leaves", (.32,.50,.19)),
}


# The centre row stays monotonic from collar to tip. Its two margins may
# fold back along the length where maple lobes project beyond a deep sinus.
MAPLE_ROWS = [0,.08,.15,.23,.32,.40,.49,.59,.68,.77,.86,.93,1]
MAPLE_WIDTH = [0,.16,.29,.49,.255,.35,.465,.26,.125,.19,.083,.045,0]
MAPLE_EDGE = [0,-.045,-.09,.025,.115,.23,.66,.48,.39,.75,.70,.87,1]


def leaf_edge_station(species, v):
    if species == "maple":
        return np.interp(v,MAPLE_ROWS,MAPLE_EDGE)
    if species == "oak":
        return v+.085*np.sin(np.pi*v)
    return v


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
        # Rounded lobes with offset sinus depths and a short terminal lobe.
        width = .49*np.sin(np.pi*v**1.25)**.70
        for sinus,depth,radius in ((.17,.085,.044),(.34,.115,.045),(.54,.155,.048),(.74,.125,.043),(.88,.085,.038)):
            width -= depth*np.exp(-((v-sinus)/radius)**2)
        width = np.maximum(0,width)
    elif species == "maple":
        # Five principal lobes. Paired lateral tips rise above their insertions.
        width = np.interp(v,MAPLE_ROWS,MAPLE_WIDTH)
    elif species == "birch":
        width = .49*np.sin(np.pi*v**.72)**.92*(1-.28*v)
    elif species == "poplar":
        width = .49*np.sin(np.pi*v**.60)**.78*(1-.18*v)
    else:
        width = .49*np.sin(np.pi*v**.92)**.90
    if species in ("birch","willow","poplar","maple"):
        count = {"birch":22,"willow":37,"poplar":16,"maple":12}[species]
        tooth = np.mod(v*count + .17*np.sin(9*v),1.)
        width *= 1-.035*(1-np.abs(tooth-.72)/np.where(tooth<.72,.72,.28))
    width = np.where((v<=0)|(v>=1),0,width)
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
        # Abaxial fir has two persistent pale bands, larch is soft and
        # translucent, spruce and pine have finer longitudinal stomatal rows.
        wax = {"fir":.38,"spruce":.16,"pine":.11,"larch":.055}[species]
        band = np.exp(-((np.abs(x)/p.width-.21)/(.090 if species=="fir" else .050))**2)
        pores = np.clip(noise(270,15)+.48,0,1)*band
        tissue = .26+.28*ribs+.09*band+.035*fine
        pigment = .96+.15*patches+.05*fine+wax*band-.07*pores
        thickness = (.27 if species=="larch" else .44)+.35*ribs+.05*patches
        bound = .000060
    else:
        ribs = np.exp(-(x/(.00007+.00032*(1-v)))**2)*(1-.55*v)
        if species == "maple":
            # Lateral primary ribs fan out from the petiole.
            for du,dv in ((.49,.23),(.465,.49)):
                t = np.abs(u-.5)/du
                path = (v-dv*t)*p.length
                ribs = np.maximum(ribs,np.exp(-(path/.00046)**2)*np.clip(1-t,0,1)**.4)
        number = {"birch":8,"oak":6,"maple":9,"willow":17,"poplar":5}[species]
        if species == "oak":
            branches = np.zeros_like(v)
            # A denser, tapering rib connects continuously to the petiole.
            ribs = np.exp(-(x/(.00013+.00039*(1-v)))**2)*(1-.36*v)
        for j in range(number):
            root = .035 + .82*j/number
            if species=="oak":
                root=(.025,.115,.26,.43,.60,.77)[j]
            reach = {"birch":.22,"oak":.15,"maple":.12,"willow":.12,"poplar":.25}[species]
            end = root + reach*(1-.5*root)
            lateral=np.minimum(across,1)
            arc=lateral**1.45 if species in ("willow","poplar") else lateral**.85
            path = v-root-(end-root)*arc
            if species == "oak":
                # Work in the parent vein's coordinates so each fork starts
                # on its ridge, even as the lobed margin changes width.
                side = np.sign(x)
                path += side*(.007 + .002*variant)*np.sin(2.7*j+variant)*lateral
                width = .00016+.00023*(1-lateral)
                ribs = np.maximum(ribs,.78*np.exp(-(path*p.length/width)**2)
                                  *np.clip(1-across,0,1)**.32)
                for k in range(5):
                    start = .14+.15*k+.035*side*np.sin(j+2*k+variant)
                    run = np.minimum(.34,1.-start)
                    t = np.clip((lateral-start)/run,0.,1.)
                    sign = 1 if (k+j)%2 else -1
                    fork = path-sign*(.032+.024*(1.-start))*t*(1.34-.34*t)
                    radius = .000125+.000102*(1.-t)
                    ridge = np.exp(-(fork*p.length/radius)**2)*(1.-t*t)
                    branches = np.maximum(branches,np.where(lateral>start,ridge,0.))
                continue
            ribs = np.maximum(ribs,.66*np.exp(-(path*p.length/.00023)**2)
                              *np.clip(1-across,0,1)**.35)
        # Small reticulate veins connect adjacent laterals. Jitter their cell
        # sites in metric coordinates so the pattern stays fixed on a blade.
        spacing = {"birch":.0013,"oak":.0022,"maple":.0020,"willow":.0010,"poplar":.0016}[species]
        cx = x/spacing+.23*patches
        cy = v*p.length/(spacing*1.35)-.42*np.abs(cx)+.26*patches
        ix,iy=np.floor(cx),np.floor(cy)
        first=np.full_like(cx,np.inf); second=first.copy()
        for dy in (-1,0,1):
            for dx in (-1,0,1):
                gx,gy=ix+dx,iy+dy
                def jitter(a,b):
                    return np.mod(np.sin(gx*a+gy*b+variant*7.7)*43758.5453,1)
                distance=(gx+.18+.64*jitter(13.71,37.13)-cx)**2+(gy+.18+.64*jitter(23.41,17.73)-cy)**2
                second=np.minimum(second,np.maximum(first,distance))
                first=np.minimum(first,distance)
        net=np.exp(-((np.sqrt(second)-np.sqrt(first))/.066)**2)
        tissue = .22+.46*ribs+.048*net+.08*patches+.035*fine
        pigment = .96+.19*patches+.055*fine+.14*ribs-.038*net
        thickness = .24+.60*ribs+.14*net+.08*patches
        if species == "oak":
            # One vascular field drives reflected pigment, surface slope
            # and absorption. The thick ribs attenuate the moving backlight.
            tissue = .18+.39*ribs+.14*branches+.040*net+.065*patches+.026*fine
            pigment = .93+.15*patches+.042*fine+.082*ribs+.032*branches+.008*net
            thickness = np.clip(.19+.98*ribs+.38*branches+.17*net+.06*patches,0.,1.)
        bound = .00024
    age = (1.,1.10,.88)[variant]
    color = np.clip(pigment[...,None]*np.asarray(p.pigment)*[1.04,age,.96],0,1)
    if species == "oak":
        color += (ribs+.45*branches+.12*net)[...,None]*np.array([.027,.012,-.005])
    if not p.needle:
        # Sparse marginal wear follows the veins and varies between growth stages.
        scars=np.zeros_like(v)
        for _ in range((5,2,11)[variant]):
            cy=rng.uniform(.09,.90)
            cx=.5+rng.choice((-1,1))*leaf_half_width(species,cy)*rng.uniform(.72,.97)
            radius=rng.uniform(.00022,.00080)
            d=((u-cx)*p.width/radius)**2+((v-cy)*p.length/(radius*1.3))**2
            scars=np.maximum(scars,np.exp(-d))
        color += scars[...,None]*(np.array([.40,.28,.14])-color)*.63
        thickness=np.clip(thickness+.16*scars,0,1)
    blend = np.clip((chart-p.collar_v)/.023,0,1)
    base = np.asarray(p.pigment)*[1.13,1.04,.89]
    color = base + (color-base)*blend[...,None]
    height = bound*(.10+(tissue-.10)*blend)
    rough = .49+.14*patches+.05*fine
    thickness = .68+(thickness-.68)*blend
    return color, rough, height, thickness, bound


def build_terra_tree_materials(out, tex, species, *, vegetation_root=None, bark_tile=None):
    """Register bark and three opaque botanical foliage charts in native group order."""
    p = TREE_PROFILES[species]
    if species == "apple":
        return build_tree_materials(out,tex,vegetation_root=vegetation_root)
    source = _pack_textures(vegetation_root)
    dest = Path(out)/"textures"
    dest.mkdir(parents=True,exist_ok=True)

    def save(name, field):
        path = dest/("terra_"+species+"_"+name+".png")
        data = field if field.dtype == np.uint8 else np.uint8(np.rint(255*np.clip(field,0,1)))
        Image.fromarray(data).save(path)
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

    bark = build_bark(species,p.bark,source,_read,save,plate_tile=bark_tile)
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
