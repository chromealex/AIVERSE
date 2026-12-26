// AIVERSE.play(game): the page side of the engine. The engine owns the picture, the physics, the sound, the input and
// every thing in the world; this file gives them short names. The guide is skills/workflow/aiverse-artifact/SKILL.md.
"use strict";
const AIVERSE = (() => {
  const ru = (document.documentElement.lang || navigator.language || "en").startsWith("ru");
  const words = ru ? { load: "Загрузка движка", play: "Играть", again: "Ещё раз", go: "Дальше", pause: "Пауза", mute: "Звук", error: "Ошибка в игре", gl: "Браузеру недоступен WebGL 2.", lost: "Видеокарта сбросила картинку. Откройте страницу заново.", broke: "Прошлый запуск оборвался на шаге «%». Теперь картинка легче." }
                   : { load: "Loading the engine", play: "Play", again: "Play again", go: "Continue", pause: "Paused", mute: "Sound", error: "Error in the game", gl: "This browser has no WebGL 2.", lost: "The graphics chip dropped the picture. Open the page again.", broke: "The last start broke off at \"%\". The picture is lighter now." };
  const SPAWN = "at rot shape parts size edge color glow alpha gloss scale plant rock seed height spin bob light body bodySize fit mass friction bounce gravity drag spinDrag fast velocity speed runSpeed jump airControl acceleration strength tall wide owner life tag data onTouch onLeave onHit onFade".split(" ");
  const PART = "shape size at rot color glow alpha gloss edge swing phase hinge".split(" ");
  const GAME = "title help touchHelp lang actions sky ground camera gravity shadows sounds music musicVolume stick start tick texts autostart".split(" ");
  const CAMERA = "follow at distance yaw pitch height lag fov min max turn behind first snap".split(" ");
  const SHAPES = "box cube ball cylinder cone ring crystal wedge capsule robot none".split(" "), BODIES = "none static dynamic kinematic sensor walker shot".split(" ");
  const ROCKS = ["rounded", "boulder", "slab", "shard"];
  const SET = { at: 0, velocity: 1, push: 2, turn: 3, scale: 4, visible: 5, glow: 6, spin: 7, walk: 8, facing: 9, color: 10, light: 11, rotate: 12 };
  let M, spec, ui, things = [], tags = new Map(), timers = [], names = [], sounds = {}, effects = {}, plants = [], running = false, playing = false, muted = false;
  let state = 0, info = 0, time = 0, ticks = 0, random = 1, broken = false, tapped = [];

  // A phone may kill a page without a word. The step it was at stays here, and the next start is lighter and names it.
  const trace = { key: "aiverse.trace", get() { try { return localStorage.getItem(this.key); } catch { return null; } }, set(v) { try { v ? localStorage.setItem(this.key, v) : localStorage.removeItem(this.key); } catch { /* the page keeps nothing here */ } } };
  const fail = text => { throw Error(text); };
  function check(object, known, where) { // a typo must not pass silently
    for (const k of Object.keys(object)) if (!known.includes(k)) fail(`${where}: unknown key "${k}". Known keys: ${known.join(", ")}`);
  }
  const text = (s, f) => { const p = M.stringToNewUTF8(s); try { return f(p); } finally { M._free(p); } };
  const json = (o, f) => text(JSON.stringify(o), f);
  const colours = new Map(), pen = document.createElement("canvas").getContext("2d");
  function colour(c) { // any CSS colour or 0xRRGGBB
    if (typeof c === "number") return c;
    if (!colours.has(c)) {
      pen.fillStyle = "#010203"; pen.fillStyle = c;
      if (pen.fillStyle === "#010203") fail(`unknown colour "${c}"`);
      colours.set(c, pen.fillStyle[0] === "#" ? parseInt(pen.fillStyle.slice(1), 16) : pen.fillStyle.match(/[\d.]+/g).slice(0, 3).reduce((a, v) => a * 256 + Math.round(+v), 0));
    }
    return colours.get(c);
  }
  const point = (p, y = 0) => Array.isArray(p) ? p : p && typeof p === "object" ? [p.x, p.y ?? y, p.z] : fail("a place is [x, y, z] or a thing");
  const finite = (a, where) => { for (const v of a) if (!Number.isFinite(v)) fail(`${where}: not a number (${a.join(", ")})`); return a; };

  class Thing {
    constructor(id, s) { this.id = id; this.tag = s.tag; this.data = s.data ?? {}; for (const k of ["onTouch", "onLeave", "onHit", "onFade"]) if (s[k]) this[k] = s[k]; }
    get alive() { return things[this.id] === this; }
    _n(i) { return M.HEAPF32[state + this.id * 16 + i]; }
    get x() { return this._last ? this._last.x : this._n(0); } get y() { return this._last ? this._last.y : this._n(1); } get z() { return this._last ? this._last.z : this._n(2); }
    get place() { return { x: this.x, y: this.y, z: this.z }; }
    get vx() { return this._n(7); } get vy() { return this._n(8); } get vz() { return this._n(9); }
    set x(v) { this.at(v, this.y, this.z); } set y(v) { this.at(this.x, v, this.z); } set z(v) { this.at(this.x, this.y, v); }
    get speed() { return Math.hypot(this.vx, this.vz); }
    get grounded() { return (this._n(10) & 2) > 0; }
    get yaw() { return this._n(11); }
    get standsOn() { return things[this._n(12)] ?? null; }
    get ahead() { const a = this.yaw * Math.PI / 180; return { x: Math.sin(a), z: Math.cos(a) }; }
    _s(what, x = 0, y = 0, z = 0, w = 0) { if (this.alive) { finite([x, y, z, w], "set"); M._aiv_set(this.id, what, x, y, z, w); } return this; }
    at(x, y, z) { return Array.isArray(x) ? this._s(SET.at, ...x) : this._s(SET.at, x, y, z); }
    teleport(x, y, z) { return this._s(SET.at, x, y, z, 1); }
    velocity(x, y, z) { return this._s(SET.velocity, x, y, z); }
    push(x, y, z) { return this._s(SET.push, x, y, z); }
    turn(x, y, z) { return this._s(SET.turn, x, y, z); }
    rotate(x, y, z) { return this._s(SET.rotate, x, y, z); }
    face(yaw) { return this._s(SET.facing, yaw); }
    aim(yaw) { return this._s(SET.facing, yaw, 0, 0, 1); }
    lookAt(p) { const [x, , z] = point(p); return this.face(Math.atan2(x - this.x, z - this.z) * 180 / Math.PI); }
    walk(x, z, { jump = false, run = false } = {}) { return this._s(SET.walk, x, 0, z, (jump ? 1 : 0) | (run ? 2 : 0)); }
    walkTo(p, options) { const [x, , z] = point(p), dx = x - this.x, dz = z - this.z, d = Math.hypot(dx, dz); return d > .1 ? this.walk(dx / d, dz / d, options) : this.walk(0, 0); }
    scale(s) { return this._s(SET.scale, s); }
    show(on = true) { return this._s(SET.visible, on ? 1 : 0); }
    glow(v) { return this._s(SET.glow, v); }
    flash(v = 1, seconds = .12) { this.glow(v); AIVERSE.game.after(seconds, () => this.glow(0)); return this; }
    spin(x, y, z) { return this._s(SET.spin, x, y, z); }
    color(c, part = -1) { return this._s(SET.color, colour(c), 0, 0, part); }
    light(power, radius = 0) { return this._s(SET.light, power, radius); }
    distance(p) { const [x, y, z] = point(p, this.y); return Math.hypot(x - this.x, y - this.y, z - this.z); }
    remove() { if (!this.alive) return; this._last = this.place; delete things[this.id]; tags.get(this.tag)?.delete(this); M._aiv_remove(this.id); }
  }

  const fx = { // one emitter each; "tint" multiplies the colours
    explosion: { emitters: [
      { texture: "builtin:soft", blend: "additive", burst: 18, duration: .1, life: [.25, .5], speed: [1, 5], size: [.8, 1.6], shape: "sphere", radius: .3, spread: 180, drag: 3, sizeOverLife: [[0, .5], [1, 1.5]], color: [[0, "#fff2c0ff"], [.3, "#ff9030d0"], [1, "#c0200000"]], light: { color: "#ffb060", radius: 9, intensity: 2, max: 1, ratio: .1 } },
      { texture: "builtin:smoke", burst: 14, duration: .1, life: [.7, 1.4], speed: [.6, 2.4], size: [.7, 1.4], shape: "sphere", radius: .5, spread: 180, drag: 2, gravity: [0, 1.2, 0], spin: [-60, 60], sizeOverLife: [[0, .6], [1, 2]], color: [[0, "#50484000"], [.15, "#504840b0"], [1, "#30303000"]] },
      { texture: "builtin:spark", blend: "additive", align: "velocity", burst: 26, duration: .1, life: [.4, .9], speed: [5, 12], size: [.08, .16], spread: 180, gravity: [0, -12, 0], stretch: .05, color: [[0, "#ffe0a0ff"], [1, "#ff500000"]] }] },
    spark: { emitters: [{ texture: "builtin:spark", blend: "additive", align: "velocity", burst: 14, duration: .1, life: [.2, .5], speed: [3, 8], size: [.06, .12], spread: 80, gravity: [0, -12, 0], stretch: .05, color: [[0, "#ffffffff"], [1, "#ffffff00"]] }] },
    sparkle: { emitters: [{ texture: "builtin:spark", blend: "additive", burst: 16, duration: .1, life: [.4, .8], speed: [1, 3], size: [.12, .3], shape: "sphere", radius: .2, spread: 180, drag: 2, gravity: [0, 1, 0], color: [[0, "#ffffffff"], [1, "#ffffff00"]] }] },
    puff: { emitters: [{ texture: "builtin:smoke", burst: 10, duration: .1, life: [.35, .7], speed: [.6, 2], size: [.25, .5], shape: "disc", radius: .2, spread: 80, drag: 3, sizeOverLife: [[0, .6], [1, 1.8]], color: [[0, "#ffffff90"], [1, "#ffffff00"]] }] },
    confetti: { emitters: [{ texture: "builtin:soft", mesh: undefined, burst: 90, duration: .1, life: [1.4, 2.6], speed: [5, 11], size: [.12, .22], spread: 35, drag: 1.4, gravity: [0, -7, 0], startColor: [[0, "#ff4d6d"], [.25, "#ffd166"], [.5, "#06d6a0"], [.75, "#4cc9f0"], [1, "#b388ff"]], color: [[0, "#ffffffff"], [.8, "#ffffffff"], [1, "#ffffff00"]] }] },
    splash: { emitters: [{ texture: "builtin:soft", burst: 24, duration: .1, life: [.4, .8], speed: [2, 6], size: [.1, .22], spread: 40, gravity: [0, -14, 0], color: [[0, "#d8f2ffd0"], [1, "#d8f2ff00"]] }] },
    fire: { emitters: [
      { texture: "builtin:soft", blend: "additive", rate: 28, duration: 1, loop: true, life: [.4, .8], speed: [.8, 1.8], size: [.35, .6], shape: "disc", radius: .18, spread: 12, sizeOverLife: [[0, 1], [1, .2]], color: [[0, "#ffd070d0"], [.4, "#ff6a18b0"], [1, "#a0100000"]] },
      { texture: "builtin:spark", blend: "additive", rate: 6, duration: 1, loop: true, life: [.6, 1.3], speed: [1, 2.4], size: [.04, .08], shape: "disc", radius: .2, spread: 25, color: [[0, "#ffd080ff"], [1, "#ff400000"]] }] },
    smoke: { emitters: [{ texture: "builtin:smoke", rate: 10, duration: 1, loop: true, life: [1.2, 2.4], speed: [.6, 1.2], size: [.4, .7], spread: 14, spin: [-30, 30], sizeOverLife: [[0, .5], [1, 2.4]], color: [[0, "#90909000"], [.2, "#90909080"], [1, "#90909000"]] }] },
    trail: { emitters: [{ texture: "builtin:soft", blend: "additive", rate: 50, duration: 1, loop: true, life: [.25, .45], speed: [0, .3], size: [.18, .28], spread: 180, sizeOverLife: [[0, 1], [1, 0]], color: [[0, "#ffffffb0"], [1, "#ffffff00"]] }] },
    magic: { emitters: [{ texture: "builtin:spark", blend: "additive", rate: 22, duration: 1, loop: true, life: [.6, 1.2], speed: [.3, .9], size: [.1, .22], shape: "ring", radius: .6, spread: 20, color: [[0, "#ffffff00"], [.2, "#ffffffff"], [1, "#ffffff00"]] }] },
    snow: { emitters: [{ texture: "builtin:soft", rate: 160, duration: 4, loop: true, prewarm: true, life: [5, 7], speed: [.2, .5], size: [.05, .1], shape: "box", box: [36, 1, 36], offset: [0, 10, 0], direction: [0, -1, 0], gravity: [0, -.5, 0], spread: 30, color: [[0, "#ffffff00"], [.1, "#ffffffd0"], [1, "#ffffffc0"]] }] },
  };
  fx.confetti.emitters[0] = Object.fromEntries(Object.entries(fx.confetti.emitters[0]).filter(([, v]) => v !== undefined));

  function style() {
    const s = document.createElement("style");
    s.textContent = `html,body{height:100%;margin:0}body{overflow:hidden;background:#12151a}
#canvas{position:fixed;inset:0;width:100%;height:100%;display:block;touch-action:none;outline:0}
#aiv{position:fixed;inset:0;pointer-events:none;color:#fff;font:600 17px/1.35 system-ui,sans-serif;-webkit-user-select:none;user-select:none;--accent:#ffd166}
#aiv button{font:inherit;color:#14181d;background:var(--accent);border:0;border-radius:14px;padding:12px 26px;min-height:46px;cursor:pointer;pointer-events:auto}
#aiv button:focus-visible{outline:3px solid #fff;outline-offset:3px}
#aiv .hud{position:absolute;display:grid;gap:4px;padding:max(14px,env(safe-area-inset-top)) 16px;text-shadow:0 1px 3px #000a,0 0 12px #0006;font-size:20px;font-variant-numeric:tabular-nums}
#aiv .left{left:0}#aiv .right{right:0;text-align:right}#aiv .middle{left:50%;transform:translateX(-50%);text-align:center}#aiv .cross{left:50%;top:50%;transform:translate(-50%,-50%);padding:0;text-align:center}#aiv .top{top:0}#aiv .bottom{bottom:0}#aiv .right.top{padding-right:68px}
@media(max-width:480px){#aiv .hud{font-size:16px}}
#aiv .note{position:absolute;left:50%;top:22%;transform:translateX(-50%);font-size:26px;text-align:center;text-shadow:0 2px 8px #000b;transition:opacity .3s;width:min(90%,640px)}
#aiv .panel{position:absolute;inset:0;display:grid;place-content:center;justify-items:center;gap:14px;text-align:center;padding:24px;background:#0b0e1280;pointer-events:auto}#aiv [hidden]{display:none}
#aiv .panel h1{font-size:clamp(30px,6vw,52px);line-height:1.05;margin:0;text-wrap:balance}#aiv .panel p{margin:0;max-width:46ch;white-space:pre-line;font-weight:500}
#aiv progress{width:220px;height:8px;accent-color:var(--accent)}
#aiv .small{font-size:14px;opacity:.8}#aiv .mute{position:absolute;right:12px;top:max(10px,env(safe-area-inset-top));width:44px;min-height:44px;padding:0;background:#0b0e1266;color:#fff;border-radius:12px}
#aiv .stick{position:absolute;left:22px;bottom:max(26px,env(safe-area-inset-bottom));width:124px;height:124px;border-radius:50%;background:#ffffff24;border:2px solid #ffffff55;pointer-events:auto;touch-action:none}
#aiv .stick i{position:absolute;left:37px;top:37px;width:46px;height:46px;border-radius:50%;background:#ffffffb0}
#aiv .keys{position:absolute;right:20px;bottom:max(30px,env(safe-area-inset-bottom));display:flex;flex-direction:row-reverse;flex-wrap:wrap-reverse;gap:12px;max-width:190px}
#aiv .keys button{width:84px;height:84px;padding:4px;border-radius:50%;background:#ffffff30;color:#fff;border:2px solid #ffffff66;touch-action:none;font-size:14px;overflow:hidden}#aiv .keys button.on{background:#ffffff80}
#aiv pre{position:absolute;left:12px;right:12px;bottom:12px;margin:0;max-height:45%;overflow:auto;background:#3d0a12f2;color:#ffe3e6;padding:12px 14px;border-radius:12px;font:14px/1.4 ui-monospace,monospace;white-space:pre-wrap;pointer-events:auto;-webkit-user-select:text;user-select:text}`;
    document.head.prepend(s);
  }
  const make = (tag, cls, parent = ui, content = "") => { const e = document.createElement(tag); if (cls) e.className = cls; e.textContent = content; parent.append(e); return e; };
  function report(e) {
    trace.set(null);
    console.error(e); broken = true; running = false; M?._aiv_pause?.(1);
    AIVERSE.errors.push(String(e?.message ?? e));
    if (!ui) return;
    (ui.querySelector("pre") ?? make("pre")).textContent = `${words.error}: ${e?.message ?? e}\n${(e?.stack ?? "").split("\n").slice(1, 4).join("\n")}`;
    if (ui.panel) ui.panel.hidden = true;
  }
  const guard = f => { if (broken) return; try { return f(); } catch (e) { report(e); } };

  function panel({ title = "", text: body = "", button = words.go, onButton }) {
    ui.panel?.remove();
    const p = ui.panel = make("div", "panel");
    if (title) make("h1", "", p, title);
    if (body) make("p", "", p, body);
    const b = make("button", "", p, button);
    b.onclick = () => { p.remove(); ui.panel = null; M.canvas.focus(); onButton?.(); };
    b.focus({ preventScroll: true });
    return p;
  }
  function touchControls() {
    ui.stick?.remove(); ui.keys?.remove();
    if (!matchMedia("(pointer: coarse)").matches && !navigator.webdriver?.touch) return;
    if (spec.stick !== false) {
      const s = ui.stick = make("div", "stick"), knob = make("i", "", s);
      const move = e => { const r = s.getBoundingClientRect(); let x = (e.clientX - r.left - 62) / 48, y = (e.clientY - r.top - 62) / 48; const n = Math.max(1, Math.hypot(x, y)); x /= n; y /= n; knob.style.transform = `translate(${x * 40}px,${y * 40}px)`; M._aiv_touch(100, x); M._aiv_touch(101, -y); };
      const end = () => { knob.style.transform = ""; M._aiv_touch(100, 0); M._aiv_touch(101, 0); };
      s.onpointerdown = e => { s.setPointerCapture(e.pointerId); move(e); }; s.onpointermove = e => s.hasPointerCapture(e.pointerId) && move(e); s.onpointerup = s.onpointercancel = end;
    }
    ui.keys = make("div", "keys");
    names.forEach((name, i) => {
      const a = spec.actions[name], label = Array.isArray(a) ? name : a.touch;
      if (label === false) return;
      const b = make("button", "", ui.keys, label ?? name), set = v => { b.classList.toggle("on", !!v); M._aiv_touch(200 + i, v); };
      b.onpointerdown = e => { b.setPointerCapture(e.pointerId); set(1); }; b.onpointerup = b.onpointercancel = () => set(0); b.oncontextmenu = e => e.preventDefault();
    });
  }

  const g = {
    get time() { return time; }, get ticks() { return ticks; }, dt: 1 / 60, get running() { return running; }, get touch() { return matchMedia("(pointer: coarse)").matches; },
    random(a = 1, b) { random = Math.imul(random ^ random >>> 15, 0x2c1b3c6d) + 0x9e3779b9 | 0; let t = Math.imul(random ^ random >>> 12, 0x297a2d39); t = (t ^ t >>> 15) >>> 0; const v = t / 4294967296; return b === undefined ? v * a : a + v * (b - a); },
    choose(list) { return list[Math.floor(g.random() * list.length)]; },
    spawn(s) {
      check(s, SPAWN, "spawn");
      if (s.shape && !SHAPES.includes(s.shape)) fail(`spawn: unknown shape "${s.shape}". Shapes: ${SHAPES.join(", ")}`);
      if (s.body && !BODIES.includes(s.body)) fail(`spawn: unknown body "${s.body}". Bodies: ${BODIES.join(", ")}`);
      const o = { ...s, at: finite(point(s.at ?? [0, 0, 0]), "spawn at") };
      for (const k of ["tag", "data", "onTouch", "onLeave", "onHit", "onFade"]) delete o[k];
      const paint = p => { if (p.color !== undefined) p.color = colour(p.color); return p; };
      paint(o);
      for (const k of ["size", "bodySize"]) if (typeof o[k] === "number") o[k] = [o[k], o[k], o[k]];
      if (o.parts) o.parts = o.parts.map(p => { check(p, PART, "part"); if (p.shape && !SHAPES.slice(0, 9).includes(p.shape)) fail(`part: unknown shape "${p.shape}"`); p = paint({ ...p }); if (typeof p.size === "number") p.size = [p.size, p.size, p.size]; return p; });
      if (o.light) o.light = paint({ ...o.light });
      if (o.plant !== undefined) { const i = plants.indexOf(o.plant); if (i < 0) fail(`spawn: unknown plant "${o.plant}". Plants: ${plants.join(", ")}`); o.plant = i; }
      if (o.rock !== undefined) o.rock = Math.max(0, ROCKS.indexOf(o.rock));
      if (o.owner) o.owner = o.owner.id;
      const id = json(o, p => M._aiv_spawn(p));
      if (!id) fail("spawn: more than 8192 things at once");
      const t = things[id] = new Thing(id, s);
      if (s.tag) { if (!tags.has(s.tag)) tags.set(s.tag, new Set()); tags.get(s.tag).add(t); }
      return t;
    },
    all(tag) { return [...tags.get(tag) ?? []]; },
    count(tag) { return tags.get(tag)?.size ?? 0; },
    near(tag, p, radius = 1e9) { let best = null, d = radius; for (const t of tags.get(tag) ?? []) { const v = t.distance(p); if (v < d) { d = v; best = t; } } return best; },
    input: {
      get x() { return M.HEAPF32[info]; }, get z() { return M.HEAPF32[info + 1]; }, get right() { return M.HEAPF32[info + 2]; }, get ahead() { return M.HEAPF32[info + 3]; },
      _a(n, bit) { const i = names.indexOf(n); if (i < 0) fail(`input: unknown action "${n}". Actions: ${names.join(", ")}`); return (M._aiv_action(i) & bit) > 0; },
      held(n) { return this._a(n, 1); }, pressed(n) { return this._a(n, 2); }, released(n) { return this._a(n, 4); },
    },
    ray(from, way, ignore) {
      const p = M._aiv_ray(...finite(point(from), "ray"), ...finite(point(way), "ray"), ignore?.id ?? 0) / 4, h = M.HEAPF32;
      return h[p] < 0 ? null : { thing: things[h[p]] ?? null, x: h[p + 1], y: h[p + 2], z: h[p + 3], normal: [h[p + 4], h[p + 5], h[p + 6]], distance: h[p + 7] };
    },
    get eye() { const h = M.HEAPF32; return { x: h[info + 4], y: h[info + 5], z: h[info + 6] }; },
    get look() { const h = M.HEAPF32; return { x: h[info + 7], y: h[info + 8], z: h[info + 9] }; },
    get cameraYaw() { return M.HEAPF32[info + 10]; },
    pick(ignore) { const l = g.look; return g.ray(g.eye, [l.x * 500, l.y * 500, l.z * 500], ignore); },
    pointer(y = 0) { const e = g.eye, l = g.look, t = l.y < -.001 ? (y - e.y) / l.y : 0; return t > 0 ? { x: e.x + l.x * t, y, z: e.z + l.z * t } : null; },
    camera(c) {
      check(c, CAMERA, "camera"); const v = g._view = { height: 1, lag: .12, fov: 45, min: 2, max: 60, turn: true, behind: false, first: false, ...g._view, ...c };
      const at = point(v.at ?? [0, 0, 0]);
      M._aiv_view(v.follow?.id ?? 0, ...finite(at, "camera at"), c.distance ?? -1, c.yaw ?? -1e6, c.pitch ?? -1e6, v.height, v.lag, v.fov, v.min, v.max, (v.turn ? 1 : 0) | (v.behind ? 2 : 0) | (v.first ? 4 : 0) | (c.snap ? 8 : 0));
    },
    shake(v = .5) { M._aiv_shake(v); },
    sky(s) { json(sky(s), p => M._aiv_sky(p)); },
    effect(name, at, { scale = 1, color = "#ffffff" } = {}) {
      if (!(name in effects)) { if (!fx[name]) fail(`effect: unknown "${name}". Effects: ${Object.keys(fx).join(", ")}`); effects[name] = text(name, n => json(fx[name], p => M._aiv_effect(n, p))); }
      if (effects[name] < 0) fail(`effect: "${name}" is not valid, see the console`);
      const id = M._aiv_play_effect(effects[name], ...finite(point(at), "effect at"), scale, colour(color));
      return { move(p) { M._aiv_move_effect(id, ...point(p)); }, stop() { M._aiv_stop_effect(id); } };
    },
    defineEffect(name, def) { fx[name] = def; delete effects[name]; },
    sound(name, { at, volume = 1, pitch = 1, loop } = {}) {
      if (!(name in sounds)) fail(`sound: "${name}" is not in "sounds" of the game`);
      const p = at ? point(at) : [0, 0, 0]; let id = 0;
      heard(() => id = text(name, n => M._aiv_sound(n, volume, pitch, at ? 1 : 0, ...p, loop === undefined ? -1 : loop ? 1 : 0)));
      return { set(v, k = 1) { heard(() => M._aiv_sound_set(id, v, k)); }, stop() { heard(() => M._aiv_sound_stop(id)); } };
    },
    music(name = "main", volume = .6) { heard(() => text(name || "", n => M._aiv_music(n, volume))); },
    hud(id, content, place = "top left") {
      let box = [...ui.querySelectorAll(".hud")].find(b => b.dataset.place === place);
      if (!box) { box = make("div", "hud " + (place === "center" ? "cross" : place.replace("center", "middle"))); box.dataset.place = place; }
      let e = ui.lines.get(id); if (!e) ui.lines.set(id, e = make("div", "", box)); if (e.parentNode !== box) box.append(e);
      if (e.textContent !== String(content)) e.textContent = content;
    },
    note(content, seconds = 2) { ui.note ??= make("div", "note"); ui.note.textContent = content; ui.note.style.opacity = 1; ui.noteEnd = time + seconds; },
    after(seconds, f) { const t = { at: time + seconds, f }; timers.push(t); return () => { t.f = null; }; },
    every(seconds, f) { const t = { at: time + seconds, f, every: seconds }; timers.push(t); return () => { t.f = null; }; },
    pause(on = true) { if (broken) return; running = !on; M._aiv_pause(on ? 1 : 0); },
    screen(o) { g.pause(); panel({ ...o, onButton: () => { g.pause(false); guard(() => o.onButton?.()); } }); },
    over(o) { if (!playing) return; playing = false; const { delay = 0, ...rest } = o; const show = () => { g.pause(); panel({ button: spec.texts?.again ?? words.again, ...rest, onButton: () => { guard(() => o.onButton?.()); begin(); } }); }; delay ? g.after(delay, show) : show(); },
    get playing() { return playing; },
    restart() { begin(); },
    load(key, def) { try { return JSON.parse(localStorage.getItem("aiverse." + key)) ?? def; } catch { return def; } },
    save(key, value) { try { localStorage.setItem("aiverse." + key, JSON.stringify(value)); } catch { /* the page keeps nothing here */ } },
  };
  function sky(s = {}) {
    check(s, "sun side night horizon top sunColor power ambient fog".split(" "), "sky");
    s = { ...s }; for (const k of ["horizon", "top", "sunColor"]) if (s[k] !== undefined) s[k] = colour(s[k]); return s;
  }
  function ground(s) {
    if (s === undefined) s = {}; if (typeof s === "string") s = { type: s }; if (s === null || s === false) s = { type: "none" };
    check(s, "type size hills color preset tall wind".split(" "), "ground");
    const types = "grass sand snow dirt stone floor none".split(" "); if (s.type && !types.includes(s.type)) fail(`ground: unknown type "${s.type}". Types: ${types.join(", ")}`);
    s = { ...s }; if (s.color !== undefined) s.color = colour(s.color); return s;
  }
  function begin() {
    broken = false; ui.querySelector("pre")?.remove();
    guard(() => {
      if (later) later = []; things = []; tags = new Map(); timers = []; time = 0; ticks = 0; random = 20261; g._view = {};
      ui.lines.forEach(e => e.remove()); ui.lines.clear(); if (ui.note) ui.note.style.opacity = 0;
      const actions = {}; names = Object.keys(spec.actions ?? {});
      names.forEach((n, i) => { const a = spec.actions[n]; actions[n] = [...(Array.isArray(a) ? a : a.keys ?? []), "Touch" + i]; });
      json({ gravity: spec.gravity ?? 20, shadows: spec.shadows ?? 26, ground: ground(spec.ground), sky: sky(spec.sky), actions }, p => M._aiv_begin(p));
      state = M._aiv_state() / 4; info = M._aiv_frame() / 4;
      g.camera({ distance: 14, yaw: 0, pitch: 35, snap: true, ...spec.camera });
      spec.start?.(g);
      playing = true; running = true;
      if (spec.music) g.music("main", spec.musicVolume ?? .5);
    });
    if (broken) M._aiv_pause(1);
  }
  const hooks = {
    tick() {
      guard(() => {
        time += 1 / 60; ++ticks;
        for (const t of [...timers]) if (t.f && time >= t.at - 1e-6) { const f = t.f; if (t.every) t.at += t.every; else t.f = null; f(); if (!running) break; }
        timers = timers.filter(t => t.f);
        if (running) spec.tick?.(g);
      });
    },
    after(p, n) {
      guard(() => {
        const list = M.HEAPF32.slice(p / 4, p / 4 + n * 8);
        for (let i = 0; i < n; ++i) {
          const [kind, ia, ib, speed, x, y, z] = list.subarray(i * 8, i * 8 + 7), a = things[ia] ?? null, b = things[ib] ?? null, hit = { speed, x, y, z };
          if (kind === 1) { if (b || !ib) a?.onTouch?.(b, hit); if ((a || !ia) && (!b || b.alive)) b?.onTouch?.(a && a.alive ? a : null, hit); }
          else if (kind === 2) { a?.onLeave?.(b); b?.onLeave?.(a); }
          else if (kind === 3) { if (a) { if (a.onHit) a.onHit(b, hit); a.remove(); } }
          else if (a) { a.onFade?.(); a.remove(); }
        }
      });
    },
    frame(dt) { if (ui.note && time > ui.noteEnd) ui.note.style.opacity = 0; if (!broken) spec.frame?.(g, dt); },
  };

  const shown = hooks.frame;

  async function engine(progress) {
    // The engine is a string next to this code: a page may load scripts from a CDN, but not fetch files from it.
    const packed = AIVERSE.wasm; AIVERSE.wasm = null;
    const size = packed.length, bytes = new Uint8Array(size / 4 * 3 - (packed.endsWith("==") ? 2 : packed.endsWith("=") ? 1 : 0)), step = 1 << 20;
    for (let i = 0; i < size; i += step) {
      const s = atob(packed.slice(i, i + step)), at = i / 4 * 3;
      for (let k = 0; k < s.length; ++k) bytes[at + k] = s.charCodeAt(k);
      if (i % (4 * step) === 0) { progress(.6 * i / size); await new Promise(r => setTimeout(r)); }
    }
    progress(.65);
    return new Uint8Array(await new Response(new Blob([bytes]).stream().pipeThrough(new DecompressionStream("gzip"))).arrayBuffer());
  }

  const helpText = game => g.touch && game.touchHelp || game.help || "";
  let later = null, tune; // the calls for sounds that are not composed yet
  const heard = f => { if (later) later.push(f); else f(); };

  async function play(game) {
    if (spec) fail("AIVERSE.play is called once. Use game.restart() to begin again");
    spec = game;
    if (game.title) document.title ||= game.title;
    style();
    const canvas = document.getElementById("canvas") ?? document.body.appendChild(Object.assign(document.createElement("canvas"), { id: "canvas" }));
    canvas.tabIndex = 0; canvas.oncontextmenu = e => e.preventDefault();
    ui = make("div", "", document.body); ui.id = "aiv"; ui.lines = new Map();
    // A key pressed on a button of the page belongs to that button.
    canvas.addEventListener("webglcontextlost", () => report(Error(words.lost)));
    const broke = trace.get(); trace.set("engine"); addEventListener("pagehide", () => trace.set(null));
    for (const type of ["keydown", "keyup"]) window.addEventListener(type, e => { if (e.target.closest?.("button,input,textarea,select,a")) e.stopImmediatePropagation(); }, true);
    const wait = ui.panel = make("div", "panel"); if (game.title) make("h1", "", wait, game.title); if (game.help && !game.autostart) make("p", "", wait, helpText(game)); make("p", "small", wait, words.load); if (broke) make("p", "small", wait, words.broke.replace("%", broke)); const bar = make("progress", "", wait); bar.max = 1; bar.value = 0;
    try {
      for (const [k, v] of Object.entries(game)) if (typeof v !== "function") check({ [k]: v }, GAME, "play"); // functions of the game itself may have any name
      if (!document.createElement("canvas").getContext("webgl2")) fail(words.gl);
      const wasmBinary = await engine(v => bar.value = v); bar.value = .75;
      let ready; const up = new Promise(r => ready = r);
      M = { canvas, wasmBinary, ...hooks, engineReady: ready, print: console.log, printErr: console.warn, onAbort: e => report(Error("the engine stopped: " + e)) };
      M = await AiverseEngine(M); await up; bar.value = .8; if (broke) M._aiv_spare(); 
      const gl = canvas.getContext("webgl2"), chip = gl.getExtension("WEBGL_debug_renderer_info");
      if (chip && /swiftshader|llvmpipe|software/i.test(gl.getParameter(chip.UNMASKED_RENDERER_WEBGL))) M._aiv_software();
      plants = M.UTF8ToString(M._aiv_plants()).split(",");
      sounds = game.sounds ?? {};
      if (game.music || game.sounds) {
        const wrap = v => typeof v === "string" ? { generate: v } : v, bank = { sounds: {}, music: {} };
        for (const [k, v] of Object.entries(sounds)) bank.sounds[k] = wrap(v);
        for (const [k, v] of Object.entries(typeof game.music === "string" ? { main: game.music } : game.music ?? {})) bank.music[k] = wrap(v);
        // The engine composes the sounds: it does so behind the first screen, and what the game asks for before that waits.
        later = []; tune = () => { trace.set("sound"); json(bank, p => M._aiv_sounds(p)); const all = later; later = null; for (const f of all) f(); trace.set("game"); };
        if (game.autostart) { await new Promise(r => setTimeout(r)); tune(); }
      }
    } catch (e) { wait.remove(); report(e); return; }
    if (game.sounds || game.music) { const b = make("button", "mute", ui, "♪"); b.title = b.ariaLabel = words.mute; b.onclick = () => { muted = !muted; b.style.opacity = muted ? .4 : 1; M._aiv_mute(muted ? 1 : 0); canvas.focus(); }; }
    // The scene stands behind the first screen, so the player sees the game at once.
    const first = window.stageReady; window.stageReady = () => first?.();
    trace.set("scene"); begin(); if (broken) { wait.remove(); trace.set(null); return; }
    g.pause(); ui.panel = null;
    // The shaders compile side by side in the background; the driver answers "not yet" for each one that a frame wants.
    const gl = canvas.getContext("webgl2"), ask = gl.getProgramParameter; let building = 0;
    gl.getProgramParameter = (p, what) => { const v = ask.call(gl, p, what); if (what === 0x91B1 && !v) ++building; return v; };
    // The first screen comes as soon as there is a picture. The other plants grow behind it, and a player who is faster than they are waits for them.
    let whole = false, start = null; // start: the player has pressed the button already
    const go = () => { g.pause(false); if (spec.camera?.first || g._view.first) lock(); };
    const loading = share => { const p = make("div", "panel"), b = make("progress", "", p); if (game.title) make("h1", "", p, game.title).after(b); make("p", "small", p, words.load); b.max = 1; b.value = share; return ui.panel = p; };
    const firstScreen = () => { wait.remove(); panel({ title: game.title, text: helpText(game) + (broke ? "\n\n" + words.broke.replace("%", broke) : ""), button: game.texts?.play ?? words.play, onButton: () => { if (whole) go(); else { start = go; loading(0); } } }); };
    const fill = (bar, share) => { if (bar) bar.value = Math.max(bar.value, Math.min(share, .97)); };
    await new Promise(done => {
      let frames = 0, calm = 0, still = 0, shaders = 1, most = 1, open = game.autostart;
      M.frame = () => { // comes before the drawing of its frame: the counts are of the frame before
        if (!frames++) return;
        const plants = M._aiv_waiting(), busy = building; building = 0; shaders = Math.max(shaders, busy); most = Math.max(most, plants);
        trace.set(`plants ${plants}, shaders ${busy}`);
        if (open) fill(ui.querySelector(".panel progress"), 1 - (plants + busy) / (most + shaders)); else fill(bar, .8 + .2 * (1 - busy / shaders));
        still = busy ? 0 : still + 1; calm = plants + busy ? 0 : calm + 1;
        if (!open && still) { open = true; firstScreen(); AIVERSE.opened = performance.now(); document.body.dataset.open = "true"; }
        if (calm > 1) { M.frame = shown; done(); }
      };
    });
    delete gl.getProgramParameter; M._aiv_ready(); whole = true; touchControls();
    trace.set("game"); if (later) { if (start) tune(); else setTimeout(() => { if (later) tune(); }, 100); } setTimeout(() => trace.set(null), 20000); // it stands: later the page may go away as it likes
    if (game.autostart) { wait.remove(); g.pause(false); } else if (start) { ui.panel?.remove(); ui.panel = null; canvas.focus(); start(); }
    canvas.addEventListener("click", () => { if (g._view.first && running) lock(); });
    document.addEventListener("visibilitychange", () => { if (document.hidden && running && !broken) { g.screen({ title: words.pause }); } });
    document.body.dataset.ready = "true";
  }
  const lock = () => { try { Promise.resolve(M.canvas.requestPointerLock()).catch(() => {}); } catch { /* dragging turns the view then */ } };
  return { play, game: g, errors: [], wasm: null, version: "@VERSION@" };
})();
