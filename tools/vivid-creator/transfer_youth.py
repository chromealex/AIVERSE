"""Fit the eight-year Nobody surface and complexion to a catalog relief pack."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, map_coordinates

from transfer_bust import MATURE, Mesh
from transfer_pigment import face_chart, smooth
from transfer_strands import unit


def chart(points):
    x, y, z = points.T
    return np.array([-1000*y+20, 120+60*np.arctan2(x, z+.060)])


def envelope(points):
    # Front envelope in 1 mm vertical and ~1 mm angular cells. The
    # outermost sample excludes the mouth cavity and inner eyelids.
    cells = np.rint(chart(points)).astype(int)
    valid = ((cells >= 0) & (cells < np.array([[146], [241]]))).all(0)
    radius = np.hypot(points[:, 0], points[:, 2]+.060)
    field = np.zeros((146, 241))
    np.maximum.at(field, tuple(cells[:, valid]), radius[valid])
    density = gaussian_filter((field > 0).astype(float), 7)
    return gaussian_filter(field, 7)/np.maximum(density, 1e-8), density


def fit(child, source, lip, mouth):
    # Match the oral landmark without moving the orbit or neck. Use a
    # continuous field so the two lips and the underlying cavity agree.
    rise = np.clip((lip-mouth)*.72, -.005, .006)

    def lift(x):
        depth = -x[:, 1]
        return rise*smooth((depth-.012)/.035)*smooth((.113-depth)/.032)*smooth((x[:, 2]+.05)/.045)

    moved = child.copy()
    moved[:, 1] += lift(child)
    measured, density = envelope(source)
    recipient, available = envelope(moved)
    residual = .012*np.tanh((measured-recipient)/.012)
    residual *= smooth(np.minimum(density, available)/.04)
    residual = gaussian_filter(residual, 4)

    def warp(x):
        y = x.copy()
        y[:, 1] += lift(x)
        coords = chart(y)
        dr = map_coordinates(residual, coords, order=1, mode='nearest')
        mask = smooth((-x[:, 1]-.012)/.035)*smooth((x[:, 1]+.106)/.025)
        mask *= smooth((x[:, 2]+.039)/.035)*smooth((101-abs(coords[1]-120))/30)
        ray = unit(np.column_stack((x[:, 0], np.zeros(len(x)), x[:, 2]+.060)))
        return y+(.68*mask*dr)[:, None]*ray

    jac = np.stack([(warp(child+d)-warp(child-d))/.0005 for d in np.eye(3)*.00025], axis=2)
    if np.linalg.det(jac).min() < .2:
        raise ValueError('Child profile folds the recipient surface')
    return warp(child), np.linalg.inv(jac).transpose(0, 2, 1)


def shading(points, normals, source):
    # Derive a continuous low-frequency child normal field from the
    # measured front envelope. Directly averaging nearest normals folds
    # the lip corners and inner mouth into the cheek shading.
    x, y, z = points.T
    mask = smooth((-y-.012)/.014)*smooth((y+.095)/.024)*smooth((z+.025)/.023)
    mask *= smooth((abs(x)-.011)/.016)
    mask *= smooth((np.hypot(x/.031, (y+.057)/.018)-.9)/.6)
    use = mask > 0
    field, density = envelope(source)
    coords = chart(points[use])
    slope_y, slope_angle = (map_coordinates(d, coords, order=1, mode='nearest')
                            for d in np.gradient(field))
    theta = (coords[1]-120)/60
    radius = map_coordinates(field, coords, order=1, mode='nearest')
    slope = slope_angle*60/np.maximum(radius, .04)
    sampled = unit(np.column_stack((np.sin(theta)-slope*np.cos(theta), 1000*slope_y,
                                    np.cos(theta)+slope*np.sin(theta))))
    confidence = smooth(map_coordinates(density, coords, order=1, mode='nearest')/.05)
    mix = .82*mask[use]*confidence
    result = normals.copy()
    result[use] = unit(normals[use]+mix[:, None]*(sampled-normals[use]))
    return result


def complexion(image, base, pigment):
    # Separate painted adult shading from the measured high frequencies.
    # Preserve the surrounding complexion, lips and eyelid margins.
    region = (1500, 820, 2025, 1290)
    x0, y0, x1, y1 = region
    v, u = (np.mgrid[y0:y1, x0:x1]+.5)/2048
    across, down, side, width = face_chart(u, v)
    mask = smooth((width-abs(side))/.018)*smooth((u-.754)/.024)*smooth((.97-u)/.022)
    for center, offset, length, radius in [
            (.834, .036, .009, .021), (.881, .011, .009, .012), (.91, 0, .012, .029)]:
        r = np.hypot((u-center)/length, (abs(side)-offset)/radius)
        mask *= smooth((r-.85)/.55)
    original = np.asarray(image.crop(region), dtype=float)
    catalog = np.asarray(base.crop(region).convert('RGB'), dtype=float)
    rgb = np.asarray(pigment.crop((0, 0, 1024, 1024)).convert('RGB'), dtype=float)
    field = np.log(np.maximum(rgb, 32))
    broad = gaussian_filter(field, (11, 11, 0))
    mid = np.median(broad[745:820, 425:599], axis=(0, 1))
    coords = np.array([down, across])*1024-.5
    delta = np.stack([map_coordinates(c, coords, order=1, mode='nearest')
                      for c in (field-mid).transpose(2, 0, 1)], axis=2)
    # Match measured skin to the recipient forehead. Limit dark regions
    # near the source hairline and displaced features of the nose.
    tone = np.median(catalog[(u > .785) & (u < .809) & (abs(side) < .032)], axis=0)
    soft = gaussian_filter(catalog, (13, 13, 0))
    target = (.75*tone+.25*soft)*np.exp(np.clip(delta, -.11, .13))
    corrected = original+mask[..., None]*(target-original)
    image.paste(Image.fromarray(np.clip(np.rint(corrected), 0, 255).astype('uint8')), region)


def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar') or output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Expected a separate output directory')
    h, ref = Mesh(path), Mesh(live/'head.gltf')
    if not (path.parent/'relief.bin').exists() or (path.parent/'brows.bin').exists():
        raise ValueError('Fit youth after relief and before the brow pass')
    skin, source = h.mesh['primitives'][0], ref.mesh['primitives'][0]
    identity = 'VIVID_ID_'+actor
    key = 'VIVID_TRANSFER_8'

    def resolve(field):
        return (h.channel(skin, None, field)+h.channel(skin, identity, field)
                +h.channel(skin, key, field)-MATURE*h.channel(skin, 'VIVID_TRANSFER_58', field))

    def landmark(mesh, part, points, uv):
        coords = mesh.channel(part, None, 'TEXCOORD_0')
        return points[np.linalg.norm(coords-uv, axis=1).argmin(), 1]

    child = resolve('POSITION')
    measured = ref.channel(source, None)+ref.channel(source, 'VIVID_AGE_8')
    lip = landmark(ref, source, measured, [.5, .49])
    mouth = landmark(h, skin, child, [.906, .51684])
    moved, inverse = fit(child, measured, lip, mouth)
    normal = resolve('NORMAL')
    rotated = unit((inverse@normal[..., None])[..., 0])
    rotated = shading(moved, rotated, measured)
    active = np.any(moved != child, axis=1)
    target = skin['targets'][h.names.index(key)]
    data = bytearray()
    for field, offset in [('POSITION', moved-child), ('NORMAL', rotated-normal)]:
        channel = h.channel(skin, key, field)
        channel[active] += offset[active]
        a = channel.astype('<f4')
        if not np.isfinite(a).all():
            raise ValueError('Invalid child pose')
        doc = h.doc
        doc['bufferViews'].append(dict(buffer=len(h.buffers), byteOffset=len(data), byteLength=a.nbytes))
        target[field] = len(doc['accessors'])
        doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, type='VEC3',
                                     componentType=5126, count=len(a),
                                     min=a.min(0).tolist(), max=a.max(0).tolist()))
        data.extend(a.tobytes())
    h.doc['buffers'].append(dict(uri='youth.bin', byteLength=len(data)))
    shutil.copytree(pack, output)
    dest = output/path.relative_to(pack)
    with Image.open(path.parent/'age-pigment.png') as image, Image.open(live/'pigment.png') as pigment, \
            Image.open(path.parent/(actor+'-skin-colour.png')) as base:
        complexion(image, base, pigment)
        image.save(dest.parent/'age-pigment.png', compress_level=2)
    (dest.parent/'youth.bin').write_bytes(data)
    dest.write_text(json.dumps(h.doc, separators=(',', ':')))


def chin_height(points):
    # Ignore the open neck and the underside of the chin.
    x, y, z = points.T
    return -y[(abs(x) < .016) & (z > -.008)].min()


def volume_fit(child, source):
    """Match bilateral cheek fullness in a chin-relative coordinate system."""
    height = chin_height(child)
    ratio = chin_height(source)/height
    if not .85 < ratio < 1.2:
        raise ValueError('Incompatible chin landmarks')
    scaled = child.copy()
    scaled[:, 1] *= ratio
    def profiles(points, axis):
        # Front and side silhouettes on symmetric 1 mm grids. Use
        # millimetres for chart coordinates, metres for displacements.
        from scipy.ndimage import maximum_filter
        x, y, z = points.T*1000
        along, across = (abs(x), z+40) if axis == 0 else (z+40, abs(x))
        grid = np.zeros((128, 100))
        row, col = np.rint([-y, across]).astype(int)
        use = (row >= 0) & (row < 128) & (col >= 0) & (col < 100) & (along > 0)
        np.maximum.at(grid, (row[use], col[use]), along[use])
        # Fill sparse samples before smoothing so neither topology
        # dominates the fit by placing more vertices near the mouth.
        grid = maximum_filter(grid, 7)
        confidence = gaussian_filter((grid > 0).astype(float), 4)
        return gaussian_filter(grid, 4)/np.maximum(confidence, 1.e-6), confidence

    offsets = []
    for axis in (0, 2):
        measured, density = profiles(source, axis)
        current, available = profiles(scaled, axis)
        mask = smooth((np.minimum(density, available)-.2)/.65)
        offsets.append(gaussian_filter(.008*np.tanh((measured-current)/8)*mask, 3))

    def warp(points):
        x, y, z = points.T
        row = -1000*y*ratio
        width = map_coordinates(offsets[0], [row, 1000*z+40], order=1, mode='nearest')
        depth = map_coordinates(offsets[1], [row, 1000*abs(x)], order=1, mode='nearest')
        mask = smooth((-y-.025)/.018)*smooth((y+.100)/.012)
        mask *= smooth((z+.049)/.026)
        # Keep the oral opening and bridge. Fade toward the centre
        # of the chin below the lower lip.
        lateral = smooth((abs(x)-.010)/.016)
        mask *= lateral+(1-lateral)*smooth((-y-.061)/.016)
        result = points.copy()
        result[:, 0] += .72*mask*np.sign(x)*width*smooth((abs(x)-.019)/.022)
        result[:, 2] += .72*mask*depth*smooth((z+.016)/.024)
        return result

    jac = np.stack([(warp(child+d)-warp(child-d))/.0005 for d in np.eye(3)*.00025], axis=2)
    if np.linalg.det(jac).min() < .35:
        raise ValueError('Child volume folds the recipient surface')
    return warp(child), np.linalg.inv(jac).transpose(0, 2, 1)


def orbital_pigment(path, source):
    """Match the first tile to the measured orbital contrast in log RGB."""
    region = (1650, 900, 1780, 1216)
    x0, y0, x1, y1 = region
    v, u = (np.mgrid[y0:y1, x0:x1]+.5)/2048
    across, down, side, _ = face_chart(u, v)
    with Image.open(source) as pigment:
        tile = np.asarray(pigment.crop((0, 0, 1024, 1024)).convert('RGB'), dtype=float)
    reference = np.log(np.maximum(tile, 32))
    smooth_ref = gaussian_filter(reference, (5, 5, 0))
    baseline = np.median(smooth_ref[745:820, 425:599], axis=(0, 1))
    coords = np.array([down, across])*1024-.5
    relative = np.stack([map_coordinates(c, coords, order=1, mode='nearest')
                         for c in (smooth_ref-baseline).transpose(2, 0, 1)], axis=2)
    # Keep local pigment detail, including creases. Remove only the
    # low-frequency component of the old painted shadow. The moving
    # lids and orbital geometry still cast their own shadows.
    r = np.hypot((u-.834)/.019, (abs(side)-.036)/.031)
    weight = .80*smooth((1-r)/.43)
    with Image.open(path) as image:
        if image.size != (4096, 4096) or image.mode not in ('RGB', 'RGBA'):
            raise ValueError('Expected the catalog age atlas')
        patch = np.array(image.crop(region))
        rgb = patch[..., :3].astype(float)
        forehead = np.asarray(image.crop((1608, 1000, 1650, 1115)), dtype=float)[..., :3]
        tone = np.log(np.maximum(np.median(forehead, axis=(0, 1)), 32))
        low = gaussian_filter(np.log(np.maximum(rgb, 32)), (5, 5, 0))
        correction = np.clip(tone+np.clip(relative, -.14, .04)-low, 0, .56)
        patch[..., :3] = np.clip(np.rint(rgb*np.exp(weight[..., None]*correction)), 0, 255)
        image.paste(Image.fromarray(patch), region)
        image.save(path, compress_level=2)


def cheek_light(points, normals, source, source_normals):
    # Average the measured normal field on a 1 mm frontal grid.
    # Work in a mirrored frame and reject inner/occluded surfaces.
    x, y, z = source.T
    valid = (z > -.008) & (abs(x) < .07) & (y < -.01) & (y > -.095) & (source_normals[:, 2] > .2)
    grid = np.zeros((100, 72, 3))
    n = source_normals[valid].copy()
    n[:, 0] *= np.sign(x[valid])
    cells = np.rint([-1000*y[valid], 1000*abs(x[valid])]).astype(int)
    np.add.at(grid, tuple(cells), n)
    grid = gaussian_filter(unit(grid), (7, 7, 0))
    x, y, z = points.T
    coords = np.array([-1000*y*chin_height(source)/chin_height(points), 1000*abs(x)])
    ref = np.stack([map_coordinates(c, coords, order=1) for c in grid.transpose(2, 0, 1)], axis=1)
    ref[:, 0] *= np.sign(x)
    weight = smooth((abs(x)-.019)/.011)*smooth((.059-abs(x))/.013)
    weight *= smooth((-y-.025)/.012)*smooth((y+.079)/.018)*smooth((z+.005)/.012)
    weight *= smooth((np.linalg.norm(ref, axis=1)-.18)/.42)
    weight *= smooth(((unit(ref)*normals).sum(axis=1)-.55)/.30)
    return unit(normals+.84*weight[:, None]*(unit(ref)-normals))


def volume_pack(live, pack, output, *, skin_fit=False):
    """Refine the dedicated youth buffer in a separate portrait package."""
    if (output.exists() or pack in output.parents or live in output.parents
            or any(p.is_symlink() for p in pack.rglob('*'))):
        raise ValueError('Expected a local pack and a new output directory')
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h, ref = Mesh(path, portrait=True), Mesh(live/'head.gltf', portrait=True)
    skin, source = h.mesh['primitives'][0], ref.mesh['primitives'][0]
    key = 'VIVID_TRANSFER_8'
    target = skin['targets'][h.names.index(key)]
    if h.mesh['extras'].get('vividChildVolume'):
        raise ValueError('Child volume already fitted')

    def resolve(field):
        return (h.channel(skin, None, field)+h.channel(skin, 'VIVID_ID_'+actor, field)
                +h.channel(skin, key, field)-MATURE*h.channel(skin, 'VIVID_TRANSFER_58', field))

    child = resolve('POSITION')
    measured = ref.channel(source, None)+ref.channel(source, 'VIVID_AGE_8')
    moved, inverse = volume_fit(child, measured)
    normal = resolve('NORMAL')
    rotated = unit((inverse@normal[..., None])[..., 0])
    if skin_fit:
        surface = ref.channel(source, None, 'NORMAL')+ref.channel(source, 'VIVID_AGE_8', 'NORMAL')
        rotated = cheek_light(moved, rotated, measured, surface)
    active = np.any(moved != child, axis=1)
    data = bytearray()
    for field, offset in [('POSITION', moved-child), ('NORMAL', rotated-normal)]:
        channel = h.channel(skin, key, field)
        channel[active] += offset[active]
        a = channel.astype('<f4')
        acc = h.doc['accessors'][target[field]]
        view = h.doc['bufferViews'][acc['bufferView']]
        if (h.doc['buffers'][view['buffer']]['uri'] != 'youth.bin' or
                view.get('byteOffset', 0) != len(data) or view['byteLength'] != a.nbytes or
                acc.get('byteOffset', 0) or not np.isfinite(a).all()):
            raise ValueError('Expected the dedicated youth position and normal buffer')
        acc.update(min=a.min(0).tolist(), max=a.max(0).tolist())
        data.extend(a.tobytes())
    if len(data) != (path.parent/'youth.bin').stat().st_size:
        raise ValueError('Unexpected youth buffer length')
    h.mesh['extras']['vividChildVolume'] = 1
    shutil.copytree(pack, output)
    dest = output/path.relative_to(pack)
    if skin_fit:
        orbital_pigment(dest.parent/'age-pigment.png', live/'pigment.png')
    (dest.parent/'youth.bin').write_bytes(data)
    dest.write_text(json.dumps(h.doc, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    parser.add_argument('--volume', action='store_true', help='Refine the fitted child cheek and jaw profiles')
    parser.add_argument('--skin', action='store_true', help='Include child orbital pigment and cheek normals with --volume')
    args = parser.parse_args()
    paths = (args.live.resolve(), args.pack.resolve(), args.output.resolve())
    if args.volume:
        volume_pack(*paths, skin_fit=args.skin)
    elif args.skin:
        parser.error('--skin requires --volume')
    else:
        bake(*paths)
