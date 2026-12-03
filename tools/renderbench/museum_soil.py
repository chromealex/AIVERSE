"""Bake continuous planter relief for dark, loose loam. Run from the repository root."""
import copy
import json
from pathlib import Path
from types import SimpleNamespace

import numpy as np
from PIL import Image

from macro_sand_grass import normal_map, srgb
from macro_vegetation_profiles import SOIL_RELIEF, soil_profile
from museum_showcase import Scene
from soil_surface import soil_surface


def slope_maps(height, color, micro, cavity, loose, tile, rng):
    """Sample a fixed 3D pore field on steep faces instead of stretching a top projection."""
    size = 4096
    pitch = tile / size
    volume = rng.standard_normal((96, 96, 96)).astype("f")
    def expand(a):
        return np.asarray(Image.fromarray(a.astype("f")).resize((size,size), Image.Resampling.BICUBIC))

    y = expand(height)
    pigment = np.stack([expand(c) for c in color.transpose(2,0,1)],axis=-1)
    relief = expand(micro).copy()
    dz_map,dx_map = np.gradient(y,pitch)
    for start in range(0,size,128):
        rows = slice(start,start+128)
        z,x = np.mgrid[rows, :size]
        h = y[rows]
        dz,dx = dz_map[rows],dx_map[rows]
        slope = np.clip((np.hypot(dx,dz)-.20)/.85, 0., 1.)
        # Integrate height as a third metric coordinate. A cliff can cross
        # several grain boundaries within a single projected texel.
        field = np.zeros_like(h)
        for spacing, amplitude in ((.000084,.82),(.000039,.68),(.000019,.36)):
            xyz = (x*pitch/spacing, h/spacing, z*pitch/spacing)
            ix,iy,iz = [np.floor(a).astype(int) for a in xyz]
            u,v,w = [a%1 for a in xyz]
            def plane(j):
                def line(k):
                    return volume[j%96,k%96,ix%96]*(1-u) + volume[j%96,k%96,(ix+1)%96]*u
                return line(iy)*(1-v) + line(iy+1)*v
            field += amplitude*(plane(iz)*(1-w) + plane(iz+1)*w)
        # Break the long highlights on steep flanks with recessed grain seams.
        seam = np.exp(-((field + .08)/.24)**2)
        weight = (.09 + .91*slope)*np.clip(field - .85*seam,-1.6,1.2)
        pigment[rows] *= np.exp(1.15*weight[...,None])
        relief[rows] += .000016*weight
    # Roll off sunlit mineral flecks in linear reflectance. Scale all three
    # channels together so the warm hue and dark cavities stay intact.
    # Dark soil lodged between crumbs receives less diffuse light.
    pigment *= (.84 - .32*expand(cavity))[..., None]
    peak = pigment.max(axis=-1)
    excess = np.maximum(peak - .011, 0.)
    shoulder = .024
    compressed = .011 + excess / (1. + excess / shoulder)
    pigment *= np.minimum(1., compressed / np.maximum(peak, 1e-8))[..., None]
    # Small lit facets stand out against the dark, porous bed. Keep the
    # contribution local so an entire clod cannot turn into a bright patch.
    facets = np.clip((expand(micro) - .000002)/.000008, 0., 1.)
    pigment += (facets**2 * expand(1. - cavity) * expand(loose))[..., None] * np.array([.115, .054, .020])
    return srgb(np.maximum(0, pigment)), normal_map(relief, (tile, tile))


def bake(out):
    tile = .040
    color, height, rough = soil_surface(512, SOIL_RELIEF)
    # The mineral field contributes fine inclusions. Connected, multi-scale
    # clumps and recessed seams dominate the organic layer of the planter.
    rng = np.random.default_rng(3191629)

    def field(cells):
        grid = rng.standard_normal((cells, cells)).astype("f")
        return np.asarray(Image.fromarray(grid).resize((1024, 1024), Image.Resampling.BICUBIC))

    # Stamp embedded, fractured clods in loose patches. Vary their size,
    # packing and elevation independently to leave exposed soil between them.
    bank = .62*field(12) + .32*field(27)
    aggregate = field(115)*.42 + field(226)*.19
    edge = field(87)*.13 + field(202)*.07
    packing = np.clip(.58 + .27*field(9), .16, .95)
    clods = np.zeros_like(bank)
    tint = np.ones_like(bank)
    for count, small, large, rise in ((530, 9, 36, .00042), (4300, 3, 13, .00017)):
        for _ in range(count):
            x,y = rng.integers(0,1024,2)
            if rng.random() > packing[y,x]:
                continue
            radius = rng.uniform(small,large)
            aspect = rng.uniform(.42,.94)
            a = rng.uniform(0,np.pi)
            k = int(radius*1.3)+1
            patch = np.s_[max(y-k,0):min(y+k+1,1024),max(x-k,0):min(x+k+1,1024)]
            v,u = np.mgrid[patch]
            u,v = (u-x)/radius,(v-y)/radius
            dx = u*np.cos(a) + v*np.sin(a)
            dy = (v*np.cos(a) - u*np.sin(a))/aspect
            dome = np.clip(1 - dx*dx - dy*dy + edge[patch], 0., 1.)
            top = rise * rng.uniform(.42,1.) * dome**.72
            tint[patch] = np.where(top > clods[patch],rng.uniform(.54,1.42),tint[patch])
            clods[patch] = np.maximum(clods[patch],top)
    relief = np.clip(clods/.00031 + .28*bank + .18*aggregate,-1.,1.)
    seam = np.clip(.5 - .42*bank - relief,0.,1.)
    height = .000025 + .000115*bank + .000052*aggregate + clods + .13*(height-.00015)
    # Fractured aggregates share the underlying bed. Break their domed
    # tops into adjoining crumbs and bury the lower portions in the bed.
    fragments = .72*field(159) + .49*field(316) + .27*field(457)
    fissure = np.exp(-((fragments + .12*aggregate)/.29)**2)
    clusters = .64*field(37) + .36*field(72)
    loose = np.clip(.68 + .46*clusters, .22, 1.)
    height += (loose*(.000059*np.tanh(fragments) - .000064*fissure)
               - .34*clods + .000048*aggregate + .000134*clusters)
    # Fine pores affect pigment and roughness only. Keep them out of the
    # displaced silhouette so highlights do not turn into repeated spikes.
    pore = field(472)
    occlusion = np.clip(.75 + .32*clusters - .43*fissure + .18*relief - .22*seam + .13*aggregate, .12, 1.)
    pigment = np.clip(.86 - .47*fissure + .29*aggregate + .27*pore + .10*bank, .19, 1.7)
    color = color * np.array([.96, .595, .37]) * (pigment*occlusion*tint)[..., None]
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
    # Tiny crumbs should not form a continuous ridge along every boundary.
    detail = .000021*grain + .000004*pores
    # Sparse curved strands of plant matter embedded in the top layer.
    fibres = np.zeros_like(detail)
    for _ in range(108):
        x,y = rng.uniform(0,2048,2)
        a = rng.uniform(0,2*np.pi)
        length = rng.uniform(19,121)
        bend = rng.uniform(-.28,.28)
        k = int(length*.8)+4
        patch = np.s_[max(int(y)-k,0):int(y)+k,max(int(x)-k,0):int(x)+k]
        v,u = np.mgrid[max(int(y)-k,0):min(int(y)+k,2048),max(int(x)-k,0):min(int(x)+k,2048)]
        t = ((u-x)*np.cos(a)+(v-y)*np.sin(a))/length
        dist = (v-y)*np.cos(a)-(u-x)*np.sin(a)-length*bend*np.sin(3.5*t)
        strand = np.exp(-(dist/rng.uniform(.8,2.1))**2)*np.clip(4*(.5-abs(t)),0.,1.)
        fibres[patch] = np.maximum(fibres[patch],strand)
    detail += .000046*fibres
    visibility = np.clip(.88 + .65*grain + .34*pores, .05, 1.9)
    color = np.stack([resample(c,2048) for c in color.transpose(2,0,1)], axis=-1)
    color = np.maximum(color,0) * (visibility**1.65)[...,None]
    color += fibres[...,None]*np.array([.12,.063,.024])
    occlusion = np.clip(occlusion - .39*cavity.reshape(1024,2,1024,2).mean((1,3)), .1, 1.)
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
    profile.update(density=.80, maxDisplacementMetres=.00014)
    profile["grain"].update(layoutVersion=10, cellMetres=.00012, minDiameter=.000075,
                            maxDiameter=.000218, maxHeight=.000039, minAspect=.61,
                            microShadowStrength=.68)
    profile["appearance"].update(grainMix=.66, grainTint=.35)
    profile["appearance"].update(roughnessVariation=.015, dielectricIor=1.17, diffuseCoupling=.15)
    # The coarse slope is already present on the mesh. Only unresolved
    # pores belong in the normal map, or the same ridge catches light twice.
    low = Image.fromarray(h.astype("f")).resize((512,512), Image.Resampling.BOX)
    residual = h - np.asarray(low.resize((1024,1024), Image.Resampling.BICUBIC))
    micro = resample(.4*residual,2048) + .62*(detail-resample(resample(detail,1024),2048))
    orm = np.stack((occlusion, rough, np.zeros_like(rough)), axis=-1)
    albedo, normals = slope_maps(resample(h,2048)+detail, color, micro, cavity, loose, tile, rng)
    pbr = dict(baseColorTexture=texture("albedo", albedo), metallicFactor=0,
               metallicRoughnessTexture=texture("orm", orm), roughnessFactor=1)
    scene.materials.append(dict(name="Planter soil relief", pbrMetallicRoughness=pbr,
                                occlusionTexture=pbr["metallicRoughnessTexture"],
                                normalTexture=texture("normal", normals),
                                extras={"aiverseMacro": profile}))
    # Both LODs meet on the same piecewise linear boundary. Preserve the
    # height of the bed there instead of sinking each tile into the disc.
    coarse = resample(h, 65).copy()
    coarse[:, 0] = coarse[:, -1] = .5*(coarse[:, 0] + coarse[:, -1])
    coarse[0] = coarse[-1] = .5*(coarse[0] + coarse[-1])
    def surface(coords, elevation, name):
        n = len(coords)
        u,v = np.meshgrid(coords,coords)
        x,z = (u-.5)*tile, (v-.5)*tile
        base = elevation.astype(float)
        # Approach the shared edge over a narrow band without flattening it.
        for plane, field in ((base, coarse), (base.T, coarse.T)):
            edge = np.interp(coords, np.linspace(0, 1, len(field)), field[0])
            for side in (plane, plane[::-1]):
                width = max(1, (n-1)//128)
                w = np.linspace(1.,0.,width+1)[:,None]
                side[:width+1] += w*w*(3-2*w)*(edge-side[0])
        y = .00048 + 1.17*base
        dz,dx = np.gradient(y, coords*tile, coords*tile)
        dz[0] = dz[-1] = (y[1]-y[-2])/(2*tile*coords[1])
        dx[:,0] = dx[:,-1] = (y[:,1]-y[:,-2])/(2*tile*coords[1])
        for field in (y,dz,dx):
            assert np.allclose(field[0],field[-1]) and np.allclose(field[:,0],field[:,-1])
        normals = np.stack((-dx,np.ones_like(y),-dz), -1)
        a = np.arange(n*n).reshape(n,n)[:-1,:-1]
        indices = np.stack((a,a+n,a+n+1,a,a+n+1,a+1), -1)
        scene.add(name, SimpleNamespace(p=np.stack((x,y,z),-1).reshape(-1,3),
                  n=normals.reshape(-1,3), uv=np.stack((u,v),-1).reshape(-1,2),
                  i=indices.ravel().tolist()), 0)

    surface(np.linspace(0,1,961), resample(resample(h,2048)+detail,961), "soil-relief")
    surface(np.linspace(0,1,65), coarse, "soil-distance")
    surface(np.linspace(0,1,193), resample(h,193), "soil-middle")
    # MACRO 2 retains the continuous chart outside the nine grain tiles.
    # Taper its height and slope radially into MACRO 1. The inner edge
    # samples the same 65 vertices as both neighbouring mesh LODs.
    middle = copy.deepcopy(scene.materials[0])
    middle["name"] = "Planter continuous height"
    middle["extras"]["aiverseMacro"]["maxDetail"] = 2
    # Height tracing requires a matched normal/height pair on the same grid.
    middle["normalTexture"] = texture("transition_normal", normal_map(
        (2*bounded-1)*SOIL_RELIEF, (tile,tile)))
    scene.materials.append(middle)
    half = 352  # 5.5 repeats of 64 intervals
    z,x = np.mgrid[-half:half+1,-half:half+1]
    u,v = x/64., z/64.
    distance = np.hypot(u,v)
    a = np.clip((distance-2.15)/3.25, 0., 1.)
    weight = 1.-a*a*(3.-2.*a)
    level = coarse[(z+32)%64,(x+32)%64]
    y = (.00056 + 1.17*level)*weight - .00008
    dz,dx = np.gradient(y, tile/64.)
    n = np.stack((-dx,np.ones_like(y),-dz),-1)
    side = 2*half+1
    cells = np.arange(side*side).reshape(side,side)[:-1,:-1]
    keep = (np.maximum(abs(x[:-1,:-1]+.5),abs(z[:-1,:-1]+.5))>96) & (distance[:-1,:-1]<5.46)
    i = cells[keep]
    idx = np.stack((i,i+side,i+side+1,i,i+side+1,i+1),-1)
    scene.add("soil-transition", SimpleNamespace(p=np.stack((u*tile,y,v*tile),-1).reshape(-1,3),
              n=n.reshape(-1,3), uv=np.stack((u+.5,v+.5),-1).reshape(-1,2),
              i=idx.ravel().tolist()), 1)
    path = out / "soil-relief.gltf"
    scene.write(path)
    doc = json.loads(path.read_bytes())
    doc["meshes"][0]["extras"] = {"aiverseLods": [{"mesh": 2, "maxPixels": 440}, {"mesh": 1, "maxPixels": 105}]}
    doc["nodes"] = [dict(mesh=0, name=f"soil-{x}-{z}", translation=[x*tile,0,z*tile])
                    for x in range(-1,2) for z in range(-1,2)] + [doc["nodes"][3]]
    doc["scenes"][0]["nodes"] = list(range(len(doc["nodes"])))
    path.write_text(json.dumps(doc))


if __name__ == "__main__":
    bake(Path("demos/museum/macro/specimens"))
