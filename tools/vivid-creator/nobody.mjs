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
function normals(p) {
  const sums = new Float64Array(p.length);
  for (let i = 0; i < indices.length; i += 3) {
    const a = 3 * indices[i], b = 3 * indices[i + 1], c = 3 * indices[i + 2];
    const x = p[b]-p[a], y = p[b+1]-p[a+1], z = p[b+2]-p[a+2];
    const u = p[c]-p[a], v = p[c+1]-p[a+1], w = p[c+2]-p[a+2];
    for (let k = i; k < i + 3; k++) {
      const j = 3 * seam[indices[k]];
      sums[j] += y*w-z*v;
      sums[j+1] += z*u-x*w;
      sums[j+2] += x*v-y*u;
    }
  }
  const n = new Float32Array(p.length);
  seam.forEach((v, i) => {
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

// Bake upstream pigment fields once. All four tiles use the original
// 400 mm UV domain. The renderer interpolates their linear reflectances.
async function skinForExport() {
  const { yasAc } = await upstream('doku/yasboya.ts');
  const { YAS_BOYA, YAS_KUTU, YAS_ORTA, YAS_BENEK } = await upstream('doku/yasharita.ts');
  const { KOD64, ornekle } = await upstream('doku/yasogrenci.ts');
  const { ogrenciAc, ortaAc } = await upstream('doku/ogrencikur.ts');
  const { BOLGE } = await upstream('doku/bolge.ts');
  const { yuzKur } = await upstream('doku/basta.ts');
  const { ten } = await upstream('doku/ten.ts');
  const { ADAM } = await upstream('sozlesme/kisi.ts');
  const { deriRengi, srgb, TABLO } = await upstream('cizici/renk.ts');
  const surface = yuzKur(kafaKur(), ADAM);
  const adult = ogrenciAc(), detail = ortaAc();
  const lip = ten(ADAM).dudak;
  const lipFields = [Math.log(ADAM.melanin*BOLGE.dudak.mel*lip[1]),
    Math.log(ADAM.kan*BOLGE.dudak.kan*lip[0]), lip[2]];
  const n = 512, w = 2*n, stride = w*3+1;
  const pixels = Buffer.alloc(w*stride);
  const clamp = (x, [lo, hi]) => Math.max(lo, Math.min(hi, x));
  const unit = x => Math.max(0, Math.min(1, x));
  function resample(fields, [x,y,width,height]) {
    return fields.map(f => ornekle(yasAc(f), f[0], n, n,
      [-x/width, -y/height, 1/width, 1/height]));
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
    const data = YAS_BOYA[age];
    const base = data && resample(data.taban, YAS_KUTU);
    const mid = data && resample(data.orta, YAS_ORTA);
    if (data) spots(base, data.leke);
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
        fields=['mel','kan','ok'].map((key,k) => adult.oku(key,u,v)+(local?.[k] ?? 0));
      }
      const [m,h,o]=fields.map((f,k) => f+amount*(lipAtAge[k]-f));
      const rgb=deriRengi(clamp(Math.exp(m),TABLO.mel),clamp(Math.exp(h),TABLO.kan),clamp(o,TABLO.oks));
      const offset=((tile>>1)*n+y)*stride+1+3*((tile%2)*n+x);
      for (let k=0;k<3;k++) {
        assert(Number.isFinite(rgb[k]));
        pixels[offset+k]=Math.round(255*unit(srgb(rgb[k])));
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
  const { gozKisi } = await upstream('goz/kisilik.ts');
  const { OLCU, yuzeyR, yuzey, bir } = await upstream('goz/olcu.ts');
  function eyeTexture(left) {
    const iris = irisKur(ADAM.tohum + (left ? 11 : 23), {
      lekeli: !left, iris: gozKisi(ADAM).iris
    }).renk[0];
    const w = 512, stride = w*3+1;
    const pixels = Buffer.alloc(w*stride);
    for (let j = 0; j < w; ++j) for (let i = 0; i < w; ++i) {
      const x = ((i+0.5)/w-0.5)*2*OLCU.R;
      const y = (0.5-(j+0.5)/w)*2*OLCU.R/OLCU.dikey;
      const radius = Math.hypot(x, y);
      const off = j*stride+1+3*i;
      if (radius < IRIS.rp0) {
        pixels.set([7,5,4], off);
      } else if (radius < OLCU.iris) {
        const col = Math.floor((Math.atan2(y,x)/(2*Math.PI)+1)%1 * iris.w);
        const row = Math.floor((radius-IRIS.rp0)/(OLCU.iris-IRIS.rp0)*iris.h);
        const idx = (row*iris.w+col)*4;
        pixels.set(iris.v.subarray(idx,idx+3), off);
      } else {
        pixels.set([194,186,175], off);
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

const skin = process.argv.includes('--skin') ? await skinForExport() : null;
const includeEyes = process.argv.includes('--eyes');
if (includeEyes) assert(typeof Float16Array === 'function', 'Node 22 requires --js-float16array');
const eyes = includeEyes ? await eyesForExport() : [];
mkdirSync(output);
const poses = new Map();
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
    const mesh = gltf.meshes[0];
    const targets = mesh.primitives[0].targets = [];
    mesh.extras = {targetNames: []};
    mesh.weights = [0, 0, 0];
    const append = (delta, type, bounds = false) => {
      assert(delta.every(Number.isFinite), 'Non-finite geometry');
      const bufferView = bufferViews.length;
      const count = delta.length / ({VEC3: 3, VEC2: 2, SCALAR: 1})[type];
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
      const [p, n] = poses.get(anchor);
      mesh.extras.targetNames.push('VIVID_AGE_' + anchor);
      targets.push({POSITION: addDelta(p, positions, true), NORMAL: addDelta(n, directions, false)});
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
        gltf.images.push({uri});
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
    gltf.buffers[0].byteLength = size;
    writeAsset(live, Boolean(skin));
    for (const years of [8, 16, 24, 34, 58, 70, 90]) {
      writeFileSync(join(live, years + '.json'), JSON.stringify({
        version: 1, materials: skin ? {VIVID_AGE_Skin: 'skin'} : {}, values: {'portrait.age': years}
      }));
    }
  }
  console.log(age, seam.length, indices.length / 3, 'eye spacing mm',
    (1000 * Math.abs(left[0] - right[0])).toFixed(2));
}
