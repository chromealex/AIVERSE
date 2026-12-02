"""Periodic dry earth and embedded mineral fragments for the MACRO trail margin."""

import numpy as np


def soil_surface(size, relief):
    # Average coverage in linear space before quantizing the signed relief.
    # One physical chip spans different texels along its sloping edge.
    result = None
    for dx, dy in ((.25,.25),(.75,.25),(.25,.75),(.75,.75)):
        fields = _sample_soil(size, relief, dx, dy)
        if result is None:
            result = list(fields)
        else:
            for total, field in zip(result, fields):
                total += field
    color, height, roughness = (total*.25 for total in result)
    # The opaque source triangle is the depth floor. Place compacted earth
    # above it so fine aggregates can contribute visible relief in hollows.
    height += .000245
    return color, height, roughness


def _sample_soil(size, relief, dx, dy):
    rng = np.random.default_rng(128037)
    y, x = np.indices((size, size), dtype=np.float64)
    x += dx
    y += dy

    def field(cells):
        samples = rng.uniform(-1, 1, (cells, cells))
        u, v = x * cells / size, y * cells / size
        i, j = u.astype(int), v.astype(int)
        u, v = u-i, v-j
        u, v = u*u*(3-2*u), v*v*(3-2*v)
        a, b = samples[j, i], samples[j, (i+1) % cells]
        c, d = samples[(j+1) % cells, i], samples[(j+1) % cells, (i+1) % cells]
        return (a*(1-u)+b*u)*(1-v) + (c*(1-u)+d*u)*v

    # Compacted patches expose fine earth. Coarser grit accumulates in the
    # hollows between them, with mostly embedded, differently tilted faces.
    deposit = np.clip(.47 + .56*field(4) + .29*field(9), .04, 1.)
    silt, clumps = field(174), field(49)
    dust = rng.uniform(-1, 1, (size, size))
    bed = -.28 + .095*field(12) + .115*clumps + .055*silt + .018*dust
    umber = .052 + .010*clumps + .009*silt + .008*dust + .006*field(14)
    color = umber[..., None] * np.array([1., .733, .532])
    height = bed.copy()
    rough = .92 + .025*silt

    # Each periodic cell owns one rotated split-faced chip. Neighbouring
    # cells stamp across the edge of the tile with the same deterministic ID.
    for cells, probability, lift in ((108, .84, .19), (46, .71, .47), (19, .40, .90)):
        shape = (cells, cells)
        cx, cy = rng.random(shape), rng.random(shape)
        angle = rng.uniform(0, 2*np.pi, shape)
        radius = rng.uniform(.14, .53, shape)
        aspect = rng.uniform(.47, .95, shape)
        threshold = rng.random(shape)
        facet = rng.uniform(.75, 1.24, shape)
        mineral = rng.uniform(.030, .122, shape)
        hue = rng.uniform(.60, .95, shape)
        u, v = x*cells/size, y*cells/size
        i, j = u.astype(int), v.astype(int)
        for dj in (-1, 0, 1):
            for di in (-1, 0, 1):
                index = ((j+dj) % cells, (i+di) % cells)
                dx, dy = u-i-di-cx[index], v-j-dj-cy[index]
                co, si = np.cos(angle[index]), np.sin(angle[index])
                a = (dx*co+dy*si)/radius[index]
                b = (dy*co-dx*si)/(radius[index]*aspect[index])
                face = 1 - np.maximum.reduce((abs(a)*.91, abs(b)*.92, abs(.69*a+.73*b)*facet[index], abs(.79*a-.61*b)))
                exposed = (face > .0) & (threshold[index] < probability*(.12+.88*deposit))
                cap = np.minimum(face, .64+.15*a-.10*b)
                top = bed + lift*cap + lift*.055*silt
                visible = exposed & (top > height)
                height = np.where(visible, top, height)
                tone = mineral[index]*(1+.11*clumps+.10*silt+.08*dust)
                stone = np.stack((tone, tone*hue[index], tone*(hue[index]-.12)), axis=-1)
                color = np.where(visible[..., None], stone, color)
                rough = np.where(visible, .80+.07*facet[index]+.03*silt, rough)
    return color, relief*height, rough
