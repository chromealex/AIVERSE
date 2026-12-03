// Supplied by the originating WebView. Never initialize a second native reply handler.
export let invoke:typeof import('../bridge').invoke;
export const nativeConnected=()=>!!invoke;
export function connect(call:typeof invoke){invoke=call;}
