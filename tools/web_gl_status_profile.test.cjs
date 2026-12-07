// No browser or npm dependency required for this diagnostic contract.
const assert=require("node:assert/strict");
const {installWebGLStatusProfile}=require("./web_gl_status_profile.cjs");
const {median,summarizeComparison}=require("./web_gl_status_compare.cjs");
let time=0;
class FakeGL{
    getError(){time+=2;return 0;}
    getProgramParameter(_,p){time+=3;if(p===-1)throw new Error("probe");return p===0x8b82;}
}
const messages=[];
const scope={WebGL2RenderingContext:FakeGL,performance:{now:()=>time},
    console:{log(...args){messages.push(args);}}};
installWebGLStatusProfile(scope);
const original=FakeGL.prototype.getError;
installWebGLStatusProfile(scope);
assert.equal(FakeGL.prototype.getError,original);
const gl=new FakeGL();
assert.equal(gl.getError(),0);
assert.equal(gl.getProgramParameter(null,0x8b82),true);
assert.throws(()=>gl.getProgramParameter(null,-1),/probe/);
scope.console.log("[loading] map assets ready");
gl.getError();
scope.console.log("[loading] first map frame");
gl.getError();
const p=scope.__aiverseGLStatusProfile;
const ready=p.milestones["map assets ready"],frame=p.milestones["first map frame"];
assert.equal(ready.queries.getError.calls,1);
assert.equal(frame.queries.getError.calls,2);
assert.equal(frame.queries.getError.totalMs,4);
assert.equal(frame.queries["getProgramParameter.LINK_STATUS"].calls,1);
assert.equal(frame.queries["getProgramParameter.-1"].throws,1);
assert.equal(p.snapshot().queries.getError.calls,3);
assert.equal(messages.length,2);
assert.equal(median([9,1,3,7]),5);
const sample=(variant,calls,elapsedMs)=>({variant,failure:null,profile:{milestones:{
    "map assets ready":{elapsedMs,queries:{getError:{calls,totalMs:calls*2,maxMs:2,throws:0}}},
    "first map frame":{elapsedMs:elapsedMs+1,queries:{getError:{calls,totalMs:calls*2,maxMs:2,throws:0}}}
}}});
const summary=summarizeComparison([sample("baseline",10,20),sample("candidate",8,15),
    sample("baseline",12,22),sample("candidate",6,17),{variant:"candidate",failure:"failed"}]);
assert.deepEqual(summary.counts,{baseline:2,candidate:2});
assert.deepEqual(summary.metrics["frame.getError.calls"],{baseline:11,candidate:7,delta:-4});
assert.deepEqual(summary.metrics["ready.elapsedMs"],{baseline:21,candidate:16,delta:-5});
console.log("PASS WebGL status profile and A/B aggregation contracts");
