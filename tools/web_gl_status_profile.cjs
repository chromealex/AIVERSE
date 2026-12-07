#!/usr/bin/env node
// Diagnostic only. Run against an already served Release Web client.
// Requires the same Playwright installation as other browser acceptance scripts.
const { chromium, firefox, webkit } = require("playwright");

function installWebGLStatusProfile(scope=globalThis) {
    const proto=scope.WebGL2RenderingContext?.prototype;
    if (!proto) return;
    if (scope.__aiverseGLStatusProfile) return;
    const counters=Object.create(null), milestones=Object.create(null);
    const now=()=>scope.performance.now();
    const snapshot=()=>({elapsedMs:now(),queries:Object.fromEntries(Object.entries(counters).map(([k,v])=>[k,{...v}]))});
    function wrap(name,keyFor) {
        const original=proto[name];
        if(typeof original!=="function") throw new Error("Missing WebGL2 method "+name);
        const descriptor=Object.getOwnPropertyDescriptor(proto,name);
        Object.defineProperty(proto,name,{configurable:true,writable:true,enumerable:descriptor?.enumerable??false,value:function(...args){
            const key=keyFor(args);
            const c=counters[key]??(counters[key]={calls:0,totalMs:0,maxMs:0,throws:0});
            c.calls++;
            const start=now();
            try { return Reflect.apply(original,this,args); }
            catch(err) { c.throws++; throw err; }
            finally { const elapsed=now()-start; c.totalMs+=elapsed;c.maxMs=Math.max(c.maxMs,elapsed); }
        }});
    }
    wrap("getError",()=>"getError");
    wrap("getProgramParameter",args=>args[1]===0x8b82?"getProgramParameter.LINK_STATUS":args[1]===0x91b1?"getProgramParameter.COMPLETION_STATUS_KHR":"getProgramParameter."+String(args[1]));
    for(const level of ["log","info","debug","warn","error"]){
        const original=scope.console[level];
        if(typeof original!=="function")continue;
        scope.console[level]=function(...args){
            const line=args.filter(a=>typeof a==="string").join(" ");
            for(const marker of ["map assets ready","first map frame"]){
                if(!milestones[marker]&&line.includes("[loading]")&&line.includes(marker))milestones[marker]=snapshot();
            }
            return Reflect.apply(original,this,args);
        };
    }
    scope.__aiverseGLStatusProfile={milestones,snapshot};
}

async function main() {
    const [url, engine="chromium", timeoutArg="180000"] = process.argv.slice(2);
    const timeout=Number(timeoutArg);
    if (!url || !["chromium","firefox","webkit"].includes(engine) || !Number.isFinite(timeout) || timeout<=0)
        throw new Error("Usage: node tools/web_gl_status_profile.cjs URL [chromium|firefox|webkit] [timeout-ms]");
    const browser=await ({chromium,firefox,webkit})[engine].launch({headless:process.env.AIVERSE_PROFILE_HEADED!=="1"});
    try {
        const context=await browser.newContext();
        const page=await context.newPage();
        await page.addInitScript(installWebGLStatusProfile);
        let failure=null;
        try {
            await page.goto(url,{waitUntil:"commit",timeout});
            await page.waitForFunction(()=>!!globalThis.__aiverseGLStatusProfile?.milestones["first map frame"],null,{timeout});
        } catch(error) { failure=String(error); }
        const data=await page.evaluate(()=>{
            const p=globalThis.__aiverseGLStatusProfile;
            return p?{milestones:p.milestones,final:p.snapshot()}:null;
        });
        console.log(JSON.stringify({url,engine,browserVersion:browser.version(),failure,profile:data},null,2));
        if(failure||!data?.milestones["map assets ready"]||!data?.milestones["first map frame"]||
            !data.milestones["first map frame"].queries.getError?.calls)process.exitCode=1;
    } finally { await browser.close(); }
}
main().catch(error=>{console.error(error);process.exitCode=1;});
