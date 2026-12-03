const { webkit, chromium } = require("playwright");
const assert = require("node:assert/strict");

async function check(engine, url) {
    const browser = await engine.launch(engine === chromium ? { channel: "chrome" } : {});
    try {
        const page = await browser.newPage({
            viewport: { width: 2018, height: 1236 }, deviceScaleFactor: 2,
        });
        const errors = [];
        page.on("pageerror", error => errors.push(error.message));
        page.on("console", message => {
            if (/context lost|INVALID_OPERATION|context unavailable/i.test(message.text()))
                errors.push(message.text().slice(0, 240));
        });
        for (const pass of ["cold", "repeat"]) {
            const start = Date.now();
            const [event] = await Promise.all([
                page.waitForEvent("console", {
                    predicate: m => /first interactive walk frame|context lost/i.test(m.text()),
                    timeout: 330000,
                }),
                page.goto(url, { waitUntil: "domcontentloaded", timeout: 120000 }),
            ]);
            assert.match(event.text(), /first interactive walk frame/);
            const elapsed = Date.now() - start;
            await page.mouse.click(350, 230);
            await page.keyboard.press("2");
            await page.waitForTimeout(3000);
            const [healthy, width, height] = await page.evaluate(() => {
                const canvas = document.querySelector("#canvas");
                const gl = canvas.getContext("webgl2");
                return [crossOriginIsolated && gl && !gl.isContextLost(),
                        canvas.width, canvas.height];
            });
            assert.deepEqual(errors, []);
            assert.ok(healthy && width > 0 && height > 0 && width * height <= 1440000);
            console.log(engine.name(), pass, elapsed, "ms", width, height);
        }
    } finally {
        await browser.close();
    }
}

const url = process.argv[2];
assert.match(url || "", /^https?:\/\//);
Promise.all([webkit, chromium].map(engine => check(engine, url))).catch(error => {
    console.error(error);
    process.exitCode = 1;
});
