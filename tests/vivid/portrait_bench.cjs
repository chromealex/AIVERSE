// Local Renderer3D edit latency, measured inside Chrome. Observe uploads only.
// No drawing or changes to the engine's resources or presentation clock.
const { chromium } = require('playwright');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const http = require('node:http');
const path = require('node:path');
const root = process.argv[2];
const frames = process.argv[3];
const types = new Map([
  ['index.html', 'text/html; charset=utf-8'], ['portrait.js', 'text/javascript'],
  ['portrait.wasm', 'application/wasm'], ['portrait.data', 'application/octet-stream']
]);
for (const name of types.keys()) assert(fs.statSync(path.join(root, name)).isFile());
if (frames) fs.mkdirSync(frames, {recursive: true});

const server = http.createServer((req, res) => {
  const name = req.url.slice(1) || 'index.html';
  if (!types.has(name)) return res.writeHead(404).end();
  const file = path.join(root, name);
  res.writeHead(200, {
    'Content-Type': types.get(name), 'Content-Length': fs.statSync(file).size,
    'Cache-Control': 'public,max-age=600'
  });
  fs.createReadStream(file).pipe(res);
});

function observeUploads() {
  const getContext = HTMLCanvasElement.prototype.getContext;
  HTMLCanvasElement.prototype.getContext = function(type, ...args) {
    const gl = getContext.call(this, type, ...args);
    if (this.id === 'canvas' && type === 'webgl2' && gl && !window.canvasCoverage) {
      window.canvasCoverage = { requested: args[0]?.antialias, samples: gl.getParameter(gl.SAMPLES) };
    }
    return gl;
  };
  const proto = WebGL2RenderingContext.prototype;
  const link = proto.linkProgram;
  proto.linkProgram = function(...args) {
    if (window.editSample) window.editSample.links++;
    return link.apply(this, args);
  };
  const upload = proto.bufferSubData;
  proto.bufferSubData = function(target, ...args) {
    const sample = window.editSample;
    if (sample && target === this.ARRAY_BUFFER) {
      sample.callStart = performance.now();
      if (!sample.buffer) sample.buffer = sample.callStart;
    }
    const result = upload.call(this, target, ...args);
    if (sample && target === this.ARRAY_BUFFER) {
      sample.uploadMs += performance.now() - sample.callStart;
    }
    return result;
  };
}

function edit([id, value]) {
  return new Promise((resolve, reject) => {
    const control = document.getElementById(id);
    const ready = window.portraitReady;
    const timeout = setTimeout(() => reject(Error('Missing Renderer3D submission')), 15000);
    window.portraitReady = (age, side) => {
      const end = performance.now();
      window.portraitReady = ready;
      ready(age, side);
      const {begin, buffer, links, uploadMs} = window.editSample;
      window.editSample = null;
      requestAnimationFrame(() => {
        clearTimeout(timeout);
        resolve({id, value, links, uploadMs, age: Math.round(age), buffer: buffer ? buffer - begin : null,
          submit: end - begin, raf: performance.now() - begin});
      });
    };
    control.value = value;
    window.editSample = {begin: performance.now(), links: 0, uploadMs: 0};
    control.dispatchEvent(new Event('input', {bubbles: true}));
  });
}

function median(rows, key) {
  const times = rows.map(r => r[key]).sort((a, b) => a - b);
  return ((times[Math.floor((times.length - 1) / 2)] + times[Math.floor(times.length / 2)]) / 2).toFixed(1);
}

async function checkRecovery(page, visit) {
  const canvas = page.locator('canvas');
  const box = await canvas.boundingBox();
  const move = (x, y) => page.mouse.move(box.x+x*box.width, box.y+y*box.height);
  const rest = await canvas.screenshot();
  const studio = await page.locator('h1').innerText() === 'Nobody';
  await move(studio ? .462 : .5, studio ? .506 : .56);
  await page.mouse.down();
  await move(.54, .51);
  assert(rest.equals(await canvas.screenshot()), 'a drag from the nose grabbed a cheek');
  await page.mouse.up();
  for (const x of studio ? [.54, .38] : [.62, .38]) {
    await move(x, studio ? .51 : .56);
    await page.mouse.down();
    await page.waitForFunction(() => document.querySelector('#state').textContent.includes('щека'));
    await move(x+.06, studio ? .43 : .48);
    const grip = await canvas.screenshot();
    await page.mouse.up();
    await page.waitForSelector('canvas[data-recovering="true"]');
    const recovering = await canvas.screenshot();
    await page.waitForSelector('canvas[data-recovering="false"]');
    assert(!grip.equals(rest) && !recovering.equals(grip) && !recovering.equals(rest));
    assert(rest.equals(await canvas.screenshot()), 'cheek did not restore the authored pose');
  }
  console.log(visit, 'both cheeks changed during release and returned to rest');
}

async function run(browser) {
  const page = await browser.newPage({viewport: {width: 1160, height: 860}});
  const errors = [];
  page.on('pageerror', e => errors.push(e.message));
  await page.addInitScript(observeUploads);
  for (const visit of ['cold', 'warm']) {
    const start = Date.now();
    if (visit === 'cold') await page.goto('http://127.0.0.1:' + server.address().port);
    else await page.reload();
    await page.waitForSelector('fieldset:not([disabled])', {timeout: 60000});
    console.log(visit, 'ready ms', Date.now() - start);
    const measured = await page.locator('h1').innerText() === 'Nobody';
    const coverage = await page.evaluate(() => window.canvasCoverage);
    assert.equal(coverage.requested, measured, 'unexpected canvas antialias request');
    console.log(visit, 'canvas samples', coverage.samples);
    {
      const canvas = page.locator('canvas');
      const neutral = await canvas.screenshot();
      for (const [id,value] of (measured ? [['light',100],['expression',1],['gaze',-12],['gaze',12]] : [['gaze',-12],['gaze',12]])) {
        const sample = await page.evaluate(edit,[id,value]);
        assert.equal(sample.links,0,id+' changed program');
        const capture = await canvas.screenshot(frames && visit === 'cold' ?
          {path:path.join(frames,id+(value<0?'-left':'')+'-active.png')} : {});
        assert(!neutral.equals(capture), id+' had no visible effect');
        await page.evaluate(edit,[id,0]);
        assert(neutral.equals(await canvas.screenshot()), id+' did not reset');
      }
      console.log(visit, measured?'Nobody pupil, fold and gaze edits rendered and reset':'Iris gaze edits rendered and reset');
    }
    const samples = [];
    for (const [id, values] of [['age', [8, 90, 16, 24, 58, 45, 80, 34]],
                                 ['press', [30, 80, 0]], ['light', [50, 0]]]) {
      for (const value of values) {
        const row = await page.evaluate(edit, [id, value]);
        assert.equal(row.age, id === 'age' ? value : 34);
        assert(row.raf >= row.submit && row.submit > 0);
        if (id !== 'light') assert(row.buffer > 0 && row.buffer <= row.submit);
        assert(row.links <= (id === 'age' ? 1 : 0), id + ' linked ' + row.links + ' programs');
        samples.push(row);
        if (visit === 'cold' && [8, 24, 58, 90, 80, 34].includes(value)) {
          // Keep the same capture workload with and without a destination.
          await page.locator('canvas').screenshot(frames ? {path: path.join(frames, id+'-'+value+'.png')} : {});
        }
      }
    }
    console.log(visit, 'links per edit', samples.map(r => r.links).join(','));
    const age = samples.filter(r => r.id === 'age' && r.value !== 34);
    const press = samples.filter(r => r.id === 'press' && r.value !== 0);
    console.log(visit, 'age n=7 median ms to upload', median(age,'buffer'),
      'to submit', median(age,'submit'), 'to next RAF', median(age,'raf'),
      'first age edit', age[0].submit.toFixed(1), 'pressure n=2 to submit', median(press,'submit'));
    for (const years of [34, 8, 90]) {
      if (years !== 34) await page.evaluate(edit, ['age', years]);
      const steps = [];
      for (const value of [10, 25, 50, 75, 100, 70, 40, 20, 0]) {
        const sample = await page.evaluate(edit, ['press', value]);
        assert.equal(sample.age, years);
        assert.equal(sample.links, 0);
        assert(sample.buffer > 0 && sample.buffer <= sample.submit);
        steps.push(sample);
        if (frames && visit === 'cold' && [100, 0].includes(value)) {
          await page.locator('canvas').screenshot({path: path.join(frames, 'pressure-'+years+'-'+value+'.png')});
        }
      }
      console.log(visit, 'pressure age', years, 'n=9 median ms to upload', median(steps,'buffer'),
        'in GL upload calls', median(steps,'uploadMs'), 'to submit', median(steps,'submit'));
    }
    await page.evaluate(edit, ['age', 34]);
    if (measured) {
      // Switching age with the brush and eye pose already active must
      // resolve exactly as editing the same pose on a fresh age bind.
      const surface=page.locator('canvas');
      const rest=await surface.screenshot();
      await page.evaluate(edit,['press',75]);
      await page.evaluate(edit,['gaze',-9]);
      const reference=await surface.screenshot();
      assert(!rest.equals(reference));
      for(const age of [8,90,58,34])await page.evaluate(edit,['age',age]);
      assert(reference.equals(await surface.screenshot()),'stale cheek or eye pose after changing age');
      await page.evaluate(edit,['gaze',0]);
      await page.evaluate(edit,['press',0]);
      assert(rest.equals(await surface.screenshot()),'preview did not recover its neutral pose');
      console.log(visit,'active pressure and gaze round trip across ages passed');
    }
    await checkRecovery(page, visit+' dry');
    // Nine percent at 20 C leaves film above the wet threshold but below
    // sliding onset, so a moving droplet cannot satisfy the recovery check.
    await page.evaluate(edit, ['wet', 9]);
    const canvas = page.locator('canvas');
    const damp = await canvas.screenshot();
    for (const pressure of [80, 0]) {
      const row = await page.evaluate(edit, ['press', pressure]);
      assert.equal(row.links, 0, 'wet pressure relinked the skin');
      assert.equal(damp.equals(await canvas.screenshot()), pressure === 0);
    }
    await checkRecovery(page, visit+' damp');
  }
  assert.equal(errors.length, 0);
}

server.listen(0, '127.0.0.1', async () => {
  let browser;
  try {
    browser = await chromium.launch({channel: 'chrome', headless: true,
      args: ['--enable-webgl', '--use-gl=angle', '--use-angle=metal']});
    await run(browser);
  } catch (error) {
    console.error(error.message);
    process.exitCode = 1;
  } finally {
    await browser?.close();
    server.close();
  }
});
