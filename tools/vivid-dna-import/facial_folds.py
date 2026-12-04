"""Expression relief on the pinned hm08 face. Bind coordinates are decimetres."""
import numpy as np


def _ramp(t):
    t = np.clip(t, 0., 1.)
    return t*t*(3-2*t)


def _fields(bind):
    x, y, z = bind.T
    x = abs(x)
    # Sweep from the nasal wing around the outer lip corner. Restrict the
    # profile to the front surface and feather both ends before the lip seam.
    t = (6.94-y)/.39
    distance = x-(.168+.238*t-.067*t*t)
    cover = _ramp(t/.24)*_ramp((1-t)/.32)*_ramp((z-1.25)/.12)
    fold = cover*(.00060*np.exp(-((distance-.047)/.046)**2)
                  -.00135*np.exp(-(distance/.030)**2))
    # Lower orbital arc and short lateral crease, clear of the wet lid rim.
    arc = y-(7.169+1.55*(x-.316)**2)
    cover = _ramp((x-.134)/.10)*_ramp((.51-x)/.13)*_ramp((z-1.20)/.12)
    lid = cover*(.00039*np.exp(-((arc-.033)/.030)**2)
                 -.00056*np.exp(-(arc/.021)**2))
    tail = y-(7.305-.42*(x-.448))
    fade = _ramp((x-.426)/.065)*_ramp((.63-x)/.12)*_ramp((z-1.10)/.14)
    lid -= fade*.00042*np.exp(-(tail/.017)**2)
    return np.stack((fold,lid),axis=1)


def _split(triangles, edges):
    # Each shared edge has exactly one midpoint per UV island. The cases
    # with one or two marked edges stitch the boundary without T junctions.
    result = []
    for a,b,c in triangles:
        ab,bc,ca = (edges.get((min(i,j),max(i,j))) for i,j in ((a,b),(b,c),(c,a)))
        count = sum(i is not None for i in (ab,bc,ca))
        if not count:
            result.append((a,b,c))
        elif count == 3:
            result.extend(((a,ab,ca),(ab,b,bc),(ca,bc,c),(ab,bc,ca)))
        else:
            while ab is None or (count==2 and bc is None):
                a,b,c = b,c,a
                ab,bc,ca = bc,ca,ab
            if count == 1:
                result.extend(((a,ab,c),(ab,b,c)))
            else:
                result.extend(((ab,b,bc),(a,ab,c),(ab,bc,c)))
    return np.asarray(result)


def contour(points, normals, uv, faces, bind, weights=None):
    """Cubic PN edge midpoints, shared by incident triangles for every morph."""
    edges = np.unique(np.sort(faces[:,[[0,1],[1,2],[2,0]]].reshape(-1,2),axis=1),axis=0)
    a,b = edges.T
    # Leave the cut and the shared neck ring untouched. The dense eyelid
    # and lip seams already have short edges and must close as authored.
    length = np.linalg.norm(bind[a]-bind[b],axis=1)
    selected = edges[(np.minimum(bind[a,1],bind[b,1])>6.18)&(length>.023)]
    a,b = selected.T
    faces = _split(faces,{tuple(pair):len(bind)+i for i,pair in enumerate(selected)})
    def extend(values):
        return np.concatenate((values,(values[...,a,:]+values[...,b,:])*.5),axis=-2)
    # Project both cubic controls onto their endpoint tangent planes.
    # Reduce curvature across hard creases. Use common endpoint normals on
    # UV splits so both copies of an edge describe the same surface.
    chord = points[:,b]-points[:,a]
    na,nb = normals[:,a],normals[:,b]
    dot = lambda u,v: (u*v).sum(axis=2,keepdims=True)
    lift = (nb*dot(chord,nb)-na*dot(chord,na))*.125
    lift *= _ramp((dot(na,nb)-.45)/.45)
    points = extend(points)
    points[:,len(bind):] += lift
    normals = extend(normals)
    added = normals[:,len(bind):]
    added /= np.maximum(np.linalg.norm(added,axis=2,keepdims=True),1e-12)
    return points,normals,extend(uv),faces,None if weights is None else extend(weights)


def refine(points, normals, uv, faces, bind, weights, channels):
    """Interpolate every shape before adding relief to three bilateral poses."""
    for _ in range(2):
        edges = np.unique(np.sort(faces[:,[[0,1],[1,2],[2,0]]].reshape(-1,2),axis=1),axis=0)
        a,b = edges.T
        center = (bind[a]+bind[b])*.5
        x,y,z = center.T
        x = abs(x)
        t = (6.94-y)/.39
        cheek = (abs(x-(.168+.238*t-.067*t*t))<.107)&(y>6.53)&(y<6.96)&(z>1.235)
        eye = (x>.12)&(x<.65)&(y>7.10)&(y<7.36)&(z>1.09)
        selected = edges[(cheek|eye)&(np.linalg.norm(bind[a]-bind[b],axis=1)>.018)]
        a,b = selected.T
        faces = _split(faces,{tuple(pair):len(bind)+i for i,pair in enumerate(selected)})
        def extend(v):
            return np.concatenate((v,(v[...,a,:]+v[...,b,:])*.5),axis=-2)
        bind,weights,uv,points,normals = map(extend,(bind,weights,uv,points,normals))
        added = normals[:,len(bind)-len(selected):]
        added /= np.maximum(np.linalg.norm(added,axis=2,keepdims=True),1e-12)

    front = _ramp((normals[0,:,2]-.25)/.5)
    height = _fields(bind)*front[:,None]
    # Convert metre displacement per decimetre to a dimensionless slope.
    slope = np.stack([(_fields(bind+s)-_fields(bind-s))/.0002 for s in np.eye(3)*.001],axis=2)
    relief = {}
    for side,sign in (("Left",1),("Right",-1)):
        mask = bind[:,0]*sign>0
        for key,profile,gain in (("mouthSmile",0,1.),("cheekSquint",1,1.),("eyeSquint",1,.45)):
            i = channels.index(key+side)
            active = mask & (abs(height[:,profile])>1e-9)
            n = normals[i,active]
            relief[i] = np.zeros_like(points[0])
            relief[i][active] = n*(gain*height[active,profile,None])
            g = gain*slope[active,profile]*front[active,None]
            tilted = n-(g-n*(g*n).sum(axis=1,keepdims=True))
            normals[i,active] = tilted/np.maximum(np.linalg.norm(tilted,axis=1,keepdims=True),1e-12)
    # A nearly closed lid can leave very little room for physical relief.
    # Limit displacement where the original expression is already compressed.
    # Keep the fine shading detail even where the crease must stay shallow.
    _limit_relief(points,faces,channels,relief)
    for i,offset in relief.items():
        points[i] += offset
    return contour(points,normals,uv,faces,bind,weights)


def _limit_relief(points,faces,channels,relief):
    def area(p):
        a,b,c = p[faces].transpose(1,0,2)
        return np.cross(b-a,c-a)

    affected = np.any(np.stack(list(relief.values())),axis=(0,2))
    faces = faces[affected[faces].any(axis=1)]
    indices = [i for i,key in enumerate(channels) if key.startswith("VIVID_ID_")]
    cases = []
    for smile,cheek,lid,upper,jaw in ((.75,.4,.2,0,0),(1,.7,.55,.3,.45),(0,0,1,0,0)):
        weights = {channels.index(key+side):weight for side in ("Left","Right")
                   for key,weight in (("mouthSmile",smile),("cheekSquint",cheek),
                                      ("eyeSquint",lid),("mouthUpperUp",upper))}
        weights[channels.index("jawOpen")] = jaw
        motion = sum((points[i]-points[0])*w for i,w in weights.items())
        offset = sum(relief[i]*weights[i] for i in relief)
        for i in indices:
            posed = points[i]+motion
            cases.append((posed,area(posed),offset))

    scale = np.ones((len(points[0]),1))
    for _ in range(16):
        bad = np.zeros(len(faces),dtype=bool)
        for posed,original,offset in cases:
            updated = area(posed+offset*scale)
            # Retain at least half of each signed projected area.
            bad |= (updated*original).sum(axis=1) < .5*(original*original).sum(axis=1)
        if not bad.any():
            for offset in relief.values():
                offset *= scale
            return
        scale[np.unique(faces[bad])] *= .5
    raise ValueError("Expression relief collapses a face triangle")
