"""Generate fitted VIVID hair cards in metres, with one topology for all morphs."""
import numpy as np

STYLES = ("bob", "short", "curls", "long", "waves")
PI = np.pi


def unit(v):
    return v / np.maximum(np.linalg.norm(v, axis=-1, keepdims=True), 1e-10)


def facial_fibres(folder, brows):
    """Rasterize tapered hairs on the pinned brow and eyelid attachment UVs."""
    from PIL import Image, ImageDraw

    # Coordinates below are in the original 512-unit UV frame. Supersample
    # the shaft and its tip before building the engine's texture mip chain.
    scale = 6
    t = np.linspace(0, 1, 17)
    def strand(x, y, width, opacity):
        dx, dy = np.gradient(x), np.gradient(y)
        r = width*.5*(1-.94*t**2)*(.54+.46*np.minimum(1,5*t))*scale/np.maximum(.001, np.hypot(dx,dy))
        a = np.column_stack((x*scale-dy*r, y*scale+dx*r))
        b = np.column_stack((x*scale+dy*r, y*scale-dx*r))
        pen.polygon([tuple(p) for p in np.vstack((a,b[::-1]))], fill=int(opacity))

    def save(name, colour):
        texture = Image.new("RGBA", (1024,1024), colour)
        texture.putalpha(mask.resize(texture.size, Image.Resampling.LANCZOS))
        texture.save(folder/name)

    # Centreline and half-height from the inner brow to the tail. The lower
    # island runs in reverse, with a different vertical offset for each mesh.
    profiles = {
        1: ([218,194,182,178,181,200,239],[28,24,18,15,14,10,4],137,375,1.16),
        7: ([256,244,242,243,242,243,251],[15,11,9,8,7,5,2],120,190,.93),
        9: ([253,221,206,207,211,227,250],[23,51,59,50,46,42,13],189,830,1.34),
    }
    for name, style in brows:
        centre, radius, offset, count, width = profiles[style]
        # Stable per identity across hairstyles, build order and actor/bust export.
        rng = np.random.default_rng(list(name.encode("ascii")))
        fullness = rng.uniform(.86,1.05)
        arch = rng.uniform(-.20,.20)
        sweep = rng.uniform(.85,1.13)
        mask = Image.new("L",(512*scale,)*2)
        pen = ImageDraw.Draw(mask)
        grid = np.linspace(24,484,len(centre))
        for side in range(2):
            ridge = np.array(centre)+radius*np.array([0,0,.45,1,.7,.2,0])*(arch+rng.uniform(-.05,.05))
            for i in range(count):
                # Sparse fine hairs escape the silhouette. The denser core
                # grows in two converging layers with a soft medial fan.
                stray = i%11 == 0
                root = rng.uniform(28,451)
                lift = np.exp(-((root-34)/79)**2)
                base = rng.uniform(-1.12,1.15) if stray else rng.uniform(-.88,.97)
                length = rng.uniform(43,92)*sweep*(1-.79*lift)
                # Vary the exit from the UV island. A fixed clamp stacks
                # hundreds of tips along the same straight line at the tail.
                end = rng.uniform(453,466 if style==1 else 482)
                x = root+min(length,end-root)*t
                h = np.interp(x,grid,radius)*fullness
                # Start medial hairs lower so the fan has irregular tips
                # instead of hitting a continuous upper boundary.
                base += lift*(.38-.42*base)
                tip = .58*base-.10-.72*lift+rng.normal(0,.26 if stray else .18)
                tip = np.clip(tip,-1.12 if stray else -.94,.96)
                bend = rng.uniform(.03,.16)
                y = np.interp(x,grid,ridge)+h*(base*(1-t)+tip*t-bend*np.sin(PI*t))
                if side:
                    x, y = 507-x, y+offset
                fade = np.interp(root,[28,55,375,451],[.46,1,1,.32])
                opacity = rng.uniform(78,161) if stray else rng.uniform(180,255)
                strand(x,y,width*rng.uniform(.65,1.28),opacity*fade)
        save(f"{name}-brow{style:03}.png",(62,42,30))

    # Keep the original lash sequence independent of brow count and order.
    rng = np.random.default_rng(377)
    rng.bit_generator.advance(2*7*(230+114+508))
    mask = Image.new("L",(512*scale,)*2)
    pen = ImageDraw.Draw(mask)
    for side in range(2):
        # Lash roots follow the two curved lid margins. Offset each root
        # independently to avoid repeated triangular fans at the lower lid.
        for lower in (False,True):
            count = 47 if lower else 83
            for i in range(count):
                s = (i+rng.uniform(.09,.91))/count
                if lower:
                    x0 = 206+226*s
                    y0 = np.interp(s,[0,.24,.54,.76,1],[300,319,332,322,283])
                    x0 += 16*side
                    y0 += 107*side
                    length = rng.uniform(20,49)*(.7+.3*np.sin(PI*s))
                    drift = 39*s-15+rng.uniform(-11,11)
                    width = rng.uniform(1.35,2.35)
                else:
                    x0 = 38+258*s
                    y0 = np.interp(s,[0,.2,.43,.62,.85,1],[103,98,82,90,126,159])+142*side
                    length = -rng.uniform(41,76)*(.59+.49*s)
                    drift = 59*s**2-7+rng.uniform(-10,10)
                    width = rng.uniform(2.4,4.25)
                x = x0+drift*t+rng.uniform(-8,3)*np.sin(PI*t)
                y = y0+length*t
                strand(x,y,width,rng.uniform(190,255))
    save("eyelashes01.png",(36,19,13))


def atlas(path):
    # The solid strip at the bottom covers the scalp. Four cards above it
    # contain independent, tapered filaments with small changes in direction.
    from PIL import Image
    rng = np.random.default_rng(710)
    y = np.linspace(0, 1, 960)[:, None]
    x = np.arange(256)[None, :]
    image = np.empty((1024, 1024, 4), np.uint8)
    image[:] = (57, 36, 26, 255)
    for i in range(4):
        density = np.zeros((960, 256))
        light = np.zeros_like(density)
        for _ in range(127):
            u = rng.uniform(-108, 108)
            wave = rng.uniform(0, 2*PI)
            center = 128 + u*(1-.22*y) + 6*np.sin(wave+6*y) + rng.uniform(-14,14)*y
            # Break up the silhouette while keeping enough density in the
            # centre for a stable mip chain. Stagger roots and individual tips.
            tip = rng.uniform(.59, 1.01)
            root = rng.uniform(-.12, .055)
            taper = np.clip((tip-y)*5,0,1)*np.clip((y-root)*14,0,1)
            width = rng.uniform(.83, 1.86)*taper*(1-.46*(abs(u)/108)**3)
            coverage = np.clip(width - abs(x-center), 0, 1)
            density += coverage
            light += coverage*rng.uniform(28, 155)*(.65+.35*np.minimum(1,4*y))
        brightness = light/np.maximum(density, .01)
        if i==1:
            # The inner layer carries volume behind fine silhouette strands.
            density = np.minimum(1,1.25*density)
        elif i<3:
            # A portrait lock spans only a handful of pixels. Individual
            # fibres merge in the mip chain, so also separate small groups
            # with longitudinal gaps wide enough to survive filtering.
            lane = (x + 9*np.sin(4*y+i) + 4*np.sin(8*y+i)) / (61+7*i)
            split = np.sin(PI*(lane+.19*i))**2
            envelope = np.clip((112-abs(x-128))/48,0,1)
            density = np.minimum(density,1)*(.10+.90*split**.48)*envelope
            brightness *= .78+.42*split
        image[:960, i*256:(i+1)*256] = np.stack(
            [brightness, brightness*.67, brightness*.45, 255*np.minimum(density, 1)], axis=-1)
    # The fourth tile belongs to short root cards. Begin below the mask
    # threshold and gain coverage gradually, so only the blend fringe draws
    # at the follicle. The other tiles keep the full body of the lock.
    # Root cards often project to only two or three pixels across. A
    # continuous core avoids isolated opaque samples between sparse strands.
    opacity = np.clip((y-.06)/.39,0,1)
    across = np.clip((.96-np.abs((x-128)/128))/.52,0,1)
    fiber = image[:960,768:,3].astype(float)/255
    core = across*np.clip((.95-y)/.34,0,1)
    density = (.75*core+.25*fiber)*opacity**1.45
    image[:960,768:,3] = np.rint(255*density).astype(np.uint8)
    image[:960,768:,:3] = np.maximum(image[:960,768:,:3],[62,42,31])
    # Reserve a padded ramp below the filaments for the two outer scalp rings.
    # Small coherent variations keep the edge from reading as a solid band.
    row = np.arange(64)[:,None]
    phase = 2*PI*np.arange(1024)[None,:]/1024
    # Keep a dense interior but vary follicle coverage across the outer rings.
    # The frequencies wrap at the nape and remain coherent through mip levels.
    boundary = (32+5*np.sin(43*phase)+4*np.sin(87*phase)
                +7*np.sin(193*phase+row*.08)+4*np.sin(311*phase-row*.13))
    pigment = 1+.22*np.sin(117*phase+row*.075)+.15*np.cos(59*phase-row*.04)
    image[960:,:,:3] = np.rint(pigment[...,None]*[67,43,32]).astype(np.uint8)
    # The blended pass reaches full opacity at alpha .42. Keep most
    # of the transition below that threshold, with narrow tilted streaks.
    streak = .5+.5*np.sin(373*phase+row*.32+2*np.sin(31*phase))
    fade = np.clip((54-row+.48*(boundary-32))/40,0,1)
    fade = fade**1.85 * (1-(1-fade)*.72*streak)
    image[960:,:,3] = np.rint(255*fade*fade*(3-2*fade)).astype(np.uint8)
    Image.fromarray(image).save(path)


def direction(a, p):
    a, p = np.broadcast_arrays(a, p)
    return np.stack([np.sin(a)*np.sin(p), np.cos(p), np.cos(a)*np.sin(p)], axis=-1)


def hairline(a):
    # Keep the temples above the ears, then drop towards the nape.
    angle = np.arccos(np.clip(np.cos(a), -1, 1))
    return np.interp(angle, [0,.25,.63,.88,1.08,1.25,1.62,2.1,2.6,PI],
                     [.96,.93,1.01,1.13,1.38,1.43,1.41,1.70,2.16,2.24]) + .014*np.sin(11*a)


class Scalp:
    def __init__(self, head, triangles):
        # Intersect the actual skin once. Carry barycentric coordinates across
        # the full identity set to prevent hair sliding during a blend.
        self.center = np.array([0., .009, -.066])
        self.scale = np.array([.076, .1, .094])
        t = (head[0, triangles]-self.center)/self.scale
        valid = (np.abs(np.linalg.det(t)) > 1e-8) & (t[:,:,1].max(axis=1)>-.88)
        inv = np.linalg.inv(t[valid])
        p, a = np.mgrid[0:2.5:41j, 0:2*PI:81j]
        coords = []
        for rays in direction(a,np.minimum(p,np.minimum(hairline(a)+.10,2.30))):
            w = rays @ inv
            sums = w.sum(axis=-1)
            distance = np.where((w.min(axis=-1)>-1e-6) & (sums>.65), -sums, np.inf)
            face = distance.argmin(axis=0)
            if not np.isfinite(distance.min(axis=0)).all():
                raise ValueError(f"Open scalp at row {len(coords)}, columns {np.where(~np.isfinite(distance.min(axis=0)))[0]}")
            weights = w[face, np.arange(len(rays))]
            weights /= weights.sum(axis=-1,keepdims=True)
            coords.append((head[:,triangles[valid][face]]*weights[None,:,:,None]).sum(axis=2))
        self.grid = np.stack(coords,axis=1)

    def sample(self, a, p):
        x = (a % (2*PI))*(80/(2*PI))
        y = np.clip(p*16, 0, 40)
        i, j = np.minimum(x.astype(int),79), np.minimum(y.astype(int),39)
        u, v = (x-i)[...,None], (y-j)[...,None]
        g = self.grid
        return ((1-v)*((1-u)*g[:,j,i]+u*g[:,j,i+1]) +
                v*((1-u)*g[:,j+1,i]+u*g[:,j+1,i+1]))

    def mesh(self, style, bust, drape=None):
        rng = np.random.default_rng(430 + STYLES.index(style))
        a = np.linspace(0,2*PI,81)[None,:]
        # Leave room for roots between the dense cap and the visible hairline.
        # Sink its last edge towards the skin to avoid a raised horizontal lip.
        ring = np.linspace(.001,1,19)[:,None]
        temple = np.exp(-((np.cos(a)-.17)/.57)**2)
        inset = .031+.018*temple+.009*np.sin(19*a)+.006*np.sin(29*a)
        p = ring*(hairline(a)-inset)
        cap = self.sample(a,p) + (.00145-.0013*ring[...,None]**14)*direction(a,p)
        rows = np.arange(18)[:,None]*81 + np.arange(80)
        faces = [np.stack([rows, rows+81, rows+1, rows+1, rows+81, rows+82],axis=-1).reshape(-1,3)]
        points = [cap.reshape(len(cap),-1,3)]
        tangents = [unit(np.gradient(cap[0],axis=0)).reshape(-1,3)]
        scalp_uv = np.full((19,81,2), [.5, .952])
        scalp_uv[:,:,0] = np.linspace(.001,.999,81)
        scalp_uv[-2,:,1] = .968
        scalp_uv[-1,:,1] = .995
        uv = [scalp_uv.reshape(-1,2)]

        sections = [np.full(19*81,-1)]
        def cards(path, out, width, twist, loose=False, root_tile=False, inner=None):
            n, steps = path.shape[1:3]
            # One sector per complete strip, including both edges. Otherwise
            # neighbouring vertices can separate when a guide touches a shoulder.
            if loose:
                anchor = path[0,:,steps*2//3]
                sector = np.clip(np.floor((anchor[:,2]+.115)/.044).astype(int),0,3)
                bundle = sector+4*(anchor[:,0]<0)
                if drape is not None:
                    drape(path,bundle[:,None])
                # Relax sharp changes at the crown and shoulder before computing
                # strip tangents. Keep both endpoints fixed for every identity.
                for _ in range(2):
                    path[:,:,1:-1] = (.2*path[:,:,:-2] + .6*path[:,:,1:-1]
                                      + .2*path[:,:,2:])
                sections.append(np.repeat(bundle,steps*2))
            else:
                sections.append(np.full(n*steps*2,-1))
            t = np.linspace(0,1,steps)[None,:,None]
            tangent = unit(np.gradient(path,axis=2))
            # The native hair lobe follows vertex tangent, while UV U runs
            # across the strip. Export the longitudinal direction explicitly.
            tangents.append(np.repeat(tangent[0].reshape(-1,3),2,axis=0))
            across = unit(np.cross(tangent,out))
            turn = twist[...,None]
            across = np.cos(turn)*across + np.sin(turn)*np.cross(tangent,across)
            # Taper both ends so a root at the hairline cannot expose a
            # rectangular leading edge, even in the opaque coverage pass.
            root = .08+.92*np.minimum(1,t*steps*.65)
            taper = 1-.82*t**2
            if inner is not None:
                # Hold the underlayer through the mid-lengths. Only the
                # fine outer layer should reveal the background early.
                taper = np.where(inner[...,None],1-.8*t**4,taper)
            edge = width[...,None]*root*taper*across
            start = sum(len(item) for item in uv)
            points.append(np.stack([path-edge,path+edge],axis=3).reshape(len(cap),-1,3))
            base = np.full((n,1,1),3) if root_tile else rng.integers(3,size=(n,1,1))
            if inner is not None:
                base = np.where(inner[...,None],1,2*(base%2))
            u = (base+np.array([.015,.985]))/4
            uv.append(np.stack(np.broadcast_arrays(u,.006+.923*t),axis=-1).reshape(-1,2))
            k = start+2*(np.arange(n)[:,None]*steps+np.arange(steps-1))
            faces.append(np.stack([k,k+2,k+1,k+1,k+2,k+3],axis=-1).reshape(-1,3))

        # Staggered tapered roots extend from skin onto the cap. Blend the
        # front sweep into flatter temple hair and shorter nape hairs.
        roots = np.random.default_rng(724+STYLES.index(style))
        # More independent follicles within the same vertex budget. Bias
        # density towards the forehead and stagger the first visible segment.
        a = np.linspace(-PI,PI,720,endpoint=False)[:,None]+roots.uniform(-.006,.006,(720,1))
        a -= .24*np.sin(a)
        t = np.linspace(0,1,4)[None,:]
        front = np.clip((np.cos(a)-.2)/.72,0,1)
        temple = np.exp(-((np.cos(a)-.17)/.49)**2)
        scatter = roots.uniform(-.077,.016,a.shape)+.007*np.sin(37*a)+.005*np.sin(61*a)
        scatter += .012*temple*np.exp(-((abs(a)-1.25)/.105)**2)
        reach = roots.uniform(.095,.188,a.shape)+.018*front
        p = hairline(a)+scatter-t*reach
        sweep = .115*np.sin(a)+.04*np.sin(7*a)
        if style=="short":
            sweep += .12*front
        elif style=="curls":
            sweep += .09*np.sin(33*a)
        else:
            sweep += .165*front*np.tanh((a-.08)*6)
        u = a + t*(sweep+roots.uniform(-.071,.071,a.shape))
        out = direction(u,p)
        lift = -.00014+roots.uniform(.0017,.0044,a.shape)*np.sin(1.84*t)
        width = roots.uniform(.00019,.00052,a.shape)
        cards(self.sample(u,p)+out*lift[...,None],out,width,.28*np.sin(a*12+3*t),root_tile=True)

        # Wisps follow the surface before lifting away.
        wisps = np.random.default_rng(89)
        a = wisps.uniform(-PI,PI,(156,1))
        t = np.linspace(0,1,7)[None,:]
        p = hairline(a)*wisps.uniform(.32,.985,a.shape)-t*wisps.uniform(.12,.48,a.shape)
        a = a+wisps.uniform(-.18,.18,a.shape)*t
        out = direction(a,p)
        lift = .00065+wisps.uniform(.004,.012,(len(a),1))*np.sin(2.1*t)
        cards(self.sample(a,p)+lift[...,None]*out,out,
              wisps.uniform(.0004,.0009,(len(a),1)),.26*np.cos(5*t+a))

        if style in ("short","curls"):
            curl = style=="curls"
            n = 780 if curl else 1120
            a = rng.uniform(-PI,PI,(n,1))
            p = (hairline(a)-.12-.036*np.exp(-((np.cos(a)-.17)/.49)**2))*np.sqrt(rng.uniform(.001,1,(n,1)))
            t = np.linspace(0,1,13 if curl else 8)[None,:]
            phase = rng.uniform(0,2*PI,a.shape)
            if curl:
                # Coil in the root tangent plane. Offsetting polar angles
                # directly folds curls at the crown and kinks the tips.
                axis = direction(a,p)
                east = direction(a+PI/2,PI/2)
                south = direction(a,p+PI/2)
                angle = phase+t*rng.uniform(5.1,7.4,a.shape)*rng.choice([-1,1],a.shape)
                radius = rng.uniform(.046,.112,a.shape)*(1-(1-t)**3)
                bend = np.sin(angle)[...,None]*east + np.cos(angle)[...,None]*south
                ray = unit(axis+radius[...,None]*bend)
                u = np.arctan2(ray[...,0],ray[...,2])
                v = np.arctan2(np.hypot(ray[...,0],ray[...,2]),ray[...,1])
                height = rng.uniform(.013,.027,a.shape)
                inner = height<.019
                lift = .001 + height*np.sin(2.15*t)
            else:
                # Sweep the front up and sideways. Follow the nape at the back.
                u = a + t*(.31+.12*np.sin(phase))
                v = np.maximum(.005,p-t*(.27+.2*np.cos(a)))
                lift = .002 + (.008+.006*np.cos(a)+.004*np.sin(phase))*np.sin(2.5*t)
                inner = np.sin(phase)<0
                lift = np.maximum(lift,.002)*np.where(inner,.69,1)
            out = direction(u,v)
            width = rng.uniform(.0007,.0021,a.shape) if curl else rng.uniform(.00056,.00169,a.shape)
            cards(self.sample(u,v)+lift[...,None]*out,out,width,.44*np.sin(phase+5*t),inner=inner)
        else:
            n = 378 if style=="waves" else 470
            side = rng.choice([-1,1],(n,1))
            part = rng.uniform(-1.76,.89,(n,1))
            phase = rng.uniform(0,2*PI,(n,1))
            t = np.linspace(0,1,23 if style=="waves" else 18)[None,:]
            s = np.minimum(t/.49,1)
            # Long locks separate gently before the shoulder. Vary their
            # crown height and direction instead of tracing concentric bands.
            angle = s*1.53 + .063*np.sin(phase+4*s)*np.sin(PI*s)
            # Offset the part and let narrow locks cross the centre at the
            # root. A common x=0 starting plane creates a straight visible seam.
            parting = .085+.028*np.sin(5*part)+rng.uniform(-.041,.041,part.shape)
            x = side*np.sin(angle)*np.cos(part*.56)+(parting-.043*side)*(1-s)**3
            # Pull the leading layer back from the forehead and break the
            # uniform arc of the locks crossing the temple.
            leading = np.clip((part-.48)/.41,0,1)
            bend = leading*(.093+.044*np.sin(phase+5*s)+.07*s)
            z = np.sin(part-bend)*(1-.52*s**2)
            y = np.cos(part-bend)*np.cos(angle)
            u = np.arctan2(x,z)
            v = np.arctan2(np.hypot(x,z),y)
            out = direction(u,v)
            offset = rng.uniform(.004,.020,(n,1))
            inner = offset<.0125
            depth = offset*(1+.17*np.sin(phase+7*s))
            path = self.sample(u,v) + out*(.002+depth[...,None]*np.sin(1.95*s[...,None]))
            fall = np.maximum(0,(t-.49)/.51)
            length = (.112 if style=="bob" else .17 if bust else .265)
            path[...,1] -= length*fall*rng.uniform(.9,1.05,(n,1))
            path[...,2] += .045*fall*np.sin(part)
            path[...,0] += side*(.012*fall-.031*fall**4 if style=="bob" else .022*fall)
            if style=="long":
                # Small, phase-shifted bends in the free lengths. Keep the
                # first ring fixed and end in varied inward or outward tips.
                path[...,0] += side*fall*(.009*np.sin(5*fall+phase)+.005*np.sin(8*fall+part))
                path[...,2] += fall*(.016*np.sin(4*fall+phase)+.012*np.sin(6*fall+part))
            if style=="waves":
                path[...,0] += side*(.011+.014*np.sin(12*fall+phase*.65))*np.minimum(1,fall*5)
                path[...,2] += .012*np.cos(12*fall+phase*.65)*np.minimum(1,fall*5)
                path[...,2] += .023*fall*np.maximum(0,np.sin(part))
            width = rng.uniform(.00091,.00288,(n,1))*(1-.66*leading**2*(1-fall))
            cards(path,out,width,.48*np.sin(phase+6*t),loose=True,inner=inner)
            # Continue the layers down the back. The side locks alone leave
            # an empty wedge between the neck and the silhouette in front view.
            a = np.linspace(1.55,2*PI-1.55,108)[:,None]
            phase = rng.uniform(0,2*PI,a.shape)
            t = np.linspace(0,1,14)[None,:]
            p = .71+.95*np.minimum(1,t/.4)
            u = a+.06*np.sin(phase+4*t)
            out = direction(u,p)
            fall = np.maximum(0,(t-.4)/.6)
            depth = .003 + .013*np.minimum(1,3*t)+.009*fall
            path = self.sample(u,p) + depth[...,None]*out
            path[...,1] -= length*fall*rng.uniform(.86,1.03,a.shape)
            path[...,0] *= 1-.14*fall**2
            if style=="long":
                path[...,0] += .009*fall*np.sin(6*fall+phase)
                path[...,2] += .008*fall*np.cos(4*fall+phase)
            if style=="waves":
                path[...,0] += .009*np.sin(11*fall+phase*.4)*fall
            cards(path,out,rng.uniform(.00155,.0037,a.shape),.23*np.sin(phase+4*t),
                  loose=True,inner=np.cos(phase)>0)
        xyz = np.concatenate(points,axis=1)
        tangent = np.concatenate(tangents)
        tangent[np.linalg.norm(tangent,axis=1)<.5] = (0,-1,0)
        return (xyz, np.concatenate(uv), np.arange(xyz.shape[1]), np.concatenate(faces),
                tangent, np.concatenate(sections))
