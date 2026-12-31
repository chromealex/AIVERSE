// Exercise the live facial material at a fixed camera, without idle motion.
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
    for(const age of [8,34,90]){
      await set('age',age);
      const initial=await snap(age+'-rest');
      for(const [name,value] of [['smile',1],['anger',2],['surprise',3],['reset',0]]){
        await set('expression',value);
        const pixels=await snap(age+'-'+name);
        assert.equal(initial.equals(pixels),value===0,actor+' '+age+' '+name);
      }
    }
    assert.deepEqual(errors,[]);
    console.log('PASS expression frames and exact reset',actor,variant);
  } finally {await page.close();}
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,
    args:['--enable-webgl','--use-gl=angle','--use-angle=metal']});
  try {
    for(const actor of process.argv.slice(4)){
      await capture(browser,actor,'arcs');
    }
  } finally {await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
