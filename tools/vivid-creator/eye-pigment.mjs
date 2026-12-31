// Adapted from Nobody goz/goz.wgsl and goz/kisilik.ts (MIT).
// Each tile uses the matching age profile. No pose-dependent light
// belongs here: the live VIVID material owns the lids and reflection.
const linear = Array.from({length: 256}, (_, i) => {
  const v = i / 255;
  return v <= .04045 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4;
});
function encode(value) {
  const x = Math.max(0, Math.min(1, value));
  return Math.round(255 * (x <= .0031308 ? 12.92*x : 1.055*x**(1/2.4) - .055));
}
function smooth(a,b,x) {
  const t = Math.max(0, Math.min(1, (x-a)/(b-a)));
  return t*t*(3-2*t);
}
const rim = [.92, 1, 1.06];

// Match the vessel map footprint to a 512-square globe. The first
// mip of the sharp map retains finer branches than the soft layers.
function sample(map,u,v,stride,k) {
  const x = Math.max(0, Math.min(map.w-1, u*map.w-.5));
  const y = Math.max(0, Math.min(map.h-1, v*map.h-.5));
  const i = Math.floor(x), j = Math.floor(y);
  const a = (j*map.w+i)*stride+k;
  const dx = i+1<map.w ? stride : 0, dy = j+1<map.h ? stride*map.w : 0;
  const data = map.v;
  const top = data[a]+(x-i)*(data[a+dx]-data[a]);
  const bot = data[a+dy]+(x-i)*(data[a+dy+dx]-data[a+dy]);
  return (top+(y-j)*(bot-top))/255;
}
const yellow = [.02,.07,.16], deep = [.22,.34,.20], mid = [.15,.85,.82];
const sharp = [.20,1.35,1.28], inner = [.08,.42,.44];

export function makeEyePigment(profile, globe, age=58) {
  const anchor = [8,24,58,90].indexOf(age);
  if (anchor < 0) throw new Error('Expected a portrait age anchor');
  const mature = age >= 58 ? 1 : 0;
  const vesselGain = 1+.45*mature;
  if (profile.length < 13 || !profile.slice(0,13).every(Number.isFinite))
    throw new Error('Invalid Nobody eye profile');
  return {
    iris(dst, off, rgba, i, radiusMm) {
      const grey = .2126*linear[rgba[i]] + .7152*linear[rgba[i+1]] + .0722*linear[rgba[i+2]];
      // The fourth channel is cavity visibility, not transparency.
      const ao = (rgba[i+3]/255)**2;
      const direct = .55 + .45*ao;
      const limbus = profile[12]*(1+.22*mature)*(age===8 ? .72 : 1)
                   * smooth(4.2,5.45,radiusMm-(age===24 ? .18 : 0));
      for (let k=0; k<3; ++k) {
        const c = grey + profile[11]*(linear[rgba[i+k]] - grey);
        dst[off+k] = encode(c*profile[8+k]*direct*(1-limbus*rim[k]));
      }
    },
    sclera(dst, off, x, y) {
      const {side,radius,halfExtent,vessels} = globe;
      const r = Math.hypot(x,y);
      const arc = radius*Math.asin(Math.min(1,r/radius));
      const scale = r ? arc/r : 1;
      const u = .5+x*scale/(2*halfExtent), v = .5+y*scale/(2*halfExtent);
      const red = sample(vessels.keskin[1],u,v,1,0);
      const soft = vessels.yumusak[0];
      const green = sample(soft,u,v,4,0), blue = sample(soft,u,v,4,1);
      const spots = sample(soft,u,v,4,2)-.28;
      const temporal = side*x*scale;
      const corner = smooth(7.5,14.5,Math.hypot(x,.8*y)*scale)
                   * (1-.28*smooth(-2,4,temporal));
      const tint = Math.max(0,Math.min(1,corner+.95*spots));
      const nasal = age===58 ? 1-smooth(-4,2,temporal) : 0;
      const edge = 1-smooth(5.5,7.6+1.2*nasal,arc);
      const relief = (side>0 ? [.42,.34,.10,0] : [.06,.12,0,0])[anchor];
      const medial = corner*corner*(1-.7*smooth(-4,4,temporal));
      for (let k=0; k<3; ++k) {
        const c = profile[k]+(profile[4+k]-profile[k])*tint;
        const grey = (k===2 ? .53 : .52)+relief*.35;
        const base = c*(.885+.4*spots)*(1+(grey-1)*edge);
        // Use the mean fine-vessel contrast. Procedural noise and the
        // live shader's own capillaries are independent of this atlas.
        const depth = blue*deep[k]+mature*corner*yellow[k]+vesselGain*green*mid[k]
                    +vesselGain*red*1.15*(1-.40*corner)*sharp[k]+inner[k]*medial;
        dst[off+k] = encode(base*(1+profile[3]*(Math.exp(-depth)-1)));
      }
    }
  };
}
