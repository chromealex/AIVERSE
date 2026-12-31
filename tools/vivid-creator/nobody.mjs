// Offline format bridge only. Run with Node 22.23+ and the pinned Nobody
// checkout documented in README.md. No network or browser dependency.
import { readFileSync, mkdirSync, writeFileSync } from 'node:fs';
import { resolve, join } from 'node:path';
import { pathToFileURL } from 'node:url';
import assert from 'node:assert/strict';

const [, , source, output] = process.argv;
assert(source && output, 'Expected Nobody checkout and a new output directory');
const license = readFileSync(join(source, 'LICENSE'), 'utf8');
assert(license.includes('Copyright (c) 2026 Ediz Ege Mercan'));
const { kafaKur, yasKonum, yasGozler } =
  await import(pathToFileURL(resolve(source, 'src/kafes/kafa.ts')));
const { uv, ucgen: indices, asil: seam } = kafaKur();
assert(uv.length === 2 * seam.length && indices.length % 3 === 0);
assert(indices.every(v => v < seam.length) && seam.every(v => v < seam.length));

// glTF uses one normal per UV vertex. Weld the normal sums across UV seams.
function normals(p, triangles = indices, weld = seam) {
  const sums = new Float64Array(p.length);
  for (let i = 0; i < triangles.length; i += 3) {
    const a = 3 * triangles[i], b = 3 * triangles[i + 1], c = 3 * triangles[i + 2];
    const x = p[b]-p[a], y = p[b+1]-p[a+1], z = p[b+2]-p[a+2];
    const u = p[c]-p[a], v = p[c+1]-p[a+1], w = p[c+2]-p[a+2];
    for (let k = i; k < i + 3; k++) {
      const j = 3 * weld[triangles[k]];
      sums[j] += y*w-z*v;
      sums[j+1] += z*u-x*w;
      sums[j+2] += x*v-y*u;
    }
  }
  const n = new Float32Array(p.length);
  weld.forEach((v, i) => {
    const j = 3*v;
    const length = Math.hypot(sums[j], sums[j+1], sums[j+2]);
    assert(length > 0, 'Missing normal at vertex ' + i);
    for (let k = 0; k < 3; k++) n[3*i+k] = sums[j+k] / length;
  });
  return n;
}

const upstream = file => import(pathToFileURL(resolve(source, 'src', file)));
const { deflateSync, crc32 } = await import('node:zlib');
const u32 = n => { const b = Buffer.alloc(4); b.writeUInt32BE(n); return b; };
function chunk(name, data) {
  const body = Buffer.concat([Buffer.from(name), data]);
  return Buffer.concat([u32(data.length), body, u32(crc32(body))]);
}
function rgbPng(w,pixels) {
  const header = Buffer.concat([u32(w),u32(w),Buffer.from([8,2,0,0,0])]);
  return Buffer.concat([Buffer.from([137,80,78,71,13,10,26,10]),
    chunk('IHDR',header),chunk('IDAT',deflateSync(pixels)),chunk('IEND',Buffer.alloc(0))]);
}

// Nobody stores short measured ridges and colour marks in a 400 mm UV
// square. Reconstruct the two profiles used by doku/harita.wgsl at
// export time. These are source measurements, independent of lighting.
function rasterMarks(records, size, height) {
  const pitch = 400/size;
  const first = new Float32Array(size*size);
  const second = height ? null : new Float32Array(size*size);
  assert(records.length%8===0 && records.every(Number.isFinite));
  for (let i=0;i<records.length;i+=8) {
    const cx=records[i], cy=records[i+1], dx=records[i+2], dy=records[i+3];
    const sigma=records[i+4], reach=records[i+5];
    if (!sigma || !reach) continue;
    const width=Math.sqrt(sigma*sigma+pitch*pitch/12);
    const a=records[i+6]*sigma/width, b=records[i+7]*sigma/width;
    const rx=Math.abs(dx)*reach+6*Math.abs(dy)*width;
    const ry=Math.abs(dy)*reach+6*Math.abs(dx)*width;
    const x0=Math.max(0,Math.ceil((cx-rx)/pitch-.5));
    const x1=Math.min(size-1,Math.floor((cx+rx)/pitch-.5));
    const y0=Math.max(0,Math.ceil((cy-ry)/pitch-.5));
    const y1=Math.min(size-1,Math.floor((cy+ry)/pitch-.5));
    for(let y=y0;y<=y1;y++) for(let x=x0;x<=x1;x++) {
      const px=(x+.5)*pitch-cx, py=(y+.5)*pitch-cy;
      const t=(dx*px+dy*py)/reach, s=(dx*py-dy*px)/width;
      if(Math.abs(t)>=1 || Math.abs(s)>6)continue;
      const k=y*size+x, window=(1-t*t)**2, g=Math.exp(-.5*s*s);
      if(height) first[k]+=window*(a*(g-.5*Math.exp(-.125*s*s))+b*s*g);
      else {
        first[k]+=window*a*g;
        second[k]+=window*b*g;
      }
    }
  }
  return [first,second];
}

// Only the CPU decoder is invoked. Resolve its bundler's raw shader
// import as text, without evaluating shader source or modifying Nobody.
async function measuredMarks(adult) {
  const {registerHooks}=await import('node:module');
  const shader=pathToFileURL(resolve(source,'src/doku/yaskatman.wgsl'));
  const hook=registerHooks({load(url,ctx,next) {
    if(url!==shader.href+'?raw')return next(url,ctx);
    return {format:'module',shortCircuit:true,
      source:'export default '+JSON.stringify(readFileSync(shader,'utf8'))};
  }});
  try {
    const {ac}=await upstream('doku/yaskatman.ts');
    const {YAS_OGRENCI}=await upstream('doku/yasogrenci.ts');
    const layers=new Map([[58,adult]]);
    const gains=[[1,1,1,1,1,1,1.6,1.5],[1,.95,.9,.95,1,1,1.6,1.45],[1,0,0,1,1,1,1.65,1.5]];
    for(const [index,age] of [8,24,90].entries()){
      const decoder=ac(YAS_OGRENCI[index],gains[index],index);
      let step;
      do {step=decoder.next();} while(!step.done);
      layers.set(age,step.value);
    }
    return layers;
  } finally { hook.deregister(); }
}

// Derive shading normals on a temporary raised surface. Shared seams
// receive one displacement. Keep the actual positions, clay references
// and follicle frames intact, even at the oldest age.
function reliefNormals(positions, directions, height) {
  const size=Math.sqrt(height.length);
  const raised=positions.slice();
  for(let i=0;i<seam.length;i++){
    const j=seam[i];
    const u=Math.min(size-1,Math.max(0,uv[2*j]*size-.5));
    const v=Math.min(size-1,Math.max(0,uv[2*j+1]*size-.5));
    const x=Math.floor(u), y=Math.floor(v), fx=u-x, fy=v-y;
    const row=r=>height[r*size+x]*(1-fx)+height[r*size+Math.min(x+1,size-1)]*fx;
    const mm=row(y)*(1-fy)+row(Math.min(y+1,size-1))*fy;
    for(let k=0;k<3;k++)raised[3*i+k]+=directions[3*j+k]*mm*.001;
  }
  const result=normals(raised);
  // Very thin triangles at seams and eyelids can flip when raised.
  // Project the perturbation into the original tangent plane, fading
  // unreliable estimates and limiting the local tilt to 22 degrees.
  const limit=Math.tan(22*Math.PI/180);
  for(let i=0;i<result.length;i+=3) {
    const x=directions[i],y=directions[i+1],z=directions[i+2];
    const dot=x*result[i]+y*result[i+1]+z*result[i+2];
    const tx=result[i]-dot*x,ty=result[i+1]-dot*y,tz=result[i+2]-dot*z;
    const gain=Math.max(0,dot)/Math.sqrt(1+(tx*tx+ty*ty+tz*tz)/(limit*limit));
    const scale=1/Math.hypot(x+tx*gain,y+ty*gain,z+tz*gain);
    result[i]=(x+tx*gain)*scale;
    result[i+1]=(y+ty*gain)*scale;
    result[i+2]=(z+tz*gain)*scale;
  }
  return result;
}

// Bake upstream pigment fields once. All four tiles use the original
// 400 mm UV domain. The renderer interpolates their linear reflectances.
// Region measurements from doku/bolge.ts are per square centimetre,
// millimetres and micrometres. Sample the source metric in small cells,
// then integrate an elliptical depression with a finite texel footprint.
// One resting field follows the mesh through every age and expression.
function skinSurface(surface, regions) {
  const size=2048, q=256, pitch=surface.mm/size, cell=surface.mm/q;
  const stride=1+3*size, normal=Buffer.alloc(size*stride);
  const oil=new Float32Array(q*q), dx=new Float32Array(size*size), dy=new Float32Array(size*size);
  let seed=0x73555246, count=0;
  function random() {
    seed=(Math.imul(seed,1664525)+1013904223)>>>0;
    return seed/4294967296;
  }
  for(let j=0;j<q;j++) for(let i=0;i<q;i++) {
    const u=(i+.5)/q,v=(j+.5)/q,weights=surface.agirlik(u,v);
    // Padding around UV islands may contain overlapping region votes.
    const total=weights.reduce((s,w)=>s+w,0);
    assert(total>0 && weights.every(w=>w>=0));
    const mean=key=>regions.reduce((s,r,k)=>s+weights[k]*r[key],0)/total;
    oil[j*q+i]=mean('yag');
    const [a,b,c]=surface.olcek(u,v);
    const area=Math.max(0,a*c-b*b);
    const expected=mean('nG')*.01*area*cell*cell;
    assert(Number.isFinite(expected) && expected<100);
    const pores=Math.floor(expected+random());
    if(!pores) continue;
    const [cos2,sin2]=surface.yonu(u,v);
    const theta=.5*Math.atan2(sin2,cos2), co=Math.cos(theta), si=Math.sin(theta);
    const stretch=Math.sqrt(mean('uz')), radius=mean('d')/2.6, depth=mean('Dg')*.001;
    for(let k=0;k<pores;k++) {
      const x=(i+random())*size/q-.5,y=(j+random())*size/q-.5;
      const r=radius*(.75+.5*random());
      const blur=pitch*pitch*(a*a+2*b*b+c*c)/24;
      const sx=r*r*stretch*stretch+blur, sy=r*r/(stretch*stretch)+blur;
      const h=depth*r*r/Math.sqrt(sx*sy);
      const reach=Math.min(12,Math.ceil(3*Math.sqrt(sx)*(a+c)/(area*pitch)));
      for(let t=Math.max(0,Math.ceil(y-reach));t<=Math.min(size-1,y+reach);t++)
        for(let s=Math.max(0,Math.ceil(x-reach));s<=Math.min(size-1,x+reach);s++) {
          const X=pitch*(a*(s-x)+b*(t-y)),Y=pitch*(b*(s-x)+c*(t-y));
          const U=X*co+Y*si,V=Y*co-X*si;
          const d=U*U/sx+V*V/sy;
          if(d>9)continue;
          const slope=-h*Math.exp(-.5*d);
          const gx=slope*(U*co/sx-V*si/sy),gy=slope*(U*si/sx+V*co/sy);
          // Project into the orthonormal tangent frame of the UV chart.
          const len=Math.hypot(a,b);
          dx[t*size+s]+=(a*gx+b*gy)/len;
          dy[t*size+s]+=(a*gy-b*gx)/len;
        }
      count++;
    }
  }
  for(let i=0;i<size*size;i++) {
    const pos=1+3*i+Math.floor(i/size), scale=127.5/Math.hypot(1,dx[i],dy[i]);
    normal[pos]=Math.round(127.5+scale*dx[i]);
    normal[pos+1]=Math.round(127.5+scale*dy[i]);
    normal[pos+2]=Math.round(127.5+scale);
  }
  const mr=Buffer.alloc((3*q+1)*q);
  for(let i=0;i<q*q;i++) {
    const pos=1+3*i+Math.floor(i/q);
    mr[pos]=255;
    mr[pos+1]=Math.round(255*Math.max(0,Math.min(1,1-.32*oil[i])));
  }
  console.log('regional pores',count);
  return {normal:rgbPng(size,normal),roughness:rgbPng(q,mr)};
}

async function skinForExport() {
  const { yasAc } = await upstream('doku/yasboya.ts');
  const { YAS_BOYA, YAS_KUTU, YAS_ORTA, YAS_BENEK } = await upstream('doku/yasharita.ts');
  const { KOD64, ornekle } = await upstream('doku/yasogrenci.ts');
  const { ogrenciAc, ortaAc } = await upstream('doku/ogrencikur.ts');
  const { BOLGE, ADLAR } = await upstream('doku/bolge.ts');
  const { yuzKur } = await upstream('doku/basta.ts');
  const { ten } = await upstream('doku/ten.ts');
  const { ADAM } = await upstream('sozlesme/kisi.ts');
  const { deriRengi, srgb, TABLO } = await upstream('cizici/renk.ts');
  const surface = yuzKur(kafaKur(), ADAM);
  if(process.argv.includes('--pores'))maps=skinSurface(surface,ADLAR.map(name=>BOLGE[name]));
  const adult = ogrenciAc(), detail = ortaAc();
  const layers=includeRelief ? await measuredMarks(adult) : null;
  const nose = ['burunsirti','burunucu','burunkanadi'].map(key=>ADLAR.indexOf(key));
  assert(nose.every(index=>index>=0));
  const lip = ten(ADAM).dudak;
  const lipFields = [Math.log(ADAM.melanin*BOLGE.dudak.mel*lip[1]),
    Math.log(ADAM.kan*BOLGE.dudak.kan*lip[0]), lip[2]];
  const n = includeComplexion ? 1024 : 512, w = 2*n, stride = w*3+1;
  const pixels = Buffer.alloc(w*stride);
  const clamp = (x, [lo, hi]) => Math.max(lo, Math.min(hi, x));
  const unit = x => Math.max(0, Math.min(1, x));
  function resample(fields, [x,y,width,height]) {
    return fields.map(f => ornekle(yasAc(f), f[0], n, n,
      [-x/width, -y/height, 1/width, 1/height]));
  }
  const complexion = new Map();
  if (includeComplexion) {
    // Match the source metric texture independently of the pigment resolution.
    const { yasBoyaKur, belirisYasi } = await upstream('doku/yasboya.ts');
    const q=256, metric=new Uint8Array(4*q*q);
    const onset=new Float32Array(2*q*q), pores=new Uint8Array(q*q);
    for(let i=0;i<q*q;i++) {
      const u=(i%q+.5)/q, v=(Math.floor(i/q)+.5)/q;
      const weights=surface.agirlik(u,v);
      onset.set(belirisYasi(weights),2*i);
      const density=ADLAR.reduce((sum,key,k)=>sum+weights[k]*BOLGE[key].nG,0);
      assert(Number.isFinite(density));
      pores[i]=Math.round(255*unit(density/100));
      const scale=surface.olcek(u,v);
      for(let k=0;k<3;k++) {
        assert(Number.isFinite(scale[k]));
        metric[4*i+k]=Math.round(255*unit(scale[k]/3+(k===1 ? .5 : 0)));
      }
    }
    const bake=yasBoyaKur(q,onset,pores,n,metric,(index,bytes)=>{
      assert.equal(bytes.length,4*n*n);
      complexion.set([8,24,90][index],bytes);
    });
    while(!bake.next().done) { /* exhaust progressive source bake */ }
    assert.equal(complexion.size,3);
  }
  function applyComplexion(fields,bytes) {
    const [u,v,width,height]=YAS_BENEK;
    for(let y=0;y<n;y++) for(let x=0;x<n;x++) {
      const a=((x+.5)/n-u)/width, b=((y+.5)/n-v)/height;
      if(a<0 || b<0 || a>1 || b>1)continue;
      const px=clamp(a,[.006,.994])*n-.5, py=clamp(b,[.006,.994])*n-.5;
      const j=Math.floor(px), i=Math.floor(py), dx=px-j, dy=py-i;
      for(let k=0;k<2;k++) {
        const p=4*(i*n+j)+k, r=p+4*n;
        const top=bytes[p]*(1-dx)+bytes[p+4]*dx;
        const bottom=bytes[r]*(1-dx)+bytes[r+4]*dx;
        fields[k][y*n+x]+=(top*(1-dy)+bottom*dy-128)/100;
      }
    }
  }
  function spots(fields, encoded) {
    const digit = i => KOD64[encoded.charCodeAt(i)];
    const fraction = i => (64*digit(i)+digit(i+1))/4095;
    const [u,v,width,height] = YAS_BENEK;
    assert(encoded.length%7===0);
    for (let i=0; i<encoded.length; i+=7) {
      const x = (u+width*fraction(i))*n-0.5;
      const y = (v+height*fraction(i+2))*n-0.5;
      const r = Math.max(1.1,(0.35+6.65*(digit(i+4)/63)**2)*1.25*n/surface.mm);
      for (let j=Math.max(0,Math.ceil(y-r)); j<=Math.min(n-1,y+r); j++) {
        for (let k=Math.max(0,Math.ceil(x-r)); k<=Math.min(n-1,x+r); k++) {
          const gain = unit(1-((x-k)**2+(y-j)**2)/(r*r))**2;
          for (let c=0;c<2;c++) fields[c][j*n+k] += gain*(digit(i+5+c)-24)/32;
        }
      }
    }
  }
  for (const [tile,age] of [8,24,58,90].entries()) {
    const shade = groom?.shade(age);
    const marks=layers?.get(age);
    const pigment=marks && rasterMarks(marks.renk,n,false);
    if(marks)relief.set(age,rasterMarks(marks.kab,1024,true)[0]);
    const data = YAS_BOYA[age];
    const base = data && resample(data.taban, YAS_KUTU);
    const mid = data && resample(data.orta, YAS_ORTA);
    if (data && includeComplexion) applyComplexion(base,complexion.get(age));
    else if (data) spots(base, data.leke);
    const lipAtAge = lipFields.map((v,i) => v+(data?.dudak[i] ?? 0));
    for (let y=0;y<n;y++) for (let x=0;x<n;x++) {
      const u=(x+0.5)/n, v=(y+0.5)/n, i=y*n+x;
      const amount=unit(0.5+surface.dudak(u,v)/1.5);
      let fields;
      if (data) {
        const [a,b,du,dv]=YAS_ORTA;
        const edge=unit(40*Math.min(u-a,a+du-u,v-b,b+dv-v));
        fields=base.map((channel,k) => channel[i]+edge*mid[k][i]);
      } else {
        const local=detail(u,v);
        fields=['mel','kan','ok'].map((key,k) => adult.oku(key,u,v)+(includeComplexion ? .65 : .45)*(local?.[k] ?? 0));
      }
      if(pigment) {
        let mel=pigment[0][i], blood=pigment[1][i];
        if(age===58 && (mel || blood)) {
          // The adult source has stronger marks. Follow deri.ts for
          // the nasal mask and ogrR for the optical density shoulder.
          const weights=surface.agirlik(u,v);
          const mask=1-.65*unit(weights[nose[0]]+weights[nose[1]]+weights[nose[2]]);
          // Limit the contrast at preview resolution, where several
          // separate pigment marks can occupy the same texel.
          const gain=(includeComplexion ? .8 : .55)*mask*unit(adult.oku('pr',u,v));
          mel*=gain;
          blood*=gain;
          const density=8.4*mel+8*blood;
          if(density>0) {
            const compression=-12*Math.expm1(-density/12)/density;
            const transfer=.2*Math.max(0,mel);
            mel=(mel-transfer)*compression;
            blood=(blood+1.05*transfer)*compression;
          }
        }
        fields[0]+=mel;
        fields[1]+=blood;
      }
      const [m,h,o]=fields.map((f,k) => f+amount*(lipAtAge[k]-f));
      const rgb=deriRengi(clamp(Math.exp(m),TABLO.mel),clamp(Math.exp(h),TABLO.kan),clamp(o,TABLO.oks));
      const offset=((tile>>1)*n+y)*stride+1+3*((tile%2)*n+x);
      for (let k=0;k<3;k++) {
        assert(Number.isFinite(rgb[k]));
        pixels[offset+k]=Math.round(255*unit(srgb(rgb[k]*(shade ? shade(Math.floor(x*512/n),Math.floor(y*512/n),k) : 1))));
      }
    }
  }
  return rgbPng(w,pixels);
}

// Bake upstream polar iris colour into each eye's own UV space. The
// height field is not sampled here. The base glTF material uses PBR.
async function eyesForExport() {
  const { agEgri } = await upstream('goz/kapak_oynat.ts');
  const { pinarAg } = await upstream('goz/kapak.ts');
  const { irisKur, IRIS } = await upstream('goz/iris.ts');
  const { ADAM } = await upstream('sozlesme/kisi.ts');
  const { gozKisi, yasSayi } = await upstream('goz/kisilik.ts');
  const { makeEyePigment } = await import('./eye-pigment.mjs');
  const profile = gozKisi(ADAM);
  const { damarKur, DAMAR } = await upstream('goz/damar.ts');
  const { OLCU, yuzeyR, yuzey, bir } = await upstream('goz/olcu.ts');
  function eyeTexture(left) {
    const seed = ADAM.tohum + (left ? 11 : 23);
    const side = left ? 1 : -1;
    const globe = {side, radius: OLCU.R, halfExtent: DAMAR.yari, vessels: damarKur(seed, side)};
    const iris = irisKur(seed, {
      lekeli: !left, iris: profile.iris
    }).renk[0];
    const tile = 512, w = skin ? 2*tile : tile, stride = w*3+1;
    const pixels = Buffer.alloc(w*stride);
    // Keep eyes-only PBR exports usable by ordinary glTF viewers.
    const ages = skin ? [8,24,58,90] : [58];
    for (const [index,age] of ages.entries()) {
      const pigment = makeEyePigment(yasSayi(profile, age), globe, age);
      const ox = (index%2)*tile, oy = Math.floor(index/2)*tile;
      for (let j = 0; j < tile; ++j) for (let i = 0; i < tile; ++i) {
        const x = ((i+0.5)/tile-0.5)*2*OLCU.R;
        const y = (0.5-(j+0.5)/tile)*2*OLCU.R/OLCU.dikey;
        const radius = Math.hypot(x, y);
        const off = (oy+j)*stride+1+3*(ox+i);
        if (radius < IRIS.rp0) {
          pixels.set([7,5,4], off);
        } else if (radius < OLCU.iris) {
          const col = Math.floor((Math.atan2(y,x)/(2*Math.PI)+1)%1 * iris.w);
          const row = Math.floor((radius-IRIS.rp0)/(OLCU.iris-IRIS.rp0)*iris.h);
          const idx = (row*iris.w+col)*4;
          pigment.iris(pixels, off, iris.v, idx, radius);
        } else {
          pigment.sclera(pixels, off, x, y*OLCU.dikey);
        }
      }
    }
    return rgbPng(w,pixels);
  }
  // Sample the original implicit cornea and sclera in millimetres.
  const xyz = [], normal = [], tex = [], tri = [];
  const rings = 80, sectors = 128;
  for (let ring = 0; ring <= rings; ring++) {
    const theta = Math.PI*ring/rings;
    const z = Math.cos(theta), r = yuzeyR(z);
    for (let j = 0; j < sectors; j++) {
      const a = 2*Math.PI*j/sectors;
      const x = r*Math.sin(theta)*Math.cos(a), y = r*Math.sin(theta)*Math.sin(a);
      const point = [x,y,z*r];
      xyz.push(...point.map(v => v/1000));
      normal.push(...bir(yuzey(point).g));
      tex.push(0.5+x/(2*OLCU.R), 0.5-y/(2*OLCU.R));
      if (ring === rings) continue;
      const u = ring*sectors+j, v = ring*sectors+(j+1)%sectors;
      if (ring > 0) tri.push(u,u+sectors,v);
      if (ring+1 < rings) tri.push(v,u+sectors,v+sectors);
    }
  }
  const heads = new Map([8,24,58,90].map(age => [age,kafaKur({...ADAM, yas: age})]));
  return [0,1].map(side => {
    const rims = new Map();
    for (const [age, head] of heads) {
      const curve = agEgri(head, head.konum, side === 0 ? 'L' : 'R');
      const centers = yasGozler(age);
      const offset = centers[side].map((x,i) => (x-centers[1-side][i])/2);
      const part = pinarAg(curve);
      rims.set(age, {
        points: part.konum.map((v,i) => v/1000+offset[i%3]),
        normals: part.normal, indices: part.ucgen
      });
    }
    const pose = age => {
      const centers = yasGozler(age);
      const offset = centers[side].map((x,i) => (x-centers[1-side][i])/2);
      return Float32Array.from(xyz,(v,i) => v+offset[i%3]);
    };
    return {pose, rims, normal: Float32Array.from(normal), uv: Float32Array.from(tex),
      indices: Uint32Array.from(tri), png: eyeTexture(side===0)};
  });
}

// Convert Nobody's packed follicle records into portable glTF ribbons.
// Each root stays attached to the same triangle on all four age targets.
// The portable preview samples a subset of the full WebGPU strand budget.
async function groomForExport() {
  const { kilKur, KELIME, TUR } = await upstream('kil/kok.ts');
  const { gencTeller, gencSac, yasMaske, deriPay } = await upstream('kil/yas.ts');
  const { deriHaritasi } = await upstream('kil/deri.ts');
  const { ADAM } = await upstream('sozlesme/kisi.ts');
  const { bir, vek, nok, kat, cik, top } = await upstream('goz/olcu.ts');
  const head = kafaKur(), roots = kilKur(head,ADAM);
  roots.genc ??= gencTeller(head,ADAM,roots);
  if(process.argv.includes('--groom-inputs')) {
    const {ardina,YAS_WGSL,yasAgirlik}=await upstream('kil/yas.ts');
    const all=ardina(roots,roots.genc);
    const n58=roots.kok.sayi, n=all.sayi, gs=gencSac(roots.genc);
    assert(KELIME===12 && n===n58+roots.genc.kok.sayi);
    mkdirSync(output);
    const save=(file,data)=>writeFileSync(join(output,file),data);
    save('age.wgsl',YAS_WGSL);
    save('roots.bin',all.tel.subarray(0,n*KELIME));
    save('triangles.bin',Uint32Array.from(head.ucgen));
    save('positions.bin',Float32Array.from(head.konum));
    for(const age of [8,24,90]) {
      const row=new Float32Array([...yasAgirlik(age),age,0,0,0]);
      new Uint32Array(row.buffer).set([n58,n,gs],5);
      save(age+'.uniform',row);
    }
    console.log('Age compute inputs',n58,n,gs);
    return null;
  }
  const flow=new Map();
  if(ageGroom) {
    // Match the exact input ordering before addressing GPU rows by root ID.
    // 58 uses the original table directly, as in kil.ts.
    const {ardina}=await upstream('kil/yas.ts');
    const all=ardina(roots,roots.genc);
    const bytes=all.sayi*KELIME*4;
    assert(readFileSync(join(ageGroom,'roots.bin')).equals(
      Buffer.from(all.tel.buffer,all.tel.byteOffset,bytes)),'Groom source mismatch');
    for(const age of [8,24,90]) {
      const row=readFileSync(join(ageGroom,age+'.bin'));
      assert.equal(row.length,bytes);
      const words=new Uint32Array(row.buffer,row.byteOffset,row.length/4);
      for(let j=0;j<words.length;j+=KELIME)
        assert(words[j]===all.tel[j] && words[j+1]===all.tel[j+1],'Mismatched follicle');
      flow.set(age,{half:new Float16Array(row.buffer,row.byteOffset,row.length/2),
        signed:new Int16Array(row.buffer,row.byteOffset,row.length/2)});
    }
  }
  const mask = yasMaske(roots,head);
  const shadow = deriHaritasi(head,roots,'hep',512);
  const groups = [
    {name:'Chestnut', colour:[0.038,0.021,0.014], strands:[]},
    {name:'Ash', colour:[0.26,0.226,0.187], strands:[]},
    {name:'Lashes', colour:[0.018,0.012,0.009], strands:[]}
  ];
  const sample = (a,b,c,u,v) => (1-u-v)*a+u*b+v*c;
  // The extra table begins with the young scalp but also contains
  // separate stubble and late-life curls after the brow/lash records.
  const youngScalp=gencSac(roots.genc);
  const [leftEye,rightEye]=yasGozler(58);
  const eyeDepth=(leftEye[2]+rightEye[2])*.5;
  // Estimate the shadow of the complete young hairline before reducing
  // the mesh. The 128px age mask deliberately softens this transition.
  // Accumulate projected area in the 400mm atlas, smoothing over 1.6mm.
  const fringe=new Float32Array(512*512);
  const childFringe=ageGroom ? new Float32Array(512*512) : null;
  function castRoot(u,v,area,target=fringe) {
    const x=512*u-0.5,y=512*v-0.5;
    const gain=area/(8*Math.PI*(400/512)**2);
    for(let j=Math.max(0,Math.ceil(y-5));j<=Math.min(511,y+5);j++) {
      const row=gain*Math.exp(-((y-j)**2)/8);
      for(let k=Math.max(0,Math.ceil(x-5));k<=Math.min(511,x+5);k++)
        target[512*j+k]+=row*Math.exp(-((x-k)**2)/8);
    }
  }
  function collect({tel},count,extra) {
    const half = new Float16Array(tel.buffer,tel.byteOffset,tel.byteLength/2);
    const signed = new Int16Array(tel.buffer,tel.byteOffset,tel.byteLength/2);
    for (let i=0;i<count;i++) {
      const o=i*KELIME, f=2*o, type=tel[o+7]&255;
      const hair=type===TUR.sac, beard=type===TUR.sakal, brow=type===TUR.kas;
      const lash=type===TUR.kirpikUst || type===TUR.kirpikAlt;
      if (!(hair || beard || brow || lash)) continue;
      const young=extra && i<youngScalp;
      const cluster=tel[o+11];
      const stubble=extra && beard && (cluster===2 || cluster===3);
      const elder=extra && !young && cluster===4 && (hair || beard || brow);
      const measured=ageGroom && (hair || brow || beard);
      if (extra && !young && !stubble && !elder && !measured) continue;
      const slot=f+(extra ? 2*KELIME*roots.kok.sayi : 0);
      // Auxiliary beard and brow rows are dormant at 58. Keep
      // the union of active roots so the topology stays fixed while aging.
      const active=measured && [8,24,90].find(age=>{
        const h=flow.get(age).half;
        return h[slot+8]>0 && h[slot+9]>0;
      });
      const adult=!extra && half[f+8]>0 && half[f+9]>0;
      if(measured && !adult && !active)continue;
      const tri=3*tel[o], a=indices[tri], b=indices[tri+1], c=indices[tri+2];
      const u=(tel[o+1]&65535)/65535, v=(tel[o+1]>>>16)/65535;
      const mixAttr = (array,k) => sample(array[3*a+k],array[3*b+k],array[3*c+k],u,v);
      const y=mixAttr(head.konum,1), z=mixAttr(head.konum,2);
      if (ageGroom ? hair : young) {
        const coord=k=>sample(uv[2*a+k],uv[2*b+k],uv[2*c+k],u,v);
        if(ageGroom) {
          // The auxiliary table includes unrelated ages. Its union casts
          // a detached stripe below the actual juvenile hairline.
          for(const age of [8,24]) {
            const h=flow.get(age).half;
            const area=h[slot+8]*2*h[slot+9]*.001;
            if(area>0)castRoot(coord(0),coord(1),area,age===8 ? childFringe : fringe);
          }
        } else castRoot(coord(0),coord(1),half[f+8]*2*half[f+9]*0.001);
      }
      // Retain more of the visible hairline than the back of the head.
      // Select by the packed seed, independent of the source sort order.
      const seed=tel[o+7]>>>16;
      const stride=elder ? 1 : hair ? (z>0 ? 5 : 12) : 1;
      // Split each ordinary scalp sampling bucket into two disjoint
      // seed classes. The extra class is another measured follicle,
      // with its own colour, curvature and attachment at each age.
      // Leave the posterior cap at its original budget. A transferred
      // bust also carries seven identity and four blink channels.
      // Measure depth relative to the eyes, like the exported head.
      const fine=fineGroom && hair && stride>1 && z>eyeDepth-.14;
      if (seed%stride && !(fine && seed%stride===Math.floor(stride/2))) continue;
      const grey=elder ? (brow || beard || half[f+12]<0.16) :
        !extra && !lash && Boolean(roots.kok.ak[i]);
      // One ribbon represents several subpixel hairs. Preserve projected
      // coverage as roots are decimated for the preview.
      const radius=half[f+9]*1e-6*(elder ? 2.1 : hair ? Math.min(stride,8) : beard ? 1 : lash ? 3.2 : 2.4);
      const length=half[f+8]*0.001;
      if (!measured && !(length>0 && radius>0)) continue;
      // Preserve every active beard root in the shared morph texture.
      // Choose topology from the longest live pose, including dormant
      // moustache curls. Reserve 3/5 segments for scalp and 4/6 for brows
      // as expected by transfer_strands.py.
      let beardSteps;
      if (measured && beard) {
        let longest=adult ? half[f+8] : 0;
        for(const {half:h} of flow.values())
          if(h[slot+9]>0)longest=Math.max(longest,h[slot+8]);
        beardSteps=longest>=6 ? 7 : longest>=2.5 ? 2 : 1;
      }
      const steps=beardSteps ?? (lash ? 8 : brow ? (elder ? 6 : 4) : elder ? 5 : beard ? (length<0.0018 ? 1 : 2) : 3);
      const falloff=Math.max(0,Math.min(1,(0.108-y-0.014*Math.max(0,z/0.05))/0.03));
      function trace(age,points,normals,pose,tangents,coords) {
        const [p,n] = pose;
        const point = id => [p[3*id],p[3*id+1],p[3*id+2]];
        const origin=[0,1,2].map(k=>mixAttr(p,k));
        const normal=bir([0,1,2].map(k=>mixAttr(n,k)));
        let row=measured && flow.get(age);
        const live=measured && (row ? row.half[slot+8]>0 && row.half[slot+9]>0 : adult);
        if(measured && !live)row=adult ? null : flow.get(active);
        const h=row ? row.half : half, xy=row ? row.signed : signed, at=row ? slot : f;
        const ab=cik(point(b),point(a)),ac=cik(point(c),point(a));
        const tangent=top(kat(ab,xy[at+4]),kat(ac,xy[at+5]));
        const axis=bir(cik(tangent,kat(normal,nok(tangent,normal))));
        const side=vek(normal,axis);
        // Finer coverage for the young hairline and the sparse elder crown.
        const visibility=elder ? Number(age===90) : stubble ? Number(age===24) :
          young ? Number(age<=24) : beard ?
          ({8:0,24:0,58:1,90:0.24})[age] : lash ? 1 : brow ?
          ({8:0.55,24:1,58:1,90:0.58})[age] :
          age===90 ? falloff*(grey ? 1 : 0.25) : (grey && age<=24 ? 0.15 : 1);
        const size=measured ? (live ? 1 : .001) : Math.max(0.001,visibility);
        const span=(measured ? h[at+8]*.001 : length)*size;
        // Decimation affects width only, never the source centreline.
        // kil.wgsl r0 at the home view (yakV >= 350 mm). Younger
        // translucent cheek fibres narrow with their packed root offset.
        // Dense beard rows and terminal stubble keep their full diameter.
        const vellus=portraitFibres && beard && h[at+19]<=0 && h[at+7]>0;
        const lift=vellus ? h[at+7]/.002 : 0;
        const coverage=vellus ? 1/((1+2.3*lift)*(1+.8*lift)) :
          portraitFibres && brow ? 1 : beard ? 1 : hair ? (elder ? 1.65 : Math.min(stride,age===90 ? 3.2 : 8)) :
          elder ? 1.65 : age===58 ? 2.4 : 1.35;
        const ribbon=measured ? h[at+9]*1e-6*coverage*(fine ? .5 : 1) : radius;
        // kil.wgsl integrates a constant curvature vector in the plane
        // through the initial tangent and the direction of bending.
        const area=measured ? Math.sqrt(Math.hypot(...vek(ab,ac)))*1000 : 0;
        const strain=measured && h[at+18]>0 ? Math.max(-.3,Math.min(.5,1-area/h[at+18])) : 0;
        const tilt=h[at+6]+.436*strain, bend=h[at+10], twist=h[at+11];
        assert([span,ribbon,tilt,bend,twist,h[at+7]].every(Number.isFinite));
        const start=top(origin,kat(normal,h[at+7]*.001));
        const first=top(kat(axis,Math.cos(tilt)),kat(normal,Math.sin(tilt)));
        const up=top(kat(axis,-Math.sin(tilt)),kat(normal,Math.cos(tilt)));
        const reverse=brow && bend>0;
        const rate=Math.max(.001,Math.hypot(bend,twist));
        const curve=kat(top(kat(up,reverse ? -bend : bend),kat(side,twist)),1/rate);
        function arc(root,heading,turn,speed,distance) {
          const angle=speed*distance, c=Math.cos(angle), s=Math.sin(angle);
          return {
            pos:top(root,top(kat(heading,s/speed),kat(turn,(1-c)/speed))),
            dir:bir(top(kat(heading,c),kat(turn,s))),
            back:cik(kat(heading,s),kat(turn,c))
          };
        }
        const elbow=reverse && arc(start,first,curve,rate,.45*span);
        let pos=top(origin,kat(normal,Math.max(0,half[f+7])*.001-.00004));
        for (let k=0;k<=steps;k++) {
          const t=k/steps;
          let dir;
          if(lash) {
            // The closed-lid register uses the same discrete lash path.
            const angle=tilt+span*t*bend;
            dir=bir(top(top(kat(axis,Math.cos(angle)),kat(normal,Math.sin(angle))),kat(side,span*t*twist)));
            if(k)pos=top(pos,kat(dir,span/steps));
          } else {
            ({pos,dir}=reverse && t>.45 ?
              arc(elbow.pos,elbow.dir,elbow.back,1.25*rate,(t-.45)*span) :
              arc(start,first,curve,rate,t*span));
          }
          // kil.wgsl yaricapi keeps scalp fibres cylindrical.
          const width=ribbon*size*(hair ? 1 : 1-(beard ? 0.72 : 0.78)*t*t);
          const across=bir(vek(dir,Math.abs(dir[2])<0.98 ? [0,0,1] : normal));
          // Approximate a rounded strand with two edge normals.
          const facing=bir(vek(across,dir));
          for (const sign of [-1,1]) {
            points.push(...top(pos,kat(across,width*sign)));
            const edge=hair || beard ? bir(top(facing,kat(across,sign*.65))) : normal;
            normals.push(...edge);
            if(tangents) {
              // U follows the fibre and V selects its row. Preserve each
              // brow's skin normal while projecting its tangent onto it.
              const strand=bir(cik(dir,kat(edge,nok(dir,edge))));
              tangents.push(...strand,nok(vek(edge,strand),across)<0 ? -1 : 1);
              coords.push(t,(seed+.5+.25*sign)/65536);
            }
          }
        }
      }
      // Each lane stores the resting optical transmission at one age.
      const transmission=ageGroom && !lash ? [8,24,58,90].map(age=>{
        const row=flow.get(age), at=row ? slot : f;
        const h=row ? row.half : half;
        if(!row && !adult || !(h[at+8]>0 && h[at+9]>0))return 0;
        // Green-band extinction from kil.wgsl sigma. Approximate the
        // combined optical path in the portable single-lobe pigment.
        const mel=h[at+12],red=h[at+13];
        const density=.697*mel+Math.max(.4*red,-1.04*red);
        return Math.exp(-3.6*Math.max(0,density));
      }) : null;
      groups[lash ? 2 : grey ? 1 : 0].strands.push({steps,trace,transmission});
    }
  }
  collect(roots,roots.kok.sayi,false);
  collect(roots.genc,roots.genc.kok.sayi,true);
  function geometry(group,age,pose=poses.get(age)) {
    const points=[], normals=[], triangles=[];
    const lit=strandLight && age===58 && group.name!=='Lashes';
    const tangents=lit ? [] : null, coords=lit ? [] : null;
    const pigment=lit && ageGroom ? [] : null;
    for (const {steps,trace,transmission} of group.strands) {
      const first=points.length/3;
      trace(age,points,normals,pose,tangents,coords);
      if(pigment)for(let k=0;k<2*(steps+1);k++)pigment.push(...transmission);
      if (age===58) for (let j=0;j<steps;j++) {
        const v=first+2*j;
        triangles.push(v,v+1,v+2,v+1,v+3,v+2);
      }
    }
    return {points:Float32Array.from(points),normals:Float32Array.from(normals),
      ...(pigment && {pigment:Float32Array.from(pigment)}),
      ...(lit && {tangents:Float32Array.from(tangents),coords:Float32Array.from(coords)}),
      indices:Uint32Array.from(triangles)};
  }
  function shade(age) {
    const [beard,brow,tau,grey,,young,child,stubble,elder]=deriPay(age);
    return (x,y,k) => {
      const j=4*((y>>2)*128+(x>>2)), second=j+4*128*128;
      const coverage=mask[child ? second+3 : j+3]/255;
      const q=4*((y>>1)*256+(x>>1));
      const optical=ageGroom ? Math.min(1.8,(age===8 ? childFringe : fringe)[y*512+x]) :
        Math.max(1.65*coverage,Math.min(2,fringe[y*512+x]));
      const density=young ? optical*young : shadow.tau[q]/255*tau;
      const transmission=young ? 0.02 : grey+(1-grey)*shadow.tau[q+1]/255;
      const hair=Math.exp(-1.83*density);
      const dark=1-shadow.kok[4*(y*512+x)+k]/255;
      const roots=1-dark*(1+(beard-1)*mask[j]/255+(brow-1)*mask[j+1]/255);
      return Math.max(0.02,roots)*(hair+(1-hair)*transmission)*
        (1-stubble*mask[second]/255)*(1-elder*mask[second+1]/255);
    };
  }
  return {groups,geometry,shade};
}

// Nobody's CPU fitting pass returns a closed ring per row, in mm.
// Store its rest surface and age offsets in the same eye-centred frame
// as the head. No GPU cloth simulation or authored topology is required.
async function shirtForExport() {
  const { TISORT, A, N } = await upstream('giysi/kalip.ts');
  const { dik } = await upstream('giysi/dik.ts');
  const { cocukFark } = await upstream('giysi/cocuk.ts');
  const { BEDEN } = await upstream('yas/yas.ts');
  const { gorunenDeri, satirlar, yuzeyde } = await upstream('giysi/yuzey.ts');
  const head = kafaKur();
  const { P } = dik(TISORT, head);
  // Exclude the covered torso just as in the source renderer. Keep
  // the full bind vertex stream for stable face bounds and morphs.
  const exposed = gorunenDeri(head,P);
  assert(exposed.length && exposed.length%3===0 && exposed.every(i=>i<seam.length));
  const { D } = cocukFark(TISORT);
  assert(P.length === 3*N && D.length === 4*N && N%A === 0);
  // The fit is the centre of the cloth. Sample the source spline
  // through the inner band, rounded collar and exterior. Keep one
  // circumferential sample per column in the portable mesh.
  const rows = satirlar(TISORT).s;
  const count = A*rows.length;
  const triangles = [];
  for (let i=0; i<count-A; i++) {
    const next = (i+1)%A ? i+1 : i+1-A;
    triangles.push(i,next,i+A, next,next+A,i+A);
  }
  const topology = Uint32Array.from(triangles);
  const weld = Uint32Array.from({length:count}, (_,i)=>i);
  const samples = new Map();
  for (const [index,age] of [8,24,58,90].entries()) {
    const [left,right] = yasGozler(age);
    const fit = P.map((x,i) => {
      const k = i%3;
      const child = age===8 ? D[4*Math.floor(i/3)+k] : 0;
      return x*BEDEN.olcek[index][k]+1000*(BEDEN.kay[index][k]+child-(left[k]+right[k])/2);
    });
    const points = new Float32Array(3*count);
    for (const [j,row] of rows.entries()) {
      // Allow one band thickness for collision clearance on the
      // coarser exported surface. Fade it below the neckline.
      const clearance = TISORT.yaka.kalin*Math.max(0,1-row[0]/8);
      for (let i=0;i<A;i++) {
        const {p,n} = yuzeyde(fit,i,row);
        for (let k=0;k<3;k++)points[3*(j*A+i)+k]=(p[k]+clearance*n[k])*0.001;
      }
    }
    assert(points.every(Number.isFinite));
    samples.set(age,{points,normals:normals(points,topology,weld)});
  }
  return {samples,topology,exposed};
}

// Keep the normal age targets at rest. Each additional glTF target
// is a relative blink for one anchor, blended by the same age weights.
async function exportBlinks(gltf,mesh,store) {
  const {kurguAl,kurguEs,halBul,kapakKayma,kaymaUygula,GERI}=await upstream('goz/kapak_oynat.ts');
  const {ADAM}=await upstream('sozlesme/kisi.ts');
  const accessor=(count,position,delta)=>{
    const a={componentType:5126,count,type:'VEC3'};
    if(position){a.min=[0,0,0];a.max=[0,0,0];}
    if(delta){
      assert(delta.length===count*3 && delta.every(Number.isFinite));
      const ids=[], values=[];
      for(let i=0;i<count;i++){
        const j=i*3;
        if(!delta[j] && !delta[j+1] && !delta[j+2])continue;
        ids.push(i);
        for(let k=0;k<3;k++){
          const v=delta[j+k];
          values.push(v);
          if(position){a.min[k]=Math.min(a.min[k],v);a.max[k]=Math.max(a.max[k],v);}
        }
      }
      if(ids.length)a.sparse={count:ids.length,
        indices:{bufferView:store(Uint32Array.from(ids)),componentType:5125},
        values:{bufferView:store(Float32Array.from(values))}};
    }
    return gltf.accessors.push(a)-1;
  };
  const diff=(a,b)=>a.map((v,i)=>v-b[i]);
  // Match yas/hazir.ts. Register each age against the same 58-year
  // surface. Keep the separately authored brows in their rest pose.
  const neutral=kafaKur({...ADAM,yas:58});
  const reference=kurguAl(neutral);
  const lid={...halBul(0,[0,0]),kas:0};
  for(const years of [8,24,58,90]){
    const head=years===58?neutral:kafaKur({...ADAM,yas:years});
    const rig=years===58?reference:kurguEs(head,reference,years);
    const motion=kapakKayma(head,{L:lid,R:lid},rig);
    const [p,n]=poses.get(years);
    const closed=p.slice();
    kaymaUygula(closed,motion);
    const direction=normals(closed);
    mesh.extras.targetNames.push('VIVID_BLINK_'+years);
    mesh.weights.push(0);
    for(const part of mesh.primitives){
      const name=gltf.materials[part.material].name;
      const count=gltf.accessors[part.attributes.POSITION].count;
      let dp,dn;
      if(part===mesh.primitives[0]){
        dp=diff(closed,p);
        dn=diff(direction,n);
      }else if(name==='LeftEye'||name==='RightEye'){
        dp=new Float32Array(count*3);
        for(let i=2;i<dp.length;i+=3)dp[i]=-GERI/1000;
      }else if(name==='Lashes'){
        const lashes=groom.groups.find(g=>g.name===name);
        const open=groom.geometry(lashes,years);
        const shut=groom.geometry(lashes,years,[closed,direction]);
        dp=diff(shut.points,open.points);
        dn=diff(shut.normals,open.normals);
      }
      const target={POSITION:accessor(count,true,dp)};
      if(dn)target.NORMAL=accessor(count,false,dn);
      part.targets.push(target);
    }
    console.log('Blink',years,motion.kose.length);
  }
}

const includeComplexion = process.argv.includes('--complexion');
assert(!includeComplexion || process.argv.includes('--skin'),'--complexion requires --skin');
const includeRelief = process.argv.includes('--relief');
assert(!includeRelief || process.argv.includes('--skin'),'--relief requires --skin');
const relief = new Map();
const shirt = process.argv.includes('--shirt') ? await shirtForExport() : null;
const strandLight=process.argv.includes('--strand-light');
assert(!strandLight || (process.argv.includes('--groom') && process.argv.includes('--skin')),
  '--strand-light requires --skin and --groom');
const includeGroom = process.argv.includes('--groom');
const flowIndex=process.argv.indexOf('--age-groom');
const ageGroom=flowIndex<0 ? null : process.argv[flowIndex+1];
assert(flowIndex<0 || (strandLight && includeGroom && ageGroom && !ageGroom.startsWith('--')),
  '--age-groom needs --strand-light and the computed table directory');
const portraitFibres=process.argv.includes('--portrait-fibres');
assert(!portraitFibres || ageGroom,'--portrait-fibres requires --age-groom');
const fineGroom=process.argv.includes('--fine-groom');
assert(!fineGroom || ageGroom,'--fine-groom requires --age-groom');
if (includeGroom) assert(typeof Float16Array === 'function', 'Node 22 requires --js-float16array');
const groom = includeGroom ? await groomForExport() : null;
if(process.argv.includes('--groom-inputs')) {
  assert(includeGroom,'--groom-inputs requires --groom');
  process.exit(0);
}
let maps;
assert(!process.argv.includes('--pores') || process.argv.includes('--skin'),'--pores requires --skin');
const skin = process.argv.includes('--skin') ? await skinForExport() : null;
const includeEyes = process.argv.includes('--eyes');
if (includeEyes) assert(typeof Float16Array === 'function', 'Node 22 requires --js-float16array');
const eyes = includeEyes ? await eyesForExport() : [];
mkdirSync(output);
const poses = new Map(), shading = new Map();
for (const age of [8, 24, 90, 58]) {
  const dir = join(output, String(age));
  mkdirSync(dir);
  const [left, right] = yasGozler(age);
  const center = left.map((v, i) => (v + right[i]) / 2);
  const positions = yasKonum(age).map((v, i) => v - center[i % 3]);
  assert(positions.length === seam.length * 3 && positions.every(Number.isFinite));
  const min = [Infinity, Infinity, Infinity], max = min.map(v => -v);
  positions.forEach((v, i) => {
    min[i%3] = Math.min(min[i%3], v);
    max[i%3] = Math.max(max[i%3], v);
  });
  const directions = normals(positions);
  poses.set(age, [positions, directions]);
  shading.set(age,includeRelief ? reliefNormals(positions,directions,relief.get(age)) : directions);
  const chunks = [positions, directions, uv, indices];
  let size = 0;
  const bufferViews = chunks.map(({byteLength}) => {
    const byteOffset = size;
    size += byteLength;
    return {buffer: 0, byteOffset, byteLength};
  });
  const accessors = chunks.map((data, i) => ({
    bufferView: i, componentType: i === 3 ? 5125 : 5126,
    count: i === 3 ? indices.length : seam.length,
    type: ['VEC3', 'VEC3', 'VEC2', 'SCALAR'][i], ...(!i && {min, max})
  }));
  const gltf = {
    asset: {version: '2.0', copyright: license.split('\n')[2]},
    scene: 0, scenes: [{nodes: [0]}], nodes: [{name: 'Head', mesh: 0}],
    meshes: [{name: 'VividHead', primitives: [{
      attributes: {POSITION: 0, NORMAL: 1, TEXCOORD_0: 2}, indices: 3, material: 0
    }]}],
    materials: [{name: 'Clay', pbrMetallicRoughness: {
      baseColorFactor: [0.52, 0.46, 0.41, 1], metallicFactor: 0, roughnessFactor: 0.68
    }}],
    buffers: [{uri: 'head.bin', byteLength: size}], bufferViews, accessors
  };
  function writeAsset(dir, withSkin = false) {
    writeFileSync(join(dir, 'LICENSE'), license);
    writeFileSync(join(dir, 'head.bin'), Buffer.concat(chunks.map(a =>
      Buffer.from(a.buffer, a.byteOffset, a.byteLength))));
    writeFileSync(join(dir, 'head.gltf'), JSON.stringify(gltf));
    writeFileSync(join(dir, 'asset.json'), JSON.stringify({
      version: 1, model: 'head.gltf', authoredHair: true,
      ...(withSkin && {appearance: '58.json'})
    }));
  }
  writeAsset(dir);
  if (age === 58) {
    // Relative glTF morphs share the same index and UV streams.
    chunks[1]=shading.get(58);
    const mesh = gltf.meshes[0];
    const targets = mesh.primitives[0].targets = [];
    mesh.extras = {targetNames: []};
    mesh.weights = [0, 0, 0];
    const append = (delta, type, bounds = false) => {
      assert(delta.every(Number.isFinite), 'Non-finite geometry');
      const bufferView = bufferViews.length;
      const count = delta.length / ({VEC4: 4, VEC3: 3, VEC2: 2, SCALAR: 1})[type];
      const accessor = {bufferView, componentType: type === 'SCALAR' ? 5125 : 5126, count, type};
      if (bounds) {
        accessor.min = [Infinity, Infinity, Infinity];
        accessor.max = accessor.min.map(v => -v);
        delta.forEach((v, i) => {
          accessor.min[i%3] = Math.min(accessor.min[i%3], v);
          accessor.max[i%3] = Math.max(accessor.max[i%3], v);
        });
      }
      accessors.push(accessor);
      bufferViews.push({buffer: 0, byteOffset: size, byteLength: delta.byteLength});
      size += delta.byteLength;
      chunks.push(delta);
      return bufferView;
    };
    const addDelta = (sample, base, bounds) =>
      append(sample.map((v,i) => v - base[i]), 'VEC3', bounds);
    for (const anchor of [8, 24, 90]) {
      const [p] = poses.get(anchor);
      mesh.extras.targetNames.push('VIVID_AGE_' + anchor);
      targets.push({POSITION: addDelta(p, positions, true), NORMAL: addDelta(shading.get(anchor), shading.get(58), false)});
    }
    const live = join(output, 'live');
    mkdirSync(live);
    if (eyes.length) {
      gltf.images = [];
      gltf.textures = [];
      for (const [index, eye] of eyes.entries()) {
        const name = index === 0 ? 'LeftEye' : 'RightEye';
        const uri = name + '.png';
        writeFileSync(join(live, uri), eye.png);
        gltf.images.push(skin ? {uri, name:'VIVID_AGE_'+name} : {uri});
        gltf.textures.push({source: index});
        const material = gltf.materials.length;
        gltf.materials.push({name, pbrMetallicRoughness: {
          baseColorTexture: {index}, metallicFactor: 0, roughnessFactor: 0.19
        }});
        {
          const rim = eye.rims.get(58);
          const slot = gltf.materials.length;
          gltf.materials.push({name: name+'Corners', doubleSided: true,
            pbrMetallicRoughness: {baseColorFactor: [0.44,0.28,0.23,1],
              metallicFactor: 0, roughnessFactor: 0.35}});
          mesh.primitives.push({
            attributes: {POSITION: append(rim.points,'VEC3',true),
              NORMAL: append(rim.normals,'VEC3')},
            indices: append(rim.indices,'SCALAR'), material: slot,
            targets: [8,24,90].map(years => {
              const sample = eye.rims.get(years);
              assert.deepEqual(sample.indices, rim.indices);
              return {POSITION: addDelta(sample.points,rim.points,true),
                NORMAL: addDelta(sample.normals,rim.normals,false)};
            })
          });
        }
        const neutral = eye.pose(58);
        mesh.primitives.push({
          attributes: {POSITION: append(neutral, 'VEC3', true),
            NORMAL: append(eye.normal, 'VEC3'), TEXCOORD_0: append(eye.uv, 'VEC2')},
          indices: append(eye.indices, 'SCALAR'), material,
          targets: [8,24,90].map(years => ({
            POSITION: addDelta(eye.pose(years), neutral, true)
          }))
        });
      }
    }
    if (shirt) {
      mesh.primitives[0].indices=append(shirt.exposed,'SCALAR');
      const material = gltf.materials.length;
      gltf.materials.push({name:'Jersey',doubleSided:true,pbrMetallicRoughness:{
        baseColorFactor:[0.002,0.002,0.003,1],metallicFactor:0,roughnessFactor:0.93
      }});
      const rest = shirt.samples.get(58);
      mesh.primitives.push({
        attributes:{POSITION:append(rest.points,'VEC3',true),NORMAL:append(rest.normals,'VEC3')},
        indices:append(shirt.topology,'SCALAR'), material,
        targets:[8,24,90].map(age => {
          const sample = shirt.samples.get(age);
          return {POSITION:addDelta(sample.points,rest.points,true),
            NORMAL:addDelta(sample.normals,rest.normals,false)};
        })
      });
    }
    if (groom) for (const group of groom.groups) {
      if (!group.strands.length) continue;
      const material = gltf.materials.length;
      const name=ageGroom && group.name!=='Lashes' ? 'VIVID_AGE_'+group.name : group.name;
      gltf.materials.push({name, doubleSided:true, pbrMetallicRoughness:{
        baseColorFactor:[...group.colour,1], metallicFactor:0, roughnessFactor:0.68
      }});
      const rest=groom.geometry(group,58);
      mesh.primitives.push({
        attributes:{POSITION:append(rest.points,'VEC3',true),NORMAL:append(rest.normals,'VEC3'),
          ...(rest.pigment && {COLOR_0:append(rest.pigment,'VEC4')}),
          ...(rest.tangents && {TANGENT:append(rest.tangents,'VEC4'),TEXCOORD_0:append(rest.coords,'VEC2')})},
        indices:append(rest.indices,'SCALAR'),material,
        targets:[8,24,90].map(years => {
          const sample=groom.geometry(group,years);
          return {POSITION:addDelta(sample.points,rest.points,true),
            NORMAL:addDelta(sample.normals,rest.normals,false)};
        })
      });
      console.log(group.name,group.strands.length);
    }
    if (skin) {
      gltf.images ??= [];
      gltf.textures ??= [];
      const uri = 'pigment.png';
      writeFileSync(join(live,uri),skin);
      const index = gltf.textures.length;
      gltf.textures.push({source: gltf.images.length});
      gltf.images.push({uri});
      gltf.materials[0] = {name: 'VIVID_AGE_Skin', pbrMetallicRoughness: {
        baseColorTexture: {index}, metallicFactor: 0, roughnessFactor: 0.62
      }};
    }
    if(maps) {
      function texture(uri,bytes) {
        writeFileSync(join(live,uri),bytes);
        const source=gltf.images.push({uri})-1;
        return {index:gltf.textures.push({source})-1};
      }
      gltf.materials[0].normalTexture=texture('pores.png',maps.normal);
      gltf.materials[0].pbrMetallicRoughness.metallicRoughnessTexture=texture('oil.png',maps.roughness);
    }
    if(process.argv.includes('--blink'))await exportBlinks(gltf,mesh,data=>{
      const view=bufferViews.push({buffer:0,byteOffset:size,byteLength:data.byteLength})-1;
      chunks.push(data);
      size+=data.byteLength;
      return view;
    });
    if(portraitFibres)mesh.extras.vividPortraitFibres=true;
    gltf.buffers[0].byteLength = size;
    writeAsset(live, Boolean(skin));
    for (const years of [8, 16, 24, 34, 58, 70, 90]) {
      const look = JSON.stringify({
        version: 1, materials: {
          ...(skin && {VIVID_AGE_Skin: 'skin'}),
          ...(strandLight && (ageGroom ? {VIVID_AGE_Chestnut:'hair',VIVID_AGE_Ash:'hair'} :
            {Chestnut:'hair',Ash:'hair'})),
          ...(skin && eyes.length && {LeftEye: 'eyes', RightEye: 'eyes'})
        },
        values: {
          'portrait.age': years,
          ...(strandLight && {'hair.shine':.36,'hair.shineWidth':.53,'hair.roughness':.59}),
          ...(skin && {'skin.roughness':0.76,'skin.saturation':0.83}),
          ...(skin && eyes.length && {
            'eyes.bakedIris':1, 'eyes.irisUvScale':0.55, 'eyes.irisSize':0.14,
            'eyes.pupilSize':0.03915, 'eyes.leftU':0.5, 'eyes.rightU':0.5,
            'eyes.centerV':0.5, 'eyes.roughness':0.22, 'eyes.lidShadow':0.92
          })
        }
      });
      writeFileSync(join(live, years + '.json'),look);
      // Studio discovers a neighbouring look by filename.
      if(skin && years===34)writeFileSync(join(live,'appearance.json'),look);
    }
  }
  console.log(age, seam.length, indices.length / 3, 'eye spacing mm',
    (1000 * Math.abs(left[0] - right[0])).toFixed(2));
}
