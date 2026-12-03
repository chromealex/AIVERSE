// Load the Emscripten data archive in independently cacheable pieces.
(async () => {
    try {
        if (!crossOriginIsolated) {
            if (!navigator.serviceWorker || sessionStorage.getItem("museum-isolation-retry"))
                throw Error("The museum needs cross-origin isolation. Serve it over HTTPS with COOP and COEP.");
            await navigator.serviceWorker.register("isolation.js");
            await navigator.serviceWorker.ready;
            sessionStorage.setItem("museum-isolation-retry", "1");
            location.reload();
            return;
        }
        sessionStorage.removeItem("museum-isolation-retry");
        const response = await fetch("startup.json", {cache: "no-cache"});
        if (!response.ok) throw Error("Could not load the museum manifest.");
        const {size, parts} = await response.json();
        let data = new Uint8Array(size);
        let queued = 0, loaded = 0;
        async function worker() {
            while (queued < parts.length) {
                const {path, offset, length, integrity} = parts[queued++];
                const r = await fetch(path, {cache: "force-cache", integrity});
                if (!r.ok) throw Error("Could not download " + path);
                const bytes = new Uint8Array(await new Response(r.body.pipeThrough(new DecompressionStream("gzip"))).arrayBuffer());
                if (bytes.length !== length) throw Error("Incomplete museum download.");
                data.set(bytes, offset);
                loaded += length;
                Module.setStatus("Loading museum (" + loaded + "/" + size + ")");
            }
        }
        await Promise.all(Array.from({length: Math.min(4, parts.length)}, worker));
        Module.getPreloadedPackage = (_, expected) => {
            if (!data || expected !== data.length) throw Error("Museum archive size mismatch.");
            const buffer = data.buffer;
            data = null;
            return buffer;
        };
        const script = document.createElement("script");
        script.src = "index.js";
        script.onerror = () => Module.setStatus("Could not load the museum runtime.");
        document.body.append(script);
    } catch (error) {
        Module.setStatus(error.message);
    }
})();
