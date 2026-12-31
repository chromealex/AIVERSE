// Compare full, otherwise identical Nobody exports across the arc migration.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

function load(dir) {
  const file=name=>readFileSync(join(dir,'live',name));
  const g=JSON.parse(file('head.gltf')), data=file('head.bin');
  const parts=new Map(g.meshes[0].primitives.map(p=>[g.materials[p.material].name,p]));
  const view=id=>{
    const v=g.bufferViews[id];
    return data.subarray(v.byteOffset,v.byteOffset+v.byteLength);
  };
  function array(id,Type) {
    const a=g.accessors[id], b=view(a.bufferView);
    assert.equal(a.byteOffset??0,0);
    return new Type(b.buffer,b.byteOffset,b.byteLength/4);
  }
  return {file,g,parts,view,array};
}
const [before,after]=process.argv.slice(2);
assert(before && after,'Supply the sampled and full beard export directories');
const old=load(before), current=load(after);
for(const name of ['LeftEye.png','RightEye.png','appearance.json','pigment.png'])
  assert(old.file(name).equals(current.file(name)),name);
for(const [name,p] of old.parts) {
  if(name==='Ash'||name==='Chestnut')continue;
  assert.deepEqual(current.parts.get(name),p);
  for(const id of [p.indices,...Object.values(p.attributes),...p.targets.flatMap(Object.values)]) {
    const a=old.g.accessors[id], b=current.g.accessors[id];
    assert.deepEqual(b,a);
    const views=[a.bufferView,a.sparse?.indices.bufferView,a.sparse?.values.bufferView];
    for(const v of views)if(v!==undefined)
      assert(old.view(v).equals(current.view(v)),name+' geometry or closure');
  }
}
function inspect(model) {
  let beard=0, width=0, scalp=0, brow=0, elderBrow=0, curved=0, reversed=0;
  for(const name of ['Chestnut','Ash']) {
    const p=model.parts.get(name);
    const x=model.array(p.attributes.POSITION,Float32Array);
    const ids=model.array(p.indices,Uint32Array);
    const offsets=p.targets.slice(0,3).map(t=>model.array(t.POSITION,Float32Array));
    const sub=(a,b)=>a.map((v,k)=>v-b[k]);
    const norm=a=>Math.hypot(...a);
    for(let i=0;i<ids.length;) {
      const first=ids[i];
      let end=first;
      do {end+=2;i+=6;} while(ids[i]===end);
      const steps=(end-first)/2;
      if(steps<=2) {
        const d=norm([0,1,2].map(k=>x[3*first+k]-x[3*first+3+k]));
        if(d>1e-6){beard++;width+=1e6*d;}
      } else if(steps===3 || steps===4 || steps===6) {
        const elder=steps===6;
        const coord=i=>x[i]+(elder ? offsets[2][i] : 0);
        const centre=v=>[0,1,2].map(k=>(coord(3*v+k)+coord(3*v+k+3))/2);
        if(elder) {
          assert.equal(name,'Ash');
          const width=delta=>norm([0,1,2].map(k=>{
            const i=first*3+k;
            return x[i]-x[i+3]+(delta ? delta[i]-delta[i+3] : 0);
          }));
          assert([null,offsets[0],offsets[1]].every(d=>width(d)<1e-6),'early white brow');
          assert(width(offsets[2])>1e-6,'missing elder brow');
        }
        const segments=Array.from({length:steps},(_,j)=>
          sub(centre(first+2*j+2),centre(first+2*j)));
        const lengths=segments.map(norm);
        if(steps===3) {
          scalp++;
          if(model===current)assert(Math.max(...lengths)-Math.min(...lengths)<1e-7,'unequal arc chords');
          if(norm(sub(segments[1],segments[0]))>1e-5)curved++;
        } else {
          if(elder)elderBrow++;else brow++;
          const a=sub(segments[1],segments[0]), b=sub(segments[steps-1],segments[steps-2]);
          if(a.reduce((sum,v,k)=>sum+v*b[k],0)<-1e-11)reversed++;
        }
      }
    }
  }
  return {beard,meanWidth:width/beard,scalp,brow,elderBrow,curved,reversed};
}
const a=inspect(old), b=inspect(current);
console.log('Sampled',a,'Arcs',b);
assert.equal(a.scalp,b.scalp);
assert.equal(a.brow,b.brow);
assert(a.elderBrow===0 && b.elderBrow>0);
assert(b.curved>0 && b.reversed>a.reversed,'missing curved scalp or inflected brows');
assert(b.beard>1.8*a.beard && b.beard<2.2*a.beard);
assert(b.meanWidth>.45*a.meanWidth && b.meanWidth<.55*a.meanWidth);
