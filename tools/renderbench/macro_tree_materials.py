"""Terra apple materials for metric Arbor bark and individual leaves."""
from pathlib import Path
import shutil
import sys

import numpy as np
from PIL import Image

BARK_TILE = (.060, .090)
LEAF_TILE = (.036, .072)
RELIEF_SIZE = 1024
PACKAGE_VERSION = "1.0.0"


def _pack_textures(root):
    if root is None:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "pkg"))
        from aiverse_pkg import cached_dir, package_dir
        root = cached_dir("vegetation-pbr", PACKAGE_VERSION)
        if not (root / "textures" / "oak_bark_basecolor.png").is_file():
            root = package_dir("vegetation-pbr", PACKAGE_VERSION)
    root = Path(root)
    return root / "textures" if (root / "textures").is_dir() else root


def _read(source, name):
    with Image.open(source / (name + ".png")) as image:
        pixels = np.asarray(image).copy()
    divisor = 65535 if pixels.dtype.itemsize > 1 else 255
    return pixels.astype(np.float32) / divisor


def _resize(field, size):
    return np.asarray(Image.fromarray(field).resize((size, size), Image.Resampling.LANCZOS))


def _bark_scales(source):
    # At centimetre range the transverse fissures, plates and small fibres
    # occupy different bandwidths. Start each band from the native oak maps.
    color = _read(source, "oak_bark_basecolor")[..., :3]
    height = _read(source, "oak_bark_height")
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
    return color, _resize(elevation.astype(np.float32), RELIEF_SIZE)


def _leaf_lamina(variant):
    from terra_apple_geometry import leaf_half_width, COLLAR_V
    axis=(np.arange(RELIEF_SIZE)+.5)/RELIEF_SIZE
    u,chart_v=np.meshgrid(axis,axis)
    v=np.clip((chart_v-COLLAR_V)/(1.-COLLAR_V),0,1)
    width=np.maximum(leaf_half_width(v),.002)
    lateral=np.clip((u-.5)/width,-1,1)
    midrib=np.exp(-(((u-.5)*LEAF_TILE[0])/(.000085+.00031*(1-v)))**2)*(1-v)**.52
    veins = np.zeros_like(v)
    veinlets = np.zeros_like(v)
    for side in (-1, 1):
        across = np.maximum(lateral * side, 0)
        for i in range(10):
            base = .044 + i*.087 + .009*np.sin(i*2.7+side+.8*variant) + (.022 if side == 1 else 0)
            curve = base + (1.-.52*base)*(.228*across - .073*across**2)
            distance = (v-curve)*LEAF_TILE[1]
            ridge = np.exp(-(distance/(.000115+.00016*(1-across)))**2)
            ridge *= (lateral*side>0) * np.maximum(0,1-across)**.30
            veins = np.maximum(veins, ridge*(1-.45*base))
            # Short tertiary branches arise from the parent and taper into the lamina.
            for junction in (.26,.50,.73):
                t = (across-junction)/.21
                branch = curve + (.044+.011*np.sin(i+junction*11))*np.clip(t,0,1)
                path = (v-branch)*LEAF_TILE[1]
                width = .000062*(1-.55*np.clip(t,0,1))
                twig = np.exp(-(path/width)**2)*np.clip(1-t,0,1)*(t>=0)*(lateral*side>0)
                veinlets = np.maximum(veinlets,twig)
    fade = np.minimum(1, v/.025) * np.minimum(1, (1-v)/.035)
    # Irregular epidermal cells share one metric field for pigment and relief.
    rng=np.random.default_rng(92653+619*variant)
    def cell_boundaries(gx,gy):
        ix,iy=np.floor(gx).astype(int),np.floor(gy).astype(int)
        ix-=ix.min();iy-=iy.min()
        fx,fy=gx-np.floor(gx),gy-np.floor(gy)
        offsets=rng.uniform(.09,.91,(iy.max()+4,ix.max()+4,2))
        first=np.full_like(v,np.inf); second=first.copy()
        for j in (-1,0,1):
            for i in (-1,0,1):
                o=offsets[iy+j+1,ix+i+1]
                d=(i+o[...,0]-fx)**2+(j+o[...,1]-fy)**2
                second=np.minimum(second,np.maximum(first,d))
                first=np.minimum(first,d)
        return np.sqrt(second)-np.sqrt(first)
    cells=np.clip(cell_boundaries(u*LEAF_TILE[0]/.00020,v*LEAF_TILE[1]/.00020)*3.5,0,1)
    # Smaller veins form irregular closed areoles, stretched along the
    # lateral flow. Turgid interveinal tissue arches between vascular walls.
    du=u-.5
    flow=v-.13*np.sqrt(du*du+.0001)+.008*np.sin(24*u+8*v)
    edge=cell_boundaries(du*LEAF_TILE[0]/.00115,flow*LEAF_TILE[1]/.00082)
    capillary=np.exp(-(edge/.085)**2)
    dome=np.clip(edge*1.7,0,1)
    pigment=.34+.22*cells+.18*dome+.10*np.cos(np.pi*lateral)+.06*np.sin(5.1*v)
    green=np.stack((.32+.17*pigment,.43+.21*pigment,.13+.10*pigment),axis=-1)
    vascular=np.clip(midrib+.76*veins+.42*veinlets,0,1)
    albedo=green*(1.-.13*vascular[...,None]-.09*capillary[...,None])
    # Chlorophyll varies in broad patches between the ribs. Smaller patches
    # concentrate along the margin, and local tissue damage affects all maps.
    def patch_noise(rows,cols):
        field=rng.random((rows,cols),dtype=np.float32)
        return np.asarray(Image.fromarray(field).resize((RELIEF_SIZE,RELIEF_SIZE),Image.Resampling.BICUBIC))
    patches=.64*patch_noise(10,7)+.36*patch_noise(27,16)
    edge_band=np.clip((np.abs(lateral)-.68)/.31,0,1)
    pale=np.clip((patches-.39)*1.95+.17*edge_band,0,1)*(1.-.52*vascular)
    age=(.60,.85,1.15)[variant]
    pale*=age
    albedo+=pale[...,None]*np.array([.22,.075,-.048])
    albedo*=1.+(.16*(patches-.48))[...,None]
    dry=np.clip((patches-.45)*3.1,0,1)*edge_band**4*age
    scar=np.zeros_like(v)
    for _ in range((5,9,16)[variant]):
        cy=rng.uniform(.09,.92);cx=.5+leaf_half_width(cy)*rng.uniform(-.98,.98)
        rx=rng.uniform(.00024,.00105);ry=rx*rng.uniform(.75,1.65)
        d=((u-cx)*LEAF_TILE[0]/rx)**2+((v-cy)*LEAF_TILE[1]/ry)**2
        scar=np.maximum(scar,np.exp(-1.6*d)*(1.-.18*vascular))
        pale+=.16*np.exp(-.60*d)
    injury=np.clip(.53*dry+.81*scar,0,.92)
    albedo=albedo*(1.-injury[...,None])+np.array([.44,.29,.12])*injury[...,None]
    roughness=.51+.14*(1.-cells)+.12*vascular+.13*injury
    orm=np.stack((np.ones_like(v),roughness,np.zeros_like(v)),axis=-1)
    height=.000038+fade*(.00018*midrib+.000074*veins+.000032*veinlets+
                         .000019*cells+.000028*dome+.000015*capillary+.000014*np.cos(lateral*np.pi))
    thickness = np.clip(.185 + .65*midrib + .50*veins + .29*veinlets + .13*capillary + .08*dome + .035*cells, 0, 1)
    height+=fade*(.000028*(patches-.5)-.000024*scar)
    thickness=np.clip(thickness*(1.-.31*pale)+.26*scar+.08*dry,0,1)
    # The petiole occupies 12 mm of this same continuous chart. Blend
    # its waxy surface into the midrib over the basal two millimetres.
    blade=np.clip((chart_v-COLLAR_V)/.025,0,1)
    blade=blade*blade*(3.-2.*blade)
    stem=np.stack((.37+.03*patches,.51+.045*patches,.17+.018*patches),axis=-1)
    albedo=stem+(albedo-stem)*blade[...,None]
    orm[...,1]=.52+(orm[...,1]-.52)*blade
    height=.000020+(height-.000020)*blade
    thickness=.72+(thickness-.72)*blade
    return albedo, orm, height, thickness


def build_tree_materials(out, tex, *, vegetation_root=None):
    """Return glTF bark and opaque lamina in native mesh group order.

    `out` is the generated scene directory. `tex(relative_uri)` registers an
    image and returns its glTF textureInfo. The optional vegetation_root is
    an unpacked vegetation-pbr@1.0.0 directory or its textures subdirectory.
    """
    source = _pack_textures(vegetation_root)
    dest = Path(out) / "textures"
    dest.mkdir(parents=True, exist_ok=True)

    def image(name, pixels):
        path = dest / ("terra_apple_" + name + ".png")
        Image.fromarray(np.uint8(np.rint(255*np.clip(pixels, 0, 1)))).save(path)
        return tex("textures/" + path.name)

    def copy(name):
        path = dest / ("terra_" + name + ".png")
        shutil.copyfile(source / (name + ".png"), path)
        return tex("textures/" + path.name)

    def pbr(name, albedo, orm, normal, leaf=False):
        # Each apple leaf has outward-facing top and underside geometry.
        result = dict(name=name, doubleSided=False, alphaMode="OPAQUE",
                      pbrMetallicRoughness=dict(baseColorTexture=albedo,
                          metallicRoughnessTexture=orm, metallicFactor=0, roughnessFactor=1),
                      normalTexture=dict(normal, scale=1), extras={})
        if not leaf:
            result["occlusionTexture"] = orm
        return result

    def relief(name, height, tile, bound):
        # Quantize first: the optical normal and depth rays see the same surface.
        height = _resize(height.astype(np.float32),512)
        encoded = np.rint(255*np.clip(.5+.5*height/bound, 0, 1))/255
        actual = (encoded*2-1)*bound
        dx = (np.roll(actual,-1,1)-np.roll(actual,1,1))*actual.shape[1]/(2*tile[0])
        dy = (np.roll(actual,-1,0)-np.roll(actual,1,0))*actual.shape[0]/(2*tile[1])
        n = np.stack((-dx,-dy,np.ones_like(actual)),axis=-1)
        n /= np.linalg.norm(n,axis=-1,keepdims=True)
        return image(name+"_normal",.5+.5*n), image(name+"_height",encoded)

    bark_bound = .00030
    bark_color, bark_field = _bark_scales(source)
    bark_n, bark_h = relief("bark", bark_field, BARK_TILE, bark_bound)
    bark = pbr("Terra apple bark",image("bark_basecolor",bark_color),copy("oak_bark_orm"),bark_n)
    bark["extras"]["aiverseMacro"] = dict(version=1, mode="normalHeight", maxDetail=3,
        tileMetres=list(BARK_TILE), maxDisplacementMetres=bark_bound, heightTexture=bark_h,
        grain=dict(seed=17829), fineRelief=dict(subdivisionsU=4, subdivisionsV=2, amplitudeMetres=.000004),
        appearance=dict(pattern="fibresV", strength=.22, chroma=.045, firstScaleMetres=.0009))

    from terra_apple_geometry import LEAF_WIDTH, LEAF_LENGTH, PETIOLE_LENGTH
    leaf_chart=(LEAF_WIDTH, LEAF_LENGTH+PETIOLE_LENGTH)
    leaves=[]
    labels=("Terra apple leaf lamina","Terra apple leaf sunlit growth","Terra apple leaf mature")
    for variant,label in enumerate(labels):
        key=("leaf","leaf_light","leaf_mature")[variant]
        color, orm, lamina, thickness = _leaf_lamina(variant)
        leaf_bound = .00027
        leaf_n, leaf_h = relief(key,lamina, leaf_chart, leaf_bound)
        leaf = pbr(label,image(key+"_basecolor",color),image(key+"_orm",orm),leaf_n,True)
        leaf["extras"]["aiverseMacro"] = dict(version=1, mode="normalHeight", maxDetail=3,
            tileMetres=list(leaf_chart), maxDisplacementMetres=leaf_bound, heightTexture=leaf_h,
            grain=dict(seed=92653+619*variant), fineRelief=dict(subdivisionsU=2, subdivisionsV=2,
                amplitudeMetres=.000001, twoSided=True),
            appearance=dict(strength=.06, chroma=.02, firstScaleMetres=.00016))
        leaf["extras"]["aiverseSubsurface"] = dict(preset="foliage", mode="thin", thinTransmission=.59, mfp=[.00018,.00025,.00012],
            strength=.09, wrap=.20, backlight=.46, color=[.65,.80,.27], thickness=.00024,
            thicknessChannel="r", thicknessTexture=image(key+"_thickness",thickness))
        leaves.append(leaf)
    return (bark,*leaves)
