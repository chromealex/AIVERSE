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

mkdirSync(output);
for (const age of [8, 24, 58, 90]) {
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
  const chunks = [positions, normals(positions), uv, indices];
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
  writeFileSync(join(dir, 'LICENSE'), license);
  writeFileSync(join(dir, 'head.bin'), Buffer.concat(chunks.map(a =>
    Buffer.from(a.buffer, a.byteOffset, a.byteLength))));
  writeFileSync(join(dir, 'head.gltf'), JSON.stringify(gltf));
  writeFileSync(join(dir, 'asset.json'), JSON.stringify({
    version: 1, model: 'head.gltf', authoredHair: true
  }));
  console.log(age, seam.length, indices.length / 3, 'eye spacing mm',
    (1000 * Math.abs(left[0] - right[0])).toFixed(2));
}
