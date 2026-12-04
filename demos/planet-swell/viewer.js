const $ = id => document.getElementById(id);
const ru = new URLSearchParams(location.search).get("lang") === "ru" || navigator.language.startsWith("ru");
const t = (en, local) => ru ? local : en;
if (ru) {
  document.documentElement.lang = "ru";
  for (const [id, text] of Object.entries({
    title: "Волны на планете", intro: "Оранжевый буй движется по расчёту симуляции. Поверхность воды рисует шейдер. Остановите волну и перемещайте ползунок времени, чтобы сравнить высоты.",
    phys: "Буй", gpu: "Поверхность", timeTitle: "Время", ampTitle: "Амплитуда", radius: "Радиус 32 м",
    state: "Загрузка…", toggle: "Пауза"
  })) $(id).textContent = text;
}
async function start() {
  const canvas = document.querySelector("canvas");
  const gl = canvas.getContext("webgl2", {antialias:true, alpha:true});
  if (!gl) throw Error(t("WebGL 2 unavailable","WebGL 2 недоступен"));
  const engine = await (await import("./engine.js")).default();
  const program = gl.createProgram();
  function shader(type, source) {
    const obj = gl.createShader(type);
    gl.shaderSource(obj, "#version 300 es\nprecision highp float;\n" + source);
    gl.compileShader(obj);
    if (!gl.getShaderParameter(obj, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(obj));
    gl.attachShader(program,obj);
  }
  shader(gl.VERTEX_SHADER, engine.UTF8ToString(engine._swell_source()) + `
    uniform vec4 wave;
    uniform float amp, aspect;
    out float height, depth, light;
    out vec2 point;
    void main(){
      float x = float(gl_VertexID/2-512)/512.0;
      float base = float(gl_VertexID%2);
      float angle = x * asin(min(0.94, 0.28*aspect));
      vec3 up = vec3(sin(angle), cos(angle), 0.);
      height = nereidSwell(up,wave,amp);
      float radius = 32.0 + height;
      float scale = 1.0/8.0;
      vec2 surface = vec2(up.x*radius,up.y*radius-32.);
      vec3 n = nereidSwellNormal(up,up,wave,amp,radius);
      light = clamp(dot(n, normalize(vec3(-.7,.8,.3))),0.,1.);
      depth = base*18.;
      point = surface - vec2(0.,depth);
      gl_Position = vec4(point*vec2(scale/aspect,scale)+vec2(0.,.15),0.,1.);
    }`);
  shader(gl.FRAGMENT_SHADER, `
    in float height, depth, light;
    in vec2 point;
    out vec4 color;
    void main(){
      vec3 deep = vec3(.02,.092,.19);
      vec3 water = mix(deep,vec3(.03,.55,.65),exp(-.40*depth)*(.4+.6*light));
      float band = fract((length(point+vec2(0.,32.))-32.)*.5);
      water += vec3(.028,.07,.08)*smoothstep(.94,1.,band);
      water += vec3(.32,.66,.57)*exp(-10.*depth);
      water += vec3(.13,.24,.18)*pow(light,10.)*exp(-1.2*depth);
      color=vec4(water,1.);
    }`);
  gl.transformFeedbackVaryings(program, ["height"], gl.INTERLEAVED_ATTRIBS);
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);
  const feedback = gl.createBuffer();
  gl.bindBuffer(gl.TRANSFORM_FEEDBACK_BUFFER,feedback);
  gl.bufferData(gl.TRANSFORM_FEEDBACK_BUFFER,4,gl.DYNAMIC_READ);
  gl.bindBufferBase(gl.TRANSFORM_FEEDBACK_BUFFER,0,feedback);
  const u = Object.fromEntries(["wave","amp","aspect"].map(k=>[k,gl.getUniformLocation(program,k)]));
  const measured = new Float32Array(1);
  let playing=true, value=0, previous=0, lastRead=-Infinity;
  const metres = h => h.toFixed(3) + t(" m"," м");
  function draw(now,force=false) {
    const dpr=Math.min(devicePixelRatio,2);
    const width=Math.round(canvas.clientWidth*dpr), h=Math.round(canvas.clientHeight*dpr);
    if (canvas.width!==width || canvas.height!==h) {canvas.width=width;canvas.height=h;}
    const tick=Math.round(value), cm=Number($("amp").value);
    const ptr=engine._swell_frame(tick,cm)>>>2;
    const frame=engine.HEAPF32.subarray(ptr,ptr+6);
    gl.viewport(0,0,width,h);
    gl.uniform4fv(u.wave,frame.subarray(0,4));
    gl.uniform1f(u.amp,frame[4]);gl.uniform1f(u.aspect,width/h);
    gl.clear(gl.COLOR_BUFFER_BIT);
    gl.drawArrays(gl.TRIANGLE_STRIP,0,2050);
    $("buoy").hidden=false;
    $("buoy").style.top=(42.5-frame[5]*6.25)+"%";
    $("time").value=tick;
    $("timeValue").textContent=(tick/60).toFixed(2)+t(" s"," с");
    $("ampValue").textContent=(cm/100).toFixed(2)+t(" m"," м");
    if (force || now-lastRead>=150) {
      gl.enable(gl.RASTERIZER_DISCARD);
      gl.beginTransformFeedback(gl.POINTS);
      gl.drawArrays(gl.POINTS,1024,1);
      gl.endTransformFeedback();
      gl.disable(gl.RASTERIZER_DISCARD);
      gl.getBufferSubData(gl.TRANSFORM_FEEDBACK_BUFFER,0,measured);
      $("sample").textContent=metres(frame[5]);
      $("surface").textContent=metres(measured[0]);
      $("state").textContent=t("Difference ","Разница ")+(1000*Math.abs(frame[5]-measured[0])).toFixed(2)+t(" mm"," мм");
      lastRead=now;
    }
  }
  function pause(stop){
    playing=!stop; previous=performance.now();
    $("toggle").textContent=playing?t("Pause","Пауза"):t("Resume","Продолжить");
    draw(previous,true);
  }
  $("toggle").onclick=()=>pause(playing);
  $("toggle").disabled=false;
  $("time").oninput=()=>{value=Number($("time").value);pause(true);};
  $("amp").oninput=()=>draw(performance.now(),true);
  new ResizeObserver(()=>draw(performance.now(),true)).observe(canvas);
  function loop(now){
    if (playing && now>previous) {
      value=(value+Math.min(100,now-previous)*.06)%360;
      draw(now);
    }
    previous=now; requestAnimationFrame(loop);
  }
  draw(0,true); requestAnimationFrame(loop);
}
start().catch(error=>{$("state").textContent=error.message;console.error(error);});
