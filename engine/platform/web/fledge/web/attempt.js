// What Fledge cannot say itself: catch what a call throws, and reach the names that only code inside of the module sees.
// Both attempts give an array: [what came back], or [undefined, the error].
export const attempt_call = (o, method, args) => { try { return [o[method](...args)]; } catch (e) { return [undefined, e || new Error("unknown")]; } };
export const attempt_new = (type, args) => { try { return [new type(...args)]; } catch (e) { return [undefined, e || new Error("unknown")]; } };
export const inside = name => name === "Module" ? Module : name === "FS" ? (typeof FS === "undefined" ? undefined : FS)
	: name === "IDBFS" ? (typeof IDBFS === "undefined" ? undefined : IDBFS) : name === "GL" ? (typeof GL === "undefined" ? undefined : GL) : undefined;
