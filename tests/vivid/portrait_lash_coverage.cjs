// Run the unfiltered and coverage-filtered portraits at identical settings.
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
    const initial=await canvas.screenshot();
    for(const zoom of [100,200,300]){
      await set('zoom',zoom);
      for(const blink of [0,50,100]){
        await set('blink',blink);
        await snap(zoom+'-'+blink);
      }
      await set('blink',0);
    }
    await set('zoom',100);
    assert(initial.equals(await canvas.screenshot()),'camera or blink did not reset');
    assert.deepEqual(errors,[]);
    console.log('PASS zoom and dry blink reset',actor,variant);
  } finally {await page.close();}
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,
    args:['--enable-webgl','--use-gl=angle','--use-angle=metal']});
  try {
    for(const actor of process.argv.slice(4)){
      for(const variant of ['wetlash','fibreaa'])await capture(browser,actor,variant);
    }
  } finally {await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
