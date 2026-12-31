// Run with Node and Playwright against the built Renderer3D portraits.
const assert = require('node:assert/strict');
const { chromium } = require('playwright');
const [base, ...actors] = process.argv.slice(2);
const ages = [8, 24, 58, 90];

async function check(browser, actor) {
  const page = await browser.newPage({viewport:{width:1160,height:860},deviceScaleFactor:2});
  const errors = [];
  page.on('pageerror', e => errors.push(e.message));
  const canvas = page.locator('canvas');
  const links = page.locator('.ticks a');
  const url = new URL(actor+'-views/', base).href;
  const shot = async age => {
    await page.waitForFunction(n => document.querySelector('#state').textContent.endsWith(' '+n), age);
    await page.evaluate(async () => {
      for(let i=0;i<5;i++)await new Promise(requestAnimationFrame);
    });
    const result=await canvas.screenshot();
    assert.equal(result.readUInt32BE(16),1262);
    assert.equal(result.readUInt32BE(20),1262);
    return result;
  };
  const set = values => page.evaluate(settings => {
    for(const [key,value] of Object.entries(settings)){
      const input=document.getElementById(key);
      input.value=value;
      input.dispatchEvent(new Event('input',{bubbles:true}));
    }
  }, values);
  try {
    await page.goto(url+'#24');
    await page.waitForSelector('fieldset:not([disabled])',{timeout:90000});
    if(actor!=='nobody'){
      assert.equal(await links.count(),0);
      await shot(34);
      assert.equal(errors.length,0);
      console.log('PASS unchanged catalog',actor);
      return;
    }
    assert.equal(await links.count(),4);
    const cold=await shot(24);
    await set({age:40,expression:1});
    assert(!cold.equals(await shot(40)));
    await page.locator('fieldset button').click();
    assert(cold.equals(await shot(24)), 'cold reset');
    await page.reload();
    await page.waitForSelector('fieldset:not([disabled])',{timeout:90000});
    assert(cold.equals(await shot(24)), 'reload');
    await page.goto(url);
    const neutral=await shot(34);
    const frames=new Map();
    for(const age of ages){
      await set({age,orbit:15,key:16,light:18,blink:age<30?10:3});
      frames.set(age,await shot(age));
    }
    assert(cold.equals(frames.get(24)), 'direct link');
    for(const age of ages){
      await set({expression:2,wind:25,zoom:150});
      await page.locator('.ticks a[href="#'+age+'"]').click();
      assert(frames.get(age).equals(await shot(age)), 'view '+age);
      await set({age:50,blink:70});
      await page.locator('fieldset button').click();
      assert(frames.get(age).equals(await shot(age)), 'reset '+age);
    }
    await page.goBack();
    assert(frames.get(58).equals(await shot(58)), 'history');
    await page.goto(url);
    assert(neutral.equals(await shot(34)), 'original pose');
    assert.deepEqual(errors,[]);
    console.log('PASS Nobody direct load, reload, four manual matches, reset, history and original pose');
  } finally {await page.close();}
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true});
  try {for(const actor of actors.length?actors:['nobody','iris','omar'])await check(browser,actor);}
  finally {await browser.close();}
})();
