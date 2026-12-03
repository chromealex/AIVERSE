"""Independent decoder checks for a single synchronized synthetic frame."""
import base64
import copy
import math
import struct
import zlib


def png(encoded, w, h):
    raw = base64.b64decode(encoded, validate=True)
    assert raw[:8] == b"\x89PNG\r\n\x1a\n"
    i, data = 8, b""
    while i < len(raw):
        n, name = struct.unpack_from(">I4s", raw, i)
        block = raw[i+8:i+8+n]
        assert zlib.crc32(name+block) == struct.unpack_from(">I", raw, i+8+n)[0]
        if name == b"IHDR":
            assert struct.unpack_from(">IIBB", block) == (w, h, 8, 6)
        if name == b"IDAT":
            data += block
        i += 12+n
    pixels = zlib.decompress(data)
    stride = w*4+1
    assert len(pixels) == h*stride and not any(pixels[::stride])
    return b"".join(pixels[j+1:j+stride] for j in range(0, len(pixels), stride))


def exr(encoded, w, h):
    raw = base64.b64decode(encoded, validate=True)
    assert struct.unpack_from("<II", raw) == (20000630, 2)
    i = 8
    while raw[i]:
        i = raw.index(0, raw.index(0, i)+1)+1
        i += 4+struct.unpack_from("<I", raw, i)[0]
    rows = struct.unpack_from("<%dQ" % h, raw, i+1)
    for y, offset in enumerate(rows):
        assert struct.unpack_from("<II", raw, offset) == (y, w*8)
    return lambda x, y: tuple(struct.unpack_from("<e", raw, rows[y]+8+2*(k*w+x))[0] for k in (3, 2, 1, 0))


def check_capture(calls, project, document):
    doc = copy.deepcopy(document)
    doc["camera"].update(width=160, height=144, eye=[2, 1.45, 5], target=[2, .9, 2])
    doc["flow"].update(count=0, appointments=[dict(tick=0, mode="walk", duration=10, priority=1)])
    def request(tick, **camera):
        return {"hospital": {"action": "capture", "tick": tick, "document":
                {**doc, "camera": {**doc["camera"], **camera}}}}
    frame, other, screen, invalid, bad, later = calls(project, [
        request(0), request(0, variation=2, eye=[3, 2, 5]),
        request(0, occluders=[{"min": [0, 0, 3], "max": [4, 3, 3.2]}]),
        request(-1), request(0, width=9000), request(1)])
    assert isinstance(invalid, str) and isinstance(bad, str)
    meta, files = frame["metadata"], frame["files"]
    assert meta["tick"] == 0 and meta["tracksCm"] == [[1, 0, 200, 0, 200]]
    assert later["metadata"]["tracksCm"][-1][2] > 200 and later["metadata"]["tick"] == 1
    assert not screen["metadata"]["annotations"] and screen["metadata"]["poses"]
    assert files["rgb.png"] != other["files"]["rgb.png"] and other["metadata"]["light"] != meta["light"]
    assert other["metadata"]["poses"][0]["variant"] != meta["poses"][0]["variant"]
    w, h = 160, 144
    ids, mask, rgb, preview = [png(files[k+".png"], w, h) for k in ("ids", "mask", "rgb", "normals")]
    depth, normals = [exr(files[k+".exr"], w, h) for k in ("depth", "normals")]
    actor, = meta["annotations"]
    pose, = meta["poses"]
    assert actor["keypoints"] == pose["pixels"] and len(pose["joints"]) == 17
    assert math.isclose(sum(c*c for c in pose["gaze"]), 1, abs_tol=.0001)
    pixels = [(i//4 % w, i//4//w) for i in range(0, len(ids), 4) if ids[i:i+3] == b"\1\0\0"]
    assert len(pixels) == actor["area"] > 100
    assert len({rgb[(y*w+x)*4:(y*w+x)*4+3] for x, y in pixels}) > 8
    for x, y in pixels:
        k = (y*w+x)*4
        assert mask[k] == 1 and 2 < depth(x, y)[0] < 4
        n = normals(x, y)
        assert n[3] == 1 and abs(sum(c*c for c in n[:3])-1) < .003
        assert all(abs(preview[k+i]-(n[i]+1)*127.5) < 1 for i in range(3))
    # Reconstruct pinhole coordinates independently of the exported matrix.
    f = h/(2*math.tan(math.radians(doc["camera"]["fov"])/2))
    d = math.hypot(.55, 3)
    seen = 0
    for i, (x, y, z) in enumerate(pose["joints"]):
        u, v, state = actor["keypoints"][3*i:3*i+3]
        if not state:
            continue
        axial = ((1.45-y)*.55+(5-z)*3)/d
        up = ((y-1.45)*3-(z-5)*.55)/d
        assert abs(u-w/2-f*(x-2)/axial) < .01 and abs(v-h/2+f*up/axial) < .01
        if state == 2:
            seen += 1
            assert (int(u), int(v)) in pixels
            assert abs(depth(int(u), int(v))[0]-axial) < .205
    assert seen >= 8
    print("SYNTHETIC", seen, "visible joints,", len(pixels), "person pixels, PNG/EXR/COCO alignment verified")
