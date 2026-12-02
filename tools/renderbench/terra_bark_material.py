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


# Repeats set the physical width of scales and the length of longitudinal cracks.
BARK = {
    "spruce": Bark((3, 4), (.93, .93, .92), .00078),
    "pine": Bark((2, 2), (.99, .95, .90), .00105),
    "fir": Bark((2, 3), (1.13, 1.17, 1.12), .00053),
    "larch": Bark((4, 2), (.94, .87, .83), .00120),
    "oak": Bark((2, 2), (.93, .93, .90), .00140),
    "birch": Bark((2, 3), (.97, .98, 1.0), .00038),
    "maple": Bark((4, 3), (1.02, 1.05, 1.04), .00068),
    "apple": Bark((4, 5), (1.01, .91, .87), .00074),
    "willow": Bark((5, 2), (.88, .91, .83), .0012),
    "poplar": Bark((2, 3), (.76, .80, .72), .00063),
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


def apple_scan(color,height):
    # At centimetre range the transverse fissures, plates and small fibres
    # occupy different bandwidths. Start each band from the native oak maps.
    y, x = np.indices(height.shape)
    rows, cols = height.shape
    def repeat(field, sx, sy, ox, oy):
        return field[(sy*y+oy) % rows, (sx*x+ox) % cols]
    lum = color @ np.array([.2126, .7152, .0722])
    def creases(sx, sy, ox, oy):
        pigment = repeat(lum, sx, sy, ox, oy)
        # Isolate narrow, dark negative excursions along the native grain.
        shoulders = .5*(np.roll(pigment, 5, 1)+np.roll(pigment,-5,1))
        return np.clip((shoulders-pigment-.025)*4.5, 0, 1)
    cracks = creases(1,1,0,0)
    fibres = creases(4,2,193,51)
    flecks = creases(11,5,39,109)
    fine = repeat(lum,4,2,193,51)
    # sRGB source pigment, warm exposed wood and dark fibrous recesses.
    detail = np.clip(1+.55*(fine-fine.mean())-.16*cracks-.20*fibres-.31*flecks,.49,1.20)
    color = np.clip(color*detail[..., None]*np.array([.88,.79,.69]), 0, 1)
    # The low band carries broad plates, without large spherical bulges.
    elevation = .00017 + .00010*(height-.5) - .00020*cracks - .00010*fibres - .000055*flecks
    return color.astype(np.float32), elevation.astype(np.float32)


def build_bark(species, source_name, source, read, save):
    profile = BARK[species]
    # Four native photograph periods over the larger chart give exactly the old
    # source densities: 4096 colour and 2048 physical height texels per chart.
    # One coarse pattern sets the plate spacing. Fine cracks come directly from
    # registered colour/16-bit displacement captured together, in the same UVs.
    from PIL import ImageFilter
    color_scan = read(source,source_name+"_basecolor")[...,:3]
    height_scan = scalar(read(source,source_name+"_height"))
    orm_scan = read(source,source_name+"_orm")[...,:3]
    apple_height = None
    if species == "apple":
        color_scan,apple_height = apple_scan(color_scan,height_scan)
    # Band-limit the broad plate modifier before changing its scale. Periodic
    # padding prevents a rectangular seam at the crop boundary.
    pad = 32
    low = np.pad(height_scan,pad,mode="wrap")
    lo_image = Image.fromarray(np.uint8(np.rint(low*255))).filter(ImageFilter.GaussianBlur(radius=8))
    broad_scan = np.asarray(lo_image,dtype=np.float32)[pad:-pad,pad:-pad]/255
    age = list(BARK).index(species)
    phase = age*.682
    broad_mean = broad_scan.mean()
    two_pi = np.float32(2*np.pi)

    def coordinates(u,v):
        # Continuous offsets vary much more slowly than a pore. No regular
        # lenticel grid, cell hash, or cross-hatched second source on smooth bark.
        longitudinal=np.sin(two_pi*(u+v)+phase)+.45*np.cos(two_pi*(2*u-v)+2*phase)
        lateral=np.cos(two_pi*(u-2*v)+phase)+.32*np.sin(two_pi*(2*u+v)-phase)
        s=4*u+.11*longitudinal
        t=4*v+(.022 if source_name=="birch_bark" else .095)*lateral
        broad=sample(broad_scan,u*profile.repeats[0]+.10*longitudinal,
                      v*profile.repeats[1]+.025*lateral)
        return s,t,broad-broad_mean

    def strip_grid(size,first,last):
        u=(np.arange(size,dtype=np.float32)[None,:]+.5)/size
        v=(np.arange(first,last,dtype=np.float32)[:,None]+.5)/size
        return coordinates(u,v)

    pigment = np.empty((4096,4096,3),dtype=np.uint8)
    for first in range(0,4096,128):
        s,t,broad=strip_grid(4096,first,first+128)
        colour=sample(color_scan,s,t)*np.float32(profile.tint)
        colour*=1+.31*broad[...,None]
        pigment[first:first+128]=np.uint8(np.rint(np.clip(colour,0,1)*255))

    height_side=2048
    encoded=np.empty((height_side,height_side),dtype=np.float32)
    # Keep the measured micro relief at the original 60×90 mm physical
    # scale. Larger plates affect the reference level, not the fine slopes.
    source_depth={"spruce_bark":.00045,"pine_bark":.00065,
                  "oak_bark":.00050,"birch_bark":.00023}[source_name]
    for first in range(0,height_side,128):
        s,t,broad=strip_grid(height_side,first,first+128)
        metres=(sample(height_scan,s,t)-.38)*(1.5*source_depth)
        if apple_height is not None:
            metres=sample(apple_height,s,t)
        metres+=broad*profile.displacement*.54
        encoded[first:first+128]=np.rint(255*np.clip(.5+.5*metres/profile.displacement,0,1))/255
    metres=(2*encoded-1)*profile.displacement
    slopes=[(np.roll(metres,1,axis)-np.roll(metres,-1,axis))*height_side/(2*period)
            for axis,period in ((1,BARK_TILE[0]),(0,BARK_TILE[1]))]
    normal=np.stack((*slopes,np.ones_like(metres)),axis=-1)
    normal/=np.linalg.norm(normal,axis=-1,keepdims=True)
    s,t,_=strip_grid(1024,0,1024)
    orm=sample(orm_scan,s,t)
    orm[...,2]=0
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
