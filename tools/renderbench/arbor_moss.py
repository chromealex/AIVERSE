"""Render-only bark colonies on a displaced Terra Arbor surface, in local metres."""
from types import SimpleNamespace

import numpy as np

from bark_specimens import TAU, grid_faces, smooth_normals, unit


# Local footprint, shoot count, tips per shoot, pad height, filament length,
# half-width, linear tip colour. Positions and lengths are metres.
FORMS = {
    "cushion": ((.024, .022), 830, 7, .010, .0046, .00018, (.32, .32, .049)),
    "creeping": ((.0065, .012), 162, 6, .0024, .0031, .00017, (.24, .35, .045)),
    "turf": ((.019, .018), 730, 8, .008, .0035, .00021, (.22, .44, .029)),
}


def tint_fissures(wood, chart):
    """Tint only the base of the mature trunk, following its displaced chart."""
    from terra_bark_material import sample
    from PIL import Image
    with Image.open(chart) as image:
        field = np.asarray(image.convert("L"), dtype=float)/255.
    x, y, z = wood.p.T
    u, v = wood.uv.T
    depth = sample(field, u, v)
    angle = np.arctan2(z, x)
    streaks = (.36*np.sin(16*angle+2.4*y) + .24*np.cos(29*angle-3*y) +
               .20*np.sin(44*angle+np.sin(7*y)) + .12*np.cos(8*angle+15*y))
    wet = np.clip(1.55 - y*1.36, 0, 1)
    cover = wet*np.clip(.56+streaks+1.85*(.49-depth), 0., 1.)
    # Keep the existing scan, normals, roughness, and bark displacement.
    tint = 1.-cover[:, None]*np.array([.52, .12, .89])
    wood.c = np.column_stack((tint, np.ones(len(tint)))).tolist()


def bark_hits(p, faces, xy):
    """Frontmost orthographic hits in a patch-local XY window of the mature trunk."""
    low, high = xy.min(0), xy.max(0)
    candidates = faces[(p[faces, 2].max(1) > 0) &
                       (p[faces, 1].min(1) <= high[1]) & (p[faces, 1].max(1) >= low[1]) &
                       (p[faces, 0].min(1) <= high[0]) & (p[faces, 0].max(1) >= low[0])]
    if not len(candidates):
        raise ValueError("Moss patch outside bark")
    a, b, c = p[candidates].transpose(1, 0, 2)
    u, v = b-a, c-a
    n = np.cross(u, v)
    valid = abs(n[:, 2]) > 1e-12
    det = np.where(valid, n[:, 2], 1.)
    dx, dy = (xy[:, None] - a[None, :, :2]).transpose(2, 0, 1)
    s = (dx*v[:, 1] - dy*v[:, 0])/det
    t = (dy*u[:, 0] - dx*u[:, 1])/det
    z = np.where(valid & (s >= 0) & (t >= 0) & (s+t <= 1),
                 a[:, 2] + s*u[:, 2] + t*v[:, 2], -np.inf)
    selected = z.argmax(1)
    if not np.isfinite(z.max(1)).all():
        raise ValueError("Open bark under moss")
    normal = unit(n[selected])
    normal *= np.sign(normal[:, 2:3])
    return np.column_stack((xy, z.max(1))), normal


def mesh(parts):
    positions, normals, indices, pigments = [], [], [], []
    offset = 0
    for p, n, f, c in parts:
        positions.append(p)
        normals.append(n)
        indices.append(f+offset)
        pigments.append(c)
        offset += len(p)
    return SimpleNamespace(p=np.vstack(positions), n=np.vstack(normals),
                           uv=np.zeros((offset, 2)), i=np.vstack(indices).ravel().tolist(),
                           c=np.column_stack((np.vstack(pigments), np.ones(offset))).tolist())


def tuft(p, faces, origin, form, seed, scale=1.):
    radii, count, levels, height, length, width, tip = FORMS[form]
    radii = np.asarray(radii)*scale
    rng = np.random.default_rng(seed)

    def surface(r, theta):
        outline = 1 + .12*np.sin(3*theta+seed) + .085*np.cos(7*theta) + .052*np.cos(11*theta)
        x, y = r*outline*np.cos(theta), r*outline*np.sin(theta)
        if form == "creeping":
            x += .21*np.sin(y*4) + .11*np.sin(y*8)
        xy = origin + np.column_stack((x, y))*radii
        hits, normal = bark_hits(p, faces, xy)
        # Offset along the projection direction to keep every tip registered
        # to the pad on either side of a discontinuous bark face normal.
        bulge = np.maximum(0., 1.-r*r)**.63
        lumps = .85 + .10*np.sin(9*x + 3*y) + .08*np.cos(7*y - 5*x) + .05*np.sin(23*y+13*x)
        hits[:, 2] += height*bulge*lumps-.00022
        return hits, normal, bulge

    def pad(rings, sectors, brightness):
        # One continuous dark mat under the tufts. Bury the boundary ring.
        r = np.repeat(np.linspace(1/rings, 1, rings), sectors)
        theta = np.tile(np.arange(sectors)*TAU/sectors, rings)
        points, normal, bulge = surface(np.r_[0., r], np.r_[0., theta])
        j = np.arange(sectors)
        following = (j+1) % sectors
        cap = np.stack((j*0, j+1, following+1), 1)
        strips = grid_faces(rings, sectors+1)
        q = (strips//(sectors+1))*sectors + (strips % (sectors+1)) % sectors + 1
        triangles = np.vstack((cap, q[:, ::-1]))
        n = smooth_normals(points, triangles)
        n = np.where((n*normal).sum(1, keepdims=True) < 0, -n, n)
        variation = .50 + .46*bulge + .18*np.sin(points[:, 0]*2274 + points[:, 1]*1713)
        return points, n, triangles, np.array(tip)*brightness*variation[:, None]

    # A dense, jittered whorl distribution with small local combed groups.
    k = np.arange(count)
    r = np.sqrt((k + rng.uniform(.18, .82, count))/count)
    theta = 2.399963*k + rng.normal(0, .020, count)
    root, normal, bulk = surface(r, theta)
    sweep = np.stack((.41*np.cos(243*root[:, 1]), .24+.28*np.sin(254*root[:, 0]), .15*bulk), 1)
    if form == "creeping":
        sweep[:, 1] += .46
    axis = unit(normal + sweep + rng.normal(0, .22, (count, 3)))
    side = unit(np.cross(axis, [0., 1., 0.]))
    around = np.cross(axis, side)
    shoot = np.repeat(k, levels)
    phase = (np.tile(np.arange(levels), count)*2.399963 +
             np.repeat(rng.uniform(0, TAU, count), levels))
    fan = side[shoot]*np.cos(phase[:, None]) + around[shoot]*np.sin(phase[:, None])
    cross = unit(np.cross(axis[shoot], fan))
    span = length*rng.uniform(.65, 1.21, len(shoot))*(.55+.45*bulk[shoot])
    spread = rng.uniform(.22, .91, len(shoot))
    curl = .71 if form == "cushion" else .30
    start = root[shoot] - axis[shoot]*.00045
    pigment = np.asarray(tip)*rng.uniform(.51, 1.24, (count, 1))[shoot]
    pigment *= rng.uniform(.64, 1.12, (len(shoot), 1))
    offset = np.arange(len(shoot))[:, None, None]

    def filament(t):
        along = axis[shoot]*(t-curl*.52*t*t)
        bend = fan*(spread*t*(.39+curl*t))[:, None]
        return start + (along+bend)*span[:, None]

    # Thin, curled and tapered blades. A shared rib in the renderer's next
    # tier retains each insertion and tip in one triangle.
    base = filament(0.)
    mid = filament(.39)
    end = filament(.74)
    apex = filament(1.)
    w = cross*width*rng.uniform(.72, 1.22, (len(shoot), 1))
    ribbons = np.stack((base-w*.52, base+w*.52, mid-w, mid+w, end-w*.64, end+w*.64, apex), 1)
    indices = (np.array([[0,1,2],[2,1,3],[2,3,4],[4,3,5],[4,5,6]])+offset*7).reshape(-1, 3)
    vertices = ribbons.reshape(-1, 3)
    n = smooth_normals(vertices, indices)
    tone = np.array([.075,.075,.31,.33,.78,.82,1.24])
    fine = (vertices, n, indices, (pigment[:, None]*tone[None, :, None]).reshape(-1, 3))
    flat = np.stack((base-1.28*w, base+1.28*w, apex), 1)
    reduced = (flat.reshape(-1, 3), n.reshape(-1, 7, 3)[:, [0, 1, 6]].reshape(-1, 3),
               np.arange(len(shoot)*3).reshape(-1, 3),
               (pigment[:, None]*np.array([.12, .12, 1.06])[None, :, None]).reshape(-1, 3))
    if form == "creeping":
        tiers = ([fine, pad(9, 24, .26)], [reduced, pad(6, 16, .32)], [pad(4, 12, .50)])
    else:
        tiers = ([fine, pad(14, 46, .12)], [reduced, pad(9, 32, .23)], [pad(7, 28, .51)])
    target = np.median(apex, axis=0)
    return tiers, target


def colony(p, faces, origin, form, seed):
    # Small discontinuous islands follow the fissure. Share one primitive
    # per tier so the satellites do not add runtime submissions.
    offsets = [(0., 0., 1.)]
    if form == "creeping":
        offsets += [(-.003, -.015, .86), (.005, .014, .69), (.003, .026, .46)]
    parts = [[], [], []]
    for index, (x, y, scale) in enumerate(offsets):
        shapes, centre = tuft(p, faces, np.asarray(origin) + [x, y], form, seed+index, scale)
        if not index:
            target = centre
        for dst, src in zip(parts, shapes):
            dst.extend(src)
    tiers = tuple(mesh(group) for group in parts)
    count = FORMS[form][1]*len(offsets)
    return tiers, dict(shoots=count, leaves=count*FORMS[form][2], target=target.tolist(),
                       triangles=[len(m.i)//3 for m in tiers])


def add_moss(scene, wood, patches):
    """Append the local groups to the owning tree, never as detached scene instances."""
    index = len(scene.materials)
    scene.materials.append(dict(name="Moss shoots", doubleSided=True,
        pbrMetallicRoughness=dict(roughnessFactor=.96, metallicFactor=0),
        extras=dict(aiverseSubsurface=dict(preset="foliage", mode="thin", thinTransmission=.32,
            strength=.07, wrap=.18, backlight=.38, color=[.62, .82, .32], thickness=.00016))))
    chains, report = [], {}
    for name, origin, seed in patches:
        tiers, report[name] = colony(np.asarray(wood.p), np.asarray(wood.i).reshape(-1, 3),
                                     origin, name, seed)
        base = len(scene.objects)
        # Stagger the projected cutoffs to avoid simultaneous cross-fades.
        near, far = {"cushion": (335, 115), "creeping": (465, 162), "turf": (315, 112)}[name]
        chains.append((base, [{"mesh": base+1, "maxPixels": near}, {"mesh": base+2, "maxPixels": far}]))
        for lod, data in enumerate(tiers):
            scene.add(f"Moss {name} {lod}", data, index)
    return chains, report
