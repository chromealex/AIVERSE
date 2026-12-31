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
  const viewport=proto.viewport;
  const indexed=proto.drawElements;
  let shadowViewport=false;
  proto.viewport=function(x,y,w,h){
    shadowViewport=w===2048 && h===2048;
    return viewport.call(this,x,y,w,h);
  };
  proto.drawElements=function(...args){
    if(shadowViewport && window.canvasCoverage)window.canvasCoverage.caster=true;
    return indexed.apply(this,args);
  };
  const link = proto.linkProgram;
  proto.linkProgram = function(...args) {
    if (window.editSample) window.editSample.links++;
    return link.apply(this, args);
  };
  const upload = proto.bufferSubData;
  proto.bufferSubData = function(target, ...args) {
    const sample = window.editSample;
    if (sample && target === this.ARRAY_BUFFER) {
      sample.bytes += args.length>=4 ? args[3]*args[1].BYTES_PER_ELEMENT : args[1].byteLength;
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
      const {begin, buffer, links, bytes, uploadMs} = window.editSample;
      window.editSample = null;
      requestAnimationFrame(() => {
        clearTimeout(timeout);
        resolve({id, value, links, bytes, uploadMs, age: Math.round(age), buffer: buffer ? buffer - begin : null,
          submit: end - begin, raf: performance.now() - begin});
      });
    };
    control.value = value;
    window.editSample = {begin: performance.now(), links: 0, bytes: 0, uploadMs: 0};
    control.dispatchEvent(new Event('input', {bubbles: true}));
  });
}

function median(rows, key) {
  const times = rows.map(r => r[key]).sort((a, b) => a - b);
  return ((times[Math.floor((times.length - 1) / 2)] + times[Math.floor(times.length / 2)]) / 2).toFixed(1);
}

async function checkRecovery(page, visit, frontal=false) {
  const canvas = page.locator('canvas');
  const box = await canvas.boundingBox();
  const move = (x, y) => page.mouse.move(box.x+x*box.width, box.y+y*box.height);
  const rest = await canvas.screenshot();
  const studio = !!process.env.VIVID_REQUIRE_BUST || await page.locator('h1').innerText() === 'Nobody';
  await move(frontal ? .49 : studio ? .462 : .5, studio ? .506 : .56);
  await page.mouse.down();
  await move(.54, .51);
  assert(rest.equals(await canvas.screenshot()), 'a drag from the nose grabbed a cheek');
  await page.mouse.up();
  for (const x of frontal ? [.65,.33] : studio ? [.54, .38] : [.62, .38]) {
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
  const deviceScaleFactor=Number(process.env.VIVID_DPR || 1);
  assert([1,2,3].includes(deviceScaleFactor));
  const page = await browser.newPage({deviceScaleFactor,viewport: {width: 1160, height: 860}});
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
    const lit = measured || !!process.env.VIVID_REQUIRE_LIGHT;
    const coverage = await page.evaluate(() => window.canvasCoverage);
    const [css,pixels]=await page.locator('canvas').evaluate(el=>[el.getBoundingClientRect().width,el.width]);
    const target=Math.min(1280,css*(lit ? deviceScaleFactor : 1));
    assert(Math.abs(pixels-target)<=1,'unexpected portrait render size '+pixels+' for '+css);
    console.log(visit,'portrait width',pixels,'DPR',deviceScaleFactor);
    assert.equal(coverage.requested, lit, 'unexpected canvas antialias request');
    const eyelids=await page.locator('#blink').isVisible();
    if(process.env.VIVID_REQUIRE_BLINK)assert(eyelids,'eyelid targets missing');
    const key=await page.locator('#key').isVisible();
    assert.equal(key,lit);
    assert.equal(!!coverage.caster,lit,'portrait shadow draw');
    console.log(visit, 'canvas samples', coverage.samples,'shadow draw',!!coverage.caster);
    {
      const canvas = page.locator('canvas');
      const neutral = await canvas.screenshot();
      // Exercise the first morph before age or material edits can warm it.
      if(eyelids){
        const first=await page.evaluate(edit,['blink',100]);
        console.log(visit,'first blink links',first.links,'submit ms',first.submit);
        assert.equal(first.links,0,'first blink linked a new shader');
        assert(first.bytes<4096,'first blink uploaded geometry');
        const closed=await canvas.screenshot();
        assert(!neutral.equals(closed),'first blink stayed open');
        const open=await page.evaluate(edit,['blink',0]);
        assert.equal(open.links,0,'reopening linked a new shader');
        assert(neutral.equals(await canvas.screenshot()),'first blink changed bind pose');
      }
      assert.equal(await page.locator('#orbit').isVisible(),lit);
      if(lit){
        for(const [id,value] of [['orbit',-40],['orbit',40],['orbit',0],['zoom',200]]){
          const row=await page.evaluate(edit,[id,value]);
          assert.equal(row.links,0,'lens relinked shaders');
          if(id==='zoom')assert(row.bytes<4096,'optical zoom uploaded geometry');
          const capture=await canvas.screenshot(frames && visit==='cold' ?
            {path:path.join(frames,id+'-'+value+'.png')} : {});
          assert(!capture.equals(neutral),id+' unchanged');
        }
        if(measured || process.env.VIVID_REQUIRE_BUST)await checkRecovery(page,visit+' frontal 2x',true);
        await page.locator('fieldset button').click();
        await page.waitForFunction(()=>document.querySelector('#orbit').value==='16' &&
          document.querySelector('#zoom').value==='100');
        assert(neutral.equals(await canvas.screenshot()),'camera reset changed portrait');
        console.log(visit,'orbit, zoom and home passed');
      }
      for (const [id,value] of (lit ? [['key',-60],['key',60],['light',100],['expression',1],['gaze',-12],['gaze',12]] : [['gaze',-12],['gaze',12]])) {
        const sample = await page.evaluate(edit,[id,value]);
        assert.equal(sample.links,0,id+' changed program');
        if(id==='key')assert(sample.bytes<4096,'light edit uploaded geometry');
        const capture = await canvas.screenshot(frames && visit === 'cold' ?
          {path:path.join(frames,id+(value<0?'-left':'')+'-active.png')} : {});
        assert(!neutral.equals(capture), id+' had no visible effect');
        await page.evaluate(edit,[id,0]);
        assert(neutral.equals(await canvas.screenshot()), id+' did not reset');
      }
      console.log(visit, measured?'Nobody pupil, fold and gaze edits rendered and reset':'Catalog gaze edits rendered and reset');
    }
    const samples = [];
    for (const [id, values] of [['age', [8, 90, 16, 24, 58, 45, 80, 34]],
                                 ['press', [30, 80, 0]], ['light', [50, 0]]]) {
      for (const value of values) {
        const row = await page.evaluate(edit, [id, value]);
        assert.equal(row.age, id === 'age' ? value : 34);
        assert(row.raf >= row.submit && row.submit > 0);
        if (id !== 'light') assert(row.buffer > 0 && row.buffer <= row.submit);
        assert(row.links <= (id === 'age' ? (coverage.caster?2:1) : 0), id + ' linked ' + row.links + ' programs');
        samples.push(row);
        if (id === 'age' && value === 90 && process.env.VIVID_REQUIRE_RELIEF) {
          const canvas = page.locator('canvas');
          const start = await canvas.screenshot();
          const lit = [];
          for (const angle of [-60, 60]) {
            const change = await page.evaluate(edit, ['key', angle]);
            assert.equal(change.links, 0);
            assert(change.bytes < 4096, 'relighting uploaded geometry');
            const image = await canvas.screenshot(frames && visit === 'cold' ?
              {path: path.join(frames, 'relief-90-'+(angle < 0 ? 'left' : 'right')+'.png')} : {});
            assert(!image.equals(start), 'age 90 light direction had no effect');
            lit.push(image);
          }
          assert(!lit[0].equals(lit[1]), 'identical left and right lighting');
          await page.evaluate(edit, ['key', 0]);
          assert(start.equals(await canvas.screenshot()), 'age 90 lighting failed to reset');
          console.log(visit, 'age 90 relighting and reset passed');
        }
        if (visit === 'cold' && [8, 24, 58, 90, 80, 34].includes(value)) {
          // Keep the same capture workload with and without a destination.
          await page.locator('canvas').screenshot(frames ? {path: path.join(frames, id+'-'+value+'.png')} : {});
        }
      }
    }
    if(lit && visit==='cold'){
      const canvas=page.locator('canvas');
      const reference=await canvas.screenshot();
      await page.evaluate(edit,['orbit',12]);
      for(const age of [8,24,58,90]){
        await page.evaluate(edit,['age',age]);
        await canvas.screenshot(frames ? {path:path.join(frames,'comparison-'+age+'.png')} : {});
      }
      await page.evaluate(edit,['orbit',16]);
      await page.evaluate(edit,['age',34]);
      assert(reference.equals(await canvas.screenshot()),'age/orbit round trip');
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
    if (lit) {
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
    assert.equal(await page.locator('#identity').isVisible(),measured);
    if(measured) {
      const canvas=page.locator('canvas');
      const initial=await canvas.screenshot();
      for(const age of [8,24,58,90]) {
        await page.evaluate(edit,['age',age]);
        const original=await canvas.screenshot();
        let other=original;
        for(const [id,name] of [[1,'roman'],[2,'miron']]){
          const row=await page.evaluate(edit,['identity',id]);
          assert.equal(row.age,age);
          assert.equal(row.links,0,'identity recompiled material');
          const sculpt=await canvas.screenshot(frames && visit==='cold' ?
            {path:path.join(frames,name+'-'+age+'.png')} : {});
          assert(!sculpt.equals(original) && !sculpt.equals(other),'missing identity '+name);
          other=sculpt;
          if(age===24){
            for(const [control,value] of [['blink',100],['press',80],['gaze',8]]){
              if(control==='blink'&&!eyelids)continue;
              await page.evaluate(edit,[control,value]);
              assert(!sculpt.equals(await canvas.screenshot()),control+' inactive for '+name);
              await page.evaluate(edit,[control,0]);
              assert(sculpt.equals(await canvas.screenshot()),control+' reset lost '+name);
            }
          }
        }
        await page.evaluate(edit,['identity',0]);
        assert(original.equals(await canvas.screenshot()),'identity changed original');
      }
      await page.evaluate(edit,['age',34]);
      assert(initial.equals(await canvas.screenshot()),'identity round trip changed neutral');
      console.log(visit,'two sculpts across four ages and neutral reset passed');
    }
    if(eyelids){
      const canvas=page.locator('canvas');
      for(const age of [8,24,58,90,34]){
        await page.evaluate(edit,['age',age]);
        const rest=await canvas.screenshot();
        for(const value of age===34?[50,100]:[100]){
          const row=await page.evaluate(edit,['blink',value]);
          console.log(visit,'blink',age,value,'links',row.links,'submit',row.submit);
          // Renderer3D also streams per-draw records through ARRAY_BUFFER.
          assert(row.bytes<4096,'blink uploaded a mesh');
          assert.equal(row.links,0,'relinked during blink at age '+age);
          const capture=await canvas.screenshot(frames && visit==='cold' ?
            {path:path.join(frames,'blink-'+(value===50?'partial':age)+'.png')} : {});
          assert(!capture.equals(rest),'lids stationary at '+age);
          if(!measured && value===100){
            // Light changes pupil size only. No pupil pixels should
            // remain visible beneath a completely closed catalog lid.
            await page.evaluate(edit,['light',100]);
            assert(capture.equals(await canvas.screenshot()),'pupil visible through closed lids at '+age);
            await page.evaluate(edit,['light',0]);
          }
        }
        await page.evaluate(edit,['blink',0]);
        assert(rest.equals(await canvas.screenshot()),'blink reset at '+age);
      }
      console.log(visit,'GPU blink and exact reset at five ages');
    }
    const still=await page.locator('canvas').screenshot();
    await page.check('#idle');
    await page.waitForFunction(()=>Math.abs(Number(document.querySelector('canvas').dataset.yaw))>.1);
    if(eyelids)await page.waitForFunction(()=>Number(document.querySelector('canvas').dataset.closure)>.35);
    if(eyelids)await page.evaluate(edit,['blink',60]);
    await page.locator('fieldset button').click();
    assert(!(await page.isChecked('#idle')));
    await page.waitForFunction(()=>Number(document.querySelector('canvas').dataset.yaw)===0 &&
      Number(document.querySelector('canvas').dataset.closure)===0);
    assert(still.equals(await page.locator('canvas').screenshot()),'idle reset changed frame');
    console.log(visit,'idle motion and reset');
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
