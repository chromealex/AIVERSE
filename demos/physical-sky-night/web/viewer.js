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
  const header='#version 300 es\nprecision highp float;\nprecision highp int;\n';
  const program=gl.createProgram();
  gl.attachShader(program,compile(gl.VERTEX_SHADER,header+engine.UTF8ToString(engine._night_vertex())));
  gl.attachShader(program,compile(gl.FRAGMENT_SHADER,header+engine.UTF8ToString(engine._night_fragment())));
  gl.linkProgram(program);
  if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);
  gl.uniformBlockBinding(program,gl.getUniformBlockIndex(program,'U0'),0);
  gl.bindBufferBase(gl.UNIFORM_BUFFER,0,gl.createBuffer());
  gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());
  gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([-1,-1,3,-1,-1,3]),gl.STATIC_DRAW);
  gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,2,gl.FLOAT,false,0,0);
  function draw(){
    const at=engine._night_frame(+get('phase').value,+get('latitude').value,+get('angle').value,
      get('stars').checked?1:0,canvas.width/canvas.height,canvas.height)/4;
    gl.bufferData(gl.UNIFORM_BUFFER,engine.HEAPF32.subarray(at,at+engine._night_bytes()/4),gl.DYNAMIC_DRAW);
    gl.drawArrays(gl.TRIANGLES,0,3);
  }
  document.querySelectorAll('input').forEach(input=>input.addEventListener('input',draw));
  draw();status.hidden=true;
}
start().catch(e=>{status.textContent=String(e);});
