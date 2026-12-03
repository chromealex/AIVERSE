"""Bake a periodic metric blade chart for the museum's TerraWeave ribbons."""
from pathlib import Path

import numpy as np
from PIL import Image

from macro_sand_grass import noise, normal_map, srgb
from macro_vegetation_profiles import LEAF_TILE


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
    strands = (.5+.5*np.cos(2*np.pi*phase*96))**2
    cells = field(168, 53)
    pores = field(336, 287)
    flecks = field(89, 34)**5
    hue = field(51, 2)
    relief = (.06 + .34*midrib + .17*bundles + .10*strands +
              .18*cells + .08*pores + .07*flecks)
    pigment = (.33*bundles + .22*strands + .18*cells + .06*pores +
               .16 + .17*hue + .08*flecks)
    rgb = (np.array([.015, .039, .007]) + pigment[..., None]*[.069, .155, .038]
           + midrib[..., None]*[.031, .045, .009])
    # Pale vascular tissue and a thin translucent cuticle. No emissive
    # term or extra specular response, so the rim follows the incident light.
    rgb = rgb*[1.85, 1.23, 1.] + (bundles*(.56+.44*cells))[..., None]*[.135,.115,.026]
    rgb += (margin*(.80+.20*pores))[..., None]*[.31,.28,.083]
    rough = .93+.045*hue+.025*pores
    maps = dict(albedo=srgb(rgb), height=relief, normal=normal_map(relief*.00004, LEAF_TILE),
                thickness=(.24+.53*midrib+.13*bundles+.09*cells)*(1-.72*margin),
                orm=np.stack((np.ones_like(rough), rough, np.zeros_like(rough)), -1))
    for name, data in maps.items():
        if data.ndim == 2:
            data = np.repeat(data[..., None], 3, axis=2)
        Image.fromarray(np.uint8(np.clip(data, 0, 1)*255+.5)).save(out / f"grass_{name}.png")


if __name__ == "__main__":
    bake(Path("demos/museum/macro/specimens"))
