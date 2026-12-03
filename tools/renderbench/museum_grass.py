"""Bake a periodic metric blade chart for the museum's TerraWeave ribbons."""
from pathlib import Path

import numpy as np
from PIL import Image

from macro_sand_grass import noise, normal_map, srgb
from macro_vegetation_profiles import LEAF_TILE, LEAF_RELIEF


def bake(out):
    rng = np.random.default_rng(92619)
    n = 512
    u = (np.arange(n) + .5) / n
    def field(x, y):
        return noise(rng, x, y, n)

    # Vascular bundles, finer parallel strands and staggered epidermal cells.
    phase = u + .004 * (field(13, 4) - .5) + .0009 * (field(59, 19) - .5)
    midrib = np.maximum(0, np.cos(2*np.pi*(u-.5)))**96
    # Vary bundle spacing and width along the cross section. Keep both
    # margins in phase across the wrapping sampler at the edge of a blade.
    vein = 15*phase + .18*np.sin(6*np.pi*u) + .09*np.sin(14*np.pi*u)
    bundles = (.5+.5*np.cos(2*np.pi*vein))**(6+3*np.cos(8*np.pi*u))
    margin = np.exp(-(np.minimum(u, 1-u)/.011)**2)
    # Stagger rows along each file of cells. Integer periods preserve
    # the seam along V, including where file lengths differ.
    v = u[:, None]
    files = 72
    across = files*phase + .27*np.sin(2*np.pi*11*u) + .22*(field(39,12)-.5)
    index = np.floor(across).astype(int) % files
    width = np.abs(2*(across % 1)-1)
    repeats = rng.integers(21,56,files)[index]
    # Vary length within the file without reversing growth or breaking
    # the wrap. Curved end walls stay softer than longitudinal ridges.
    bend = .34*np.sin(2*np.pi*v*rng.integers(3,9,files)[index]+rng.uniform(0,2*np.pi,files)[index])
    along = v*repeats + rng.random(files)[index] + bend + .17*width**2 + .13*(field(51,23)-.5)
    end = np.abs(2*(along % 1)-1)
    cell = (1.-width**3)*(1.-.55*end**4)
    tissue = rng.uniform(.48,1.,(files,56))[index,np.floor(along).astype(int)%repeats]
    cells = cell*tissue
    strands = width**4*rng.uniform(.25,1.,files)[index]
    pores = field(336,287)
    flecks = field(162,104)**6
    hue = field(51,2)
    bundles *= .42+.58*field(22,6)
    relief = np.clip(.23 + .27*midrib + .23*bundles + .12*strands +
                     .15*cells + .075*pores + .09*flecks, 0., 1.)
    pigment = (.40*bundles + .16*strands + .24*cells + .105*pores +
               .09 + .19*hue + .18*flecks)
    rgb = (np.array([.015, .039, .007]) + pigment[..., None]*[.069, .155, .038]
           + midrib[..., None]*[.031, .045, .009])
    # Pale vascular tissue and a thin translucent cuticle. No emissive
    # term or extra specular response, so the rim follows the incident light.
    rgb = rgb*[1.85, 1.23, 1.] + (bundles*(.56+.44*cells))[..., None]*[.135,.115,.026]
    rgb += (margin*(.80+.20*pores))[..., None]*[.31,.28,.083]
    rough = .93+.045*hue+.025*pores
    # Match signed displacement at the exact quantization used by the tracer.
    relief = np.rint(relief*255)/255
    maps = dict(albedo=srgb(rgb), height=relief, normal=normal_map((2*relief-1)*LEAF_RELIEF, LEAF_TILE),
                thickness=(.24+.53*midrib+.13*bundles+.09*cells)*(1-.72*margin),
                orm=np.stack((np.ones_like(rough), rough, np.zeros_like(rough)), -1))
    for name, data in maps.items():
        if data.ndim == 2:
            data = np.repeat(data[..., None], 3, axis=2)
        Image.fromarray(np.uint8(np.clip(data, 0, 1)*255+.5)).save(out / f"grass_{name}.png")


if __name__ == "__main__":
    bake(Path("demos/museum/macro/specimens"))
