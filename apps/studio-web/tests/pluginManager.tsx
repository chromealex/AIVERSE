import { createRoot } from 'react-dom/client';
import { invoke } from '../src/bridge';
import PluginManagerPanel from '../src/panels/generated/PluginManagerPanel';

/** Run only in a disposable Studio profile. Each phase uses a fresh desktop process. */
export async function exerciseManager(root: HTMLElement, phase: string) {
  createRoot(root).render(<PluginManagerPanel/>);
  const status = () => invoke('studio.pluginManager',{action:'status'});
  const wait = async (name:string, click=true) => {
    for (let i=0;i<900;i++) {
      await new Promise(resolve=>setTimeout(resolve,200));
      if (root.querySelector('[role=alert]')) throw Error(root.innerText);
      const button=Array.from(root.querySelectorAll('button')).find(b=>b.innerText.trim()===name&&!b.disabled);
      if (button) { if(click) button.click(); return; }
    }
    throw Error(name+' timed out '+root.innerText);
  };
  const before = await status();
  if (phase==='install') {
    if (before.installed || before.active) throw Error('Expected a clean profile');
    await wait('Check for updates');
    await wait('Download');
    await wait('Install');
    await wait('Remove',false);
  } else if (phase==='update') {
    if (!before.active || !before.update) throw Error('Expected a running older release');
    await wait('Update to '+before.latest);
    await wait('Remove',false);
    const next=await status();
    if (next.active!==before.active || next.installed!==before.latest || next.update ||
        !root.innerText.includes('Restart required')) throw Error(root.innerText);
    return next;
  } else if (phase==='remove') {
    if (!before.active || before.active!==before.installed) throw Error('Plugin did not load');
    await wait('Remove');
    await wait('Cancel');
    await wait('Remove');
    await wait('Confirm removal');
    await wait('Install',false);
  } else {
    await wait('Install',false);
    if (before.installed || before.active) throw Error('Plugin still active');
    return before;
  }
  const after=await status();
  if (after.active!==before.active || !!after.installed!==(phase==='install') ||
      !root.innerText.includes('Restart required')) throw Error(root.innerText);
  return after;
}
