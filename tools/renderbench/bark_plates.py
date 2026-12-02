"""Registered periderm pigment and metric relief for the closest bark sections."""
import numpy as np
from PIL import Image

from terra_bark_material import BARK_TILE


def bake_plates(folder):
    pigment = np.array(Image.open(folder / "terra_apple_bark_basecolor.png").convert("RGB"))
    height, width = pigment.shape[:2]
    # Longitudinal plates with repeatable jitter and continuous warped boundaries.
    columns, rows = 100, 64
    sites = np.random.default_rng(17829).uniform(.12, .88, (rows, columns, 2))
    relief = np.empty((height, width), dtype=np.uint8)
    u = (np.arange(width) + .5) / width
    for start in range(0, height, 48):
        strip = slice(start, min(start + 48, height))
        v = (np.arange(strip.start, strip.stop)[:, None] + .5) / height
        x = columns*u + .63*np.sin(2*np.pi*(9*v+2*u)) + .16*np.sin(2*np.pi*(42*v+7*u))
        y = rows*v + .31*np.sin(2*np.pi*(13*u-3*v))
        ix, iy = np.floor(x).astype(int), np.floor(y).astype(int)
        nearest = np.full(x.shape, np.inf)
        second = nearest.copy()
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                site = sites[(iy+dy) % rows, (ix+dx) % columns]
                distance = (ix+dx+site[:,:,0]-x)**2 + (iy+dy+site[:,:,1]-y)**2
                second = np.minimum(second, np.maximum(nearest, distance))
                nearest = np.minimum(nearest, distance)
        edge = np.sqrt(second) - np.sqrt(nearest)
        fissure = np.exp(-(edge/.092)**2)
        lip = np.exp(-((edge-.15)/.11)**2)
        # Short splits along the grain terminate inside plates. Fine pigment follows
        # the same warped fibres as the relief averaged into the physical bed.
        phase = 2*np.pi*(3*x + .25*np.sin(2*np.pi*(2*x/columns + 27*v)))
        split = np.exp(-((np.sin(phase)+.28)/.28)**2)
        split *= np.clip(np.sin(2*np.pi*(.5*y + x)) + .15, 0, 1)
        h = .53 - .50*fissure + .30*lip - .09*split*(1-fissure)
        relief[strip] = np.rint(255*h).astype(np.uint8)
        shade = 1 - .49*fissure + .16*lip - .19*split*(1-fissure)
        pigment[strip] = np.clip(np.rint(pigment[strip]*shade[:,:,None]), 0, 255)
    Image.fromarray(pigment).save(folder / "hero-bark-color.png")
    bed = Image.fromarray(relief).resize((512, 512), Image.Resampling.BOX)
    bed.save(folder / "hero-bark-height.png")
    z = np.asarray(bed, dtype=float) * (.00025/255)
    normal = np.asarray(Image.open(folder / "mobile-bark-normal.png"), dtype=float)/127.5 - 1
    for axis, channel in ((1, 0), (0, 1)):
        slope = (np.roll(z,-1,axis)-np.roll(z,1,axis)) * 256/BARK_TILE[channel]
        normal[:,:,channel] -= slope * normal[:,:,2]
    normal /= np.maximum(np.linalg.norm(normal,axis=2,keepdims=True), 1.e-6)
    Image.fromarray(np.uint8(np.rint((normal+1)*127.5))).save(folder / "hero-bark-normal.png")


def apply_plates(doc):
    material = doc["materials"][0]
    def texture(name):
        doc["textures"].append(dict(source=len(doc["images"])))
        doc["images"].append(dict(uri="hero-bark-"+name+".png"))
        return dict(index=len(doc["textures"])-1)
    material["pbrMetallicRoughness"]["baseColorTexture"] = texture("color")
    material["normalTexture"] = texture("normal")
    profile = material["extras"]["aiverseMacro"]
    profile.update(heightTexture=texture("height"), maxDisplacementMetres=.00025,
                   density=.52, grain=dict(seed=17829, layoutVersion=4, cellMetres=.00064,
                   minAspect=.42, minDiameter=.00021, maxDiameter=.00054,
                   maxHeight=.000055, microShadowStrength=.45))
