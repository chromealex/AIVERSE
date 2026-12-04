#!/usr/bin/env python3
"""Real native GPU acceptance: NEREID open-sea LOD over a large world.
Usage: python3 verify_nereid_ocean_lod.py <renderbench> <output> [runs] [--capture-control] [--range-culling-ab] [--range-batching-ab] [--capture-transfer-ab] [--capture-transfer-profile] [--capture-demand-ab]
Variants: legacy 256 m patch (default), legacy 6 km uniform tiled patch, 6 km
stitched LOD rings, and no water (reference). Cameras sit ~3.9 km from the
origin: a low camera just before a legacy patch-cell switch, a high camera and
a grazing camera. Reports water triangles/draws, frame times, ocean coverage
below the horizon and the image change caused by a ring rebuild.
Frame times are whole-frame and the GPU is shared with other processes:
they are indicative, repeated `runs` times, never a benchmark claim.
"""
import base64, json, math, os, re, statistics, struct, subprocess, sys
from pathlib import Path

OX, OZ = 3000.0, -2500.0


def ppm(path):
    with open(path, 'rb') as f:
        assert f.readline().strip() == b'P6'
        line = f.readline()
        while line.startswith(b'#'):
            line = f.readline()
        w, h = map(int, line.split())
        assert int(f.readline()) == 255
        data = f.read()
    assert len(data) == w*h*3
    return w, h, data


def unit(a):
    l = math.sqrt(sum(x*x for x in a)); return [x/l for x in a]


def horizon_row(cam, height, distance=20000):
    eye, tgt = cam['eye'], cam['target']
    fwd = unit([t-e for t, e in zip(tgt, eye)])
    flat = unit([fwd[0], 0, fwd[2]])
    p = [eye[0]+flat[0]*distance, 0, eye[2]+flat[2]*distance]
    right = unit([fwd[1]*0-fwd[2]*1, fwd[2]*0-fwd[0]*0, fwd[0]*1-fwd[1]*0])
    up = [right[1]*fwd[2]-right[2]*fwd[1], right[2]*fwd[0]-right[0]*fwd[2], right[0]*fwd[1]-right[1]*fwd[0]]
    rel = [a-b for a, b in zip(p, eye)]
    depth = sum(a*b for a, b in zip(rel, fwd))
    scale = height/(2*depth*math.tan(math.radians(cam['fovYDegrees'])/2))
    return int(height/2-scale*sum(a*b for a, b in zip(rel, up)))


def coverage(img, ref, row0):
    w, h, a = img; _, _, b = ref
    row0 = max(0, min(h-1, row0))
    total = changed = 0
    for y in range(row0, h, 2):
        for x in range(0, w, 2):
            i = (y*w+x)*3
            total += 1
            if abs(a[i]-b[i])+abs(a[i+1]-b[i+1])+abs(a[i+2]-b[i+2]) > 6:
                changed += 1
    return changed/max(1, total)


def mean_diff(a, b):
    return sum(abs(x-y) for x, y in zip(a[2], b[2]))/len(a[2])


def write_markers(path, island, boundary):
    # Vertical panels straddle the surface. A uniform sky cannot demonstrate
    # underwater contrast or catch a missing submerged geometry pass.
    vertices, indices = [], []
    for dx, bottom, dz, width, height in [(4, -8, -1, 2, 13), (6, -7, -5, 2, 10), (5, -6, 3, 1, 4)]:
        i = len(vertices) // 3
        for y, z in [(0, 0), (0, width), (height, width), (height, 0)]:
            vertices.extend([boundary + dx, bottom + y, OZ + dz + z])
        indices.extend([i, i+1, i+2, i, i+2, i+3])
    model = json.loads(json.dumps(island))
    raw = struct.pack(f'<{len(vertices)}f{len(indices)}H', *vertices, *indices)
    model['buffers'] = [dict(byteLength=len(raw), uri='data:application/octet-stream;base64,' + base64.b64encode(raw).decode())]
    split = len(vertices) * 4
    model['bufferViews'] = [dict(buffer=0, byteLength=split), dict(buffer=0, byteOffset=split, byteLength=len(raw)-split)]
    model['accessors'][0].update(count=len(vertices)//3, min=[min(vertices[i::3]) for i in range(3)],
                                 max=[max(vertices[i::3]) for i in range(3)])
    model['accessors'][1]['count'] = len(indices)
    model['materials'] = [dict(doubleSided=True, pbrMetallicRoughness=dict(
        baseColorFactor=[1, .75, .22, 1], metallicFactor=0, roughnessFactor=1))]
    model['meshes'][0]['primitives'][0]['material'] = 0
    path.write_text(json.dumps(model))


# CPU encoding attribution; missing data is not zero. Older renderbench
# reports can still be inspected, but cannot certify this new diagnostic.
CPU_SECTIONS = ('cpuCaptureBeginMs', 'cpuCaptureReplayMs', 'cpuCaptureRestoreMs',
                'cpuCaptureSsrModelsMs', 'cpuOpaqueMeshesMs', 'cpuTransparentMeshesMs')


def cpu_section_medians(frames):
    result = {}
    for key in CPU_SECTIONS:
        values = [f.get(key) for f in frames]
        if values and all(isinstance(v, (int, float)) and not isinstance(v, bool)
                          and math.isfinite(v) and v >= 0 for v in values):
            result[key] = round(statistics.median(values), 6)
        else:
            result[key] = None
    flags = [f.get('opaqueSceneCapture') for f in frames]
    result['opaqueSceneCaptureFrames'] = sum(v is True for v in flags) if flags and all(
        isinstance(v, bool) for v in flags) else None
    result['frameCount'] = len(frames)
    return result


def self_test_cpu_sections():
    # Real hardware is not needed to test aggregation and missing data policy.
    complete = [{key: value for key in CPU_SECTIONS} | {'opaqueSceneCapture': True}
                for value in (0.25, 0.75, 0.5)]
    result = cpu_section_medians(complete)
    assert all(result[key] == 0.5 for key in CPU_SECTIONS)
    assert result['frameCount'] == result['opaqueSceneCaptureFrames'] == 3
    dry = cpu_section_medians([{'opaqueSceneCapture': False, 'cpuTransparentMeshesMs': 0.0}])
    assert dry['opaqueSceneCaptureFrames'] == 0 and dry['cpuTransparentMeshesMs'] == 0.0
    assert dry['cpuCaptureReplayMs'] is None
    for invalid in (None, float('nan'), float('inf'), -1, True, '0.5'):
        rows = [dict(complete[0]), dict(complete[1])]
        rows[1]['cpuCaptureReplayMs'] = invalid
        assert cpu_section_medians(rows)['cpuCaptureReplayMs'] is None
    for frames in ([], [{}], [{'opaqueSceneCapture': True}, {}]):
        row = cpu_section_medians(frames)
        assert row['frameCount'] == len(frames) and row['opaqueSceneCaptureFrames'] is None
    assert cpu_section_medians([{'opaqueSceneCapture': True},
                                {'opaqueSceneCapture': False}])['opaqueSceneCaptureFrames'] == 1
    print('PASS CPU section aggregation (synthetic data)')


def validate_capture_control(dry, captured, wet):
    # All measured frames must prove the intended path, not merely a requested flag.
    def match(rows, capture, diagnostic, drawn, skipped):
        return bool(rows) and all(
            f.get('opaqueSceneCapture') is capture and
            f.get('nereidCaptureOnlyDiagnostic') is diagnostic and
            type(f.get('nereidTranslucentDrawn')) is int and
            type(f.get('nereidTranslucentSkipped')) is int and
            drawn(f['nereidTranslucentDrawn']) and skipped(f['nereidTranslucentSkipped'])
            for f in rows)
    zero, positive = lambda n: n == 0, lambda n: n > 0
    return (len(dry) == len(captured) == len(wet) and
            match(dry, False, False, zero, zero) and
            match(captured, True, True, zero, positive) and
            match(wet, True, False, positive, zero) and
            all(c['nereidTranslucentSkipped'] == w['nereidTranslucentDrawn']
                for c, w in zip(captured, wet)))


def self_test_capture_control():
    def row(capture, diagnostic, drawn, skipped):
        return dict(opaqueSceneCapture=capture, nereidCaptureOnlyDiagnostic=diagnostic,
                    nereidTranslucentDrawn=drawn, nereidTranslucentSkipped=skipped)
    dry, captured, wet = [row(False, False, 0, 0)], [row(True, True, 0, 23)], [row(True, False, 23, 0)]
    assert validate_capture_control(dry, captured, wet)
    assert not validate_capture_control(dry, [], wet)
    for bad in (row(False, True, 0, 23), row(True, False, 0, 23),
                row(True, True, 1, 23), row(True, True, 0, 0),
                row(True, True, 0, 22), row(True, True, False, 23), {}):
        assert not validate_capture_control(dry, [bad], wet)
    assert not validate_capture_control(dry, captured, wet + wet)
    print('PASS capture-only control validation (synthetic data)')


def validate_range_culling(enabled, disabled):
    def counts(row):
        keys = ('nereidTranslucentDrawn', 'nereidTranslucentCulled', 'nereidTranslucentSkipped')
        values = tuple(row.get(k) for k in keys)
        return values if all(type(v) is int and v >= 0 for v in values) else None
    if not enabled or len(enabled) != len(disabled):
        return False
    for a, b in zip(enabled, disabled):
        x, y = counts(a), counts(b)
        if x is None or y is None:
            return False
        if not (a.get('opaqueSceneCapture') is True and b.get('opaqueSceneCapture') is True and
                a.get('nereidCaptureOnlyDiagnostic') is False and
                b.get('nereidCaptureOnlyDiagnostic') is False and
                x[2] == y[2] == y[1] == 0 and y[0] > 0 and
                x[0] + x[1] == y[0] and x[0] > 0):
            return False
    return True


def self_test_range_culling():
    def row(drawn, culled, skipped=0):
        return dict(opaqueSceneCapture=True, nereidCaptureOnlyDiagnostic=False,
                    nereidTranslucentDrawn=drawn, nereidTranslucentCulled=culled,
                    nereidTranslucentSkipped=skipped)
    baseline = [row(23, 0)]
    assert validate_range_culling([row(15, 8)], baseline)
    assert validate_range_culling([row(23, 0)], baseline)
    assert not validate_range_culling([row(15, 7)], baseline)
    assert not validate_range_culling([row(15, 8, 1)], baseline)
    assert not validate_range_culling([row(0, 23)], baseline)
    assert not validate_range_culling([row(15, 8)], [row(23, 1)])
    assert not validate_range_culling([row(15, True)], baseline)
    assert not validate_range_culling([{}], baseline)
    assert not validate_range_culling([], baseline)
    print('PASS range-culling counter validation (synthetic data)')


def validate_range_batching(enabled, disabled):
    keys = ('nereidTranslucentDrawn', 'nereidTranslucentCulled',
            'nereidTranslucentSkipped', 'nereidTranslucentEncodedDraws',
            'nereidTranslucentEncodedTriangles')
    if not enabled or len(enabled) != len(disabled):
        return False
    for a, b in zip(enabled, disabled):
        x, y = tuple(a.get(k) for k in keys), tuple(b.get(k) for k in keys)
        if not all(type(v) is int and v >= 0 for v in x + y):
            return False
        if not (a.get('nereidRangeBatchingEnabled') is True and
                b.get('nereidRangeBatchingEnabled') is False and
                a.get('opaqueSceneCapture') is True and b.get('opaqueSceneCapture') is True and
                a.get('nereidCaptureOnlyDiagnostic') is False and
                b.get('nereidCaptureOnlyDiagnostic') is False and
                x[:3] == y[:3] and x[2] == 0 and
                0 < x[3] <= y[3] == y[0] and x[4] == y[4] and x[4] > 0):
            return False
    return True


def self_test_range_batching():
    def row(batch, drawn=15, culled=8, encoded=15, triangles=120, skipped=0):
        return dict(nereidRangeBatchingEnabled=batch, opaqueSceneCapture=True,
                    nereidCaptureOnlyDiagnostic=False, nereidTranslucentDrawn=drawn,
                    nereidTranslucentCulled=culled, nereidTranslucentSkipped=skipped,
                    nereidTranslucentEncodedDraws=encoded, nereidTranslucentEncodedTriangles=triangles)
    base = [row(False)]
    assert validate_range_batching([row(True, encoded=7)], base)
    assert validate_range_batching([row(True)], base)
    for bad in (row(True, drawn=14), row(True, culled=7), row(True, encoded=16),
                row(True, encoded=0), row(True, encoded=True), row(True, triangles=119),
                row(True, skipped=1), row(False), {}):
        assert not validate_range_batching([bad], base)
    assert not validate_range_batching([], base)
    assert not validate_range_batching([row(True)], [row(False, encoded=7)])
    print('PASS range-batching counter validation (synthetic data)')


def validate_capture_transfer(native, shader):
    if not native or len(native) != len(shader):
        return False
    for a, b in zip(native, shader):
        for row in (a, b):
            if not (row.get('opaqueSceneCapture') is True and
                    row.get('nereidCaptureOptEligible') is True and
                    row.get('nereidCaptureOptMode') == 'force-on' and
                    row.get('nereidCaptureOnlyDiagnostic') is False):
                return False
            if any(type(row.get(k)) is not int or row[k] <= 0
                   for k in ('nereidCaptureWidth', 'nereidCaptureHeight', 'nereidTranslucentDrawn')):
                return False
            if type(row.get('nereidCaptureRejectedDemandRanges')) is not int or row['nereidCaptureRejectedDemandRanges'] != 0:
                return False
        if not (a.get('nereidCaptureTransferAttempted') is True and
                a.get('nereidCaptureNativeCopied') is True and
                a.get('nereidCaptureShaderRestored') is False and
                b.get('nereidCaptureTransferAttempted') is False and
                b.get('nereidCaptureNativeCopied') is False and
                b.get('nereidCaptureShaderRestored') is True):
            return False
        for key in ('nereidCaptureWidth', 'nereidCaptureHeight', 'nereidTranslucentDrawn',
                    'nereidTranslucentCulled', 'nereidTranslucentEncodedTriangles'):
            if type(a.get(key)) is not int or type(b.get(key)) is not int or a[key] != b[key]:
                return False
    return True


def self_test_capture_transfer():
    def row(native):
        return dict(opaqueSceneCapture=True, nereidCaptureOptEligible=True,
                    nereidCaptureOptMode='force-on', nereidCaptureOnlyDiagnostic=False,
                    nereidCaptureWidth=960, nereidCaptureHeight=540,
                    nereidCaptureTransferAttempted=native, nereidCaptureNativeCopied=native,
                    nereidCaptureShaderRestored=not native, nereidCaptureRejectedDemandRanges=0,
                    nereidTranslucentDrawn=15, nereidTranslucentCulled=8,
                    nereidTranslucentEncodedTriangles=2000)
    a, b = row(True), row(False)
    assert validate_capture_transfer([a], [b])
    assert not validate_capture_transfer([], [])
    for k, v in [('nereidCaptureNativeCopied', False), ('nereidCaptureTransferAttempted', False),
                 ('nereidCaptureShaderRestored', True), ('nereidCaptureOptEligible', False),
                 ('nereidCaptureWidth', 480), ('nereidCaptureRejectedDemandRanges', 1),
                 ('nereidTranslucentDrawn', 14), ('nereidCaptureOptMode', 'auto'),
                 ('nereidTranslucentEncodedTriangles', 1999)]:
        assert not validate_capture_transfer([dict(a, **{k:v})], [b])
    assert not validate_capture_transfer([a], [a])
    print('PASS capture-transfer counter validation (synthetic data)')


def validate_capture_demand(enabled, disabled):
    if not enabled or len(enabled) != len(disabled):
        return False
    for a, b in zip(enabled, disabled):
        for row in (a, b):
            if not (row.get('nereidCaptureOptMode') == 'force-on' and
                    row.get('nereidCaptureOptEligible') is True and
                    row.get('nereidCaptureOnlyDiagnostic') is False and
                    row.get('nereidCaptureTransferAttempted') is False and
                    row.get('nereidCaptureNativeCopied') is False):
                return False
            if type(row.get('nereidTranslucentDrawn')) is not int or row['nereidTranslucentDrawn'] != 0:
                return False
            if type(row.get('nereidTranslucentCulled')) is not int or row['nereidTranslucentCulled'] <= 0:
                return False
            if type(row.get('nereidCaptureRejectedDemandRanges')) is not int:
                return False
        if not (a.get('opaqueSceneCapture') is False and
                a.get('nereidCaptureShaderRestored') is False and
                b.get('opaqueSceneCapture') is True and
                b.get('nereidCaptureShaderRestored') is True and
                a['nereidTranslucentCulled'] == b['nereidTranslucentCulled'] and
                0 < a['nereidCaptureRejectedDemandRanges'] <= a['nereidTranslucentCulled'] and
                b['nereidCaptureRejectedDemandRanges'] == 0):
            return False
    return True


def self_test_capture_demand():
    def row(enabled):
        return dict(nereidCaptureOptMode='force-on', nereidCaptureOptEligible=True,
                    nereidCaptureOnlyDiagnostic=False, nereidCaptureTransferAttempted=False,
                    nereidCaptureNativeCopied=False, nereidTranslucentDrawn=0,
                    nereidTranslucentCulled=44, nereidCaptureRejectedDemandRanges=44 if enabled else 0,
                    opaqueSceneCapture=not enabled, nereidCaptureShaderRestored=not enabled)
    a, b = row(True), row(False)
    assert validate_capture_demand([a], [b])
    assert not validate_capture_demand([], [])
    for k, v in [('opaqueSceneCapture', True), ('nereidCaptureRejectedDemandRanges', 0),
                 ('nereidCaptureRejectedDemandRanges', 45), ('nereidTranslucentDrawn', 1),
                 ('nereidTranslucentCulled', 43), ('nereidCaptureShaderRestored', True),
                 ('nereidCaptureTransferAttempted', True), ('nereidCaptureOptEligible', False)]:
        assert not validate_capture_demand([dict(a, **{k:v})], [b])
    assert not validate_capture_demand([a], [a])
    print('PASS capture-demand counter validation (synthetic data)')


def capture_timing_metrics(frames):
    """Missing/zero/disjoint values invalidate the entire GPU sample set."""
    def distribution(key):
        values = [f.get(key) for f in frames]
        if not values or not all(type(v) in (float, int) and math.isfinite(v) and v > 0 for v in values):
            return None
        values.sort()
        return dict(samples=len(values), p50Ms=statistics.median(values),
                    p90Ms=values[math.ceil(.9*len(values))-1])
    cpu, gpu = distribution('cpuFrameMs'), distribution('gpuMs')
    return dict(cpuFrameMs=cpu['p50Ms'] if cpu else None,
                gpuFrameMs=gpu['p50Ms'] if gpu else None,
                cpuDistribution=cpu, gpuDistribution=gpu,
                cpuSections=cpu_section_medians(frames),
                drawCalls=[f['drawCalls'] for f in frames])


def capture_profile_pair(native, shader):
    # Compare identical executable, driver, rendering profile, presentation,
    # and query semantics. A null sample is never replaced with CPU time.
    keys = ('revision', 'build', 'binaryArchitecture', 'device', 'profile',
            'gpuTimer', 'presentation', 'samplesPerCamera', 'warmupPerCamera')
    if not all(k in native and k in shader and native[k] == shader[k] and native[k] not in (None, '') for k in keys):
        return None
    if not str(native['device']).startswith('GLES3 ') or 'EXT_disjoint_timer_query' not in native['gpuTimer']:
        return None
    if native.get('gpuTimingSupported') is not True or shader.get('gpuTimingSupported') is not True:
        return None
    a, b = (capture_timing_metrics(r['frames']) for r in (native, shader))
    if not a['gpuDistribution'] or not b['gpuDistribution'] or not a['cpuDistribution'] or not b['cpuDistribution']:
        return None
    if a['gpuDistribution']['samples'] != b['gpuDistribution']['samples']:
        return None
    return dict(identity={k:native[k] for k in keys},
                native=a, shader=b,
                gpuP50SavedMs=b['gpuFrameMs']-a['gpuFrameMs'],
                gpuP50SavedPercent=100*(1-a['gpuFrameMs']/b['gpuFrameMs']),
                gpuP90SavedMs=b['gpuDistribution']['p90Ms']-a['gpuDistribution']['p90Ms'])


def self_test_capture_profile():
    common=dict(revision='test', build='Release', binaryArchitecture='arm64', device='GLES3 test / ES 3.2',
                profile='low', gpuTimer='EXT_disjoint_timer_query', presentation='offscreen',
                samplesPerCamera=3, warmupPerCamera=10, gpuTimingSupported=True)
    def report(gpu):
        return dict(common, frames=[dict(cpuFrameMs=3., gpuMs=v, drawCalls=5) for v in gpu])
    a,b=report([1.,2.,3.]),report([3.,4.,5.])
    p=capture_profile_pair(a,b)
    assert p['gpuP50SavedMs']==2 and p['gpuP50SavedPercent']==50 and p['gpuP90SavedMs']==2
    for bad in (None,0.,-1.,True,float('nan'),float('inf')):
        assert capture_profile_pair(report([1.,bad,3.]),b) is None
    for key in ('revision','device','gpuTimer','presentation','profile'):
        assert capture_profile_pair(dict(a, **{key:'other'}),b) is None
    assert capture_profile_pair(dict(a,gpuTimingSupported=False),b) is None
    assert capture_profile_pair(a,report([3.,4.])) is None
    print('PASS capture profile metrics (synthetic data)')


def main():
    if sys.argv[1:] == ['--self-test']:
        self_test_cpu_sections()
        self_test_capture_control()
        self_test_range_culling()
        self_test_range_batching()
        self_test_capture_transfer()
        self_test_capture_demand()
        self_test_capture_profile()
        return
    args = sys.argv[1:]
    capture_control = '--capture-control' in args
    range_ab = '--range-culling-ab' in args
    batch_ab = '--range-batching-ab' in args
    transfer_profile = '--capture-transfer-profile' in args
    transfer_ab = '--capture-transfer-ab' in args or transfer_profile
    demand_ab = '--capture-demand-ab' in args
    args = [a for a in args if a not in ('--capture-control', '--range-culling-ab', '--range-batching-ab', '--capture-transfer-ab', '--capture-transfer-profile', '--capture-demand-ab')]
    if len(args) not in (2, 3):
        raise SystemExit(__doc__)
    binary, out = Path(args[0]).resolve(), Path(args[1]).resolve()
    runs = int(args[2]) if len(args) > 2 else 3
    if runs < 1:
        raise SystemExit('runs must be positive')
    if transfer_profile and runs < 3:
        raise SystemExit('capture transfer profiling requires at least three paired runs')
    out.mkdir(parents=True, exist_ok=True)
    # Small island behind the start position: the bench needs a model.
    v = [OX-1500, 1, OZ-30, OX-1440, 1, OZ-30, OX-1440, 1, OZ+30, OX-1500, 1, OZ+30]
    raw = struct.pack('<12f', *v)+struct.pack('<6H', 0, 2, 1, 0, 3, 2)
    gltf = {'asset': {'version': '2.0'}, 'scene': 0, 'scenes': [{'nodes': [0]}], 'nodes': [{'mesh': 0}],
            'meshes': [{'primitives': [{'attributes': {'POSITION': 0}, 'indices': 1}]}],
            'buffers': [{'byteLength': len(raw), 'uri': 'data:application/octet-stream;base64,'+base64.b64encode(raw).decode()}],
            'bufferViews': [{'buffer': 0, 'byteLength': 48}, {'buffer': 0, 'byteOffset': 48, 'byteLength': 12}],
            'accessors': [{'bufferView': 0, 'componentType': 5126, 'count': 4, 'type': 'VEC3',
                           'min': [OX-1500, 1, OZ-30], 'max': [OX-1440, 1, OZ+30]},
                          {'bufferView': 1, 'componentType': 5123, 'count': 6, 'type': 'SCALAR'}]}
    (out/'island.gltf').write_text(json.dumps(gltf))
    edge = math.floor((OX+71.5)/256)*256-0.5  # 2815.5: 0.5 m before a legacy 256 m cell switch
    cameras = [
        {'name': 'low-cell-edge', 'eye': [edge, 6, OZ], 'target': [edge+400, 2, OZ], 'fovYDegrees': 60},
        {'name': 'high', 'eye': [OX, 400, OZ], 'target': [OX+2500, 0, OZ+300], 'fovYDegrees': 60},
        {'name': 'grazing-far', 'eye': [OX, 30, OZ], 'target': [OX+5000, 0, OZ-900], 'fovYDegrees': 60},
    ]
    style = {'deepColor': [0.02, 0.16, 0.24], 'absorption': 0.35, 'depthTint': 0.8, 'opacity': 0.9}
    base = {'model': str(out/'island.gltf'), 'width': 960, 'height': 540, 'near': .2, 'far': 12000,
            'cameras': cameras, 'sunDirection': [-.5, .7, -.4], 'sunColor': [1, 1, 1], 'sunIntensity': 1,
            'skyColor': [.55, .65, .8], 'groundColor': [.1, .1, .1], 'fogDensity': 0, 'clearColor': [.55, .65, .8]}
    sea = {'id': 1, 'kind': 'ocean', 'shape': 'infinite', 'surfaceY': 0, 'bottomY': -200, 'style': style}
    variants = {
        'nowater': None,
        'patch256': dict(sea),
        'patch6000-tiled': dict(sea, oceanPatchRadius=6000, rippleTileGrid=8, lod='near'),
        'rings6000': dict(sea, oceanLod='rings', oceanPatchRadius=6000, oceanInnerCell=4, oceanInnerCells=16,
                          lod='medium', rippleTileGrid=4),
    }

    def render(name, surface, cam, eye=None, samples=30, model=None, capture_only=False, no_culling=False, no_batching=False, transfer=None, demand=None):
        scene = json.loads(json.dumps(base))
        if model is not None:
            scene['model'] = str(model)
        if surface is not None:
            scene['nereidWater'] = {'surfaces': [surface]}
        if eye is not None:
            scene['cameras'][cam]['eye'] = eye[0]
            scene['cameras'][cam]['target'] = eye[1]
        (out/(name+'.scene.json')).write_text(json.dumps(scene))
        env = dict(os.environ); env.pop('AIVERSE_NEREID_DIAGNOSTIC', None); env.pop('AIVERSE_BENCH_QUICK', None)
        # Isolate this fixture from any external LOD experiment or prior
        # capture policy. Only the transfer-specific runs force it on.
        assert transfer is None or demand is None
        env['AIVERSE_NEREID_CAPTURE_OPT'] = '1' if transfer is not None or demand is not None else '0'
        env['AIVERSE_NEREID_WAVE_LOD'] = '0'
        env['AIVERSE_NEREID_OPTICS_LOD'] = '0'
        if transfer is not None:
            env['AIVERSE_GLES_GPU_TIMING'] = '1' if transfer_profile else '0'
        with (out/(name+'.log')).open('w') as log:
            rc = subprocess.run([str(binary), '--scene', str(out/(name+'.scene.json')), '--output', str(out/(name+'.json')),
                                 '--capture', str(out/(name+'.ppm')), '--warmup', '10', '--samples', str(samples),
                                 '--camera', str(cam), '--freeze-time', '0', '--profile', 'low'] +
                                (['--nereid-capture-only'] if capture_only else []) +
                                (['--nereid-no-range-culling'] if no_culling else []) +
                                (['--nereid-no-range-batching'] if no_batching else []) +
                                (['--nereid-no-capture-demand-culling'] if transfer is not None or demand is False else []) +
                                (['--nereid-no-native-capture-transfer'] if transfer is False or demand is not None else []),
                                env=env, stdout=log, stderr=subprocess.STDOUT, timeout=300).returncode
        rep = json.loads((out/(name+'.json')).read_text())
        text = (out/(name+'.log')).read_text()
        assert rc == 0 and rep.get('complete') and not rep.get('error'), (name, rep.get('error'))
        assert 'GL frame error' not in text and all(int(x) == 0 for x in re.findall(r'pipelineFailures=(\d+)', text)), name
        return rep, ppm(out/(name+'.ppm'))

    results = {}
    images = {}
    controls = {}
    range_comparisons = {}
    batch_comparisons = {}
    transfer_comparisons = {}
    demand_comparisons = []
    for ci, cam in enumerate(cameras):
        for vn, surf in variants.items():
            rows = []
            for run in range(runs):
                rep, img = render(f'{vn}-{cam["name"]}-r{run}', surf, ci)
                frames = [f for f in rep['frames'] if f['camera'] == cam['name']] or rep['frames']
                rows.append({'cpuFrameMs': statistics.median(f['cpuFrameMs'] for f in frames),
                             'gpuMs': statistics.median([f['gpuMs'] for f in frames if isinstance(f.get('gpuMs'), (int, float))] or [float('nan')]),
                             'drawCalls': frames[-1]['drawCalls'],
                             'waterDraws': frames[-1].get('nereidWaterDraws', 0),
                             'waterTriangles': frames[-1].get('nereidWaterTriangles', 0),
                             'cpuSections': cpu_section_medians(frames)})
                images[vn, ci] = img
            results.setdefault(cam['name'], {})[vn] = {
                'waterTriangles': rows[-1]['waterTriangles'], 'waterDraws': rows[-1]['waterDraws'],
                'drawCalls': rows[-1]['drawCalls'],
                'cpuSectionsPerRun': [r['cpuSections'] for r in rows],
                'cpuFrameMsMedianPerRun': [round(r['cpuFrameMs'], 3) for r in rows],
                'gpuMsMedianPerRun': [None if math.isnan(r['gpuMs']) else round(r['gpuMs'], 3) for r in rows]}
            print(cam['name'], vn, results[cam['name']][vn], flush=True)
        h = images['nowater', ci][1]
        # Region the authored 6 km radius must cover (rows below the 5.5 km
        # point), and the whole band down from the true horizon (informative:
        # any finite ocean leaves a sliver below the horizon from altitude).
        inside = horizon_row(cam, h, 5500)+1
        horizon = horizon_row(cam, h)+3
        for vn in variants:
            if vn != 'nowater':
                results[cam['name']][vn]['oceanCoverageWithinRadius'] = round(coverage(images[vn, ci], images['nowater', ci], inside), 4)
                results[cam['name']][vn]['oceanCoverageToHorizon'] = round(coverage(images[vn, ci], images['nowater', ci], horizon), 4)
        print(cam['name'], 'coverage', {vn: (results[cam['name']][vn].get('oceanCoverageWithinRadius'), results[cam['name']][vn].get('oceanCoverageToHorizon')) for vn in variants}, flush=True)
    if capture_control:
        # Repeat independent launches, using the identical ring scene for the
        # capture-only and wet case. Keep this experiment outside visual verdicts.
        for ci, cam in enumerate(cameras):
            comparisons = []
            for run in range(runs):
                cases = [('dry', None, False), ('capture', variants['rings6000'], True),
                         ('wet', variants['rings6000'], False)]
                # Rotate order across runs to reduce systematic warm/thermal bias.
                cases = cases[run % 3:] + cases[:run % 3]
                frames, metrics = {}, {}
                for name, surface, only in cases:
                    rep, img = render(f'control-{cam["name"]}-{run}-{name}', surface, ci, capture_only=only)
                    frames[name] = rep['frames']
                    assert len(frames[name]) == 30 and all(f['camera'] == cam['name'] for f in frames[name]), name
                    gpu = [f.get('gpuMs') for f in frames[name]]
                    metrics[name] = dict(cpuFrameMs=statistics.median(f['cpuFrameMs'] for f in frames[name]),
                        gpuFrameMs=statistics.median(gpu) if all(type(v) in (float, int) and math.isfinite(v) and v >= 0 for v in gpu) else None,
                        cpuSections=cpu_section_medians(frames[name]))
                assert validate_capture_control(frames['dry'], frames['capture'], frames['wet']), (cam['name'], run)
                # Full-frame deltas are indicative, not per-pass GPU timestamps.
                comparisons.append(metrics)
            controls[cam['name']] = comparisons
        print('CAPTURE CONTROL (whole-frame timings; not exact GPU pass cost)', controls, flush=True)
    if range_ab:
        reduced = False
        for ci, cam in enumerate(cameras):
            pairs = []
            for run in range(runs):
                rows, captures = {}, {}
                # Alternate order to limit warm-up/thermal bias.
                for enabled in ([True, False] if run % 2 == 0 else [False, True]):
                    label = 'on' if enabled else 'off'
                    rep, captures[label] = render(f'range-{cam["name"]}-{run}-{label}',
                        variants['rings6000'], ci, no_culling=not enabled)
                    rows[label] = rep['frames']
                    assert len(rows[label]) == 30 and all(f['camera'] == cam['name'] for f in rows[label])
                assert validate_range_culling(rows['on'], rows['off']), (cam['name'], run)
                assert captures['on'] == captures['off'], ('range culling changed fixed-time pixels', cam['name'], run)
                reduced |= any(f['nereidTranslucentCulled'] > 0 for f in rows['on'])
                def metrics(frames):
                    return dict(drawn=[f['nereidTranslucentDrawn'] for f in frames],
                                culled=[f['nereidTranslucentCulled'] for f in frames],
                                cpuFrameMs=statistics.median(f['cpuFrameMs'] for f in frames),
                                gpuFrameMs=statistics.median(f['gpuMs'] for f in frames)
                                    if all(type(f.get('gpuMs')) in (int, float) and
                                           math.isfinite(f['gpuMs']) and f['gpuMs'] >= 0 for f in frames) else None)
                pairs.append(dict(enabled=metrics(rows['on']), disabled=metrics(rows['off']), pixelExact=True))
            range_comparisons[cam['name']] = pairs
        assert reduced, 'no existing ocean range rejected in the three-camera A/B fixture'
        print('RANGE CULLING A/B (fixed-time pixels equal)', range_comparisons, flush=True)
    if batch_ab:
        reduced = False
        for ci, cam in enumerate(cameras):
            pairs = []
            for run in range(runs):
                rows, captures = {}, {}
                for enabled in ([True, False] if run % 2 == 0 else [False, True]):
                    label = 'on' if enabled else 'off'
                    rep, captures[label] = render(f'batch-{cam["name"]}-{run}-{label}',
                        variants['rings6000'], ci, no_batching=not enabled)
                    rows[label] = rep['frames']
                    assert len(rows[label]) == 30 and all(f['camera'] == cam['name'] for f in rows[label])
                assert validate_range_batching(rows['on'], rows['off']), (cam['name'], run)
                assert captures['on'] == captures['off'], ('batching changed fixed-time pixels', cam['name'], run)
                reduced |= any(a['nereidTranslucentEncodedDraws'] < b['nereidTranslucentEncodedDraws']
                               for a, b in zip(rows['on'], rows['off']))
                def metrics(frames):
                    return dict(sourceRanges=[f['nereidTranslucentDrawn'] for f in frames],
                                encodedDraws=[f['nereidTranslucentEncodedDraws'] for f in frames],
                                encodedTriangles=[f['nereidTranslucentEncodedTriangles'] for f in frames],
                                cpuFrameMs=statistics.median(f['cpuFrameMs'] for f in frames),
                                gpuFrameMs=statistics.median(f['gpuMs'] for f in frames)
                                    if all(type(f.get('gpuMs')) in (int,float) and
                                           math.isfinite(f['gpuMs']) and f['gpuMs'] >= 0 for f in frames) else None)
                pairs.append(dict(enabled=metrics(rows['on']), disabled=metrics(rows['off']), pixelExact=True))
            batch_comparisons[cam['name']] = pairs
        assert reduced, 'no adjacent visible ranges coalesced in the three-camera A/B fixture'
        print('RANGE BATCHING A/B (fixed-time pixels equal)', batch_comparisons, flush=True)
    if transfer_ab:
        for ci, cam in enumerate(cameras):
            pairs = []
            for run in range(runs):
                rows, captures, reports = {}, {}, {}
                for native in ([True, False] if run % 2 == 0 else [False, True]):
                    label = 'native' if native else 'shader'
                    rep, captures[label] = render(f'transfer-{cam["name"]}-{run}-{label}',
                        variants['rings6000'], ci, transfer=native)
                    reports[label] = rep
                    rows[label] = rep['frames']
                    assert len(rows[label]) == 30 and all(f['camera'] == cam['name'] for f in rows[label])
                assert validate_capture_transfer(rows['native'], rows['shader']), ('native transfer unsupported, fell back, or changed geometry', cam['name'], run)
                # Full-frame equality is an acceptance gate, not presumed
                # from same-format attachment copy semantics.
                delta = mean_diff(captures['native'], captures['shader'])
                assert captures['native'] == captures['shader'], ('native transfer changed fixed-time pixels', cam['name'], run, delta)
                profile = capture_profile_pair(reports['native'], reports['shader'])
                if transfer_profile:
                    assert profile is not None, ('missing, disjoint or incomparable GLES GPU timing', cam['name'], run)
                pairs.append(dict(native=capture_timing_metrics(rows['native']),
                                  shader=capture_timing_metrics(rows['shader']),
                                  profile=profile, pixelExact=True))
            transfer_comparisons[cam['name']] = pairs
        print('CAPTURE TRANSFER A/B (fixed-time pixels equal)', transfer_comparisons, flush=True)
        if transfer_profile:
            for camera, pairs in transfer_comparisons.items():
                values = [p['profile']['gpuP50SavedPercent'] for p in pairs]
                print('GPU PROFILE', camera, 'paired median saving %', statistics.median(values),
                      'range', min(values), max(values), 'whole render interval, not copy-only', flush=True)
    if demand_ab:
        # Tilt upward > the half-FOV: the entire flat ocean is outside view,
        # but its resident packets still exist for independent LENS replay.
        eye = ([OX, 400, OZ], [OX+100, 1000, OZ])
        for run in range(runs):
            rows, captures = {}, {}
            for enabled in ([True, False] if run % 2 == 0 else [False, True]):
                label = 'on' if enabled else 'off'
                rep, captures[label] = render(f'demand-sky-{run}-{label}', variants['rings6000'], 1,
                                             eye=eye, demand=enabled)
                rows[label] = rep['frames']
                assert len(rows[label]) == 30 and all(f['camera'] == cameras[1]['name'] for f in rows[label])
            assert validate_capture_demand(rows['on'], rows['off']), ('invisible capture demand not isolated', run)
            assert captures['on'] == captures['off'], ('demand culling changed fixed-time pixels', run)
            demand_comparisons.append(dict(
                enabledCpuMs=statistics.median(f['cpuFrameMs'] for f in rows['on']),
                disabledCpuMs=statistics.median(f['cpuFrameMs'] for f in rows['off']),
                rejectedRanges=[f['nereidCaptureRejectedDemandRanges'] for f in rows['on']],
                pixelExact=True))
        print('CAPTURE DEMAND A/B (fixed-time pixels equal)', demand_comparisons, flush=True)
    # Ring rebuild popping: move the camera 0.4 m across a 32 m snap boundary vs
    # 0.4 m inside one cell; the crossing must not change the image more.
    step = 32.0
    x0 = math.floor((OX+40)/step)*step
    pops = {}
    for label, a, b in [('inside', x0-12.2, x0-11.8), ('crossing', x0-0.2, x0+0.2)]:
        imgs = []
        for i, x in enumerate([a, b]):
            _, img = render(f'pop-{label}-{i}', variants['rings6000'], 0, ([x, 6, OZ], [x+400, 2, OZ]), samples=30)
            imgs.append(img)
        pops[label] = round(mean_diff(imgs[0], imgs[1]), 4)
    print('ring rebuild image change', pops, flush=True)
    low, ring = results['low-cell-edge'], results['low-cell-edge']['rings6000']
    markers = out/'markers.gltf'
    write_markers(markers, gltf, x0)
    views, submerged = {}, {}
    for name, height, dx in [('dry', -4, 0), ('above', 2, 0), ('near', -.35, 0), ('deep', -4, 0),
                             ('below', -205, 0), ('left', -4, -.2), ('right', -4, .2)]:
        x = x0 + dx
        eye = ([x, height, OZ], [x+16, height+5, OZ])
        surface = None if name == 'dry' else variants['rings6000']
        report, img = render('marker-'+name, surface, 0, eye, model=markers)
        views[name] = img
        submerged[name] = dict(active=report['cameraUnderwater'], blend=report['underwaterBlend'],
                               redContrast=round(statistics.pstdev(img[2][::30]), 4))
    submerged['crossingDelta'] = round(mean_diff(views['left'], views['right']), 4)
    submerged['dryDelta'] = round(mean_diff(views['deep'], views['dry']), 4)
    print('submerged views', submerged, flush=True)
    verdict = {
        'outsideWaterClear': all(submerged[k]['active'] is False and submerged[k]['blend'] == 0
                                 for k in ('above', 'dry', 'below')),
        'submergedVolumeActive': all(submerged[k]['active'] is True and 0 < submerged[k]['blend'] <= 1
                                      for k in ('deep', 'near', 'left', 'right')),
        'markersAttenuated': submerged['dryDelta'] > 10 and
                             0.5 < submerged['deep']['redContrast'] < submerged['near']['redContrast'],
        'submergedRebuildNoPop': submerged['crossingDelta'] < 1.0,
        'ringsCoverAllCameras': all(results[c['name']]['rings6000']['oceanCoverageWithinRadius'] >= 0.99 for c in cameras),
        'ringTrianglesBounded': all(results[c['name']]['rings6000']['waterTriangles'] < 20000 for c in cameras),
        'ringRebuildNoPop': pops['crossing'] <= pops['inside']*1.5+0.5,
    }
    # Telemetry is informational, separate from the established visual gate.
    # A missing metric in an older executable cannot be counted as a speedup.
    telemetry = {}
    for cam in cameras:
        for vn in ('nowater', 'rings6000'):
            rows = results[cam['name']][vn]['cpuSectionsPerRun']
            telemetry[cam['name'] + '/' + vn] = [
                dict(samples=r['frameCount'], captureFrames=r['opaqueSceneCaptureFrames'],
                     captureBeginCpuMs=r['cpuCaptureBeginMs'], captureReplayCpuMs=r['cpuCaptureReplayMs'],
                     captureRestoreCpuMs=r['cpuCaptureRestoreMs'],
                     transparentMeshesCpuMs=r['cpuTransparentMeshesMs']) for r in rows]
    print('CPU encoding attribution (not GPU time)', telemetry, flush=True)
    (out/'ocean-lod-results.json').write_text(json.dumps({'binary': binary.name, 'submerged': submerged, 'runs': runs, 'cameras': cameras,
        'cpuEncodingAttribution': telemetry, 'captureControl': controls, 'rangeCullingAB': range_comparisons, 'rangeBatchingAB': batch_comparisons, 'captureTransferAB': transfer_comparisons, 'captureDemandAB': demand_comparisons,
        'results': results, 'ringRebuildImageChange': pops, 'verdict': verdict}, indent=2))
    assert all(verdict.values()), verdict
    print('PASS', verdict)


if __name__ == '__main__':
    main()
