"""Procedural tangent normals and roughness on the pinned MakeHuman UV layout."""
import numpy as np
from PIL import Image

NORMAL = "vivid-skin-normal.png"
SURFACE = "vivid-skin-roughness.png"


def generate(folder, seed):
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
    # Pore pits and a softer grain vary in scale and depth across the face.
    grain = field(3)
    pits = np.clip(field(2)-.75,0,2)
    relief = (.042*grain-.17*pits+.031*field(8))*(1+.5*nose+.23*cheeks-.55*lids)
    # Vermilion folds follow the short axis of the lips and curve at the corners.
    creases = np.sin((v*size+1.6*field(18)+v*(u-.906)*18000)*.94)
    lip_height = .055*grain-.16*np.maximum(creases,0)**3
    relief = face*((1-lips)*relief+lips*lip_height)
    dv, du = np.gradient(relief)
    normal = np.stack([-du,-dv,np.ones_like(du)],axis=-1)
    normal /= np.linalg.norm(normal,axis=-1,keepdims=True)
    encoded = np.rint((normal+1)*127.5).astype(np.uint8)
    atlas = Image.new("RGB",(size,size),(128,128,255))
    atlas.paste(Image.fromarray(encoded),(x0,y0))
    atlas.save(folder/NORMAL)

    # glTF metallic-roughness is linear. Preserve the scalar roughness control.
    factor = .96-.13*nose-.07*forehead-.22*lips+.024*grain+.025*field(22)
    roughness = 1+face*(np.clip(factor,.62,1)-1)
    packed = np.zeros((height,width,3),dtype=np.uint8)
    packed[:,:,0] = 255
    packed[:,:,1] = np.rint(255*roughness).astype(np.uint8)
    atlas = Image.new("RGB",(size//2,size//2),(255,255,0))
    atlas.paste(Image.fromarray(packed).resize((width//2,height//2), Image.Resampling.BOX),
                (x0//2,y0//2))
    atlas.save(folder/SURFACE)
