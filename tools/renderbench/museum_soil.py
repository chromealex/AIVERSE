"""Bake continuous planter relief for dark, loose loam. Run from the repository root."""
import json
from pathlib import Path
from types import SimpleNamespace

import numpy as np
from PIL import Image

from macro_sand_grass import normal_map, srgb
from macro_vegetation_profiles import SOIL_RELIEF, soil_profile
from museum_showcase import Scene
from soil_surface import soil_surface


def bake(out):
    tile = .040
    color, height, rough = soil_surface(512, SOIL_RELIEF)
    # The mineral field contributes fine inclusions. Connected, multi-scale
    # clumps and recessed seams dominate the organic layer of the planter.
    rng = np.random.default_rng(3191629)

    def field(cells):
        grid = rng.standard_normal((cells, cells)).astype("f")
        return np.asarray(Image.fromarray(grid).resize((1024, 1024), Image.Resampling.BICUBIC))

    bank = .68*field(16) + .38*field(36)
    aggregate = .61*field(74) + .39*field(149) + .22*field(287)
    seam = np.exp(-((bank + .31*aggregate)/.23)**2)
    relief = np.tanh(.76*bank + .82*aggregate) - .32*seam
    height = .00011 + .00016*relief + .22*(height-.00015)
    # Fine pores affect pigment and roughness only. Keep them out of the
    # displaced silhouette so highlights do not turn into repeated spikes.
    pore = field(472)
    occlusion = np.clip(.84 + .18*relief - .22*seam + .13*aggregate, .12, 1.)
    pigment = np.clip(.86 + .29*aggregate + .27*pore + .10*bank, .19, 1.7)
    color = color * np.array([.95, .56, .35]) * (pigment*occlusion)[..., None]
    rough = np.clip(.98 + .025*(rough-.9) + .012*pore, .96, 1.)
    # Keep the large clods continuous. In their surface, smaller crumbs
    # share a recessed boundary, with finer pores concentrated in hollows.
    def resample(values, n):
        return np.asarray(Image.fromarray(values.astype("f")).resize((n,n), Image.Resampling.BICUBIC))

    def fine_field(cells):
        return resample(rng.standard_normal((cells,cells)), 2048)

    crumbs = .75*fine_field(272) + .55*fine_field(525) + .33*fine_field(987)
    pores = fine_field(1381)
    cavity = np.exp(-((crumbs + .13*pores)/.31)**2)
    grain = np.tanh(1.4*crumbs) - .94*cavity
    detail = .000044*grain + .000010*pores
    visibility = np.clip(.88 + .65*grain + .34*pores, .05, 1.9)
    color = np.stack([resample(c,2048) for c in color.transpose(2,0,1)], axis=-1)
    color = np.maximum(color,0) * (visibility**1.65)[...,None]
    occlusion = np.clip(occlusion - .24*cavity.reshape(1024,2,1024,2).mean((1,3)), .1, 1.)
    q = np.rint(np.clip(.5 + .5 * height / SOIL_RELIEF, 0, 1) * 255) / 255
    h = (2*q - 1) * SOIL_RELIEF
    scene = Scene()

    def texture(key, values):
        name = "soil_" + key + ".png"
        if values.ndim == 2:
            values = np.repeat(values[..., None], 3, axis=2)
        Image.fromarray(np.uint8(np.clip(values, 0, 1)*255 + .5)).save(out / name)
        return scene.tex(name)

    # MACRO analytic height accepts at most 512 texels on each axis.
    # The mesh and tangent normals retain the full resolution source.
    bounded = q.reshape(512, 2, 512, 2).mean(axis=(1, 3))
    profile = soil_profile(texture("height", bounded))
    profile["tileMetres"] = [tile, tile]
    # Dense analytic grains sit on the continuous substrate. The relief
    # envelope only covers unresolved detail, not the mesh height again.
    profile.update(density=.94, maxDisplacementMetres=.00014)
    profile["grain"].update(layoutVersion=10, cellMetres=.00012, minDiameter=.000075,
                            maxDiameter=.000218, maxHeight=.000056, minAspect=.61,
                            microShadowStrength=.68)
    profile["appearance"].update(grainMix=.66, grainTint=.35)
    profile["appearance"]["roughnessVariation"] = .015
    # The coarse slope is already present on the mesh. Only unresolved
    # pores belong in the normal map, or the same ridge catches light twice.
    low = Image.fromarray(h.astype("f")).resize((512,512), Image.Resampling.BOX)
    residual = h - np.asarray(low.resize((1024,1024), Image.Resampling.BICUBIC))
    micro = resample(.4*residual,2048) + .62*(detail-resample(resample(detail,1024),2048))
    orm = np.stack((occlusion, rough, np.zeros_like(rough)), axis=-1)
    pbr = dict(baseColorTexture=texture("albedo", srgb(color)), metallicFactor=0,
               metallicRoughnessTexture=texture("orm", orm), roughnessFactor=1)
    scene.materials.append(dict(name="Planter soil relief", pbrMetallicRoughness=pbr,
                                occlusionTexture=pbr["metallicRoughnessTexture"],
                                normalTexture=texture("normal", normal_map(micro, (tile, tile))),
                                extras={"aiverseMacro": profile}))
    def surface(coords, elevation, name):
        n = len(coords)
        u,v = np.meshgrid(coords,coords)
        x,z = (u-.5)*tile, (v-.5)*tile
        fade = np.clip((tile/2 - np.maximum(abs(x),abs(z))) / .003, 0, 1)
        # Bilinear sampling avoids nearest-neighbour steps at the dense centre.
        cells = np.clip(coords * len(elevation) - .5, 0, len(elevation)-1.001)
        i = cells.astype(int)
        f = cells-i
        rows = elevation[:,i]*(1-f) + elevation[:,i+1]*f
        base = rows[i]*(1-f[:,None]) + rows[i+1]*f[:,None]
        y = (.00056 + 1.17*base)*fade - .00008
        dz,dx = np.gradient(y, coords*tile, coords*tile)
        normals = np.stack((-dx,np.ones_like(y),-dz), -1)
        a = np.arange(n*n).reshape(n,n)[:-1,:-1]
        indices = np.stack((a,a+n,a+n+1,a,a+n+1,a+1), -1)
        scene.add(name, SimpleNamespace(p=np.stack((x,y,z),-1).reshape(-1,3),
                  n=normals.reshape(-1,3), uv=np.stack((u,v),-1).reshape(-1,2),
                  i=indices.ravel().tolist()), 0)

    coords = np.r_[np.linspace(0,.22,97)[:-1], np.linspace(.22,.78,769), np.linspace(.78,1,97)[1:]]
    surface(coords, resample(h,2048)+detail, "soil-relief")
    surface(np.linspace(0,1,65), resample(h,65), "soil-distance")
    path = out / "soil-relief.gltf"
    scene.write(path)
    doc = json.loads(path.read_bytes())
    doc["meshes"][0]["extras"] = {"aiverseLods": [{"mesh": 1, "maxPixels": 260}]}
    doc["nodes"] = doc["nodes"][:1]
    doc["scenes"][0]["nodes"] = [0]
    path.write_text(json.dumps(doc))


if __name__ == "__main__":
    bake(Path("demos/museum/macro/specimens"))
