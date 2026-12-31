// Run the previous and current Renderer3D portraits at identical settings.
const { chromium } = require('playwright');
const assert = require('node:assert/strict');
const path = require('node:path');
const [url, folder] = process.argv.slice(2);
async function capture(browser, actor, variant) {
  const page = await browser.newPage({viewport:{width:1160,height:860},deviceScaleFactor:2});
  const errors = [];
  page.on('pageerror', e => errors.push(e.message));
  try {
    await page.goto(new URL(actor+'-'+variant+'/',url).href);
    await page.waitForSelector('fieldset:not([disabled])',{timeout:45000});
    const canvas=page.locator('canvas');
    const set = (id, value) => page.evaluate(async ([id,v])=>{
      const field=document.getElementById(id);
      field.value=v;
      field.dispatchEvent(new Event('input',{bubbles:true}));
      for(let i=0;i<5;i++)await new Promise(requestAnimationFrame);
    },[id,value]);
    const snap = name => canvas.screenshot({path:path.join(folder,actor,variant,name+'.png')});
    const initial=await snap('dry');
    for (const age of [8,24,58,90,34]) {
      await set('age',age);
      await set('wet',100);
      for(const blink of age===34?[0,50,100]:[0,100]){
        await set('blink',blink);
        await snap(age+'-'+blink);
      }
      await set('blink',0);
      await set('wet',0);
    }
    assert(initial.equals(await snap('reset')), 'dry reset drift');
    assert.deepEqual(errors,[]);
    console.log('PASS wet and dry reset',actor,variant);
  } finally {await page.close();}
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,
    args:['--enable-webgl','--use-gl=angle','--use-angle=metal']});
  try {
    for(const actor of process.argv.slice(4)){
      for(const variant of ['tone7','wetlash'])await capture(browser,actor,variant);
    }
  } finally {await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
