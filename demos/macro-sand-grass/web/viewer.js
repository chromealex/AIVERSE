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
  gl.attachShader(program, shader(gl.VERTEX_SHADER,engine.UTF8ToString(engine._material_vertex_shader())));
  gl.attachShader(program, shader(gl.FRAGMENT_SHADER,engine.UTF8ToString(engine._material_shader())));
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);
  // One triangle over the whole picture.
  gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());
  gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([-1,-1,3,-1,-1,3]),gl.STATIC_DRAW);
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0,2,gl.FLOAT,false,0,0);
  const block=gl.createBuffer();
  gl.bindBufferBase(gl.UNIFORM_BUFFER,0,block);
  gl.uniformBlockBinding(program,gl.getUniformBlockIndex(program,'U0'),0);
  const texture=gl.createTexture();
  gl.bindTexture(gl.TEXTURE_2D, texture);
  gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,1,1,0,gl.RGBA,gl.UNSIGNED_BYTE,new Uint8Array([128,128,255,255]));
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.NEAREST);
  const pigments=[[.59,.40,.19],[.82,.91,.98],[.31,.27,.21]];
  function render() {
    const index=get('material').selectedIndex;
    const address=engine._material_params(index);
    if (!address) throw Error('The selected material has no analytic profile.');
    // The 28 numbers of the material and then those of the picture: struct Chart of macro_chart.fdg.
    const numbers=new Float32Array(36);
    new Uint32Array(numbers.buffer).set(engine.HEAPU32.subarray(address/4,address/4+28));
    const width=Number(get('width').value);
    get('widthValue').value=width+(russian?' мм':' mm');
    numbers.set([canvas.width,canvas.height,width/1000,get('light').value*Math.PI/180],28);
    numbers.set([...pigments[index],get('relief').checked?1:0],32);
    gl.bindBuffer(gl.UNIFORM_BUFFER,block);
    gl.bufferData(gl.UNIFORM_BUFFER,numbers,gl.DYNAMIC_DRAW);
    gl.viewport(0,0,canvas.width,canvas.height);
    gl.drawArrays(gl.TRIANGLES,0,3);
  }
  for(const id of ['width','material','light','relief']) get(id).addEventListener('input',render);
  render();get('status').hidden=true;
}
start().catch(error=>{get('status').textContent=error.message;console.error(error);});
