"""Individual colour, tangent normals and roughness on the pinned MakeHuman UV layout."""
import hashlib

import numpy as np
from PIL import Image

def generate(folder, identity, age, diffuse):
    # Stable across library type, hairstyle, recipe order and Python processes.
    seed = int.from_bytes(hashlib.sha256(identity.encode()).digest()[:8], "little")
    normal_name = f"{identity}-skin-normal.png"
    surface_name = f"{identity}-skin-roughness.png"
    # Only allocate floating-point layers for the face island. The atlas is
    # shared with the body, which must retain neutral normals and unit factors.
    size = 4096
    x0, y0 = 3008, 1664
    height, width = 896, 1088
    y, x = np.mgrid[:height, :width].astype(np.float32)
    u = (x+x0+.5)/size
    v = (y+y0+.5)/size-.51684
    rng = np.random.default_rng(seed)

    def oval(center, side, a, b):
        # U runs down the face, V across it. Soften the edge before mip filtering.
        r = ((u-center)/a)**2 + ((v-side)/b)**2
        t = np.clip((1-r)*1.5,0,1)
        return t*t*(3-2*t)

    def field(period):
        # Seeded value noise with a smooth interpolation kernel.
        lattice = rng.standard_normal((height//period+2,width//period+2)).astype(np.float32)
        i, j = (x/period).astype(int), (y/period).astype(int)
        a, b = x/period-i, y/period-j
        a, b = a*a*(3-2*a), b*b*(3-2*b)
        return ((1-b)*((1-a)*lattice[j,i]+a*lattice[j,i+1]) +
                b*((1-a)*lattice[j+1,i]+a*lattice[j+1,i+1])).astype(np.float32)

    face = oval(.858,0,.117,.092)
    nose = oval(.863,0,.038,.017)
    forehead = oval(.807,0,.033,.05)
    cheeks = oval(.865,.038,.033,.026)+oval(.865,-.038,.033,.026)
    lids = oval(.836,.035,.014,.022)+oval(.836,-.035,.014,.022)
    lips = oval(.906,0,.016,.024)
    chin = oval(.937,0,.021,.031)
    # Scatter elliptical follicles at subpixel positions. The raised rim and
    # broader pits survive averaging across a 2x2 or 4x4 footprint.
    def follicles(count, radius):
        cx = rng.uniform(0,width,count)
        cy = rng.uniform(0,height,count)
        rx = rng.uniform(.68,1.32,count)*radius
        ry = rx*rng.uniform(.64,1.12,count)
        depth = rng.uniform(.35,1.,count)
        pits = np.zeros_like(x)
        reach = int(3*radius)+1
        for i in range(-reach,reach+1):
            ix = cx.astype(int)+i
            dx = ((ix-cx)/rx)**2
            for j in range(-reach,reach+1):
                iy = cy.astype(int)+j
                r = dx+((iy-cy)/ry)**2
                mask = (ix>=0)&(ix<width)&(iy>=0)&(iy<height)&(r<8)
                q = r[mask]
                np.add.at(pits,(iy[mask],ix[mask]),depth[mask]*(1-.68*q)*np.exp(-q))
        return np.clip(pits,-.22,1)

    grain = field(3)
    pits = follicles(61000,1.12)+.56*follicles(10500,1.9)
    strength = (1+.12*nose+.22*cheeks+.10*chin-.65*lids)*rng.uniform(.92,1.08)
    # Reduce the steep pore rims under grazing light, particularly on the
    # nose. Retain the broader relief that survives texture minification.
    relief = (.062*grain-(.30-.035*nose)*pits+.063*field(7)+.041*field(14))*strength
    # Interrupted fine lines track the brow and arc below the lower lids.
    warp = 1.4*field(23)+.48*field(7)
    fade = np.clip(.72+.42*field(34),0,1)
    lines = np.zeros_like(x)
    for centre in (.787,.796,.805):
        dist = (u-centre+2.1*v*v)*size + warp + rng.uniform(-4,4)
        lines += forehead*np.exp(-(dist/2.65)**2)
    # Interrupted glabellar furrows above the bridge follow the V axis.
    bridge = oval(.819,0,.018,.014)
    for sign in (-1,1):
        dist = (v-sign*(.003+.17*(.822-u)))*size+.55*warp
        lines += .72*bridge*np.exp(-(dist/2.3)**2)
    eye = np.abs(v)-.034
    lower = oval(.851,.035,.013,.023)+oval(.851,-.035,.013,.023)
    for centre in (.849,.854):
        dist = (u-centre+14*eye*eye)*size + .58*warp
        lines += lower*np.exp(-(dist/1.65)**2)
    relief -= (.23+.59*age)*fade*lines
    # Follow the hm08 skin island from each nasal ala towards the mouth.
    # Keep the crease short at rest, with a broader cheek-side roll. The
    # transverse gradients respond to the scene light in tangent space.
    side = np.abs(v)
    t = np.clip((u-.869)/.039,0,1)
    path = .011+.027*t-.005*t*t
    distance = (side-path)*size+.62*warp
    ends = np.maximum(0,np.sin(np.pi*t))**.78
    envelope = ends*(.54+.46*fade)*(.74+.8*age)*(1-.40*t)
    valley = envelope*np.exp(-((distance+1.2)/4.6)**2)
    roll = envelope*np.exp(-((distance-10)/10)**2)
    trough = (u-.852+.48*(side-.027)-5*(side-.027)**2)*size+.55*warp
    orbit = oval(.853,.029,.014,.019)+oval(.853,-.029,.014,.019)
    hollow = orbit*np.exp(-(trough/6.2)**2)*(.68+.32*fade)
    relief += .44*roll-.60*valley-(.22+.38*age)*hollow
    # Narrow ridges above the upper lip, with a soft centre channel.
    philtrum = oval(.890,0,.009,.010)
    ridge = ((side-.0045-.10*(u-.89))*size)
    relief += .28*philtrum*np.exp(-(ridge/4.5)**2)
    # Vermilion folds follow the short axis of the lips and curve at the corners.
    creases = np.sin((v*size+1.6*field(18)+v*(u-.906)*18000)*.94)
    lip_height = .065*grain-.25*np.maximum(creases,0)**3
    relief = face*((1-lips)*relief+lips*lip_height)
    if not np.isfinite(relief).all():
        raise ValueError(f"Non-finite skin relief for {identity}")
    dv, du = np.gradient(relief)
    # Limit steep outliers without flattening the rest of the relief.
    scale = np.maximum(1,np.hypot(du,dv)/.86)
    du, dv = du/scale, dv/scale
    normal = np.stack([-du,-dv,np.ones_like(du)],axis=-1)
    normal /= np.linalg.norm(normal,axis=-1,keepdims=True)
    encoded = np.rint((normal+1)*127.5).astype(np.uint8)
    atlas = Image.new("RGB",(size,size),(128,128,255))
    atlas.paste(Image.fromarray(encoded),(x0,y0))
    atlas.save(folder/normal_name)

    # glTF metallic-roughness is linear. Preserve the scalar roughness control.
    factor = .96-.13*nose-.07*forehead-.22*lips+.024*grain+.025*field(22)
    factor += (1-lips)*(.075*pits+.036*field(6)+.032*lines)
    factor += .052*valley+.034*hollow-.032*roll
    roughness = 1+face*(np.clip(factor,.62,1)-1)
    packed = np.zeros((height,width,3),dtype=np.uint8)
    packed[:,:,0] = 255
    packed[:,:,1] = np.rint(255*roughness).astype(np.uint8)
    atlas = Image.new("RGB",(size//2,size//2),(255,255,0))
    atlas.paste(Image.fromarray(packed).resize((width//2,height//2), Image.Resampling.BOX),
                (x0//2,y0//2))
    atlas.save(folder/surface_name)
    # Work in the source 2K sRGB atlas. The face masks and microstructure
    # share the 4K normal coordinate frame. Box-filter factors before applying
    # them to the original pixels so the body keeps its exact source values.
    colour_name = f"{identity}-skin-colour.png"
    with Image.open(diffuse) as source:
        if source.size != (size//2,size//2) or source.mode != "RGB":
            raise ValueError("Unexpected hm08 skin atlas")
        atlas = source.copy()
    box = (x0//2,y0//2,(x0+width)//2,(y0+height)//2)
    pixels = np.asarray(atlas.crop(box),dtype=np.float32)
    def half(layer):
        return layer.reshape(height//2,2,width//2,2).mean(axis=(1,3))

    # Preserve the orbital margin, nostrils and vermilion. Make the colour
    # field asymmetric at three scales without baking a lighting direction.
    mask = face*(1-lids)*(1-lips)*(1-oval(.879,0,.007,.016))
    flush = np.clip(.78*cheeks+.94*nose+.26*forehead+.23*chin,0,1)
    warmth = (.055*flush+.024*field(46)+.016*field(18)+.009*field(6))
    warmth *= rng.uniform(.82,1.18)
    pigment = .016*field(29)+.012*field(9)+.011*grain
    # Small irregular concentrations of pigment across the upper cheeks
    # and bridge, with fewer on the forehead and chin.
    flecks = np.clip(field(4)+.40*field(13)-1.52,0,1)
    pigment += (.075+.053*age)*flecks*(.19+.81*flush)
    pigment += .034*pits+(.037+.088*age)*fade*lines
    # Local colour follows the same anatomy but never a light direction.
    # Separate fine pigment islands from the broader vascular flush.
    local = np.clip(cheeks+.48*forehead+.23*chin,0,1)
    speckle = np.clip(field(3)+.45*field(8)-1.12,0,1)
    pigment += local*(.095*speckle+.022*field(3)+.014*field(12))
    pigment += (.032+.038*age)*valley+(.029+.038*age)*hollow
    warmth += .013*valley-.016*hollow+local*.016*field(9)
    blood = half(mask*warmth)[:,:,None]
    shade = half(mask*pigment)[:,:,None]
    factor = 1+blood*np.array([.26,-.7,-.48])-shade*np.array([.78,1.,1.07])
    colour = np.rint(pixels*np.clip(factor,.75,1.15)).clip(0,255).astype(np.uint8)
    atlas.paste(Image.fromarray(colour),box)
    atlas.save(folder/colour_name)
    return normal_name, surface_name, colour_name
