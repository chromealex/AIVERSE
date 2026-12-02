"""Registered Terra bark scans resynthesized on metric, species-specific trunk charts."""
from dataclasses import dataclass

import numpy as np
from PIL import Image

BARK_TILE = (.24, .36)


@dataclass(frozen=True)
class Bark:
    repeats: tuple
    tint: tuple
    displacement: float
    fissures: float
    lenticels: float = 0


# Repeats set the physical width of scales and the length of longitudinal cracks.
BARK = {
    "spruce": Bark((3, 4), (.93, .93, .92), .00078, .36),
    "pine": Bark((2, 2), (.99, .95, .90), .00105, .40),
    "fir": Bark((2, 3), (1.13, 1.17, 1.12), .00053, .18, .40),
    "larch": Bark((4, 2), (.94, .87, .83), .00120, .43),
    "oak": Bark((2, 2), (.93, .93, .90), .00140, .48),
    "birch": Bark((2, 3), (.97, .98, 1.0), .00038, .20, .28),
    "maple": Bark((4, 3), (1.02, 1.05, 1.04), .00068, .32),
    "apple": Bark((4, 5), (1.01, .91, .87), .00074, .36, .26),
    "willow": Bark((5, 2), (.88, .91, .83), .0012, .47),
    "poplar": Bark((2, 3), (.76, .80, .72), .00063, .37, .18),
}


def sample(field, u, v):
    """Continuous repeat including the wrap texel, for registered colour and height."""
    h, w = field.shape[:2]
    x, y = u*w, v*h
    ix, iy = np.floor(x).astype(np.int32), np.floor(y).astype(np.int32)
    dx, dy = (x-ix).astype(np.float32), (y-iy).astype(np.float32)
    if field.ndim == 3:
        dx, dy = dx[..., None], dy[..., None]
    a = field[iy%h,ix%w]*(1-dx) + field[iy%h,(ix+1)%w]*dx
    b = field[(iy+1)%h,ix%w]*(1-dx) + field[(iy+1)%h,(ix+1)%w]*dx
    return (a*(1-dy)+b*dy).astype(np.float32)


def scalar(field):
    return field if field.ndim == 2 else field[..., 0]


def build_bark(species, source_name, source, read, save):
    profile = BARK[species]
    rng = np.random.default_rng(12871+list(BARK).index(species))
    v, u = (np.indices((2048, 2048), dtype=np.float32)+.5)/2048

    def noise(rows, cols):
        return sample(rng.uniform(-1,1,(rows,cols)), u, v)

    # Bend and space neighbouring plates without changing the mean growth direction.
    bend = noise(9,7)
    s = u*profile.repeats[0] + .035*bend + .009*noise(19,23)
    t = v*profile.repeats[1] + (.008 if source_name == "birch_bark" else .035)*noise(8,10)
    pigment = sample(read(source,source_name+"_basecolor")[...,:3],s,t)
    height = sample(scalar(read(source,source_name+"_height")),s,t)
    orm = sample(read(source,source_name+"_orm")[...,:3],s,t)
    light = pigment.mean(axis=2)
    lo, hi = np.percentile(light,(6,94))
    ridges = np.clip((light-lo)/max(hi-lo,.01),0,1)
    if species == "poplar":
        # Grey-green poplar has narrow dark splits breaking up its pale outer skin.
        split = sample(scalar(read(source,"oak_bark_height")),u*3+.05*bend,v*2)
        ridges = .42*ridges+.58*split
        pigment *= (.65+.43*split[...,None])
    broad = noise(7,6)
    if profile.lenticels:
        # Short horizontal pores; their centres and widths vary between growth bands.
        nx, ny = 14, 63
        row = np.floor(v*ny).astype(int)
        col = np.floor(u*nx).astype(int)
        jitter = rng.uniform(.22,.78,(ny,nx,2)).astype(np.float32)[row,col]
        x = (u*nx-col-jitter[...,0])/.19
        y = (v*ny-row-jitter[...,1]+.035*x*x)/.105
        pores = np.maximum(0,1-x*x-y*y)*profile.lenticels
        ridges -= pores
        pigment *= (1-pores[...,None]*.6)
    pigment *= np.float32(profile.tint)*(1+.065*broad[...,None])
    field = np.clip((1-profile.fissures)*height+profile.fissures*ridges+.06*broad,0,1)
    # Optical slopes and ray displacement both use the same transmitted 8-bit surface.
    proxy = np.asarray(Image.fromarray(field.astype(np.float32)).resize((512,512),Image.Resampling.BOX))
    encoded = np.rint(255*np.clip(.18+.73*proxy,0,1))/255
    metres = (2*encoded-1)*profile.displacement
    slopes = [(np.roll(metres,1,axis)-np.roll(metres,-1,axis))*512/(2*period)
              for axis,period in ((1,BARK_TILE[0]),(0,BARK_TILE[1]))]
    normal = np.stack((*slopes,np.ones_like(metres)),axis=-1)
    normal /= np.linalg.norm(normal,axis=-1,keepdims=True)
    orm[...,0] *= .86+.14*np.clip(ridges,0,1)
    orm[...,2] = 0
    orm = np.asarray(Image.fromarray(np.uint8(np.rint(255*np.clip(orm,0,1)))).resize(
        (1024,1024),Image.Resampling.BOX), dtype=np.float32)/255
    packed = save("bark_orm",orm)
    macro = dict(version=1, mode="normalHeight", maxDetail=3, tileMetres=list(BARK_TILE),
                 maxDisplacementMetres=profile.displacement, heightTexture=save("bark_height",encoded))
    if species == "apple":
        macro.update(grain=dict(seed=17829),
                     fineRelief=dict(subdivisionsU=4, subdivisionsV=2, amplitudeMetres=.000004))
    return dict(name="Terra "+species+" bark",alphaMode="OPAQUE",doubleSided=False,
                pbrMetallicRoughness=dict(baseColorTexture=save("bark_basecolor",pigment),
                    metallicRoughnessTexture=packed,metallicFactor=0,roughnessFactor=1),
                occlusionTexture=packed,normalTexture=save("bark_normal",.5+.5*normal),
                extras=dict(aiverseMacro=macro))
