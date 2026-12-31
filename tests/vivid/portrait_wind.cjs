// Verify signed wind, static reset and resident geometry across age changes.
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
    await page.waitForSelector('#windControl',{timeout:5000});
    await page.evaluate(()=>{
      const p=WebGL2RenderingContext.prototype;
      window.cost={links:0,uploads:0,allocated:0};
      for(const op of ['linkProgram','bufferData','bufferSubData']){
        const original=p[op];
        p[op]=function(...a){
          if(op==='linkProgram')cost.links++;
          else if(a[0]===this.ARRAY_BUFFER){
            // Emscripten passes the entire heap with a source offset and element count.
            const i=op==='bufferData'?1:2;
            const src=a[i];
            if(typeof src==='number')cost.allocated+=src;
            const count=a[4]||src.length-(a[3]??0);
            const bytes=typeof src==='number'?0:count*src.BYTES_PER_ELEMENT||src.byteLength;
            if(bytes>4096)cost.uploads++;
          }
          return original.apply(this,a);
        };
      }
    });
    for(const age of [34,8,90]){
      await set('age',age);
      const initial=await snap(age+'-still');
      await page.evaluate(()=>{cost.links=cost.uploads=cost.allocated=0});
      for(const [name,value] of [['left',-35],['right',35],['reset',0]]){
        await set('wind',value);
        await page.waitForTimeout(900);
        const pixels=await snap(age+'-'+name);
        assert.equal(initial.equals(pixels),value===0,actor+' '+age+' '+name);
      }
      const cost=await page.evaluate(()=>window.cost);
      console.log('wind',actor,age,cost);
      assert.equal(cost.links,0);
      assert.equal(cost.uploads,0);
    }
    assert.deepEqual(errors,[]);
    console.log('PASS signed wind and dry reset',actor);
  } finally {await page.close();}
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,
    args:['--enable-webgl','--use-gl=angle','--use-angle=metal']});
  try {
    for(const actor of process.argv.slice(4)){
      await capture(browser,actor,'wind');
    }
  } finally {await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
