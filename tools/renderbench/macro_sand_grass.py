#!/usr/bin/env python3
"""Deterministic MACRO sand/grass renderbench scene, authored in metres.

Requires Python 3, numpy, Pillow and the pinned vegetation-pbr package.
Generated files: scene.gltf/bin, scene.json, scene-off.json, tour.json,
textures, asset-manifest.json. Grass is ordinary curved leaf geometry.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path

import numpy as np
from PIL import Image

SEED = 20261201
# A binary scale gives the interpolated XZ positions and UVs identical
# float32 rounding on the flat trail, even at submicrometre pixel footprints.
SAND_TILE = (1./32., 1./32.)
ROOT_DEPTH = .0008
SOIL_RELIEF = .00055
SOIL_CELL = .000054
SAND_CELL = .00016
SAND_DIAMETER = (.00024, .00032)
SAND_GRAIN_HEIGHT = .00022
LEAF_TILE = (.007, .016)
SAND_RELIEF = .00042
LEAF_RELIEF = .000040
SIZE = 512
# The 4 m macro inspection area lies in a longer gently curving trail.
# Coarser geometry away from the inspection area keeps the world bounded.
Z = np.concatenate((np.linspace(-38., -6., 65),
                    np.linspace(-6., -2., 41)[1:],
                    np.linspace(-2., 2., 81)[1:],
                    np.linspace(2., 8., 61)[1:]))
CORE_LENGTH = 4.
WORLD_HALF_WIDTH = 32.
FEATHER = .17
CENTRE = -.20*Z + .28*np.sin(-.62*Z) + .022*np.sin(3.1*Z)
HALF_WIDTH = .60 + .035*np.sin(2.2*Z+.6) + .012*np.sin(11.7*Z) + .007*np.sin(31.*Z)
# A modest crest hides the distant trail end; the close-up stage stays planar.
PATH_HEIGHT = .88*np.exp(-((Z+18.)/6.8)**2) * np.clip((-Z-2.)/5.,0.,1.)**2


def dump(path, data):
    path.write_text(json.dumps(data, indent=2, allow_nan=False) + "\n")


def unit(x):
    return x / max(float(np.linalg.norm(x)), 1e-12)


def centre(z):
    return float(np.interp(z,Z,CENTRE))


def edge(z, sign):
    # Same piecewise-linear boundary for the mesh and roots.
    return float(np.interp(z,Z,CENTRE+sign*HALF_WIDTH))


def path_height(z):
    return float(np.interp(z,Z,PATH_HEIGHT))


def landscape_height(x,z):
    # Core, path and detailed shoulders have an exact shared height field.
    # Only the outer meadow rises into softly rolling terrain.
    off = max(0.,abs(x-centre(z))-1.55)
    t = min(1.,off/4.)
    hills = .25+.40*(.5+.5*math.sin(.31*x+.17*z))+.36*(.5+.5*math.cos(.23*z-.19*x))
    return path_height(z)+t*t*(3.-2.*t)*hills


def terrain_color(x,z,kind):
    # Low-frequency world-space variation lives on geometry, not repeated UVs.
    a=.5+.5*math.sin(4.3*x+1.6*z+.8*math.sin(2.1*z))
    b=.5+.5*math.cos(10.3*x-5.7*z)
    q=.87+.13*(.7*a+.3*b)
    earth=(.89+.10*a,.87+.12*a,.83+.14*b)
    if kind=="meadow":
        return (*earth,1.)
    if kind=="trail":
        return (q,q,q,1.)
    # A continuous areal fraction for the runtime particle selector. At both
    # joints the tint also reaches the exact continuous neighbouring field.
    inward=max(0.,min(x-edge(z,-1),edge(z,1)-x))
    t=min(1.,inward/FEATHER)
    sand=t*t*(3.-2.*t)
    return tuple(e+(q-e)*sand for e in earth)+(1.-sand,)


def noise(rng, nx, ny, n=SIZE):
    """Periodic value noise; independent physical sampling axes."""
    g = rng.random((ny, nx))
    x = (np.arange(n)+.5)*nx/n
    y = (np.arange(n)+.5)*ny/n
    ix, iy = x.astype(int), y.astype(int)
    a, b = x-ix, y-iy
    a, b = a*a*(3-2*a), b*b*(3-2*b)
    left = g[iy[:, None] % ny, ix[None, :] % nx]
    right = g[iy[:, None] % ny, (ix[None, :]+1) % nx]
    lower = g[(iy[:, None]+1) % ny, ix[None, :] % nx]
    diagonal = g[(iy[:, None]+1) % ny, (ix[None, :]+1) % nx]
    return (left*(1-a)+right*a)*(1-b[:, None]) + (lower*(1-a)+diagonal*a)*b[:, None]


def srgb(x):
    return np.where(x <= .0031308, 12.92*x, 1.055*np.maximum(x, 0)**(1/2.4)-.055)


def normal_map(h, tile):
    # Same tangent-space convention as the existing MACRO material gallery:
    # both UV slopes are negated; GLTF importer owns the tangent sign.
    dy = (np.roll(h, -1, 0)-np.roll(h, 1, 0))/(2*tile[1]/h.shape[0])
    dx = (np.roll(h, -1, 1)-np.roll(h, 1, 1))/(2*tile[0]/h.shape[1])
    v = np.stack((-dx, -dy, np.ones_like(h)), axis=-1)
    return .5+.5*v/np.linalg.norm(v, axis=-1, keepdims=True)


def sand_bed(rng):
    # Periodic grain-scale proxy for unresolved views. This is not a second
    # mesh or an approximation of the resolved hit depth. The actual MACRO
    # field has independent unwrapped canonical site IDs.
    n=200  # Keep the authored proxy pattern and the subsequent seeded meadow masks stable.
    proxy_cell=SAND_TILE[0]/n
    size_t=n,n
    jx=.08+.84*rng.random(size_t)
    jy=.08+.84*rng.random(size_t)
    t=rng.random(size_t)
    t=t*(2.-t)
    ru=.5*(SAND_DIAMETER[0]+(SAND_DIAMETER[1]-SAND_DIAMETER[0])*t)/proxy_cell
    rv=ru*(.78+.22*rng.random(size_t))
    rotation=2*math.pi*rng.random(size_t)
    co,si=np.cos(rotation),np.sin(rotation)
    heights=.55+.45*rng.random(size_t)
    mineral=rng.random(size_t)
    facets=[.68+.24*rng.random(size_t) for _ in range(4)]
    cap=.72+.24*rng.random(size_t)
    x,y=np.meshgrid((np.arange(SIZE)+.5)*n/SIZE,(np.arange(SIZE)+.5)*n/SIZE)
    ix,iy=np.floor(x).astype(int),np.floor(y).astype(int)
    best=np.zeros_like(x)
    pigment=np.full_like(x,.45)
    for dv in (-1,0,1):
        for du in (-1,0,1):
            cx,cy=ix+du,iy+dv
            at=(cy%n,cx%n)
            dx=x-cx-jx[at]
            dy=y-cy-jy[at]
            u=(dx*co[at]+dy*si[at])/ru[at]
            v=(-dx*si[at]+dy*co[at])/rv[at]
            h=np.sqrt(np.maximum(0.,1.-u*u-v*v))
            for i,axis in enumerate((u,-u,v,-v)):
                h=np.minimum(h,(facets[i][at]-.8*axis)/.6)
            h=np.maximum(0.,np.minimum(h,cap[at]))*heights[at]
            update=h>best
            best=np.maximum(best,h)
            pigment=np.where(update,mineral[at],pigment)
    # Aggregate normal has limited amplitude, leaving actual grain height
    # to the analytical union. Colour has the same narrow mineral gamut.
    color=np.array([.26,.215,.154])+pigment[...,None]*np.array([.19,.166,.133])
    height=(best-.40)*SAND_GRAIN_HEIGHT*.22
    rough=.83+.12*(1.-best)
    return color,height,rough


def maps(out):
    rng = np.random.default_rng(SEED)
    textures = out / "textures"
    textures.mkdir(exist_ok=True)
    records = {}

    def save(name, value, semantic, bound):
        arr = np.asarray(value)
        if arr.ndim == 2:
            arr = np.repeat(arr[..., None], 3, axis=-1)
        assert np.isfinite(arr).all() and arr.ndim == 3 and arr.shape[2] == 3
        filename = name + ".png"
        target = textures / filename
        Image.fromarray(np.uint8(np.round(np.clip(arr, 0, 1)*255))).save(target)
        records[name] = dict(uri="textures/"+filename, semantic=semantic,
                             runtimeBound=bound, width=arr.shape[1], height=arr.shape[0],
                             sha256=hashlib.sha256(target.read_bytes()).hexdigest())
        return records[name]["uri"]

    def pbr(prefix, color, height, roughness, tile, amplitude, height_bound):
        # Store a normalized signed linear height; reconstruct matching normals
        # from the same quantized height for explicit normalHeight import.
        if max(height.shape)>512:
            height=np.asarray(Image.fromarray(height.astype(np.float32)).resize((512,512),Image.Resampling.BOX))
        q = np.round(np.clip(.5+.5*height/amplitude, 0, 1)*255)/255
        h = (2*q-1)*amplitude if height_bound else height
        return dict(
            albedo=save(prefix+"_albedo", srgb(color), "sRGB base color", True),
            normal=save(prefix+"_normal", normal_map(h, tile), "linear tangent normal", True),
            orm=save(prefix+"_orm", np.stack((np.ones_like(roughness), roughness,
                     np.zeros_like(roughness)), -1), "linear AO/roughness/metallic", True),
            height=save(prefix+"_height", q, "linear signed height", height_bound))

    # The base texture represents packed grains, not clouds of smooth
    # value noise. Mips aggregate this pattern as real grain detail fades.
    sand_color,sand_h,sand_rough=sand_bed(rng)
    sand=pbr("sand",sand_color,sand_h,sand_rough,SAND_TILE,SAND_RELIEF,True)
    # Keep the authored wind/leaf map sequence across soil material revisions.
    noise(rng,37,41)
    noise(rng,83,79)
    from soil_surface import soil_surface
    soil_color,soil_height,soil_rough=soil_surface(SIZE,SOIL_RELIEF)
    soil=pbr("soil",soil_color,soil_height,soil_rough,SAND_TILE,SOIL_RELIEF,True)

    u, v = np.meshgrid((np.arange(SIZE)+.5)/SIZE, (np.arange(SIZE)+.5)/SIZE)
    variation = noise(rng, 9, 3)
    midrib = np.maximum(0, np.cos(2*np.pi*(u-.5)))**90
    # Longitudinal irregular fibres, broken pigment and small elongated
    # epidermal cells. The GPU additionally traces a textureless subgrid.
    phase=noise(rng,17,5)
    fibres=(.5+.5*np.cos(2*np.pi*(37*u+.20*phase)))**2
    striae=(.5+.5*np.cos(2*np.pi*(83*u+.27*phase)))**2
    cells=noise(rng,137,19)
    cuticle=noise(rng,181,173)
    leaf_h=LEAF_RELIEF*(.16+.42*midrib+.17*fibres+.09*striae+.12*cells+.04*cuticle)
    leaf_color=(np.array([.022,.052,.010])
        +(variation*.30+fibres*.18+cells*.37+cuticle*.15)[...,None]*np.array([.055,.128,.034])
        +midrib[...,None]*np.array([.035,.051,.011]))
    grass = pbr("grass",leaf_color,leaf_h,.58+.20*variation,LEAF_TILE,LEAF_RELIEF,True)
    grass["thickness"] = save("grass_thickness", .35+.45*midrib+.08*variation,
         "linear leaf thickness factor; bound through the free occlusion slot", True)
    direction = np.broadcast_to(np.array([.5, 1., .5]), (SIZE, SIZE, 3))
    save("grass_direction", direction, "linear tangent-space longitudinal fibre direction", False)

    # Root-density chart uses lateral distance from the local curved edge
    # and longitudinal distance in the 4 m detailed zone.
    d = .66+.34*noise(rng,29,43)
    save("grass_density",d,"linear edge-relative vegetation density [offset,z]",False)
    return sand,grass,soil,d,records


class Mesh:
    def __init__(self):
        self.p, self.n, self.uv, self.i, self.colors = [], [], [], [], []

    def vertex(self, p, n, uv):
        self.p.append(tuple(p))
        self.n.append(tuple(n))
        self.uv.append(tuple(uv))

    def quad(self, a, b, c, d):
        self.i.extend((a, b, c, a, c, d))

    def arrays(self):
        p = np.asarray(self.p, dtype="<f4")
        n = np.asarray(self.n, dtype="<f4")
        uv = np.asarray(self.uv, dtype="<f4")
        i = np.asarray(self.i, dtype="<u4").reshape(-1, 3)
        assert len(p) and len(i) and i.max() < len(p)
        assert np.isfinite(p).all() and np.isfinite(n).all() and np.isfinite(uv).all()
        face = np.cross(p[i[:, 1]]-p[i[:, 0]], p[i[:, 2]]-p[i[:, 0]])
        assert np.all(np.linalg.norm(face, axis=1) > 1e-12)
        flip = np.sum(face*(n[i[:, 0]]+n[i[:, 1]]+n[i[:, 2]]), axis=1) < 0
        i[flip] = i[flip][:, [0, 2, 1]]
        return p, n, uv, i.reshape(-1)


def ground(a,b,z0,z1,fractions,kind):
    mesh=Mesh()
    cols=len(fractions)
    for z0value in Z[z0:z1+1]:
        z=float(z0value)
        lo,hi=a(z),b(z)
        for t in fractions:
            x=lo+(hi-lo)*t
            y=landscape_height(x,z)
            # Finite difference only affects normals, not positions or UVs.
            e=.005
            dx=(landscape_height(x+e,z)-landscape_height(x-e,z))/(2*e)
            dz=(landscape_height(x,z+e)-landscape_height(x,z-e))/(2*e)
            n=unit(np.array([-dx,1.,-dz]))
            mesh.vertex((x,y,z),n,(x/SAND_TILE[0],z/SAND_TILE[1]))
            mesh.colors.append(terrain_color(x,z,kind))
    for k in range(z1-z0):
        for j in range(cols-1):
            i=k*cols+j
            mesh.quad(i,i+1,i+cols+1,i+cols)
    return mesh


def blade(mesh, root, direction, height, lean, width, rig_nodes, steps=12, node=None, flutter=1.):
    """Developable tapered LOD0 leaf: transverse metres and exact segment arc.
    The central ridge is normalHeight relief, not a second base-mesh slope.
    WindRig uses vertex COLOR_0 as a packed node ID and flutter weight.
    """
    base = len(mesh.p)
    direction = unit(np.array([direction[0], 0., direction[1]]))
    side = np.array([-direction[2], 0., direction[0]])
    root = np.asarray(root)
    tip = root + direction*lean + np.array([0.,height,0.])
    if node is None:
        node=len(rig_nodes)
        rig_nodes.append(dict(pivot=root.tolist(), tip=tip.tolist()))
    previous = root
    arc = 0.
    hero = None
    for j in range(steps+1):
        t = j/steps
        center = root + direction*lean*t*t + np.array([0., height*(1.55*t-.55*t*t), 0.])
        tangent = unit(2*lean*t*direction + np.array([0., height*(1.55-1.10*t), 0.]))
        normal = unit(np.cross(side, tangent))
        arc += float(np.linalg.norm(center-previous))
        previous = center
        # The basal sheath emerges gradually from the soil before the blade widens.
        collar = .12 + .88*min(1.,t/.20)
        half = .5*width*collar*max(.085, (1-t)**.60)*(.84+.16*math.sin(math.pi*t))
        for k in (-1, 0, 1):
            p = center + side*(k*half)
            mesh.vertex(p, normal, (.5+k*half/LEAF_TILE[0], arc/LEAF_TILE[1]))
            # First-party WindRig encoding; base root has no flutter.
            mesh.colors.append(((node&255)/255., (node>>8)/255., flutter*.06*t*t, t))
            if j == round(.6*steps) and k == 0:
                hero = (p, normal)
    for j in range(steps):
        for k in range(2):
            a = base+3*j+k
            mesh.quad(a, a+1, a+4, a+3)
    return hero


def build(out, tree_species="apple", season="summer"):
    sand, grass, soil_maps, density, records = maps(out)
    rng = np.random.default_rng(SEED+1)
    images, textures, materials, objects = [], [], [], []

    def tex(uri):
        if uri not in images:
            images.append(uri)
            textures.append({"source": len(images)-1, "sampler": 0})
        return {"index": images.index(uri)}

    def material(name, colors, data=None, profile=None, double=False):
        m = {"name": name, "doubleSided": double, "alphaMode": "OPAQUE",
             "pbrMetallicRoughness": {"baseColorFactor": [*colors, 1],
                                      "metallicFactor": 0, "roughnessFactor": 1}}
        if data:
            m["pbrMetallicRoughness"].update(baseColorTexture=tex(data["albedo"]),
                                             metallicRoughnessTexture=tex(data["orm"]))
            m["occlusionTexture"] = tex(data["orm"])
            m["normalTexture"] = dict(tex(data["normal"]), scale=1)
        if profile:
            m["extras"] = {"aiverseMacro": profile}
        materials.append(m)
        return len(materials)-1

    sand_profile = dict(version=1, mode="granular", tileMetres=list(SAND_TILE),
                        maxDisplacementMetres=SAND_RELIEF,maxDetail=3,density=1.,
                        heightTexture=tex(sand["height"]),
                        grain=dict(seed=6968129,cellMetres=SAND_CELL,minDiameter=SAND_DIAMETER[0],
                                   maxDiameter=SAND_DIAMETER[1],maxHeight=SAND_GRAIN_HEIGHT,minAspect=.78,
                                   layoutVersion=10,microShadowStrength=.86),
                        appearance=dict(pattern="sedimentLight",strength=.48,chroma=.10,firstScaleMetres=.037,
                                        minScaleMetres=.0000005,maxOctaves=19,persistence=.72,
                                        grainTint=.84,grainMix=.93,roughnessVariation=.18))
    sm = material("Fine quartz sand - MACRO granular", (1, 1, 1), sand, sand_profile)
    soil_profile = dict(version=1, mode="granular", tileMetres=list(SAND_TILE),
                        maxDisplacementMetres=SOIL_RELIEF, maxDetail=3, density=.82,
                        heightTexture=tex(soil_maps["height"]),
                        grain=dict(seed=3191629,cellMetres=SOIL_CELL,minDiameter=.000005,
                                   maxDiameter=.000051,maxHeight=.000011,minAspect=.39,
                                   layoutVersion=3,microShadowStrength=.48),
                        appearance=dict(pattern="sedimentDark",strength=.68,chroma=.10,firstScaleMetres=.115,
                                        minScaleMetres=.0000005,maxOctaves=19,persistence=.74,
                                        grainTint=.12,grainMix=.35,roughnessVariation=.15))
    soil = material("Meadow earth and organic ground cover", (1.,1.,1.), soil_maps, soil_profile)
    mixed=material("Quartz and meadow earth - particle shoulder",(1,1,1),sand,sand_profile)
    particle_mix=dict(version=1,material=soil,fraction=1.,weightSource="COLOR_0.a",
                      cellMetres=.00020,seed=315876)
    materials[mixed]["extras"]["aiverseMacroParticleMix"]=particle_mix
    leaf_profile = dict(version=1, mode="normalHeight", tileMetres=list(LEAF_TILE),
                        maxDisplacementMetres=LEAF_RELIEF, maxDetail=3,
                        heightTexture=tex(grass["height"]),
                        grain=dict(seed=812921),
                        fineRelief=dict(subdivisionsU=4,subdivisionsV=2,
                                        amplitudeMetres=.000005,twoSided=True),
                        appearance=dict(strength=.42,chroma=.09,firstScaleMetres=.00012,
                                        minScaleMetres=.0000005,persistence=.82))
    gm = [material("Grass blade "+str(i), tone, grass, leaf_profile, True)
          for i, tone in enumerate(((.74,.81,.65), (1.,1.,1.), (1.,.91,.67)))]
    for mi in gm:
        leaf = materials[mi]
        # ORM's neutral occlusion is implicit; reserve tex4 for leaf thickness.
        leaf.pop("occlusionTexture", None)
        leaf["extras"]["aiverseSubsurface"] = dict(
            preset="grass", mode="thin", thinTransmission=.50,
            strength=.12, wrap=.22, backlight=.50, color=[.56,.84,.30],
            mfp=[.00012,.00028,.00010],
            transmissionTint=[1., 1., .76], thickness=.00016,
            thicknessChannel="r", thicknessTexture=tex(grass["thickness"]),
            anisotropy=.28, ior=1.33, ambientTransmission=True)


    # Trail has a 17 cm tinted feather on either side. The two meadow
    # strips share its edge vertices exactly and cover the visible horizon.
    trail_fractions=[0.,.025,.055,.09,.13,.18,.25,.375,.5,.625,.75,.82,.87,.91,.945,.975,1.]
    meadow_fractions=[0.,.006,.015,.025,.04,.06,.10,.17,.27,.40,.55,.72,.86,1.]
    for j in range(0,len(Z)-1,5):
        e=min(j+5,len(Z)-1)
        left=lambda z:edge(z,-1)
        right=lambda z:edge(z,1)
        # Partition the existing indexed surface; shared rows have identical
        # positions, normals and UVs. No extra coplanar shell is rendered.
        spans=(("ShoulderL",trail_fractions[:6],"mix",mixed),
               ("Sand",trail_fractions[5:-5],"trail",sm),
               ("ShoulderR",trail_fractions[-6:],"mix",mixed))
        for name,fractions,kind,mat in spans:
            objects.append((f"{name}_{j:03d}",ground(left,right,j,e,fractions,kind),mat))
        objects.append(("MeadowL_%03d"%j,ground(lambda z:-WORLD_HALF_WIDTH,left,j,e,
                        [1.-t for t in reversed(meadow_fractions)],"meadow"),soil))
        objects.append(("MeadowR_%03d"%j,ground(right,lambda z:WORLD_HALF_WIDTH,j,e,
                        meadow_fractions,"meadow"),soil))

    # Blades form variable-density small tufts, with the path-side ones leaning
    # inward. Each root stays on soil; the leaf, not the root, crosses the seam.
    groups = {}
    far_groups = {}
    rig_nodes = []
    hero_x = edge(.10,1)+.010
    hero_root = np.array([hero_x,landscape_height(hero_x,.10)-ROOT_DEPTH,.10])
    count=0
    overhang=0
    core_blades=0
    # Near area: broad, low, overlapping tufts. The same density and
    # material remain on both sides, with graded occupancy away from sand.
    # Coarse continuation has fewer blades and fewer segments, bounded to
    # avoid a giant wind table / GI triangle chunk.
    for sign in (-1,1):
        for start,end,tufts,steps in [(-2.,2.,2750,8),(-12.,-2.,900,5),(2.,5.,300,5)]:
            for j in range(tufts):
                z=rng.uniform(start+.02,end-.02)
                offset=rng.uniform(.005,.40) if j%5 else rng.uniform(.40,.85)
                x=edge(z,sign)+sign*offset
                if math.hypot(x-hero_x,z-.10)<.030:
                    continue
                row=int(np.clip(round((z+2)/4*(SIZE-1)),0,SIZE-1))
                col=int(np.clip(round(offset/.85*(SIZE-1)),0,SIZE-1))
                if rng.random()>density[row,col]:
                    continue
                theta0=rng.uniform(0,2*math.pi)
                # Several related but nonidentical leaf directions per tuft.
                for _ in range(int(rng.integers(5,10) if steps==8 else rng.integers(3,6))):
                    bz=z+rng.uniform(-.014,.014)
                    bx=x+rng.uniform(-.013,.013)
                    if (not start<bz<end or sign*(bx-edge(bz,sign))<.001
                            or math.hypot(bx-hero_x,bz-.10)<.028):
                        continue
                    if count>=42000:
                        break
                    theta=theta0+rng.uniform(-1.65,1.65)
                    direction=np.array([math.cos(theta),math.sin(theta)])
                    distance=sign*(bx-edge(bz,sign))
                    if distance<.11:
                        direction=unit(direction*.52+np.array([-sign,0.]))
                    h=rng.uniform(.023,.063)
                    lean=rng.uniform(.023,.071)
                    width=rng.uniform(.0034,.0063)
                    mat=int(rng.integers(len(gm)))
                    key=(sign,int(math.floor(bz*4)),mat)
                    mesh=groups.setdefault(key,Mesh())
                    root=(bx,landscape_height(bx,bz)-ROOT_DEPTH,bz)
                    node=len(rig_nodes)
                    blade(mesh,root,direction,h,lean,width,rig_nodes,steps=steps)
                    # Integrate subpixel blades into wider silhouettes of similar total area.
                    # Share the exact selected blade's root and wind phase at both distances.
                    if node%3==0:
                        far=far_groups.setdefault(key,Mesh())
                        blade(far,root,direction,h,lean,2.7*width,rig_nodes,
                              steps=3,node=node,flutter=.25)
                    count+=1
                    core_blades+=int(steps==8)
                    tipz=bz+direction[1]*lean
                    tipx=bx+direction[0]*lean
                    overhang+=int(sign*(tipx-edge(tipz,sign))<0)

    hero_mesh=Mesh()
    target,normal=blade(hero_mesh,hero_root,(-1,0),.052,.047,.0045,rig_nodes,steps=32)
    objects.append(("Hero_Overhanging_Leaf", hero_mesh, gm[1]))
    count += 1
    overhang += 1
    far_by_name={}
    for key, mesh in sorted(groups.items()):
        name="Grass_%s_%02d_%d"%("L" if key[0]<0 else "R",key[1],key[2])
        objects.append((name,mesh,gm[key[2]]))
        if key in far_groups:
            far_by_name[name]=far_groups[key]
    assert core_blades>18000 and count<=42001 and overhang>500 and target[0]<edge(target[2],1)

    blob = bytearray()
    views, accessors, meshes, nodes = [], [], [], []
    def push(arr, typ, ctype, target_type, bounds=False):
        blob.extend(b"\0"*((-len(blob))%4))
        raw = arr.tobytes()
        views.append(dict(buffer=0, byteOffset=len(blob), byteLength=len(raw), target=target_type))
        blob.extend(raw)
        a = dict(bufferView=len(views)-1, componentType=ctype, count=len(arr), type=typ)
        if bounds:
            a.update(min=arr.min(axis=0).tolist(), max=arr.max(axis=0).tolist())
        accessors.append(a)
        return len(accessors)-1

    def add_mesh(name, arrays, mat, colors=()):
        p, n, uv, i = arrays
        attrs = dict(POSITION=push(p, "VEC3", 5126, 34962, True),
                     NORMAL=push(n, "VEC3", 5126, 34962),
                     TEXCOORD_0=push(uv, "VEC2", 5126, 34962))
        if len(colors):
            assert len(colors)==len(p)
            attrs["COLOR_0"]=push(np.asarray(colors,dtype="<f4"),"VEC4",5126,34962)
        meshes.append(dict(name=name, primitives=[dict(attributes=attrs,
                          indices=push(i, "SCALAR", 5125, 34963), material=mat)]))
        return len(meshes)-1

    triangles = 0
    for name,mesh,mat in objects:
        index=add_mesh(name,mesh.arrays(),mat,mesh.colors)
        nodes.append(dict(name=name,mesh=index))
        triangles+=len(mesh.i)//3
        if name in far_by_name:
            far_mesh=far_by_name[name]
            coarse=add_mesh(name+"_LOD1",far_mesh.arrays(),mat,far_mesh.colors)
            meshes[index]["extras"]=dict(aiverseLods=[dict(mesh=coarse,maxPixels=210)])
    from terra_apple_geometry import chart_tangents, load_terra_tree
    from terra_tree_materials import build_terra_sprig_material, build_terra_tree_materials
    botanical = load_terra_tree(tree_species, detail="hero")
    kinds = ("bark", "leaf", "leafLight", "leafMature")
    first_tree_image = len(images)
    tree_materials = build_terra_tree_materials(out, tex, tree_species)
    from terra_bark_material import build_shoot_materials
    branch_material=len(materials)
    woody_materials=build_shoot_materials(out,tex,tree_species)
    materials.extend(woody_materials)
    spray_material=len(materials)
    materials.append(build_terra_sprig_material(out,tex,tree_species))
    pigment = json.loads((Path(__file__).parent/"assets/terra-canopy-seasons.json").read_text())[tree_species][season]
    foliage_visible = pigment[3] > 0
    if foliage_visible and pigment[:3] != [1000,1000,1000]:
        for mat in [*tree_materials[1:],materials[spray_material]]:
            idx = mat["pbrMetallicRoughness"]["baseColorTexture"]["index"]
            path = out/images[textures[idx]["source"]]
            with Image.open(path) as img:
                pixels = np.array(img)
            rgb = pixels[:,:,:3].astype(np.uint32)
            tint = np.array(pigment[:3], dtype=np.uint32)
            colored = np.minimum(255,(rgb*tint+500)//1000)
            if mat is materials[spray_material]:
                colored = np.where((rgb[:,:,1] >= rgb[:,:,0])[:,:,None],colored,rgb)
            pixels[:,:,:3] = colored
            Image.fromarray(pixels).save(path)
            sss = mat.get("extras",{}).get("aiverseSubsurface")
            if sss:
                sss["color"] = np.minimum(1,np.array(sss["color"])*tint/1000).tolist()
    if len(tree_materials) != len(kinds):
        raise ValueError("Terra crown requires one bark and three foliage materials")
    tree_z = -7.5
    tree_x = centre(tree_z) + 1.28
    tree_origin = np.array([tree_x, landscape_height(tree_x,tree_z) - .025, tree_z])
    tree = dict(preset=tree_species, season=season, geometryProof=botanical["geometryProof"], originMetres=tree_origin.tolist(), parts={},
                individualLeaves=botanical["leafCount"] if foliage_visible else 0, supportingBranches=botanical["branchCount"],
                maps={uri:hashlib.sha256((out/uri).read_bytes()).hexdigest()
                      for uri in images[first_tree_image:]},
                materials={kind:mat["name"] for kind,mat in zip(kinds,tree_materials) if foliage_visible or kind=="bark"})
    tree_vertices = []
    for kind, mat in zip(kinds, tree_materials):
        if kind != "bark" and not foliage_visible:
            continue
        part = botanical[kind]
        positions = np.asarray(np.asarray(part["position"]) + tree_origin, dtype="<f4")
        normals = np.asarray(part["normal"], dtype="<f4")
        uv = np.asarray(part["uv"], dtype="<f4")
        indices = np.asarray(part["indices"], dtype="<u4").reshape(-1)
        name = "Terra_"+tree_species.title()+"_"+kind
        faces=indices.reshape(-1,3)
        primary=faces[botanical["barkStage"]==0].ravel() if kind=="bark" else indices
        mesh = add_mesh(name, (positions,normals,uv,primary), len(materials),
                        botanical["barkTint"] if kind=="bark" else ())
        if kind=="bark":
            primitives=meshes[mesh]["primitives"]
            for stage in range(1,len(woody_materials)+1):
                subset=faces[botanical["barkStage"]==stage].ravel()
                if len(subset):
                    primitives.append(dict(attributes=primitives[0]["attributes"],
                        indices=push(subset,"SCALAR",5125,34963),material=branch_material+stage-1))
        if kind.startswith("leaf"):
            attrs=meshes[mesh]["primitives"][0]["attributes"]
            attrs["TANGENT"]=push(chart_tangents(part),"VEC4",5126,34962)
        materials.append(mat)
        nodes.append(dict(name=name, mesh=mesh))
        tree_vertices.append(positions)
        tree["parts"][kind] = dict(node=name,triangles=len(indices)//3)
        triangles += len(indices)//3
        if kind in botanical["sprigLod"]:
            far=botanical["sprigLod"][kind]
            far_pos=np.asarray(far["position"]+tree_origin,dtype="<f4")
            coarse=add_mesh(name+"_LOD1",(far_pos,far["normal"],far["uv"],far["indices"].ravel()),spray_material)
            meshes[mesh]["extras"]=dict(aiverseLods=[dict(mesh=coarse,maxPixels=9000)])
    if foliage_visible and botanical["coniferSprigs"][1] is not None:
        from terra_conifer_sprigs import emit_conifer_sprigs
        bark_slot=next(i for i,mat in enumerate(materials) if mat["name"]==tree["materials"]["bark"])
        wood_slots={0:bark_slot,**{j+1:branch_material+j for j in range(len(woody_materials))}}
        leaf_slots={k:next(i for i,mat in enumerate(materials) if mat["name"]==tree["materials"][k])
                    for k in ("leaf","leafLight","leafMature")}
        tree["coniferSprigs"]=emit_conifer_sprigs(botanical,tree_origin,meshes,nodes,push,add_mesh,
                                                 wood_slots,leaf_slots,spray_material)
        sprig_faces=tree["coniferSprigs"]["storedTriangles"]
        if botanical["triangles"]+sprig_faces>460000:
            raise ValueError("stored conifer crown exceeds triangle budget")
        triangles+=sprig_faces
    from terra_seed_cones import emit_seed_cones,cone_review_view
    cones=emit_seed_cones(tree_species,tree_origin,materials,nodes,meshes,add_mesh,push,out,tex)
    if cones:
        tree["seedCones"]=cones
        triangles+=cones["triangles"]
    if triangles>1_700_000:
        raise ValueError(f"whole LOD0 trail exceeds 1.7M triangles: {triangles}")
    tree_points = np.concatenate(tree_vertices)
    tree["boundsMetres"] = [tree_points.min(0).tolist(),tree_points.max(0).tolist()]
    (out/"scene.bin").write_bytes(blob)
    gltf = dict(asset=dict(version="2.0", generator="AIVERSE MACRO sand/grass"),
         scene=0, scenes=[dict(nodes=list(range(len(nodes))))], nodes=nodes, meshes=meshes,
         materials=materials, images=[dict(uri=u) for u in images], textures=textures,
         samplers=[dict(magFilter=9729, minFilter=9987, wrapS=10497, wrapT=10497)],
         buffers=[dict(uri="scene.bin", byteLength=len(blob))], bufferViews=views, accessors=accessors)
    dump(out/"scene.gltf", gltf)
    # Share all buffers, textures, material slots and scene nodes in the control.
    no_sss = []
    for material in materials:
        if "aiverseSubsurface" in material.get("extras",{}):
            extras = dict(material["extras"])
            del extras["aiverseSubsurface"]
            material = dict(material,extras=extras)
        no_sss.append(material)
    dump(out/"scene-no-sss.gltf",dict(gltf,materials=no_sss))
    batching = dict(autoLod=False, mergeRigid=False, geometryPool="dedicated")
    ordinary = [dict(m,extras={k:v for k,v in m["extras"].items() if k != "aiverseMacro"})
                if i in gm else m for i,m in enumerate(materials)]
    dump(out/"scene-ordinary-leaves.gltf",dict(gltf,materials=ordinary))
    for model in ("scene.gltf","scene-no-sss.gltf","scene-ordinary-leaves.gltf"):
        dump(out/(model+".batching.json"),batching)
    assert len(rig_nodes)==count and count<=65534
    dump(out/"wind-rig.json", dict(version=1,nodes=rig_nodes))

    def cam(name, eye, target, fov=42):
        eye, target = np.asarray(eye), np.asarray(target)
        assert np.linalg.norm(eye-target) >= .0015
        return dict(name=name, eye=eye.tolist(), target=target.tolist(), fovYDegrees=fov)

    sun_direction=[.64,.72,.24]
    to_sun=unit(np.asarray(sun_direction))
    side=unit(np.cross(to_sun,[0.,1.,0.]))
    # Leave an opening beside the blade for the solar disc in the clouded sky.
    aim=target+.0012*side
    # Hold the blade framing while resolving the half-degree disc through the tilted lens.
    lens_ratio=np.tan(np.deg2rad(18.))/np.tan(np.deg2rad(16.))
    eye=aim+lens_ratio*(-.032*to_sun+.0024*side)
    backlit=cam("08_backlit_blade_and_sun",eye,aim,32)
    backlit["near"]=.0002
    cameras = [
        cam("01_path", (centre(1.68)+.34,.32,1.68), (centre(-4.)-.60,.22,-4.), 52),
        cam("02_grass_edge", (edge(.10,1)-.19,.085,.32), (edge(.10,1),.026,.10), 48),
        cam("03_sand_20cm", (.00, .18, .16), (.00, 0., .10)),
        cam("04_sand_8mm", (.00, .008, .103), (.00, 0., .10), 38),
        cam("05_sand_2mm", (.00, .002, .1007), (.00, 0., .10), 38),
        cam("06_grass_blade", target+normal*.026+np.array([0, .008, .005]), target),
        cam("07_grass_4mm", target+normal*.004+np.array([0, 0, .0008]), target, 37),
        backlit,
    ]
    recipe = dict(id="macro-sand-grass", model="scene.gltf", width=1920, height=1080,
                  fovYDegrees=42, near=.0007, far=65, cameras=cameras, macroMode="auto",
                  reviewGrainGroups=[dict(label="Sand", materials=[materials[sm]["name"],materials[mixed]["name"]]),
                                     dict(label="Soil", materials=[materials[soil]["name"]]),
                                     dict(label="Bark", materials=[tree["materials"]["bark"],*(m["name"] for m in woody_materials)]),
                                     *([dict(label="Leaves", materials=[value for key,value in tree["materials"].items() if key.startswith("leaf")])] if foliage_visible else [])],
                  reviewGround=dict(materials=[materials[i]["name"] for i in (sm,mixed,soil)], clearanceMetres=.00025),
                  macroShadowSurfaces=[*tree["materials"].values(),*(m["name"] for m in woody_materials)],
                  macroShadowRadius=3.0, macroShadowMinRadius=.45,
                  macroShadowPrecision=dict(lateralMetres=.10,nearMetres=.75,farMetres=.75,biasTexels=.35),
                  sunDirection=sun_direction, sunColor=[1.,.98,.96], sunIntensity=1.65,
                  skyColor=[.44,.52,.65], groundColor=[.12,.13,.105], clearColor=[.32,.48,.68],
                  materialQuality="high", modelOptimization=dict(lod=True, instancing=False),
                  look=dict(shadowMapSize=8192,shadowSoftness=.004,screenBounce=False),
                  modelWindRig=dict(rigFile="wind-rig.json",
                      materials=[materials[i]["name"] for i in gm], windX=1.6,windZ=.6,
                      gust=.35, metresPerMps=.0004,
                      profile=dict(levels=[dict(mask="branch", stiffness=.55, flex=.6)])),
                  dynamicGI=dict(backend="cpu", origin=[-1.5,-.15,-2.5],
                      dimensions=[6,3,10], spacing=.5, samples=16, distance=3.0,
                      cpuBudgetMs=4., cascades=1, scroll=False,
                      sunDirection=sun_direction, sunColor=[1.,.98,.96],
                      sunIntensity=1.65, skyColor=[.44,.52,.65], skyIntensity=.30),
                  postfx=dict(hdr="on", physicalSky=dict(
                      enabled=True, clouds=True, godRays=True, metersPerUnit=1,
                      rayleigh=1.18, mie=.22, sunRadiance=6.5, cloudBase=1300.,
                      cloudThickness=950., cloudScale=1800., coverage=.30,
                      extinction=.0025, anisotropy=.65, windX=5., windZ=1.5,
                      haze=.000010, rayDistance=8000.),
                      effects=[
                          dict(type="ambientOcclusion", radius=.05, intensity=.45,
                               power=1.2, bias=.05, maxPixels=16),
                          dict(type="autoExposure", keyValue=.18, minEV=-2., maxEV=2.,
                               centerWeight=.75, centerRadius=.4, highlightRejection=.55),
                          # Keep the native sample centre fixed on subpixel grains and microshadows.
                          dict(type="temporalResolve", historyWeight=.55, jitterPixels=0.,
                               historyConfidence=.85, renderScale=1., reconstructionSharpness=.12),
                          dict(type="bloom", threshold=2.5, knee=.45, intensity=.16, radius=.45),
                          dict(type="colorGrade", contrast=1.02, saturation=.91, temperature=0.),
                          dict(type="smaa",threshold=.06)]))
    # Close presets have an independent clipping plane for grains/leaf cells.
    for i in (3,4,6): cameras[i]["near"]=.000045
    exposure_control=dict(recipe,cameras=[backlit],width=1920,height=1080,postfx=dict(
        hdr="on",physicalSky=recipe["postfx"]["physicalSky"],effects=[]))
    dump(out/"scene-backlight-on.json",exposure_control)
    dump(out/"scene-backlight-off.json",dict(exposure_control,model="scene-no-sss.gltf"))
    dump(out/"scene.json", recipe)
    sunlight=cam("volumetric_light_below_clouds",(0,.42,0),(.74,.81,.45),68)
    sunlight["near"]=.003
    dump(out/"scene-volumetric-light.json",dict(recipe,cameras=[sunlight]))
    root_contact=cam("hero-three-quarter",(.625,.009,.113),(.616,.002,.100),43)
    root_contact["near"]=.00012
    dump(out/"scene-root-contact.json",dict(recipe,cameras=[root_contact]))

    # Separate diagnostic poses preserve the eight ordinary review shortcuts.
    sediment_views=[cam("along_trail_1.79m",(.10,.66,1.76),(.02,0,.096),50),
                    cam("across_trail_1.79m",(1.51,.91,.08),(0,0,.41),50)]
    lower, upper = np.asarray(tree["boundsMetres"])
    crown = (lower + upper) * .5
    height = upper[1] - lower[1]
    tree_views = [cam("01_terra_"+tree_species, crown + height*np.array([-1.38,.10,2.88]), crown, 22)]
    # Keep the original seven apple shortcuts and add the two crown scales.
    for index,(kind,label) in enumerate((("bark","bark"),("leaf","leaf"),("petiole","leaf_on_branch"),
                        ("backlight","leaf_transmission"),("blade","leaf_surface"),
                        ("collar","petiolar_junction"),("branch","branch_fork"),("cluster","foliage_group")),2):
        if not foliage_visible and kind not in ("bark","branch"):
            continue
        pose = botanical["cameras"][kind]
        view = cam(f"{index:02d}_{tree_species}_{label}",
                   tree_origin + pose["eye"], tree_origin + pose["target"],
                   pose.get("fovYDegrees",38))
        if "up" in pose:view["up"]=list(pose["up"])
        view["near"] = pose.get("near", .00005)
        tree_views.append(view)
    dump(out/"scene-tree-review.json",dict(recipe,cameras=tree_views))
    dump(out/"scene-crown-review.json",dict(recipe,cameras=[tree_views[0],*tree_views[-2:]]))
    if cones:
        q,cone_centre,ray=cone_review_view(cones,botanical,tree_origin)
        _,_,branch_ray=cone_review_view(dict(subjects=[q]),botanical,tree_origin,whole_branch=True)
        views=[cam("seed_cone",cone_centre+ray*q["length"]*1.94,cone_centre,41),
               cam("seed_cone_on_branch",cone_centre+branch_ray*max(.35,q["length"]*5.2),cone_centre,48)]
        surface=np.asarray(q["surfaceSamples"])
        front=(surface[:,0]-cone_centre)@ray
        # Pick an exposed scale near the middle of the visible side.
        v=front-.9*np.linalg.norm(surface[:,0]-cone_centre-front[:,None]*ray,axis=1)
        v[surface[:,1]@ray<.55]=-1e8
        target,normal=surface[np.argmax(v)]
        along=ray-normal*(ray@normal)
        if np.linalg.norm(along)<.001:along=np.cross(normal,q["axis"])
        detail_ray=unit(.76*normal+.65*unit(along))
        detail=cam("seed_cone_scale_oblique_4mm",target+.004*detail_ray,target,42)
        detail["near"]=.000035
        views.append(detail)
        for subject in cones["subjects"]:subject.pop("surfaceSamples")
        review = dict(recipe, cameras=views)
        dump(out/"scene-cone-review.json", review)
        # The close-up gallery preserves sky and clouds. Skip the atmospheric shaft
        # march on these short sightlines on the mobile presentation path.
        post = review["postfx"]
        mobile_post = dict(post, physicalSky=dict(post["physicalSky"], godRays=False))
        dump(out/"scene-cone-mobile.json", dict(review, width=960, height=540, postfx=mobile_post))

    shoulder = cam("ground_shadow_at_shoulder", (.5710943,.0041286,.0905778), (.5732175,0,.0876288), 43)
    shoulder["near"] = .000045
    dump(out/"scene-ground-shadow-review.json", dict(recipe, cameras=[shoulder, *tree_views]))
    dump(out/"scene-sediment-review.json",dict(recipe,cameras=sediment_views))

    # Keep one chart point, view direction, lens and resolution fixed.
    distances=(.008,.18,.6,1.5,4.,10.,25.,120.)
    distance_views=[dict(cam(f"trail_{d}m",(0,d,.10+.01*d),(0,0,.10),42),near=.0002)
                    for d in distances]
    dump(out/"scene-distance.json",dict(recipe,cameras=distance_views,far=200.))
    dump(out/"scene-off.json", dict(recipe, id="macro-sand-grass-off", macroMode="off"))
    # Aim a separate shadow diagnostic at the actual projected hero-leaf
    # shadow on the sand. Fixed HDR exposure, no AO or temporal history;
    # AIVERSE_SHADOW_SAMPLE toggles only the native shadow-map receiver.
    sun=np.asarray(recipe["sunDirection"])
    shadow_target=target-sun*(target[1]/sun[1])
    shadow_target[1]=0.
    shadow_cameras=[
        cam("shadow_near",shadow_target+np.array([-.018,.035,.025]),shadow_target,46),
        cam("shadow_mid",shadow_target+np.array([-.14,.22,.18]),shadow_target,48),
    ]
    shadow_cameras[0]["near"]=.000045
    shadow_recipe=dict(recipe,id="macro-sand-grass-shadow-diagnostic",macroMode="off",
        cameras=shadow_cameras,postfx=dict(hdr="on",physicalSky=recipe["postfx"]["physicalSky"],effects=[]))
    dump(out/"scene-shadows.json",shadow_recipe)
    close_eye=aim+.34*(eye-aim)
    leaf_views=[cam("close_backlit_shadow",close_eye,aim,32),
                cam("close_oblique_shadow",close_eye+[0,0,-.0032],aim+[0,-.00055,0],25)]
    for camera in leaf_views:
        camera["near"]=.0002
    for variant,model in (("relief","scene.gltf"),("ordinary","scene-ordinary-leaves.gltf")):
        dump(out/("scene-close-shadows-"+variant+".json"),dict(recipe,cameras=leaf_views,model=model))
    # Retreat from sand before moving to the leaf; no interpolation through soil.
    order = [0, 1, 2, 3, 4, 3, 2, 1, 5, 6, 5, 1, 0]
    shots = [dict(**{"from":cameras[a], "to":cameras[b]}, duration=3.0)
             for a, b in zip(order, order[1:])]
    dump(out/"tour.json", dict(minDistanceMetres=.0015, shots=shots))
    manifest = dict(version=1, tree=tree, seed=SEED, units="metres", triangles=triangles, blades=count,
                    overhangingBlades=overhang, coreBlades=core_blades, heroLeafTarget=target.tolist(),
                    coreLengthMetres=CORE_LENGTH, pathWidthMetres=1.2, featherMetres=FEATHER,
                    pathLengthMetres=float(Z[-1]-Z[0]), landscapeWidthMetres=2*WORLD_HALF_WIDTH,
                    trailSections=[dict(z=float(z),left=edge(float(z),-1),right=edge(float(z),1),
                                        y=path_height(float(z))) for z in Z],
                    sandProfile=sand_profile, soilProfile=soil_profile, grassProfile=leaf_profile,
                    shoulderParticleMix=particle_mix,
                    sandSitesPerSquareMetre=1./(SAND_CELL*SAND_CELL),
                    soilSitesPerSquareMetre=soil_profile["density"]/(SOIL_CELL*SOIL_CELL),
                    maps=records, unboundAuthoringMaps=["grass_direction","grass_density"],
                    densityUsedByGenerator=True, windRigNodes=len(rig_nodes), nativeEvidence=False)
    dump(out/"asset-manifest.json", manifest)
    return manifest


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out", type=Path)
    from terra_tree_materials import TREE_PROFILES
    parser.add_argument("--tree",choices=tuple(TREE_PROFILES),default="apple")
    parser.add_argument("--season",choices=("spring","summer","autumn","winter"),default="summer")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    m = build(args.out,args.tree,args.season)
    print("MACRO sand/grass: %d LOD0 triangles, %d blades, %d overhangs -> %s"
          % (m["triangles"], m["blades"], m["overhangingBlades"], args.out))
