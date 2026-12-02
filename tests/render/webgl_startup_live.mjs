import { chromium, webkit } from 'playwright';
import fs from 'node:fs/promises';
const engine = process.argv[2] || 'chromium';
const out = process.argv[3] || 'webgl-startup-evidence';
await fs.mkdir(out,{recursive:true});
const browser = await (engine === 'webkit' ? webkit : chromium).launch(engine === 'webkit' ?
  {headless:false} : {headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});
const root='https://chromealex.github.io/AIVERSE/';
const packages='https://chromealex.github.io/AIVERSE-PACKAGES/';
const cases=[
  {id:'demo-direct',url:root+'demos/selection-voices/?map=0',match:'/demos/selection-voices/'},
  {id:'catalog-direct',url:packages+'viewer/?src=../view/terraweave-rocks/1.0.0&lang=ru',match:'/viewer/'},
  {id:'demo-popup',url:root+'ru/devlog.html',click:'a[href*="/demos/selection-voices/"]',match:'/demos/selection-voices/'},
  {id:'catalog-popup',url:root+'ru/catalog.html#pkg-terraweave-rocks',match:'/viewer/'}
];
const reports=[];
for(const test of cases){
  const context=await browser.newContext({viewport:{width:1280,height:800}});
  const log=[],errors=[],http=[];
  await context.addInitScript(()=>{
    const d=globalThis.__startupProbe={contexts:[],shaders:0,nullShaders:[],programs:0,nullPrograms:0,draws:0,lost:0,restored:0};
    for(const n of ['webglcontextlost','webglcontextrestored','webglcontextcreationerror'])document.addEventListener(n,e=>{
      if(n==='webglcontextlost')d.lost++; if(n==='webglcontextrestored')d.restored++;
      d.contexts.push({event:n,message:e.statusMessage||'',at:performance.now()});
    },true);
    const get=HTMLCanvasElement.prototype.getContext;
    HTMLCanvasElement.prototype.getContext=function(type,...args){
      const ctx=get.call(this,type,...args);
      if(type==='webgl2'||type==='webgl')d.contexts.push({type,ok:!!ctx,options:args[0],canvas:this.id,w:this.width,h:this.height,at:performance.now()});
      return ctx;
    };
    if(typeof WebGL2RenderingContext==='undefined')return;
    const proto=WebGL2RenderingContext.prototype;
    for(const [name,count,bad] of [['createShader','shaders','nullShaders'],['createProgram','programs','nullPrograms']]){
      const old=proto[name];
      proto[name]=function(...args){
        const result=old.apply(this,args); d[count]++;
        if(!result)d[bad].push({args,lost:this.isContextLost(),error:this.getError(),at:performance.now(),stack:new Error().stack});
        return result;
      };
    }
    for(const name of ['drawArrays','drawElements','drawArraysInstanced','drawElementsInstanced']){
      const old=proto[name];if(typeof old!=='function')continue;
      proto[name]=function(...args){const result=old.apply(this,args);d.draws++;return result;};
    }
  });
  const page=await context.newPage();
  page.on('console',m=>{if(log.length<500)log.push({type:m.type(),text:m.text(),url:m.location().url});});
  page.on('pageerror',e=>errors.push(String(e)));
  page.on('requestfailed',r=>http.push({url:r.url(),error:r.failure()?.errorText}));
  page.on('response',r=>{if(r.status()>=400||/\.(wasm|data|js)(\?|$)/.test(r.url()))http.push({url:r.url(),status:r.status()});});
  let data=null,frameUrl=null,problem=null;
  try{
    await page.goto(test.url,{waitUntil:'domcontentloaded',timeout:45000});
    if(test.click)await page.locator(test.click).first().click({timeout:30000});
    const until=Date.now()+65000;
    while(Date.now()<until){
      const f=page.frames().find(f=>f.url().includes(test.match));
      if(f){
        frameUrl=f.url();
        data=await f.evaluate(()=>({probe:globalThis.__startupProbe||null,status:document.querySelector('#status')?.textContent||'',error:document.querySelector('#error:not([hidden])')?.textContent||'',canvas:!!document.querySelector('canvas'),info:globalThis.cvInfo||null})).catch(()=>null);
        if(data?.probe?.draws>20||data?.probe?.nullShaders?.length||data?.probe?.nullPrograms?.length||errors.length||data?.error)break;
      }
      await page.waitForTimeout(500);
    }
    await page.waitForTimeout(1500);
    const f=page.frames().find(f=>f.url().includes(test.match));
    if(f)data=await f.evaluate(()=>({probe:globalThis.__startupProbe||null,status:document.querySelector('#status')?.textContent||'',error:document.querySelector('#error:not([hidden])')?.textContent||'',canvas:!!document.querySelector('canvas'),info:globalThis.cvInfo||null})).catch(()=>data);
    await page.screenshot({path:out+'/'+test.id+'.png',timeout:10000}).catch(()=>{});
    if(!(data?.probe?.draws>20)||data?.probe?.nullShaders?.length||data?.probe?.nullPrograms?.length||errors.length||data?.error)problem='runtime not verified';
  }catch(e){problem=String(e);}
  reports.push({id:test.id,url:test.url,frameUrl,data,errors,http,log,problem});
  console.log(JSON.stringify({id:test.id,frameUrl,data,errors,http,problem}));
  await fs.writeFile(out+'/report.json',JSON.stringify({engine,reports},null,2));
  await context.close();
}
await browser.close();
process.exitCode=reports.some(r=>r.problem)?1:0;
