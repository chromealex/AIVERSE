// Browser acceptance helper for the actual editor DOM, including wrapped rows and nested groups.
export function checkFieldSpacing(root:Element) {
 const controls=Array.from(root.querySelectorAll('input,select,textarea,button'))
  .map(el=>({el,r:el.getBoundingClientRect()})).filter(({r})=>r.width && r.height);
 if(!controls.length)throw Error('No visible fields');
 let min=Infinity;
 for(const [i,{el,r}] of controls.entries())for(const {el:other,r:b} of controls.slice(i+1)){
  const gap=Math.max(b.left-r.right,r.left-b.right,b.top-r.bottom,r.top-b.bottom);
  if(gap<7.99)throw Error([el.outerHTML,other.outerHTML,gap].join(' '));
  min=Math.min(min,gap);
 }
 return {count:controls.length,min};
}
