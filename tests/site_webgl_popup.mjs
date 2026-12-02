// Browser regression for the real popup code; fixture intentionally passes a null shader.
import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import http from 'node:http';
import { chromium, webkit } from 'playwright';
const engine = process.argv[2] || 'webkit';
const player = await fs.readFile(new URL('../site/demo-player.js', import.meta.url));
const css = await fs.readFile(new URL('../site/style.css', import.meta.url));
const visits = {};
const server = http.createServer((req,res)=>{
  const path = new URL(req.url,'http://localhost').pathname;
  if(path==='/demo-player.js'){res.writeHead(200,{'Content-Type':'text/javascript'});res.end(player);return;}
  if(path==='/style.css'){res.writeHead(200,{'Content-Type':'text/css'});res.end(css);return;}
  if(path.startsWith('/demos/')){
    if(req.method==='HEAD'){res.writeHead(200,{'Content-Type':'text/html'});res.end();return;}
    visits[path]=(visits[path]||0)+1;
    const fail=path.includes('persistent')||(path.includes('recover')&&visits[path]===1);
    res.writeHead(200,{'Content-Type':'text/html'});
    res.end(`<!doctype html><meta charset="utf-8"><canvas id="canvas" width="64" height="64"></canvas><div id="status">loading</div><script>
    const gl=document.getElementById('canvas').getContext('webgl2');
    window.Module={ctx:gl};
    if(!gl){document.getElementById('status').textContent='fixture: WebGL2 unavailable';throw Error('No WebGL2');}
    const get=gl.getExtension.bind(gl);
    gl.getExtension=function(name){const ex=get(name);if(name==='WEBGL_lose_context'&&ex)return {loseContext(){parent.releases.push(location.pathname);ex.loseContext();}};return ex;};
    setTimeout(()=>{
      if(${JSON.stringify(fail)}){
        try{gl.shaderSource(null,'');document.getElementById('status').textContent='fixture: expected null shader exception';}
        catch(e){document.getElementById('status').textContent='Error: '+e.message;}
      }else{
        gl.clearColor(0.25,0.5,0.75,1);gl.clear(gl.COLOR_BUFFER_BIT);
        const pixel=new Uint8Array(4);gl.readPixels(0,0,1,1,gl.RGBA,gl.UNSIGNED_BYTE,pixel);
        window.pixel=Array.from(pixel);document.getElementById('status').textContent='ready';
      }
    },100);
    </script>`);return;
  }
  res.writeHead(200,{'Content-Type':'text/html'});res.end('<!doctype html><html lang="en"><link rel="stylesheet" href="/style.css"><body><a id="open" href="/demos/recover/">Play</a><script>window.releases=[];</script><script src="/demo-player.js"></script></body></html>');
});
await new Promise(r=>server.listen(0,'127.0.0.1',r));
const root='http://127.0.0.1:'+server.address().port;
const browser=await (engine==='webkit'?webkit:chromium).launch(engine==='webkit'?{headless:false}:{args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});
try {
  const page=await browser.newPage({viewport:{width:1280,height:800},deviceScaleFactor:2});
  const errors=[];page.on('pageerror',e=>errors.push(String(e)));page.on('console',m=>console.log('browser:',m.type(),m.text()));
  await page.goto(root);
  await page.locator('#open').click();
  await page.waitForSelector('iframe.demo-frame-reduced',{timeout:15000}).catch(async e=>{console.log('startup diagnostic',visits,await page.frames()[1]?.evaluate(()=>({status:document.querySelector('#status')?.textContent,ctx:!!window.Module?.ctx})),errors);throw e;});
  await page.frameLocator('iframe').locator('#status').filter({hasText:'ready'}).waitFor({timeout:15000});
  assert.equal(visits['/demos/recover/'],2);
  assert.deepEqual(await page.evaluate(()=>window.releases),['/demos/recover/']);
  assert.equal(await page.locator('.demo-compat').getAttribute('aria-pressed'),'true');
  const pixel=await page.frames()[1].evaluate(()=>window.pixel);
  assert.ok(pixel&&pixel[0]>=63&&pixel[1]>=127&&pixel[2]>=191&&pixel[3]===255,JSON.stringify(pixel));
  const dimensions=await page.locator('iframe').evaluate(f=>({css:f.clientWidth,visible:f.getBoundingClientRect().width,context:f.contentWindow.Module.ctx.drawingBufferWidth}));
  assert.ok(dimensions.visible>dimensions.css*1.9,JSON.stringify(dimensions));
  await page.locator('.demo-close').click();
  assert.equal(await page.locator('iframe').count(),0);
  assert.equal((await page.evaluate(()=>window.releases)).length,2);
  await page.evaluate(()=>AiverseMediaPlayer.open('/demos/persistent/','Persistent',document.getElementById('open')));
  await page.waitForSelector('iframe.demo-frame-reduced',{timeout:15000});
  await page.locator('.demo-load').filter({hasText:'WebGL startup failed'}).waitFor({timeout:15000});
  assert.equal(visits['/demos/persistent/'],2);
  await page.waitForTimeout(1000);
  assert.equal(visits['/demos/persistent/'],2);
  await page.locator('.demo-close').click();
  await page.evaluate(()=>AiverseMediaPlayer.open('/demos/normal/','Normal',document.getElementById('open')));
  await page.frameLocator('iframe').locator('#status').filter({hasText:'ready'}).waitFor({timeout:15000});
  assert.equal(await page.locator('.demo-compat').getAttribute('aria-pressed'),'false');
  await page.locator('.demo-compat').click();
  await page.frameLocator('iframe.demo-frame-reduced').locator('#status').filter({hasText:'ready'}).waitFor({timeout:15000});
  assert.equal(visits['/demos/normal/'],2);
  await page.locator('.demo-close').click();
  assert.equal(await page.locator('iframe').count(),0);
  assert.deepEqual(errors,[]);
  console.log(JSON.stringify({engine,visits,contextReleases:await page.evaluate(()=>window.releases),pixel,dimensions,result:'PASS'}));
} finally {await browser.close();server.close();}
