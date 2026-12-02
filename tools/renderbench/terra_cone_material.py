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
    rng=np.random.default_rng(4137+frequency)
    ky=np.fft.fftfreq(size)[:,None]*size
    kx=np.fft.rfftfreq(size)[None,:]*size
    def tissue(cross,along):
        # Independent periodic fields prevent bundles, specks and pigment from
        # describing the same repeated comb of lines at different amplitudes.
        spectrum=np.fft.rfft2(rng.normal(size=(size,size)))
        band=np.exp(-.5*((kx/cross)**2+(ky/along)**2))
        value=np.fft.irfft2(spectrum*band,s=(size,size),axes=(0,1))
        return value/max(value.std(),1e-8)
    patches=np.tanh(.72*tissue(4,4)+.44*tissue(12,9))
    fibres=np.tanh(.66*tissue(66,12)+.50*tissue(144,36))
    tissue_grain=np.tanh(.72*tissue(178,140))
    specks=np.clip((-tissue(60,40)-1.75)*1.1,0.,1.)
    cracks=np.clip((-tissue(97,10)-1.35)*1.2,0.,1.)*np.clip(.6+.65*tissue(12,16),0,1)
    relief=.12*patches+.16*fibres+.09*tissue_grain-.32*cracks-.22*specks

    height=np.rint(127.5*(1+relief)).astype('uint8')
    metres=(height.astype(float)/127.5-1)*bound
    slopes=[(np.roll(metres,1,d)-np.roll(metres,-1,d))*size/(2*TILE) for d in (1,0)]
    n=np.stack((*slopes,np.ones_like(relief)),-1)
    n/=np.linalg.norm(n,axis=-1,keepdims=True)
    grain=.94+.085*patches+.05*fibres+.039*tissue_grain-.23*specks-.20*cracks
    warmth=patches[...,None]*np.array([3.,.5,-2.])
    color=np.clip(np.array(rgb)*grain[...,None]+warmth,0,255)
    def write(role,data):
        uri=f"textures/terra_{species}_scale_{role}.png"
        Image.fromarray(np.rint(data).astype('uint8')).save(out/uri)
        return tex(uri)
    return dict(name=f"Terra_{species}_seed_cone",alphaMode="OPAQUE",doubleSided=True,
                pbrMetallicRoughness=dict(baseColorTexture=write("pigment",color),metallicFactor=0,roughnessFactor=.84),
                normalTexture=write("normal",(n+1)*127.5),
                extras=dict(aiverseMacro=dict(version=1,mode="normalHeight",maxDetail=3,tileMetres=[TILE,TILE],
                    maxDisplacementMetres=bound,heightTexture=write("height",height))))
