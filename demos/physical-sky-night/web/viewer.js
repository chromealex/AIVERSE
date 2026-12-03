import loadEngine from './engine.js';
const get=id=>document.getElementById(id);
const status=document.querySelector('[role=status]');
if(navigator.language.startsWith('ru')){
  document.documentElement.lang='ru';
  document.querySelectorAll('[data-ru]').forEach(el=>{el.textContent=el.dataset.ru;});
}
async function start(){
  const engine=await loadEngine();
  const canvas=document.querySelector('canvas'), gl=canvas.getContext('webgl2',{alpha:false});
  if(!gl)throw Error('WebGL 2 is required.');
  function compile(kind,source){
    const shader=gl.createShader(kind);
    gl.shaderSource(shader,source);gl.compileShader(shader);
    if(!gl.getShaderParameter(shader,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(shader));
    return shader;
  }
  const header='#version 300 es\nprecision highp float;\n';
  const program=gl.createProgram();
  gl.attachShader(program,compile(gl.VERTEX_SHADER,header+'out vec2 uv;void main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);uv=p*2.-1.;gl_Position=vec4(uv,0,1);}'));
  gl.attachShader(program,compile(gl.FRAGMENT_SHADER,header+
    'in vec2 uv;out vec4 color;uniform vec3 axisX,axisY,pole;uniform vec4 moon;uniform float lit,fov,stars;\n'+engine.UTF8ToString(engine._night_source())+`
    void main(){
      vec3 forward=normalize(moon.xyz), right=normalize(cross(forward,vec3(0,1,0)));
      vec3 up=cross(right,forward);
      vec3 d=normalize(forward+fov*(uv.x*1.75*right+uv.y*up));
      vec3 sd=normalize(vec3(.2,-.45,-1.));vec4 air=vec4(1,1,20,0),light=vec4(lit,1,1,1);
      vec3 hdr=skyNight(d,1.,vec3(0),air,sd,vec3(1),vec4(axisX,0),vec4(axisY,0),vec4(pole,0),
        moon,light,vec4(1,1,1.2,0),vec4(1,0,stars,1),2.*fov/480.,skyLunar(moon,light,air,1.));
      color=vec4(pow(1.-exp(-max(hdr,vec3(0))*3.),vec3(1./2.2)),1);
    }`));
  gl.linkProgram(program);
  if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);
  const loc=name=>gl.getUniformLocation(program,name);
  function draw(){
    const at=engine._night_frame(+get('phase').value,+get('latitude').value)/4;
    const frame=engine.HEAPF32.subarray(at,at+14);
    for(const [i,name] of ['axisX','axisY','pole'].entries())gl.uniform3fv(loc(name),frame.subarray(i*3,i*3+3));
    gl.uniform4fv(loc('moon'),frame.subarray(9,13));gl.uniform1f(loc('lit'),frame[13]);
    gl.uniform1f(loc('stars'),Number(get('stars').checked));gl.uniform1f(loc('fov'),Math.tan(+get('angle').value*Math.PI/360));
    gl.drawArrays(gl.TRIANGLES,0,3);
  }
  document.querySelectorAll('input').forEach(input=>input.addEventListener('input',draw));
  draw();status.hidden=true;
}
start().catch(e=>{status.textContent=String(e);});
