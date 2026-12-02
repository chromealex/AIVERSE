"""Terra apple materials for metric Arbor bark, native sprigs and individual leaves."""
from pathlib import Path
import shutil
import sys

import numpy as np
from PIL import Image

BARK_TILE = (.12, .24)
LEAF_TILE = (.036, .072)
RELIEF_SIZE = 512
PACKAGE_VERSION = "1.0.0"


def _pack_textures(root):
    if root is None:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "pkg"))
        from aiverse_pkg import cached_dir, package_dir
        root = cached_dir("vegetation-pbr", PACKAGE_VERSION)
        if not (root / "textures" / "apple_leaves_basecolor.png").is_file():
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
    fine = repeat(lum,4,2,193,51)
    # sRGB source pigment, warm exposed wood and dark fibrous recesses.
    detail = np.clip(1+.55*(fine-fine.mean())-.16*cracks-.20*fibres,.56,1.20)
    color = np.clip(color*detail[..., None]*np.array([.88,.79,.69]), 0, 1)
    # The low band carries broad plates, without large spherical bulges.
    elevation = .00017 + .00010*(height-.5) - .00020*cracks - .00010*fibres
    return color, _resize(elevation.astype(np.float32), RELIEF_SIZE)


def _leaf_lamina(source):
    # Control stations follow the midrib of a single mature, outward-facing
    # blade in the upper-right sprig of the original 1024px Terra atlas.
    stations = [0, .13, .30, .50, .72, .88, 1]
    atlas_x = [683, 666, 647, 622, 597, 577, 562]
    atlas_y = [338, 336, 336, 340, 347, 354, 360]
    widths_top = [1, 15, 25, 30, 26, 15, 1]
    widths_bottom = [1, 14, 22, 23, 16, 8, 1]
    axis = (np.arange(RELIEF_SIZE) + .5) / RELIEF_SIZE
    u, v = np.meshgrid(axis, axis)
    lateral = u * 2 - 1
    x = np.interp(v, stations, atlas_x)
    width = np.where(lateral < 0, np.interp(v, stations, widths_top),
                     np.interp(v, stations, widths_bottom))
    y = np.interp(v, stations, atlas_y) + lateral * width
    def sample(name):
        data = _read(source, "apple_leaves_" + name)
        sx, sy = x * data.shape[1] / 1024, y * data.shape[0] / 1024
        ix, iy = sx.astype(int), sy.astype(int)
        fx, fy = sx - ix, sy - iy
        if data.ndim == 3:
            fx, fy = fx[..., None], fy[..., None]
        return ((1-fy)*((1-fx)*data[iy, ix]+fx*data[iy, ix+1]) +
                fy*((1-fx)*data[iy+1, ix]+fx*data[iy+1, ix+1]))

    albedo = sample("basecolor")[..., :3]
    orm = sample("orm")
    # The source supplies pigment and fine unevenness. Build the raised
    # midrib and pinnate laterals in the same registered metric chart.
    span = np.maximum(0, np.sin(np.pi * v)) ** .65
    midrib = np.exp(-(.5*lateral/(.007+.018*(1-v)))**2) * (1-v)**.65
    veins = np.zeros_like(v)
    for side in (-1, 1):
        across = np.maximum(lateral * side, 0)
        for i in range(7):
            base = .095 + i*.107 + (.022 if side == 1 else 0)
            curve = base + .13*across + .045*across**2
            distance = (v-curve)*LEAF_TILE[1]
            ridge = np.exp(-(distance/(.00011+.00008*(1-across)))**2)
            ridge *= (lateral*side>0) * np.maximum(0,1-across)**.7
            veins = np.maximum(veins, ridge*(1-.45*base))
    fade = np.minimum(1, v/.025) * np.minimum(1, (1-v)/.035)
    height = .000052 + fade*(.00019*midrib + .000052*veins +
                              .00013*(sample("height")-.5)*span)
    thickness = np.clip(.30 + .46*midrib + .17*veins, 0, 1)
    return albedo, orm, height, thickness


def build_tree_materials(out, tex, *, vegetation_root=None):
    """Return glTF bark, masked sprig, opaque lamina in native mesh group order.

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
        result = dict(name=name, doubleSided=leaf, alphaMode="OPAQUE",
                      pbrMetallicRoughness=dict(baseColorTexture=albedo,
                          metallicRoughnessTexture=orm, metallicFactor=0, roughnessFactor=1),
                      normalTexture=dict(normal, scale=1), extras={})
        if not leaf:
            result["occlusionTexture"] = orm
        return result

    def relief(name, height, tile, bound):
        # Quantize first: the optical normal and depth rays see the same surface.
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

    sprig = pbr("Terra apple sprig atlas",copy("apple_leaves_basecolor"),copy("apple_leaves_orm"),
                copy("apple_leaves_normal"),True)
    sprig.update(alphaMode="MASK", alphaCutoff=.5)
    sprig["extras"]["aiverseSubsurface"] = dict(preset="foliage",mode="thin",thinTransmission=.35)

    color, orm, lamina, thickness = _leaf_lamina(source)
    leaf_bound = .00027
    leaf_n, leaf_h = relief("leaf",lamina, LEAF_TILE, leaf_bound)
    leaf = pbr("Terra apple leaf lamina",image("leaf_basecolor",color),image("leaf_orm",orm),leaf_n,True)
    leaf["extras"]["aiverseMacro"] = dict(version=1, mode="normalHeight", maxDetail=3,
        tileMetres=list(LEAF_TILE), maxDisplacementMetres=leaf_bound, heightTexture=leaf_h,
        grain=dict(seed=92653), fineRelief=dict(subdivisionsU=4, subdivisionsV=4,
            amplitudeMetres=.000004, twoSided=True),
        appearance=dict(strength=.21, chroma=.045, firstScaleMetres=.00016))
    leaf["extras"]["aiverseSubsurface"] = dict(preset="foliage", mode="thin", thinTransmission=.42,
        strength=.09, wrap=.20, backlight=.46, color=[.51,.77,.24], thickness=.00024,
        thicknessChannel="r", thicknessTexture=image("leaf_thickness",thickness))
    return bark, sprig, leaf
