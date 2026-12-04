const {chromium}=require("playwright");
const assert=require("node:assert/strict");
const {join}=require("node:path");
const [url,out]=process.argv.slice(2);
(async()=>{
  const browser=await chromium.launch({channel:"chrome",headless:true,args:["--enable-webgl","--use-gl=angle","--use-angle=swiftshader"]});
  try {
    const page=await browser.newPage({locale:"en-US",viewport:{width:1120,height:810}});
    const errors=[];
    page.on("console",m=>{if (m.type()==="error") console.error(m.text().slice(0,450))});
    page.on("pageerror",e=>console.error(e.message));
    page.on("pageerror",e=>errors.push(e.message));
    page.on("console",e=>{if (e.type()==="error"||/GL_INVALID/.test(e.text()))errors.push(e.text())});
    for(const pass of ["cold","repeat"]){
      if(pass==="cold")await page.goto(url);
      else {await page.setViewportSize({width:375,height:770});await page.reload();}
      await page.locator("#toggle:enabled").waitFor({timeout:30000});
      await page.locator("#toggle").click();
      const slider=async(id,v)=>{await page.locator(id).evaluate((e,x)=>{
        e.value=String(x);e.dispatchEvent(new Event("input",{bubbles:true}));
      },v);
        await page.waitForFunction(([id,v])=>{
          const d=document.querySelector("canvas").dataset;
          return d.paused==="1" && +d.chunks>0 && +d.triangles>0 && +(id==="#time"?d.tick:d.amp)===v;
        },[id,v]);
      };
      const value=async id=>Number.parseFloat(await page.locator(id).textContent());
      let max=0;
      for (const tick of [0,16,45,90,135,180,226,270,315,360]) {
        await slider("#time",tick);
        const diff=Number.parseFloat((await page.locator("#state").innerText()).split(" ")[1]);
        assert.ok(diff<=1, "Swell frame difference in mm "+diff);
        max=Math.max(diff,max);
        const target=1.3*Math.sin(2*Math.PI*tick/360);
        for(const id of ["#sample","#surface"])assert.ok(Math.abs(await value(id)-target)<.002);
        if(tick===90||tick===270) {
          await page.evaluate(()=>new Promise(ok=>requestAnimationFrame(()=>requestAnimationFrame(()=>requestAnimationFrame(()=>ok())))));
          await page.screenshot({path:join(out,pass+tick+".jpg"),quality:95});
          const canvas=page.locator("canvas");
          const one=await canvas.screenshot();
          assert.ok(one.equals(await canvas.screenshot()),"paused canvas changed");
        }
      }
      await slider("#amp",0);await slider("#time",90);
      assert.ok(Math.abs(await value("#surface"))===0);
      await slider("#amp",200);
      assert.equal(await value("#surface"),2);
      await page.locator("#toggle").click();
      await page.waitForFunction(()=>Number(document.querySelector("#time").value)!==90);
      assert.ok(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth));
      assert.deepEqual(errors,[]);
      console.log(pass,"10 samples, pause, scrub, flat, amplitude and resume passed. Max difference",max,"mm");
    }
  }finally{await browser.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});
