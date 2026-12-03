// Browser acceptance helper for the actual editor DOM, including wrapped rows and nested groups.
export function checkFieldSpacing(root:Element) {
 const controls=Array.from(root.querySelectorAll('input,select,textarea,button'))
  .filter(el=>!el.closest('details:not([open])') && el.getClientRects().length)
  .map(el=>{
   const r=el.getBoundingClientRect();
   // Compare complete rows within a scroll port, and only painted rectangles across ports.
   const port=el.closest('aside,.clinical-body');
   const visible={left:r.left,right:r.right,top:r.top,bottom:r.bottom};
   for(let parent=port;parent&&parent!==root;parent=parent.parentElement){
    if(!['auto','scroll','hidden'].includes(getComputedStyle(parent).overflowY))continue;
    const bounds=parent.getBoundingClientRect();
    visible.top=Math.max(visible.top,bounds.top);
    visible.bottom=Math.min(visible.bottom,bounds.bottom);
   }
   return {el,r,port,visible};
  }).filter(({r})=>r.width && r.height);
 if(!controls.length)throw Error('No visible fields');
 let min=Infinity;
 for(const [i,a] of controls.entries())for(const next of controls.slice(i+1)){
  const el=a.el,other=next.el;
  const r=a.port===next.port?a.r:a.visible,b=a.port===next.port?next.r:next.visible;
  if(r.bottom<=r.top||b.bottom<=b.top)continue;
  const gap=Math.max(b.left-r.right,r.left-b.right,b.top-r.bottom,r.top-b.bottom);
  if(gap<7.99)throw Error([el.getAttribute('aria-label')||el.tagName,other.getAttribute('aria-label')||other.tagName,gap].join(' '));
  min=Math.min(min,gap);
 }
 return {count:controls.length,min};
}
