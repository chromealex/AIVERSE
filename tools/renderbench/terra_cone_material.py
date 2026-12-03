"""One repeating metric wood-fibre chart per species, shared by every cone."""
import numpy as np
from PIL import Image

TILE=.016
# sRGB dry scale pigment, ridge amplitude in metres, narrow fibre frequency.
PROFILES={"spruce":((182,132,81),.000063,44),"pine":((151,103,72),.00011,30),
          "fir":((133,99,68),.000070,37),"larch":((165,109,66),.000089,32)}


def cone_scale_material(species,out,tex):
    rgb,bound,frequency=PROFILES[species]
    size=1024
    v,u=np.mgrid[:size,:size]/size
    a,b=2*np.pi*u,2*np.pi*v
    warp=.42*np.sin(a+2*b)+.16*np.sin(4*a-b)
    bundles=np.sin(5*a+.75*np.sin(b)+.45*np.sin(3*b))
    fine=np.cos(frequency*a+4*warp+1.6*np.sin(2*a-b))
    grooves=(.5+.5*fine)**5
    flecks=(.5+.5*np.cos(17*a+8*b+warp))**8*(.5+.5*np.cos(7*a-9*b))**5
    # Periodic anisotropic wood anatomy, with short broken pores rather
    # than continuous parallel grooves. All maps share the physical field.
    rng=np.random.default_rng(4137+frequency)
    spectrum=np.fft.rfft2(rng.normal(size=(size,size)))
    ky=np.fft.fftfreq(size)[:,None]*size
    kx=np.fft.rfftfreq(size)[None,:]*size
    def field(cross,along):
        band=np.exp(-.5*((kx/cross)**2+(ky/along)**2))
        value=np.fft.irfft2(spectrum*band,s=(size,size),axes=(0,1))
        return (value-value.mean())/value.std()
    vessel=field(94,13)
    fibres=np.tanh(.75*field(214,27)+.36*vessel)
    pores=np.clip((-field(172,88)-1.12)*.77,0,1)
    relief=.20*bundles-.31*grooves-.08*flecks+.045*np.sin(13*a+2*b+warp)+.24*fibres-.105*pores

    height=np.rint(127.5*(1+relief)).astype('uint8')
    metres=(height.astype(float)/127.5-1)*bound
    slopes=[(np.roll(metres,1,d)-np.roll(metres,-1,d))*size/(2*TILE) for d in (1,0)]
    n=np.stack((*slopes,np.ones_like(u)),-1)
    n/=np.linalg.norm(n,axis=-1,keepdims=True)
    grain=.91+.09*bundles-.16*grooves-.12*flecks+.046*np.sin(2*a-b)+.090*fibres-.115*pores+.042*np.tanh(vessel)
    color=np.clip(np.array(rgb)*grain[...,None]+bundles[...,None]*np.array([5,1,-2]),0,255)
    def write(role,data):
        uri=f"textures/terra_{species}_scale_{role}.png"
        Image.fromarray(np.rint(data).astype('uint8')).save(out/uri)
        return tex(uri)
    return dict(name=f"Terra_{species}_seed_cone",alphaMode="OPAQUE",doubleSided=True,
                pbrMetallicRoughness=dict(baseColorTexture=write("pigment",color),metallicFactor=0,roughnessFactor=.84),
                normalTexture=write("normal",(n+1)*127.5),
                extras=dict(aiverseMacro=dict(version=1,mode="normalHeight",maxDetail=3,tileMetres=[TILE,TILE],
                    maxDisplacementMetres=bound,heightTexture=write("height",height))))
