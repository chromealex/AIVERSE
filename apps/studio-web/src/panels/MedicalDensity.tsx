import {useEffect,useRef,useState} from 'react';

export interface Density {
  dimension:number; density:string; inverse:number[]; stops:number[][];
  ray:number[]; start:number; step:number; steps:number;
}
interface Plane {origin:number[]; right:number[]; down:number[]}

// Analysis canvas only. The native Studio viewport and scene materials are untouched.
const vertex=`#version 300 es
void main(){
 vec2 p=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2));
 gl_Position=vec4(p*2.-1.,0.,1.);
}`;
const fragment=`#version 300 es
precision highp float;
uniform highp sampler3D density;
uniform mat4 toGrid;
uniform vec3 origin,dx,dy,ray;
uniform float startDepth,stepLength,side,dimension;
uniform int steps,count;
uniform bool maximum;
uniform float levels[16];
uniform vec4 colors[16];
out vec4 outputColor;
vec4 transfer(float v){
 for(int i=1;i<16;i++){
  if(i>=count)break;
  if(v<=levels[i])return mix(colors[i-1],colors[i],clamp((v-levels[i-1])/(levels[i]-levels[i-1]),0.,1.));
 }
 return colors[count-1];
}
void main(){
 vec3 plane=origin+(gl_FragCoord.x-.5)*dx+(side-gl_FragCoord.y-.5)*dy;
 float peak=-1.;
 vec4 acc=vec4(0.);
 for(int i=0;i<256;i++){
  if(i>=steps||acc.a>.999)break;
  vec3 p=plane+ray*(startDepth+float(i)*stepLength);
  vec3 uv=((toGrid*vec4(p,1.)).xyz+.5)/dimension;
  if(any(lessThan(uv,vec3(0.)))||any(greaterThanEqual(uv,vec3(1.))))continue;
  float v=textureLod(density,uv,0.).r*255.;
  if(maximum){peak=max(peak,v);continue;}
  vec4 c=transfer(v);
  float a=(1.-pow(1.-c.a,stepLength))*(1.-acc.a);
  acc+=vec4(c.rgb*a,a);
 }
 if(maximum)outputColor=peak<0.?vec4(0.):transfer(peak);
 else outputColor=vec4(acc.rgb/max(acc.a,1e-8),acc.a);
}`;

function draw(canvas:HTMLCanvasElement,data:Density,plane:Plane,maximum:boolean){
  const gl=canvas.getContext('webgl2',{alpha:true,premultipliedAlpha:false,preserveDrawingBuffer:true,antialias:false});
  if(!gl||gl.isContextLost())throw Error('WebGL 2 unavailable');
  const n=data.dimension,bytes=Uint8Array.from(atob(data.density),c=>c.charCodeAt(0));
  if(bytes.length!==n**3||n>gl.getParameter(gl.MAX_3D_TEXTURE_SIZE))throw Error('Unsupported texture');
  const program=gl.createProgram(),texture=gl.createTexture();
  try{
    if(!program||!texture)throw Error('Allocation failed');
    for(const [type,source] of [[gl.VERTEX_SHADER,vertex],[gl.FRAGMENT_SHADER,fragment]] as const){
      const shader=gl.createShader(type);
      if(!shader)throw Error('Shader allocation failed');
      try{
        gl.shaderSource(shader,source);gl.compileShader(shader);
        if(!gl.getShaderParameter(shader,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(shader)??'Compilation failed');
        gl.attachShader(program,shader);
      }finally{gl.deleteShader(shader);}
    }
    gl.linkProgram(program);
    if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program)??'Link failed');
    gl.useProgram(program);
    const u=(name:string)=>gl.getUniformLocation(program,name);
    gl.pixelStorei(gl.UNPACK_ALIGNMENT,1);
    gl.bindTexture(gl.TEXTURE_3D,texture);
    gl.texImage3D(gl.TEXTURE_3D,0,gl.R8,n,n,n,0,gl.RED,gl.UNSIGNED_BYTE,bytes);
    for(const key of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T,gl.TEXTURE_WRAP_R])gl.texParameteri(gl.TEXTURE_3D,key,gl.CLAMP_TO_EDGE);
    for(const key of [gl.TEXTURE_MIN_FILTER,gl.TEXTURE_MAG_FILTER])gl.texParameteri(gl.TEXTURE_3D,key,gl.LINEAR);
    gl.uniform1i(u('density'),0);gl.uniform1i(u('steps'),data.steps);gl.uniform1i(u('maximum'),Number(maximum));
    gl.uniform1f(u('dimension'),n);gl.uniform1f(u('side'),canvas.height);
    gl.uniform1f(u('startDepth'),data.start);gl.uniform1f(u('stepLength'),data.step);
    gl.uniform3fv(u('origin'),plane.origin);gl.uniform3fv(u('dx'),plane.right);gl.uniform3fv(u('dy'),plane.down);
    gl.uniform3fv(u('ray'),data.ray);gl.uniformMatrix4fv(u('toGrid'),false,data.inverse);
    gl.uniform1i(u('count'),data.stops.length);
    gl.uniform1fv(u('levels[0]'),data.stops.map(s=>s[0]));
    gl.uniform4fv(u('colors[0]'),data.stops.flatMap(s=>s.slice(1)));
    gl.viewport(0,0,canvas.width,canvas.height);
    gl.drawArrays(gl.TRIANGLES,0,3);
    if(gl.getError()!==gl.NO_ERROR)throw Error('WebGL volume projection failed');
  }finally{gl.useProgram(null);gl.deleteTexture(texture);gl.deleteProgram(program);}
}

export function MedicalDensity({data,plane,maximum}:{data:Density;plane:Plane;maximum:boolean}){
  const ref=useRef<HTMLCanvasElement>(null);
  const [status,setStatus]=useState('');
  useEffect(()=>{
    const el=ref.current!;
    const paint=()=>{try{draw(el,data,plane,maximum);setStatus('GPU');}catch(e){setStatus(String(e));}};
    const lost=(e:Event)=>{e.preventDefault();setStatus('Context lost');};
    el.addEventListener('webglcontextlost',lost);el.addEventListener('webglcontextrestored',paint);
    paint();
    return ()=>{el.removeEventListener('webglcontextlost',lost);el.removeEventListener('webglcontextrestored',paint);};
  },[data,plane,maximum]);
  return <><canvas ref={ref} width={144} height={144} hidden={status!=='GPU'} aria-label="GPU volume"/>
    <small className="viewer-backend" title={status}>{status==='GPU'?'GPU':'CPU · '+status}</small></>;
}
