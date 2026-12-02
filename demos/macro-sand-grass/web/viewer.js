import loadEngine from './engine.js';
const get = id => document.getElementById(id);
const russian=navigator.language.startsWith('ru');
if(russian){
  document.documentElement.lang='ru';
  document.querySelectorAll('[data-ru]').forEach(label=>{label.textContent=label.dataset.ru;});
  document.title='MACRO · Микроскоп материалов';
  get('status').textContent='Загрузка шейдера материала…';
}
async function start() {
  const canvas = get('chart');
  const gl = canvas.getContext('webgl2', {alpha:false, antialias:false});
  if (!gl) throw Error('This viewer requires WebGL 2.');
  const engine = await loadEngine();
  function shader(type, source) {
    const handle = gl.createShader(type);
    gl.shaderSource(handle, source);
    gl.compileShader(handle);
    if (!gl.getShaderParameter(handle, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(handle));
    return handle;
  }
  const program = gl.createProgram();
  gl.attachShader(program, shader(gl.VERTEX_SHADER, `#version 300 es
    void main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(p*2.-1.,0,1);}`));
  gl.attachShader(program, shader(gl.FRAGMENT_SHADER,engine.UTF8ToString(engine._material_shader())));
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);
  const u6=gl.createBuffer();
  gl.bindBufferBase(gl.UNIFORM_BUFFER,0,u6);
  gl.uniformBlockBinding(program,gl.getUniformBlockIndex(program,'U6'),0);
  const texture=gl.createTexture();
  gl.bindTexture(gl.TEXTURE_2D, texture);
  gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,1,1,0,gl.RGBA,gl.UNSIGNED_BYTE,new Uint8Array([128,128,255,255]));
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.NEAREST);
  const loc = name => gl.getUniformLocation(program,name);
  const pigments=[[.59,.40,.19],[.82,.91,.98],[.31,.27,.21]];
  function render() {
    const index=get('material').selectedIndex;
    const address=engine._material_params(index);
    if (!address) throw Error('The selected material has no analytic profile.');
    const words=address/4;
    gl.bindBuffer(gl.UNIFORM_BUFFER,u6);
    gl.bufferData(gl.UNIFORM_BUFFER,engine.HEAPU32.subarray(words,words+12),gl.DYNAMIC_DRAW);
    for(const [i,name] of ['grain','shape','viewData','pigmentData'].entries()){
      const offset=words+12+4*i;
      gl.uniform4fv(loc(name),engine.HEAPF32.subarray(offset,offset+4));
    }
    const width=Number(get('width').value);
    get('widthValue').value=width+(russian?' мм':' mm');
    gl.uniform2f(loc('viewport'),canvas.width,canvas.height);
    gl.uniform1f(loc('spanMetres'),width/1000);
    gl.uniform1f(loc('sunAngle'),get('light').value*Math.PI/180);
    gl.uniform1i(loc('showRelief'),get('relief').checked?1:0);
    gl.uniform3fv(loc('pigment'),pigments[index]);
    gl.viewport(0,0,canvas.width,canvas.height);
    gl.drawArrays(gl.TRIANGLES,0,3);
  }
  for(const id of ['width','material','light','relief']) get(id).addEventListener('input',render);
  render();get('status').hidden=true;
}
start().catch(error=>{get('status').textContent=error.message;console.error(error);});
