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
    await page.waitForSelector('fieldset:not([disabled])',{timeout:60000});
    if(variant!=='arcs')assert.match(await page.locator('label[for="expression"]').innerText(),/^Мимика/);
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
    if(variant==='oral'){
      assert(await page.locator('#jaw').isVisible());
      for(const age of [8,34,90]){
        await set('age',age);
        const initial=await canvas.screenshot();
        await set('jaw',35);
        const partial=await snap(age+'-partial');
        await set('jaw',100);
        const opened=await snap(age+'-open');
        assert(!opened.equals(initial) && !partial.equals(initial) && !opened.equals(partial));
        for(const orbit of [-25,25]){
          await set('orbit',orbit);
          await snap(age+'-side'+orbit);
        }
        await set('orbit',16);
        assert(opened.equals(await canvas.screenshot()),'jaw changed across view reset');
        await set('jaw',0);
        assert(initial.equals(await canvas.screenshot()),'jaw failed to close');
        console.log('PASS jaw travel, side views and reset',actor,age);
      }
    }
    if(variant!=='arcs'){
      await set('age',34);
      const neutral=await canvas.screenshot();
      await set('expression',1);
      const smile=await canvas.screenshot();
      await set('wind',35);
      await set('blink',100);
      const combined=await snap('combined');
      await set('expression',0);
      assert(!combined.equals(await canvas.screenshot()),'wind or blink suppressed expression');
      await set('expression',1);
      await set('wind',0);
      await set('blink',0);
      assert(smile.equals(await canvas.screenshot()),'stale blink or wind');
      await set('expression',0);
      assert(neutral.equals(await canvas.screenshot()),'stale expression');
      console.log('PASS blink, wind and expression reset',actor);
      if(process.env.VIVID_SQUINT){
        await set('wet',80);
        await set('temp',-20);
        await set('blink',100);
        for(const [name,value] of [['smile',1],['surprise',3],['rest',0]]){
          await set('expression',value);
          await snap('closed-'+name);
        }
        await set('wet',0);
        await set('temp',20);
        await set('blink',0);
        assert(neutral.equals(await canvas.screenshot()),'stale frozen lashes');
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
      if(process.env.VIVID_ORAL){
        await capture(browser,actor,'squint');
        await capture(browser,actor,'oral');
        continue;
      }
      if(process.env.VIVID_SQUINT)await capture(browser,actor,'motion');
      await capture(browser,actor,process.env.VIVID_SQUINT?'squint':process.env.VIVID_MOTION?'motion':'arcs');
    }
  } finally {await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
