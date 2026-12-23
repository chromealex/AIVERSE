"use strict";
// node apps/artifact/check.cjs URL FRAMES_DIR   (URL of the built folder, ending in a slash). A software GPU works, slowly.
// Opens the sample games, plays them by keys and by the pointer, and checks the world through AIVERSE.game.
const { chromium } = require("playwright");
const [, , url, frames, only] = process.argv;
const need = (ok, what) => { if (!ok) throw Error(what); console.log("ok", what); };
(async () => {
  const browser = await chromium.launch({ args: ["--use-angle=swiftshader", "--enable-unsafe-swiftshader", "--ignore-gpu-blocklist"] });
  async function open(name, options = {}, state = "ready") { // "open": the first screen stands, "ready": and all is loaded
    const page = await browser.newPage({ viewport: { width: 960, height: 600 }, ...options }), errors = [];
    page.setDefaultTimeout(240000);
    // The software GPU builds shaders at once. A real browser says "not yet" for a while: pretend that, so the first screen has to wait for the picture.
    await page.addInitScript(() => {
      const P = WebGL2RenderingContext.prototype, NAME = "KHR_parallel_shader_compile", DONE = 0x91B1, linked = new WeakMap(), { linkProgram, getSupportedExtensions, getExtension, getProgramParameter } = P;
      P.linkProgram = function (p) { linked.set(p, performance.now()); return linkProgram.call(this, p); };
      P.getSupportedExtensions = function () { return [...new Set([...getSupportedExtensions.call(this) ?? [], NAME])]; };
      P.getExtension = function (n) { return n === NAME ? { COMPLETION_STATUS_KHR: DONE } : getExtension.call(this, n); };
      P.getProgramParameter = function (p, what) { return what === DONE ? performance.now() - linked.get(p) > 600 : getProgramParameter.call(this, p, what); };
    });
    page.on("pageerror", e => errors.push(e.message)); page.on("console", m => { if (["error", "warning"].includes(m.type())) console.log("  ", m.text().slice(0, 300)); });
    page.on("pageerror", e => console.log("  ", e.message)); const t = Date.now(); await page.goto(url + name); await page.waitForFunction(s => document.body?.dataset[s] || globalThis.AIVERSE?.errors.length, state);
    if (await page.evaluate(() => AIVERSE.errors.length)) throw Error(name + ": " + await page.evaluate(() => AIVERSE.errors.join("; ")));
    const opened = await page.evaluate(() => AIVERSE.opened | 0); console.log(name, opened, "ms to the first screen,", Date.now() - t, "ms to", state);
    // Ticks of the world, whatever the frame rate is.
    page.ticks = n => page.evaluate(n => new Promise(r => { const end = AIVERSE.game.ticks + n, f = () => AIVERSE.game.ticks >= end || !AIVERSE.game.running ? r() : requestAnimationFrame(f); f(); }), n);
    page.shot = s => page.screenshot({ path: `${frames}/${s}.png` });
    page.done = async () => { need(!errors.length && !(await page.evaluate(() => AIVERSE.errors.length)), name + " without errors " + errors.join("; ")); await page.close(); };
    return page;
  }
  const tests = {
    async grove() {
      const page = await open("grove.html"); await page.shot("grove-start");
      await page.click("#aiv .panel button"); await page.ticks(30);
      const before = await page.evaluate(() => { const h = AIVERSE.game.all("hero")[0]; return { x: h.x, y: h.y, z: h.z, grounded: h.grounded, gems: AIVERSE.game.count("gem") }; });
      need(before.grounded && Math.abs(before.y) < .05, "the hero stands on the ground");
      await page.keyboard.down("KeyW"); await page.ticks(40); await page.shot("grove-run"); await page.keyboard.up("KeyW");
      const after = await page.evaluate(() => { const h = AIVERSE.game.all("hero")[0]; return { x: h.x, z: h.z }; });
      need(Math.hypot(after.x - before.x, after.z - before.z) > 2, "W moves the hero");
      need(after.z < before.z, "away from the camera");
      await page.keyboard.press("Space"); await page.ticks(8);
      need(await page.evaluate(() => AIVERSE.game.all("hero")[0].y > .3), "Space jumps");
      await page.evaluate(() => { const g = AIVERSE.game, h = g.all("hero")[0], s = g.all("gem").find(s => s.y < 1.2); h.teleport(s.x, 0, s.z); }); await page.ticks(6);
      need(await page.evaluate(n => AIVERSE.game.count("gem") === n - 1, before.gems), "a touched crystal is taken");
      const shot = await page.evaluate(() => { const g = AIVERSE.game, h = g.all("hero")[0], s = g.all("slime")[0]; h.teleport(-2, 0, 9); s.teleport(-2, 0, 14); s.data.hp = 1; return g.count("slime"); });
      await page.ticks(3); await page.keyboard.press("KeyF"); await page.ticks(8); await page.shot("grove-shot"); await page.ticks(20);
      need(await page.evaluate(n => AIVERSE.game.count("slime") < n, shot), "a shot removes a slime");
      await page.done();
    },
    async tower() {
      const page = await open("tower.html", {}, "open"); await page.click("#aiv .panel button"); // before all the trees are there
      await page.waitForFunction(() => AIVERSE.game.running); need(await page.evaluate(() => !document.querySelector("#aiv .panel")), "an early press starts the game when it is whole"); await page.ticks(60);
      need(await page.evaluate(() => AIVERSE.game.all().length === 0 && document.querySelector("#aiv").textContent.includes("Gold left 3")), "the towers stand");
      await page.shot("tower-start"); await page.mouse.click(480, 330); await page.ticks(45); await page.shot("tower-hit"); await page.ticks(120); await page.shot("tower-after");
      need(await page.evaluate(() => document.querySelector("#aiv").textContent.includes("Balls 9")), "a click throws a ball");
      await page.done();
    },
    async night() {
      const page = await open("night.html"); await page.click("#aiv .panel button"); await page.ticks(125); await page.mouse.move(520, 300); await page.mouse.move(500, 300); await page.ticks(2);
      need(await page.evaluate(() => Math.abs(AIVERSE.game.look.y) < .5 && Math.abs(AIVERSE.game.look.x) < .5), "a caught mouse does not throw the view aside"); await page.shot("night");
      await page.evaluate(() => { const g = AIVERSE.game, l = g.look, m = g.all("me")[0]; g.all("ghost")[0].teleport(m.x + l.x * 2, 0, m.z + l.z * 2); });
      await page.keyboard.down("KeyF"); await page.ticks(20); await page.keyboard.up("KeyF");
      need(await page.evaluate(() => document.querySelector("#aiv").textContent.includes("Развеяно 1")), "a shot from the eyes hits a ghost");
      await page.done();
    },
    async phone() {
      const page = await open("grove.html", { viewport: { width: 390, height: 780 }, hasTouch: true, isMobile: true }); await page.shot("phone-start");
      await page.tap("#aiv .panel button"); await page.ticks(30); need(await page.isVisible(".stick"), "a phone gets a stick"); await page.shot("phone-play");
      await page.done();
    },
  };
  try { for (const [name, test] of Object.entries(tests)) if (!only || only.split(",").includes(name)) await test(); console.log("PASS"); }
  finally { await browser.close(); }
})().catch(e => { console.error("FAIL", e.message); process.exitCode = 1; });
