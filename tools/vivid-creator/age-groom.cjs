// Offline conversion only. Chrome supplies WebGPU. No page renderer,
// remote origin or application server is used.
const {chromium}=require('playwright');
const {readFileSync,writeFileSync}=require('node:fs');
const {join}=require('node:path');
const assert=require('node:assert/strict');

async function bake(dir) {
  const ages=[8,24,90];
  const files=new Map(['age.wgsl','positions.bin','triangles.bin','roots.bin',
    ...ages.map(age=>age+'.uniform')].map(name=>[name,readFileSync(join(dir,name))]));
  const size=files.get('roots.bin').length;
  for(const age of ages) {
    const row=files.get(age+'.uniform');
    assert(row.length===32 && row.readFloatLE(16)===age && row.readUInt32LE(24)*48===size);
  }
  const browser=await chromium.launch({channel:'chrome',headless:true});
  try {
    const page=await browser.newPage({serviceWorkers:'block'});
    const results=new Map();
    const origin='https://localhost/';
    await page.route('**/*',async route=>{
      const req=route.request(), url=req.url();
      if(!url.startsWith(origin))return route.abort();
      const name=url.slice(origin.length);
      if(!name)return route.fulfill({contentType:'text/html',body:'<!doctype html>'});
      if(files.has(name))return route.fulfill({body:files.get(name)});
      if(req.method()==='POST' && ages.some(age=>name===age+'.bin')) {
        const bytes=req.postDataBuffer();
        if(bytes?.length!==size)return route.abort();
        results.set(name,bytes);
        return route.fulfill({body:'ok'});
      }
      return route.abort();
    });
    await page.goto(origin);
    await page.evaluate(async ages=>{
      const adapter=await navigator.gpu?.requestAdapter();
      if(!adapter)throw Error('WebGPU adapter required for offline conversion');
      const device=await adapter.requestDevice();
      device.pushErrorScope('validation');
      const module=device.createShaderModule({code:await (await fetch('age.wgsl')).text()});
      const pipeline=await device.createComputePipelineAsync({
        layout:'auto',compute:{module,entryPoint:'yasUygula'}
      });
      const U=GPUBufferUsage;
      async function load(name) {
        const data=await (await fetch(name)).arrayBuffer();
        const buffer=device.createBuffer({size:data.byteLength,usage:U.STORAGE,mappedAtCreation:true});
        new Uint8Array(buffer.getMappedRange()).set(new Uint8Array(data));
        buffer.unmap();
        return buffer;
      }
      const roots=await load('roots.bin'), size=roots.size;
      const params=device.createBuffer({size:32,usage:U.UNIFORM|U.COPY_DST});
      const target=device.createBuffer({size,usage:U.STORAGE|U.COPY_SRC});
      const read=device.createBuffer({size,usage:U.MAP_READ|U.COPY_DST});
      const buffers=[params,roots,await load('triangles.bin'),await load('positions.bin'),target];
      const group=device.createBindGroup({layout:pipeline.getBindGroupLayout(0),
        entries:buffers.map((buffer,binding)=>({binding,resource:{buffer}}))});
      for(const age of ages) {
        device.queue.writeBuffer(params,0,await (await fetch(age+'.uniform')).arrayBuffer());
        const encoder=device.createCommandEncoder();
        const pass=encoder.beginComputePass();
        pass.setPipeline(pipeline);
        pass.setBindGroup(0,group);
        pass.dispatchWorkgroups(Math.ceil(size/(48*64)));
        pass.end();
        encoder.copyBufferToBuffer(target,0,read,0,size);
        device.queue.submit([encoder.finish()]);
        await read.mapAsync(GPUMapMode.READ);
        const body=read.getMappedRange().slice(0);
        read.unmap();
        await fetch(age+'.bin',{method:'POST',body});
      }
      const error=await device.popErrorScope();
      device.destroy();
      if(error)throw Error(error.message);
    },ages);
    assert.equal(results.size,ages.length);
    for(const [name,bytes] of results) {
      writeFileSync(join(dir,name),bytes,{flag:'wx'});
      console.log(name,size/48,'age records');
    }
  } finally {await browser.close();}
}
bake(process.argv[2]).catch(error=>{console.error(error.message);process.exitCode=1;});
