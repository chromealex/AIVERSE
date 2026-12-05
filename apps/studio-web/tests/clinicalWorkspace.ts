import {checkFieldSpacing} from './medicalFieldSpacing';

// Exercise the actual panel in both Studio's development host and the Chromium harness.
export function verifyClinical(root:HTMLElement) {
  const css=getComputedStyle(root);
  if(css.backgroundColor!=='rgb(21, 27, 32)' || css.getPropertyValue('--au-accent').trim().toLowerCase()!=='#60dbc8')
    throw Error('Clinical palette missing');
  if(root.scrollWidth>root.clientWidth+1)throw Error('Horizontal overflow at '+root.clientWidth);
  if(window.webkit?.messageHandlers?.aiverse&&!window.__aiverseLinux){
    for(const child of root.querySelectorAll('.clinical-header > *')){
      const rect=child.getBoundingClientRect();
      if(rect.left<84&&rect.top<44)throw Error('macOS window controls overlap '+child.textContent);
    }
  }
  const rail=root.querySelector('aside')!;
  const content=root.querySelector('.clinical-content')!.getBoundingClientRect();
  if(!rail.hidden){
    const bounds=rail.getBoundingClientRect();
    if(root.clientWidth<=670 ? bounds.top<content.bottom-1 : bounds.left<content.right-1)
      throw Error('Inspector overlaps content');
    const rem=parseFloat(getComputedStyle(document.documentElement).fontSize);
    if(root.clientWidth>670 && (bounds.width<17.5*rem-1||bounds.width>19*rem+1))
      throw Error('Inspector outside approved width range');
    if(rail.scrollWidth>rail.clientWidth+1)throw Error('Inspector overflow');
  }
  return {width:root.clientWidth,...checkFieldSpacing(root)};
}
