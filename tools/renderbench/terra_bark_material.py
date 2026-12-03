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


def build_bark(species, source_name, source, read, save, *, plate_tile=None):
    profile = BARK[species]
    tile = plate_tile or BARK_TILE
    bound = .010 if plate_tile else profile.displacement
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
        if plate_tile:
            # Mature wood needs a full scan period for the large plates. Keep
            # their pigment, cavities and slopes registered at every mip.
            s = u + .028*longitudinal
            t = v + .024*lateral
            return s, t, sample(broad_scan, s, t) - broad_mean
        s=4*u+.11*longitudinal
        t=4*v+(.022 if source_name=="birch_bark" else .095)*lateral
        broad=sample(broad_scan,u*profile.repeats[0]+.10*longitudinal,
                      v*profile.repeats[1]+.025*lateral)
        return s,t,broad-broad_mean

    def plate_seam(s, t, broad):
        # Keep long channels aligned with the scan. A rotated fine band
        # fractures individual plates, interrupted by the raised shoulders.
        fine = sample(height_scan, s, t) - broad_mean
        split = sample(height_scan, 2*t + .13*fine, 3*s + .22*broad) - broad_mean
        valley = np.clip(-5.8*broad - 2.2*fine - .20, 0., 1.)
        cross = np.clip(-9.*split - .88, 0., 1.) * np.clip(.72-4.*broad, 0., 1.)
        return np.maximum(valley, .86*cross)

    def strip_grid(size,first,last):
        u=(np.arange(size,dtype=np.float32)[None,:]+.5)/size
        v=(np.arange(first,last,dtype=np.float32)[:,None]+.5)/size
        return coordinates(u,v)

    if plate_tile:
        pigment_mean = color_scan.mean(axis=(0, 1))
    pigment = np.empty((4096,4096,3),dtype=np.uint8)
    for first in range(0,4096,128):
        s,t,broad=strip_grid(4096,first,first+128)
        colour=sample(color_scan,s,t)*np.float32(profile.tint)
        if plate_tile:
            fibre = sample(color_scan, 4*s, 4*t)
            seam = plate_seam(s, t, broad)
            # Weathered crests stay grey. The exposed sides carry warm
            # inner bark, with a dark, occluded floor between them.
            shoulder = np.clip(.38 - 3.6*broad + .50*seam, 0., 1.)
            tint = np.float32([1.04, .99, .94]) + shoulder[...,None]*np.float32([.23,-.05,-.19])
            contrast = np.clip(1.02 + .55*broad - .46*seam, .39, 1.20)
            colour = colour * tint * contrast[...,None] + .25*(fibre - pigment_mean)
        else:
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
        if plate_tile:
            # Keep longitudinal fissures visible after minification. Use the
            # faster band only for fine fibres, avoiding noisy grazing normals.
            # The low frequency scan must survive mip filtering at gallery
            # distance. Widen the recesses without inflating the ridges.
            groove = np.maximum(-broad - .025, 0.)
            metres = .0055*(sample(height_scan,s,t)-broad_mean) + .011*broad
            metres -= .008*groove + .0052*plate_seam(s, t, broad)
            metres += .00068*(sample(height_scan,4*s,4*t)-broad_mean)
        else:
            metres+=broad*profile.displacement*.54
        encoded[first:first+128]=np.rint(255*np.clip(.5+.5*metres/bound,0,1))/255
    metres=(2*encoded-1)*bound
    slopes=[(np.roll(metres,1,axis)-np.roll(metres,-1,axis))*height_side/(2*period)
            for axis,period in ((1,tile[0]),(0,tile[1]))]
    normal=np.stack((*slopes,np.ones_like(metres)),axis=-1)
    normal/=np.linalg.norm(normal,axis=-1,keepdims=True)
    s,t,broad=strip_grid(1024,0,1024)
    orm=sample(orm_scan,s,t)
    if plate_tile:
        cavity = np.clip(-3.5*broad + .65*plate_seam(s, t, broad), 0., 1.)
        orm[...,0] *= 1 - .55*cavity
        orm[...,1] = np.clip(orm[...,1] - .056 + .11*cavity, .76, .99)
        # The analytic height pass accepts up to 512 texels per dimension.
        # Preserve full-resolution slopes for ordinary PBR shading.
        encoded = encoded.reshape(512,4,512,4).mean(axis=(1,3))
    orm[...,2]=0
    packed = save("bark_orm",orm)
    macro = dict(version=1, mode="normalHeight", maxDetail=3, tileMetres=list(tile),
                 maxDisplacementMetres=bound, heightTexture=save("bark_height",encoded))
    if species == "apple":
        macro.update(grain=dict(seed=17829),
                     fineRelief=dict(subdivisionsU=4, subdivisionsV=2, amplitudeMetres=.000004))
    return dict(name="Terra "+species+" bark",alphaMode="OPAQUE",doubleSided=False,
                pbrMetallicRoughness=dict(baseColorTexture=save("bark_basecolor",pigment),
                    metallicRoughnessTexture=packed,metallicFactor=0,roughnessFactor=1),
                occlusionTexture=packed,normalTexture=save("bark_normal",.5+.5*normal),
                extras=dict(aiverseMacro=macro))


# Young shoots retain living periderm and lenticels long before the mature
# ridges form. Units are metres for every chart, even on a submillimetre twig.
WOOD_TILES = (BARK_TILE, (.090,.135), (.024,.036))
TWIG_PIGMENT = {
    "spruce":(.49,.35,.23), "pine":(.51,.37,.24), "fir":(.46,.43,.33),
    "larch":(.61,.45,.29), "oak":(.48,.37,.27), "birch":(.50,.32,.24),
    "maple":(.44,.30,.23), "apple":(.48,.30,.24), "willow":(.50,.44,.25),
    "poplar":(.48,.44,.31),
}


def wood_stage(diameter):
    """Classify a connected axis by its measured basal diameter in metres."""
    return 2 if diameter <= .005 else 1 if diameter <= .030 else 0


def build_shoot_materials(out, tex, species):
    from pathlib import Path
    dest = Path(out)/"textures"
    mature = np.asarray(Image.open(dest/f"terra_{species}_bark_basecolor.png").resize((512,512)),
                        dtype=np.float32)/255
    v,u=(np.indices((512,512),dtype=np.float32)+.5)/512
    rng=np.random.default_rng(42+list(BARK).index(species))
    # Irregular, short, transverse cork pores on the surface of an intact shoot.
    nx,ny=14,37
    col,row=(u*nx).astype(int),(v*ny).astype(int)
    centres=rng.uniform(.25,.75,(ny,nx,2))[row,col]
    x=(u*nx-col-centres[...,0])/.18
    y=(v*ny-row-centres[...,1])/.075
    pore=np.maximum(0,1-x*x-y*y)
    axial=sample(rng.uniform(-1,1,(7,32)),u,v)
    light=mature.mean(2)
    detail=light-np.roll(light,1,1)
    results=[]
    roles=["branch","shoot"]
    if species in ("larch","maple"):
        roles.append("spur" if species=="larch" else "bud")
    for stage,role in enumerate(roles,1):
        tile=WOOD_TILES[min(stage,2)]
        young=stage==2
        tint=np.array(TWIG_PIGMENT[species],np.float32)
        color=(.18 if young else .66)*mature+(.82 if young else .34)*tint
        color*= (1+.045*axial+.20*detail)[...,None]
        color+= (.095 if young else .04)*pore[...,None]
        bound=.000045 if young else min(.00032,BARK[species].displacement*.36)
        h=np.rint(255*np.clip(.5+.18*axial+.12*pore+(.20 if young else .78)*(light-light.mean()),0,1))/255
        if role=="spur":
            # Mature scale bases on larch spurs are dark, ridged cork.
            color=mature*np.array([.81,.69,.56])
            bound=.00012
            h=np.rint(255*np.clip(.50+(light-light.mean())*1.1,0,1))/255
        if role=="bud":
            # Dormant/terminal maple scales carry anthocyanin under their wax.
            color=np.array([.36,.14,.12])*(.80+.42*light[...,None])
            tile=(.006,.0035)
            first=.24+.37*np.maximum(0,np.cos(2*np.pi*(u-.27)))**2
            second=.54+.29*np.maximum(0,np.cos(2*np.pi*(u-.72)))**2
            lip=np.maximum(np.exp(-((v-first)/.020)**2),np.exp(-((v-second)/.020)**2))
            groove=np.maximum(np.exp(-((v-first-.021)/.013)**2),np.exp(-((v-second-.021)/.013)**2))
            color=color*(1-.27*groove[...,None])+lip[...,None]*np.array([.18,.16,.12])
            h=np.rint(255*np.clip(.46+.25*lip-.13*groove+.08*axial,0,1))/255
            bound=.000026
        height=(h*2-1)*bound
        dx=(np.roll(height,1,1)-np.roll(height,-1,1))*512/(2*tile[0])
        dy=(np.roll(height,1,0)-np.roll(height,-1,0))*512/(2*tile[1])
        n=np.stack((dx,dy,np.ones_like(h)),axis=2)
        n/=np.linalg.norm(n,axis=2,keepdims=True)
        def save(channel,data):
            name=f"terra_{species}_{role}_{channel}.png"
            Image.fromarray(np.uint8(np.rint(255*np.clip(data,0,1)))).save(dest/name)
            return tex("textures/"+name)
        rough=(.50 if role=="bud" else .85 if role=="spur" else .68 if young else .82)+.04*axial
        orm=save("orm",np.stack((.97-.07*pore,rough,np.zeros_like(h)),axis=2))
        results.append(dict(name=f"Terra {species} {role} bark",alphaMode="OPAQUE",doubleSided=False,
            pbrMetallicRoughness=dict(baseColorTexture=save("basecolor",color),
                metallicRoughnessTexture=orm,metallicFactor=0,roughnessFactor=1),
            normalTexture=save("normal",.5+.5*n),occlusionTexture=orm,
            extras=dict(aiverseMacro=dict(version=1, mode="normalHeight", maxDetail=3,
                tileMetres=list(tile),maxDisplacementMetres=bound,heightTexture=save("height",h)))))
    return results
