const $ = id => document.getElementById(id);
const ru = new URLSearchParams(location.search).get("lang") === "ru" || navigator.language.startsWith("ru");
const t = (en, local) => ru ? local : en;
if (ru) {
  document.documentElement.lang = "ru";
  for (const [id, text] of Object.entries({
    title: "Волны на планете", intro: "Остановите волну и перемещайте ползунок времени. Сравните высоту буя с высотой волны, которую движок передаёт в рендерер.",
    phys: "Буй", gpu: "Волна", timeTitle: "Время", ampTitle: "Амплитуда", radius: "Радиус 32 м",
    state: "Загрузка…", toggle: "Пауза"
  })) $(id).textContent = text;
}
var Module = {
  canvas: $("canvas"),
  onAbort() { $("state").textContent = t("Unable to start Nemi Engine", "Не удалось запустить Nemi Engine"); }
};
$("time").disabled = $("amp").disabled = true;
$("toggle").onclick = () => Module._control(0, 0);
$("time").oninput = e => Module._control(1, Number(e.target.value));
$("amp").oninput = e => Module._control(2, Number(e.target.value));
window.swellStatus = (tick, amp, paused, height, wave, chunks, triangles) => {
  const m = t(" m", " м");
  $("toggle").disabled = $("time").disabled = $("amp").disabled = false;
  $("toggle").textContent = paused ? t("Resume","Продолжить") : t("Pause","Пауза");
  $("time").value = tick;
  $("timeValue").textContent = (tick / 60).toFixed(2) + t(" s"," с");
  $("ampValue").textContent = (amp / 100).toFixed(2) + m;
  $("sample").textContent = height.toFixed(3) + m;
  $("surface").textContent = wave.toFixed(3) + m;
  $("state").textContent = "Δ " + (Math.abs(height-wave)*1000).toFixed(3) + t(" mm"," мм");
  Object.assign(Module.canvas.dataset, {tick, amp, paused, chunks, triangles});
};
