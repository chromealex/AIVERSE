// Observe the actual two SpectraFX quad batches on the engine framebuffer.
// No particle simulation, canvas drawing, time control or test-only pose.
const {chromium}=require('playwright');
const assert=require('node:assert/strict');
const url=new URL(process.argv[2]);
assert.equal(url.hostname,'127.0.0.1');
function observe(){
  const gl=WebGL2RenderingContext.prototype, draw=gl.drawElements;
  window.falls=[];
  gl.drawElements=function(mode,n,...rest){
    if(n!==6 || this.getParameter(this.DRAW_FRAMEBUFFER_BINDING)!==null)
      return draw.call(this,mode,n,...rest);
    const w=this.drawingBufferWidth,h=this.drawingBufferHeight;
    const x=Math.floor(w*.32), y=0, dx=Math.floor(w*.36), dy=Math.floor(h*.38);
    const pixels=()=>{
      const data=new Uint8Array(dx*dy*4);
      this.readPixels(x,y,dx,dy,this.RGBA,this.UNSIGNED_BYTE,data);
      return data;
    };
    const a=pixels();
    const result=draw.call(this,mode,n,...rest), b=pixels();
    let hits=0, bottom=0, top=1, peak=0;
    for(let i=0;i<a.length;i+=4){
      const diff=Math.max(Math.abs(a[i]-b[i]),Math.abs(a[i+1]-b[i+1]),Math.abs(a[i+2]-b[i+2]));
      if(diff<3)continue;
      ++hits;
      const t=1-Math.floor(i/4/dx)/h;
      top=Math.min(top,t);bottom=Math.max(bottom,t);peak=Math.max(peak,diff);
    }
    if(hits>0)window.falls.push({top,bottom,hits,peak,t:performance.now()});
    return result;
  };
}
async function run(browser){
  const page=await browser.newPage({deviceScaleFactor:1,viewport:{width:1160,height:860}});
  const errors=[];
  page.on('pageerror',e=>errors.push(e.message));
  await page.addInitScript(observe);
  await page.goto(url.href);
  await page.waitForSelector('fieldset:not([disabled])',{timeout:90000});
  async function set(id,value){
    await page.evaluate(([key,value])=>new Promise(resolve=>{
      const field=document.getElementById(key),ready=window.portraitReady;
      window.portraitReady=(...a)=>{window.portraitReady=ready;ready(...a);requestAnimationFrame(()=>resolve());};
      field.value=value;
      field.dispatchEvent(new Event('input',{bubbles:true}));
    }),[id,value]);
  }
  await set('orbit',0);
  await set('age',58);
  const canvas=page.locator('canvas');
  const dry=await canvas.screenshot();
  assert.equal(await page.evaluate(()=>window.falls.length),0);
  await set('wet',100);
  await page.waitForFunction(()=>window.falls.some(f=>f.bottom>.84),null,{timeout:45000});
  const falls=await page.evaluate(()=>window.falls);
  console.log('visible draws',falls.length,'peak',Math.max(...falls.map(x=>x.peak)),
              'range',Math.min(...falls.map(x=>x.top)),Math.max(...falls.map(x=>x.bottom)));
  assert(falls.some((f,i)=>falls.slice(i+1).some(g=>g.t-f.t<500 && g.bottom>f.bottom+.04)),
         'no visible downward motion');
  await set('wet',0);
  assert(dry.equals(await canvas.screenshot()),'free droplets survived reset');
  assert.deepEqual(errors,[]);
  console.log('PASS SpectraFX chin detachment, free fall and reset');
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true});
  try {await run(browser);}finally{await browser.close();}
})().catch(err=>{console.error(err.message);process.exitCode=1;});
