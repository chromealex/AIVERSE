export type Vec=number[];
export type Anchor={node:string;face:number;weights:Vec}|{node:string;local:Vec};
export type Mark={kind:string;text:string;anchors:Anchor[];tone?:string};
export type Settings={marks?:Mark[];planes?:{normal:Vec;offset:number;speed:number}[];box?:Vec[];
  hidden?:string[];isolate?:string;opacity?:Record<string,number>;depth?:boolean;edges?:boolean;fill?:boolean;unit?:string};
export type Part={node:string;triangles:number[];caps:number[];contour:number[];color:Vec;alpha:number;
  radialTint?:{center:Vec;radius:number;inner:number;color:Vec;core:Vec};
  world?:Vec;surface?:{vertices:Float32Array;indices:Uint16Array};gloss?:number;windowed?:boolean;
  min:Vec;max:Vec;size:Vec;area:number;volume:number|null;closed:boolean};
export type Frame={parts:Part[];planes:number[];marks:(Mark&{points:Vec[];value?:number})[]};

export function camera(parts:Part[],yaw:number,pitch:number,zoom:number) {
 const lo=[0,1,2].map(i=>Math.min(...parts.map(p=>p.min[i])));
 const hi=lo.map((_,i)=>Math.max(...parts.map(p=>p.max[i])));
 const center=lo.map((v,i)=>(v+hi[i])/2);
 const scale=1.87/Math.max(.000001,Math.hypot(...hi.map((v,i)=>v-lo[i])));
 const c=Math.cos(yaw),s=Math.sin(yaw),u=Math.cos(pitch),v=Math.sin(pitch);
 const rows=[[c,0,-s],[s*v,u,c*v],[-s*u,v,-c*u]].map((r,i)=>r.map(x=>x*scale*(i===2?1:zoom)));
 const project=(p:Vec)=>rows.map(r=>r.reduce((sum,w,i)=>sum+w*(p[i]-center[i]),0));
 return {center,rows,project};
}
type Camera=ReturnType<typeof camera>;
export function pick(frame:Frame,cam:Camera,x:number,y:number) {
 let best=Infinity,hit:{anchor:Anchor;point:Vec}|undefined;
 for(const part of frame.parts) {
  if(part.alpha<=0)continue;
  const t=part.triangles;
  for(let i=0;i<t.length;i+=9){
   const points=[0,3,6].map(k=>t.slice(i+k,i+k+3));
   const [a,b,c]=points.map(cam.project);
   const d=(b[1]-c[1])*(a[0]-c[0])+(c[0]-b[0])*(a[1]-c[1]);
   if(Math.abs(d)<1e-12)continue;
   const u=((b[1]-c[1])*(x-c[0])+(c[0]-b[0])*(y-c[1]))/d;
   const v=((c[1]-a[1])*(x-c[0])+(a[0]-c[0])*(y-c[1]))/d;
   const weights=[u,v,1-u-v];
   if(weights.some(w=>w<0))continue;
   const point=a.map((_,k)=>points.reduce((sum,p,j)=>sum+p[k]*weights[j],0));
   if(part.windowed&&insideWindow(point,part))continue;
   const z=cam.project(point)[2];
   if(z>=best)continue;
   const q=frame.planes;
   let clipped=false;
   for(let k=0;k<q.length;k+=4)if(point[0]*q[k]+point[1]*q[k+1]+point[2]*q[k+2]>q[k+3])clipped=true;
   if(!clipped){best=z;hit={anchor:{node:part.node,face:i/9,weights},point};}
  }
 }
 return hit;
}

function insideWindow(point:Vec,p:Part){
 const q=point.map((x,i)=>(x-p.min[i])/p.size[i]);
 const y=p.node==='torso'?q[1]:(1-q[1])*2;
 return q[2]>.46&&((q[0]-.5)/.38)**4+(y/.93)**4<1;
}

// Local analysis canvas only. Scene rendering and the native viewport keep their original materials.
export function renderer(canvas:HTMLCanvasElement) {
 const gl=canvas.getContext('webgl2',{antialias:true,alpha:true});
 if(!gl)throw Error('WebGL 2 is unavailable. Use the native inspection report.');
 const program=gl.createProgram()!;
 function shader(type:number,source:string){
  const sh=gl!.createShader(type)!;
  gl!.shaderSource(sh,source);gl!.compileShader(sh);
  if(!gl!.getShaderParameter(sh,gl!.COMPILE_STATUS))throw Error(gl!.getShaderInfoLog(sh)??'Shader error');
  gl!.attachShader(program,sh);gl!.deleteShader(sh);
 }
 shader(gl.VERTEX_SHADER,`#version 300 es
 layout(location=0) in vec3 position;
 uniform vec3 center,rx,ry,rz;
 layout(location=1) in vec3 normal;
 out vec3 world,viewNormal;
 void main(){viewNormal=vec3(dot(normal,normalize(rx)),dot(normal,normalize(ry)),-dot(normal,normalize(rz)));
 world=position;vec3 p=world-center;gl_Position=vec4(dot(rx,p),dot(ry,p),dot(rz,p),1.);}`);
 shader(gl.FRAGMENT_SHADER,`#version 300 es
 precision highp float;
 in vec3 world,viewNormal;
 uniform float gloss;
 uniform vec4 tintSphere;
 uniform vec3 tintColor,tintCore;
 uniform float coreRadius;
 uniform int windowMode;
 uniform vec3 lo,extent;
 uniform vec4 planes[12],color;
 uniform int count,mode;
 uniform bool depth,edges;
 out vec4 pixel;
 void main(){
   vec3 n=normalize(cross(dFdx(world),dFdy(world)));
   if(mode==0){
     for(int i=0;i<count;i++)if(dot(world,planes[i].xyz)>planes[i].w)discard;
     if(windowMode!=0){
       vec3 q=(world-lo)/extent;
       float y=windowMode==1?q.y:(1.-q.y)*2.;
       vec2 uv=vec2((q.x-.5)/.38,y/.93);
       if(q.z>.46&&dot(uv*uv,uv*uv)<1.)discard;
     }
     if(gloss>0.){
       n=normalize(viewNormal);
       if(n.z<0.)n=-n;
       vec3 key=normalize(vec3(-.55,.74,.64));
       float diffuse=max(0.,dot(n,key));
       float sheen=pow(max(0.,dot(n,normalize(key+vec3(0.,0.,1.)))),36.);
       float fill=max(0.,dot(n,normalize(vec3(.8,.24,-.45))));
       vec3 albedo=color.rgb;
       if(tintSphere.w>0.){
         float d=distance(world,tintSphere.xyz);
         float aa=max(fwidth(d),.0002);
         vec3 dye=mix(tintCore,tintColor,smoothstep(coreRadius-aa,coreRadius+aa,d));
         albedo=mix(dye,albedo,smoothstep(tintSphere.w-aa,tintSphere.w+aa,d));
       }
       vec3 lit=albedo*(vec3(.33,.25,.23)+.8*diffuse+.13*n.z);
       pixel=vec4(lit+gloss*sheen+vec3(.22,.29,.35)*fill*fill,color.a);
       return;
     }
     float rim=pow(1.-abs(n.z),3.);
     float light=.42+.58*abs(dot(n,normalize(vec3(.35,.7,.8))));
     vec3 base=depth?mix(vec3(.14,.35,.65),vec3(.8,1.,.95),1.-gl_FragCoord.z):color.rgb;
     pixel=vec4(base*light+(edges?rim*.65:0.),edges?mix(color.a,1.,rim):color.a);
   }else pixel=color;
 }`);
 gl.linkProgram(program);
 if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program)??'Shader link failed');
 const buf=gl.createBuffer(),elements=gl.createBuffer();
 const loc=(s:string)=>gl.getUniformLocation(program,s);
 return {dispose(){gl.deleteBuffer(buf);gl.deleteBuffer(elements);gl.deleteProgram(program);},
 draw(frame:Frame,cam:Camera,s:Settings){
  gl.useProgram(program);gl.viewport(0,0,canvas.width,canvas.height);
  gl.depthMask(true);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
  gl.enable(gl.DEPTH_TEST);gl.depthFunc(gl.LEQUAL);gl.enable(gl.BLEND);
  gl.blendFuncSeparate(gl.SRC_ALPHA,gl.ONE_MINUS_SRC_ALPHA,gl.ONE,gl.ONE_MINUS_SRC_ALPHA);
  gl.bindBuffer(gl.ARRAY_BUFFER,buf);gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,3,gl.FLOAT,false,0,0);
  gl.uniform3fv(loc('center'),cam.center);
  ['rx','ry','rz'].forEach((k,i)=>gl.uniform3fv(loc(k),cam.rows[i]));
  gl.uniform1i(loc('count'),frame.planes.length/4);
  if(frame.planes.length)gl.uniform4fv(loc('planes[0]'),frame.planes);
  gl.uniform1i(loc('depth'),Number(!!s.depth));gl.uniform1i(loc('edges'),Number(!!s.edges));
  const draw=(data:number[],mode:number,color:number[])=>{
   if(!data.length)return;
   gl.disableVertexAttribArray(1);gl.vertexAttribPointer(0,3,gl.FLOAT,false,0,0);
   gl.uniform1f(loc('gloss'),0);
   gl.uniform1i(loc('mode'),mode);gl.uniform4fv(loc('color'),color);
   gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(data),gl.STREAM_DRAW);
   gl.drawArrays(mode===2?gl.LINES:gl.TRIANGLES,0,data.length/3);
  };
  const visible=frame.parts.filter(p=>p.alpha>0);
  for(const pass of [false,true]){
   gl.depthMask(!pass);
   for(const p of visible.filter(p=>(p.alpha<1)===pass)){
    const mask=p.radialTint;
    gl.uniform4fv(loc('tintSphere'),mask?[...mask.center,mask.radius]:[0,0,0,0]);
    if(mask){
      gl.uniform1f(loc('coreRadius'),mask.inner);
      gl.uniform3fv(loc('tintColor'),mask.color);
      gl.uniform3fv(loc('tintCore'),mask.core);
    }
    const tint=[...p.color.map(x=>Math.pow(x,1/2.2)),p.alpha];
    gl.uniform1i(loc('windowMode'),p.windowed?(p.node==='torso'?1:2):0);
    if(p.windowed){gl.uniform3fv(loc('lo'),p.min);gl.uniform3fv(loc('extent'),p.size);}
    if(p.surface){
     gl.uniform1f(loc('gloss'),p.gloss??0);gl.uniform1i(loc('mode'),0);gl.uniform4fv(loc('color'),tint);
     gl.enableVertexAttribArray(1);
     gl.vertexAttribPointer(0,3,gl.FLOAT,false,24,0);gl.vertexAttribPointer(1,3,gl.FLOAT,false,24,12);
     gl.bufferData(gl.ARRAY_BUFFER,p.surface.vertices,gl.STREAM_DRAW);
     gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,elements);
     gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,p.surface.indices,gl.STREAM_DRAW);
     gl.drawElements(gl.TRIANGLES,p.surface.indices.length,gl.UNSIGNED_SHORT,0);
    }else draw(p.triangles,0,tint);
    if(s.fill!==false)draw(p.caps,1,[1,.56,.23,p.alpha]);
   }
  }
  gl.depthMask(true);
  for(const p of visible)draw(p.contour,2,[1,.87,.48,1]);
 }};
}
