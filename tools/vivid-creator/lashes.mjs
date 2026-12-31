// Offline bridge to the seeded curves in Nobody, in eye-local mm.
// Input is either shaped head vertices (metres) or resampled lid arcs.
import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { pathToFileURL } from 'node:url';
import assert from 'node:assert/strict';

const checkout = process.argv[2];
assert(readFileSync(resolve(checkout, 'LICENSE'), 'utf8').includes('Copyright (c) 2026 Ediz Ege Mercan'));
const source = name => import(pathToFileURL(resolve(checkout, 'src', name)));
const { ADAM } = await source('sozlesme/kisi.ts');
const { kirpikKur, kirpikYari } = await source('goz/kirpik.ts');
const { EGRI_N } = await source('goz/kapak.ts');
const { agEgri, GERI, YANLAR } = await source('goz/kapak_oynat.ts');
const input = JSON.parse(readFileSync(0, 'utf8'));
let neutral, yasGozler;
if (input[0].head) {
  const mesh = await source('kafes/kafa.ts');
  neutral = mesh.kafaKur({...ADAM, yas:58});
  yasGozler = mesh.yasGozler;
}
const results = [];
for (const frame of input) {
  const result = [];
  for (const [i, side] of YANLAR.entries()) {
    let curve, centre;
    if (frame.head) {
      // The measured pack is eye-centred. Translate back for agEgri,
      // which uses the neutral chain indices and a socket-local basis.
      const eyes = yasGozler(frame.age);
      centre = eyes[i].map((x,k) => 500*(x-eyes[1-i][k]));
      const shift = neutral.goz[side].merkez.map((x,k) => x-centre[k]*.001);
      const data = Buffer.from(frame.head, 'base64');
      const points = new Float32Array(data.buffer, data.byteOffset, data.byteLength / 4);
      assert.equal(points.length, neutral.konum.length);
      for (let j=0;j<points.length;j++) points[j] += shift[j%3];
      curve = agEgri(neutral, points, side, frame.closed ? GERI : 0);
      if (frame.closed) centre[2] -= GERI;
    } else {
      ({curve, centre} = frame.sides[i]);
    }
    assert.equal(curve.ustOn.length, EGRI_N);
    assert.equal(Math.sign(curve.ustOn[0][0]), i ? 1 : -1);
    const strands = kirpikKur(curve, ADAM.tohum+7*i, frame.wet ? 1 : 0);
    for (const s of strands) {
      const control = [s.p0,s.p1,s.p2].map(p => p.map((v,k) => (v+centre[k])*.001));
      const radius = Array.from({length:11}, (_,j) => kirpikYari(s,j/10)*.001);
      result.push({control, radius, upper:s.ust, side});
    }
  }
  results.push(result);
}
process.stdout.write(JSON.stringify(results));
