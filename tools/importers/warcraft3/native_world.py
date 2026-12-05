"""Convert decoded W3E and WPM grids to native MapGrid and NEREID data."""
import base64
import math


def _path_grid(pathing, width, height):
    if pathing is None:
        return None
    # WC3 X becomes MapDoc Z. WPM has four samples per terrain edge.
    if (pathing.get('format') != 'warcraft3.wpm' or
            (pathing['width'], pathing['height']) != (4 * height, 4 * width)):
        raise ValueError('WPM grid must have 4x4 samples per W3E cell')
    count = width * height * 16
    data = pathing['flagsBase64']
    if not isinstance(data, str) or len(data) != 4 * ((count + 2) // 3):
        raise ValueError('WPM payload size mismatch')
    flags = base64.b64decode(data, validate=True)
    if len(flags) != count:
        raise ValueError('WPM cell count mismatch')
    return flags


def _mask(flags, x, z, stride):
    if flags is None:
        return 0
    result = 0
    first = 4 * (x * stride + z)
    for i in range(first, first + 4 * stride, stride):
        result |= flags[i] | flags[i + 1] | flags[i + 2] | flags[i + 3]
    return result


def _water(vertices, index, stride):
    # Flag 0x40 is the classic water bit (the decoder normalizes v12).
    # Use the cell centre for shoreline coverage, never flood a whole
    # bounding box around a concave lake or join two different levels.
    corners = (vertices[index], vertices[index + 1],
               vertices[index + stride], vertices[index + stride + 1])
    wet = [v[1] for v in corners if v[2] & 0x40]
    if not wet:
        return None
    level = sum(wet) / len(wet)
    if level <= sum(v[0] for v in corners) / 4:
        return None
    return level / 128, min(v[0] for v in corners) / 128


def attach_world(scene, terrain, pathing):
    width, height = scene['size']
    if (not all(type(n) is int and 4 <= n <= 2048 for n in (width, height)) or
            terrain.get('format') != 'warcraft3.w3e' or
            (terrain['width'], terrain['height']) != (height + 1, width + 1)):
        raise ValueError('W3E and preview dimensions disagree')
    vertices = terrain['verticesRowMajorBottomLeft']
    if len(vertices) != (width + 1) * (height + 1):
        raise ValueError('invalid W3E vertex count')
    for v in vertices:
        if (not isinstance(v, list) or len(v) < 3 or type(v[2]) is not int or
                not all(type(n) in (int, float) and math.isfinite(n) and abs(n) <= 262144
                        for n in v[:2])):
            raise ValueError('invalid W3E vertex')
    flags = _path_grid(pathing, width, height)
    rows, boxes, active = [], [], {}
    for z in range(height):
        row, runs = [], []
        for x in range(width):
            bits = _mask(flags, x, z, 4 * height)
            water = _water(vertices, x * (height + 1) + z, height + 1)
            if water is None:
                row.append('#' if bits & 2 else ',' if bits & 8 else '.')
                continue
            # Water appearance and movement are independent. Preserve
            # walkable shallows and impassable water explicitly.
            walk = flags is not None and not bits & 2
            swim = not bits & 64
            row.append(('=' if swim else ',') if walk else ('~' if swim else '#'))
            level, bottom = water
            if runs and runs[-1][1] == x and runs[-1][2] == level:
                runs[-1][1] += 1
                runs[-1][3] = min(runs[-1][3], bottom)
            else:
                runs.append([x, x + 1, level, bottom])
        rows.append(''.join(row))
        following = {}
        for start, end, level, bottom in runs:
            key = (start, end, level)
            box = active.get(key)
            if box is None:
                if len(boxes) >= 64:
                    raise ValueError('water needs more than 64 NEREID surfaces; use visual import or split the map')
                box = dict(id=len(boxes) + 1, kind='lake', shape='box',
                           center=[(start + end) / 2, 0, z + 0.5],
                           halfExtents=[(end - start) / 2, 0.5],
                           surfaceY=level, bottomY=bottom)
                boxes.append(box)
            else:
                box['center'][2] += 0.5
                box['halfExtents'][1] += 0.5
                box['bottomY'] = min(box['bottomY'], bottom)
            following[key] = box
        active = following
    scene['terrain'] = dict(scene['terrain'], rows=rows)
    if boxes:
        scene['nereidWater'] = {'surfaces': boxes}
        scene['terrainWaterSource'] = 'nereidWater'
    scene['warcraft3']['nativeWorld'] = dict(waterSurfaces=len(boxes), pathing=flags is not None)
    scene['warcraft3']['requires'] = [] if flags is not None else ['WPM missing, using terrain only']
