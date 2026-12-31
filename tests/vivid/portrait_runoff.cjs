// Run against the local CMake portrait served via HTTP. Only observe the
// engine canvas. Do not pause or replace its simulation clock.
const {chromium} = require('playwright');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {execFileSync} = require('node:child_process');
// Compare captured pixels only. The wet film changes on exposed cheeks,
// while the camera, facial pose, backdrop and eye pose stay fixed.
function changedPixels(first, next) {
  const script = `
import io, sys
from PIL import Image, ImageChops
data = sys.stdin.buffer.read()
n = int(sys.argv[1])
a, b = [Image.open(io.BytesIO(p)).convert('RGB') for p in (data[:n], data[n:])]
d = ImageChops.difference(a, b).convert('L')
w, h = d.size
print(*(sum(d.crop((i*w//2, 0, (i+1)*w//2, h)).histogram()[3:]) for i in range(2)))
`;
  return execFileSync('python3',['-B','-c',script,String(first.length)],
    {input:Buffer.concat([first,next])}).toString().trim().split(' ').map(Number);
}
const url = new URL(process.argv[2]);
assert.equal(url.hostname, '127.0.0.1');
const output = process.argv[3];
if (output) fs.mkdirSync(output, {recursive:true});

async function run(browser) {
  const page = await browser.newPage({deviceScaleFactor:2,viewport:{width:1160,height:860}});
  const errors = [];
  page.on('pageerror', e => errors.push(e.message));
  await page.goto(url.href);
  await page.waitForSelector('fieldset:not([disabled])', {timeout:90000});
  const canvas = page.locator('canvas');
  async function set(id, value) {
    await page.evaluate(([key, next]) => new Promise((resolve,reject) => {
      const field = document.getElementById(key);
      if (+field.value === next) return resolve();
      const ready = window.portraitReady;
      const timer = setTimeout(()=>reject(Error(key+' submission timeout')),20000);
      window.portraitReady = (...args) => {
        window.portraitReady = ready;
        ready(...args);
        clearTimeout(timer);
        requestAnimationFrame(()=>resolve());
      };
      field.value = next;
      field.dispatchEvent(new Event('input',{bubbles:true}));
    }),[id,value]);
  }
  await set('orbit', 0);
  await set('zoom', 175);
  await set('age', 58);
  const dry = await canvas.screenshot();
  for (const [label, age, wet, temp, moving] of [
    ['damp',58,25,20,false], ['adult',58,100,20,true],
    ['child',8,100,20,false], ['frozen',58,100,-20,false]
  ]) {
    await set('age',age);
    await set('wet',wet);
    await set('temp',temp);
    const first = await canvas.screenshot();
    assert(!first.equals(dry),label+' missing material change');
    let changed = 0;
    const peaks = [0,0];
    for (let i=0;i<4;i++) {
      await page.waitForTimeout(140);
      const next = await canvas.screenshot();
      if (!next.equals(first)) {
        const counts = changedPixels(first, next);
        for (let j=0;j<2;j++) peaks[j]=Math.max(peaks[j],counts[j]);
        if (counts[0]+counts[1]>0) changed++;
      }
      if (output && moving && i===0) {
        fs.writeFileSync(path.join(output,label+'-a.png'), first);
        fs.writeFileSync(path.join(output,label+'-b.png'), next);
      }
    }
    console.log(label, 'frames differing from initial', changed, 'left/right pixels',...peaks);
    if (moving) assert(Math.min(...peaks)>6 && Math.max(...peaks)<5000, 'expected local runoff');
    assert(moving ? changed>0 : changed===0, label+' unexpected cap motion');
  }
  await set('temp',20);
  await set('wet',0);
  assert(dry.equals(await canvas.screenshot()),'dry surface did not reset');
  assert.deepEqual(errors,[]);
  console.log('PASS wet adhesion, slide, freeze and dry reset');
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true});
  try { await run(browser); } finally { await browser.close(); }
})().catch(err=>{ console.error(err.message); process.exitCode=1; });
