// Made by tools/fledge/generate.py from engine/platform/web/fledge. Do not edit.
// JavaScript that the C next to this file calls: a library for Emscripten, made by `fledge build --target
// wasm32-emscripten` (spec/interop.md). Give it to emcc when it links: --js-library THIS.js
addToLibrary({
	$nemi_web_fdg_js__deps: ["nemi_web_fdg_js_scratch", "nemi_web_fdg_js_str", "nemi_web_fdg_js_arr", "nemi_web_fdg_js_flush", "nemi_web_fdg_js_enter", "nemi_web_fdg_js_leave"],
	$nemi_web_fdg_js: "{}",
	// set when the program starts: the objects that C has handles of, and the functions it calls with them
	$nemi_web_fdg_js__postset: () => `nemi_web_fdg_js = (${nemi_web_fdg_js_make})();`,
	nemi_web_fdg_js_release__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_js_release: p => nemi_web_fdg_js.release(p),
	nemi_web_fdg_js_keep__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_js_keep: p => nemi_web_fdg_js.keep(p),
	nemi_web_fdg_js_memory__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_js_memory: (p, n) => nemi_web_fdg_js.memory(p, n),
	nemi_web_fdg_fdg_js_global__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_global: (a0, n0) => nemi_web_fdg_js.fdg_js_global(a0, n0),
	nemi_web_fdg_fdg_js_get__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_get: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_get(a0, a1, n1),
	nemi_web_fdg_fdg_js_get_num__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_get_num: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_get_num(a0, a1, n1),
	nemi_web_fdg_fdg_js_get_str__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_get_str: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_get_str(a0, a1, n1),
	nemi_web_fdg_fdg_js_get_bool__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_get_bool: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_get_bool(a0, a1, n1),
	nemi_web_fdg_fdg_js_set__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_set: (a0, a1, n1, a2) => nemi_web_fdg_js.fdg_js_set(a0, a1, n1, a2),
	nemi_web_fdg_fdg_js_set_num__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_set_num: (a0, a1, n1, a2) => nemi_web_fdg_js.fdg_js_set_num(a0, a1, n1, a2),
	nemi_web_fdg_fdg_js_set_str__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_set_str: (a0, a1, n1, a2, n2) => nemi_web_fdg_js.fdg_js_set_str(a0, a1, n1, a2, n2),
	nemi_web_fdg_fdg_js_set_bool__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_set_bool: (a0, a1, n1, a2) => nemi_web_fdg_js.fdg_js_set_bool(a0, a1, n1, a2),
	nemi_web_fdg_fdg_js_call__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_call: (a0, a1, n1, a2, n2) => nemi_web_fdg_js.fdg_js_call(a0, a1, n1, a2, n2),
	nemi_web_fdg_fdg_js_new__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_new: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_new(a0, a1, n1),
	nemi_web_fdg_fdg_js_apply__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_apply: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_apply(a0, a1, n1),
	nemi_web_fdg_fdg_js_num__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_num: (a0) => nemi_web_fdg_js.fdg_js_num(a0),
	nemi_web_fdg_fdg_js_str__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_str: (a0, n0) => nemi_web_fdg_js.fdg_js_str(a0, n0),
	nemi_web_fdg_fdg_js_bool__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_bool: (a0) => nemi_web_fdg_js.fdg_js_bool(a0),
	nemi_web_fdg_fdg_js_to_num__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_to_num: (a0) => nemi_web_fdg_js.fdg_js_to_num(a0),
	nemi_web_fdg_fdg_js_to_str__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_to_str: (a0) => nemi_web_fdg_js.fdg_js_to_str(a0),
	nemi_web_fdg_fdg_js_to_bool__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_to_bool: (a0) => nemi_web_fdg_js.fdg_js_to_bool(a0),
	nemi_web_fdg_fdg_js_typeof__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_typeof: (a0) => nemi_web_fdg_js.fdg_js_typeof(a0),
	nemi_web_fdg_fdg_js_is__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_is: (a0, a1, n1) => nemi_web_fdg_js.fdg_js_is(a0, a1, n1),
	nemi_web_fdg_fdg_js_length__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_length: (a0) => nemi_web_fdg_js.fdg_js_length(a0),
	nemi_web_fdg_fdg_js_at__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_at: (a0, a1) => nemi_web_fdg_js.fdg_js_at(a0, a1),
	nemi_web_fdg_fdg_js_array__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_array: () => nemi_web_fdg_js.fdg_js_array(),
	nemi_web_fdg_fdg_js_object__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_object: () => nemi_web_fdg_js.fdg_js_object(),
	nemi_web_fdg_fdg_js_list__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_list: (a0, n0) => nemi_web_fdg_js.fdg_js_list(a0, n0),
	nemi_web_fdg_fdg_js_parse__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_parse: (a0, n0) => nemi_web_fdg_js.fdg_js_parse(a0, n0),
	nemi_web_fdg_fdg_js_stringify__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_stringify: (a0) => nemi_web_fdg_js.fdg_js_stringify(a0),
	nemi_web_fdg_fdg_js_callback__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_callback: (a0) => nemi_web_fdg_js.fdg_js_callback(a0),
	nemi_web_fdg_fdg_js_i32s__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_fdg_js_i32s: (a0, n0) => nemi_web_fdg_js.fdg_js_i32s(a0, n0),
	nemi_web_fdg_attempt_call__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_attempt_call: (a0, a1, n1, a2, n2) => nemi_web_fdg_js.attempt_call(a0, a1, n1, a2, n2),
	nemi_web_fdg_attempt_new__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_attempt_new: (a0, a1, n1) => nemi_web_fdg_js.attempt_new(a0, a1, n1),
	nemi_web_fdg_inside__deps: ["$nemi_web_fdg_js"],
	nemi_web_fdg_inside: (a0, n0) => nemi_web_fdg_js.inside(a0, n0),
});

function nemi_web_fdg_js_make() {
	class Exit {} // emcc has its own
	const memory = { get buffer() { return wasmMemory.buffer; } }, enc = new TextEncoder();
	const inst = { exports: {
		fledge_js_scratch: n => _nemi_web_fdg_js_scratch(n),
		fledge_js_str: n => _nemi_web_fdg_js_str(n),
		fledge_js_arr: (n, size) => _nemi_web_fdg_js_arr(n, size),
		fledge_js_flush: () => _nemi_web_fdg_js_flush(),
		fledge_js_enter: () => _nemi_web_fdg_js_enter(),
		fledge_js_leave: () => _nemi_web_fdg_js_leave(),
		get __indirect_function_table() { return wasmTable; },
	} };
	// ---- JavaScript interop (spec/interop.md), pasted into the glue by `fledge build --target wasm32-browser` ----
	// Handles: a `ptr` that JavaScript gives to Fledge is an index into objs; 0 is null and undefined.
	const objs = [undefined], free = [];
	const H = {
		put(o) {
			if (o === undefined || o === null) return 0;
			const i = free.length ? free.pop() : objs.length;
			objs[i] = o;
			return i;
		},
		get: i => objs[i],
		release(i) {
			if (i > 0 && objs[i] !== undefined) {
				objs[i] = undefined;
				free.push(i);
			}
		},
		// the object, and the handle given back
		take(i) {
			const o = objs[i];
			H.release(i);
			return o;
		},
	};
	const dec = new TextDecoder();
	const X = () => inst.exports;
	const VIEW = { i32: Int32Array, u32: Uint32Array, i64: BigInt64Array, u64: BigUint64Array, f64: Float64Array, f32: Float32Array, bool: Uint8Array, i8: Int8Array, u8: Uint8Array, i16: Int16Array, u16: Uint16Array, ptr: Uint32Array };
	const u32 = p => new Uint32Array(memory.buffer, p, 1)[0];
	let all = new Uint8Array(0);
	const F = {
		// all of wasm memory; its buffer is another one after it grew
		bytes: () => all.buffer === memory.buffer ? all : (all = new Uint8Array(memory.buffer)),
		text(p, n) {
			const b = F.bytes();
			p >>>= 0;
			if (n > 24) return dec.decode(b.subarray(p, p + n));
			// names of settings and fields: a decoder takes longer to start than this
			let s = "";
			for (let i = p; i < p + n; i++) {
				if (b[i] > 127) return dec.decode(b.subarray(p, p + n));
				s += String.fromCharCode(b[i]);
			}
			return s;
		},
		// the items of a Fledge array as a typed array over wasm memory, valid until the call returns
		view(t, p, n) {
			const V = VIEW[t];
			if (t === "ptr") return Array.from(new Uint32Array(memory.buffer, p, n), H.get);
			if (p % V.BYTES_PER_ELEMENT) return new V(memory.buffer.slice(p, p + n * V.BYTES_PER_ELEMENT));
			return new V(memory.buffer, p, n);
		},
		// a Fledge str (tn_str: length, then the bytes) and array (tn_arr: length, room, items)
		str(p) {
			const n = u32(p);
			return dec.decode(new Uint8Array(memory.buffer, p + 4, n));
		},
		arr(t, p) {
			const v = new Uint32Array(memory.buffer, p, 3);
			const r = F.view(t, v[2], v[0]);
			return t === "ptr" ? r : r.slice();
		},
		mkstr(s) {
			const b = enc.encode(String(s));
			const p = X().fledge_js_scratch(b.length);
			new Uint8Array(memory.buffer, p, b.length).set(b);
			return X().fledge_js_str(b.length);
		},
		mkarr(t, a) {
			const V = VIEW[t];
			const items = t === "ptr" ? Array.from(a, H.put) : t === "i64" || t === "u64" ? Array.from(a, x => BigInt(x)) : a;
			const p = X().fledge_js_scratch(items.length * V.BYTES_PER_ELEMENT);
			new V(memory.buffer, p, items.length).set(items);
			return X().fledge_js_arr(items.length, V.BYTES_PER_ELEMENT);
		},
		// JavaScript value -> wasm value of a Fledge type; handles made here are listed in tmp
		in(t, v, tmp) {
			switch (t) {
				case "i32": return v | 0;
				case "u32": return v >>> 0;
				case "i8": return v << 24 >> 24;
				case "i16": return v << 16 >> 16;
				case "u8": return v & 255;
				case "u16": return v & 65535;
				case "i64": case "u64": {
					if (typeof v === "bigint") return v;
					// the largest values of the type round up to a number just above it
					const n = BigInt(Math.trunc(Number(v))), top = t === "u64" ? 0xffffffffffffffffn : 0x7fffffffffffffffn;
					return n > top ? top : n;
				}
				case "f64": case "f32": return +v;
				case "bool": return v ? 1 : 0;
				case "ptr": { const h = H.put(v); if (tmp) tmp.push(h); return h; }
				case "str": return F.mkstr(v);
				default: if (t[0] === "[") return F.mkarr(t.slice(1), v);
			}
			throw new TypeError(`fledge: no JavaScript value for ${JSON.stringify(t)}`);
		},
		// wasm value of a Fledge type -> JavaScript value; `own`: a ptr result whose handle JavaScript takes over
		out(t, v, own) {
			switch (t) {
				case "void": return undefined;
				case "u32": return v >>> 0;
				case "i64": return Number(v);
				case "u64": return Number(BigInt.asUintN(64, v));
				case "bool": return v !== 0;
				case "ptr": return own ? H.take(v) : H.get(v);
				case "str": return F.str(v);
				default: if (typeof t === "string" && t[0] === "[") return F.arr(t.slice(1), v);
			}
			return v;
		},
		// calls a Fledge function: handles made for the arguments are let go after it, output is written
		call(fn, ps, r, args, pre) {
			if (dead) throw new Error(`fledge: the program has ended (exit code ${dead.code})`);
			const tmp = [];
			X().fledge_js_enter?.(); // a library
			try {
				const a = ps.map((t, i) => F.in(t, args[i], tmp));
				return F.out(r, fn(...pre, ...a), false);
			} catch (e) {
				if (e instanceof Exit) {
					dead = e;
					throw new Error(`fledge: the program ended with exit code ${e.code}`);
				}
				throw e;
			} finally {
				tmp.forEach(H.release);
				X().fledge_js_flush();
				X().fledge_js_leave?.();
			}
		},
		// a Fledge function value (a pointer to its code and captures) as a JavaScript function, one per value
		fns: new Map(),
		fn(f, ps, r) {
			if (f === 0) return null;
			let g = F.fns.get(f);
			if (!g) {
				g = (...args) => F.call((table ??= X().__indirect_function_table).get(u32(f)), ps, r, args, [f]);
				F.fns.set(f, g);
			}
			return g;
		},
	};
	let dead = null, table = null;
	const builtins = {
		fledge_js_release: p => H.release(p),
		fledge_js_keep: p => H.put(H.get(p)),
		fledge_js_memory: (p, n) => H.put(new Uint8Array(memory.buffer, p >>> 0, n)),
	};
	const j0 = (() => {
		const fdg_js_global = name => globalThis[name];
		const fdg_js_get = (o, k) => o[k];
		const fdg_js_get_num = (o, k) => Number(o[k]);
		const fdg_js_get_str = (o, k) => String(o[k] ?? "");
		const fdg_js_get_bool = (o, k) => !!o[k];
		const fdg_js_set = (o, k, v) => { o[k] = v; };
		const fdg_js_set_num = fdg_js_set;
		const fdg_js_set_str = fdg_js_set;
		const fdg_js_set_bool = fdg_js_set;
		const fdg_js_call = (o, m, a) => o[m](...a);
		const fdg_js_new = (c, a) => new c(...a);
		const fdg_js_apply = (f, a) => f(...a);
		const fdg_js_num = x => x;
		const fdg_js_str = s => s;
		const fdg_js_bool = b => b;
		const fdg_js_to_num = p => Number(p);
		const fdg_js_to_str = p => (p === undefined || p === null ? "" : String(p));
		const fdg_js_to_bool = p => !!p;
		const fdg_js_typeof = p => (p === null ? "null" : typeof p);
		const fdg_js_is = (p, c) => typeof globalThis[c] === "function" && p instanceof globalThis[c];
		const fdg_js_length = p => p?.length ?? 0;
		const fdg_js_at = (p, i) => p[i];
		const fdg_js_array = () => [];
		const fdg_js_object = () => ({});
		const fdg_js_list = a => a;
		const fdg_js_parse = s => JSON.parse(s);
		const fdg_js_stringify = p => JSON.stringify(p) ?? "";
		const fdg_js_callback = f => (...a) => f(a);
		function fdg_js_frames(f) {
			const raf = globalThis.requestAnimationFrame ?? (g => setTimeout(() => g(performance.now()), 16));
			const step = t => { if (f(t)) raf(step); };
			raf(step);
		}
		const fdg_js_i32s = a => a.slice();
		function fdg_js_read(p, into) {
			const n = Math.min(p.length, into.length);
			into.set(p.subarray ? p.subarray(0, n) : Array.from(p).slice(0, n));
			return n;
		}
		return { fdg_js_global, fdg_js_get, fdg_js_get_num, fdg_js_get_str, fdg_js_get_bool, fdg_js_set, fdg_js_set_num, fdg_js_set_str, fdg_js_set_bool, fdg_js_call, fdg_js_new, fdg_js_apply, fdg_js_num, fdg_js_str, fdg_js_bool, fdg_js_to_num, fdg_js_to_str, fdg_js_to_bool, fdg_js_typeof, fdg_js_is, fdg_js_length, fdg_js_at, fdg_js_array, fdg_js_object, fdg_js_list, fdg_js_parse, fdg_js_stringify, fdg_js_callback, fdg_js_i32s };
	})();
	const j1 = (() => {
		const attempt_call = (o, method, args) => { try { return [o[method](...args)]; } catch (e) { return [undefined, e || new Error("unknown")]; } };
		const attempt_new = (type, args) => { try { return [new type(...args)]; } catch (e) { return [undefined, e || new Error("unknown")]; } };
		const inside = name => name === "Module" ? Module : name === "FS" ? (typeof FS === "undefined" ? undefined : FS)
			: name === "IDBFS" ? (typeof IDBFS === "undefined" ? undefined : IDBFS) : name === "GL" ? (typeof GL === "undefined" ? undefined : GL) : undefined;
		return { attempt_call, attempt_new, inside };
	})();
	return {
		release: p => H.release(p),
		keep: p => H.put(H.get(p)),
		memory: (p, n) => H.put(new Uint8Array(memory.buffer, p >>> 0, n)),
		fdg_js_global(a0, n0) { const r = j0.fdg_js_global(F.text(a0, n0)); return H.put(r); },
		fdg_js_get(a0, a1, n1) { const r = j0.fdg_js_get(H.get(a0), F.text(a1, n1)); return H.put(r); },
		fdg_js_get_num(a0, a1, n1) { const r = j0.fdg_js_get_num(H.get(a0), F.text(a1, n1)); return +r; },
		fdg_js_get_str(a0, a1, n1) { const r = j0.fdg_js_get_str(H.get(a0), F.text(a1, n1)); return F.in("str", r); },
		fdg_js_get_bool(a0, a1, n1) { const r = j0.fdg_js_get_bool(H.get(a0), F.text(a1, n1)); return r ? 1 : 0; },
		fdg_js_set(a0, a1, n1, a2) { j0.fdg_js_set(H.get(a0), F.text(a1, n1), H.get(a2)); },
		fdg_js_set_num(a0, a1, n1, a2) { j0.fdg_js_set_num(H.get(a0), F.text(a1, n1), a2); },
		fdg_js_set_str(a0, a1, n1, a2, n2) { j0.fdg_js_set_str(H.get(a0), F.text(a1, n1), F.text(a2, n2)); },
		fdg_js_set_bool(a0, a1, n1, a2) { j0.fdg_js_set_bool(H.get(a0), F.text(a1, n1), a2 !== 0); },
		fdg_js_call(a0, a1, n1, a2, n2) { const r = j0.fdg_js_call(H.get(a0), F.text(a1, n1), F.view("ptr", a2, n2)); return H.put(r); },
		fdg_js_new(a0, a1, n1) { const r = j0.fdg_js_new(H.get(a0), F.view("ptr", a1, n1)); return H.put(r); },
		fdg_js_apply(a0, a1, n1) { const r = j0.fdg_js_apply(H.get(a0), F.view("ptr", a1, n1)); return H.put(r); },
		fdg_js_num(a0) { const r = j0.fdg_js_num(a0); return H.put(r); },
		fdg_js_str(a0, n0) { const r = j0.fdg_js_str(F.text(a0, n0)); return H.put(r); },
		fdg_js_bool(a0) { const r = j0.fdg_js_bool(a0 !== 0); return H.put(r); },
		fdg_js_to_num(a0) { const r = j0.fdg_js_to_num(H.get(a0)); return +r; },
		fdg_js_to_str(a0) { const r = j0.fdg_js_to_str(H.get(a0)); return F.in("str", r); },
		fdg_js_to_bool(a0) { const r = j0.fdg_js_to_bool(H.get(a0)); return r ? 1 : 0; },
		fdg_js_typeof(a0) { const r = j0.fdg_js_typeof(H.get(a0)); return F.in("str", r); },
		fdg_js_is(a0, a1, n1) { const r = j0.fdg_js_is(H.get(a0), F.text(a1, n1)); return r ? 1 : 0; },
		fdg_js_length(a0) { const r = j0.fdg_js_length(H.get(a0)); return r | 0; },
		fdg_js_at(a0, a1) { const r = j0.fdg_js_at(H.get(a0), a1); return H.put(r); },
		fdg_js_array() { const r = j0.fdg_js_array(); return H.put(r); },
		fdg_js_object() { const r = j0.fdg_js_object(); return H.put(r); },
		fdg_js_list(a0, n0) { const r = j0.fdg_js_list(F.view("ptr", a0, n0)); return H.put(r); },
		fdg_js_parse(a0, n0) { const r = j0.fdg_js_parse(F.text(a0, n0)); return H.put(r); },
		fdg_js_stringify(a0) { const r = j0.fdg_js_stringify(H.get(a0)); return F.in("str", r); },
		fdg_js_callback(a0) { const r = j0.fdg_js_callback(F.fn(a0, ["ptr"], "void")); return H.put(r); },
		fdg_js_i32s(a0, n0) { const r = j0.fdg_js_i32s(F.view("i32", a0, n0)); return H.put(r); },
		attempt_call(a0, a1, n1, a2, n2) { const r = j1.attempt_call(H.get(a0), F.text(a1, n1), F.view("ptr", a2, n2)); return H.put(r); },
		attempt_new(a0, a1, n1) { const r = j1.attempt_new(H.get(a0), F.view("ptr", a1, n1)); return H.put(r); },
		inside(a0, n0) { const r = j1.inside(F.text(a0, n0)); return H.put(r); },
	};
}
