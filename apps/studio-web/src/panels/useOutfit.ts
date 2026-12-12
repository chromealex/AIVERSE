// Outfit recipe shared by the Clothing and Hair tabs, with live try-on: every
// change re-assembles the preview (256 px textures, nothing written) while on.
import { useEffect, useState } from 'react';
import { invokeHuman } from '../humanCreatorApi';
import type { HumanWardrobe } from '../types';

export const emptyOutfit = (): HumanWardrobe => ({ version: 1, hiddenMeshes: [], items: [] });
export function useOutfit(guid: string, hairstyle?: string) {
  const [recipe, setRecipe] = useState<HumanWardrobe>(emptyOutfit);
  const [tryOn, setTryOn] = useState(true), [trying, setTrying] = useState(false), [error, setError] = useState('');
  useEffect(() => { setRecipe(emptyOutfit()); }, [guid]);
  useEffect(() => {
    if (!guid) return;
    let live = true;
    setError('');
    const restore = async () => {
      const {meshes, bones} = await invokeHuman('studio.humanWardrobeInfo', {guid});
      const own = meshes.filter(m => /hair|scalp|groom/i.test(m) && !/brow|lash/i.test(m));
      const hairBones = hairstyle ? (await invokeHuman('studio.humanWardrobeInfo', {guid: hairstyle})).bones : [];
      if (!live) return;
      const shared = hairBones.length > 0 && hairBones.every(b => bones.includes(b));
      const head = bones.find(b => /^head$/i.test(b)) ?? bones.find(b => /head/i.test(b) && !/end|top|nub/i.test(b));
      if (hairstyle && !shared && !head) throw Error('У персонажа не найдена кость головы');
      setRecipe(prev => {
        const items = prev.items.filter(i => i.slot !== 'hair');
        const hidden = prev.hiddenMeshes.filter(m => !own.includes(m));
        if (!hairstyle) return {...prev,items,hiddenMeshes:hidden};
        return {...prev,hiddenMeshes:[...hidden,...own],items:[...items,{
          id:'hairstyle',asset:hairstyle,slot:'hair',enabled:true,bone:shared?'':head!,
          translation:[0,0,0],rotation:[0,0,0],scale:[1,1,1],finish:'source',hideMeshes:[],masks:[],
          ...(shared?{}:{independentRig:true,attachmentRule:'keep_world' as const})}]};
      });
    };
    if (hairstyle || recipe.items.some(i => i.id === 'hairstyle'))
      void restore().catch(e => { if (live) setError(String(e)); });
    return () => { live=false; };
  }, [guid, hairstyle]);
  useEffect(() => {
    if (!guid) return;
    if (!recipe.items.length) {
      void invokeHuman('studio.humanTryOn',{wardrobe:null}).catch(()=>{});
      return;
    }
    const timer = setTimeout(() => {
      setTrying(true); setError('');
      void invokeHuman('studio.humanTryOn', { wardrobe: tryOn ? recipe : null })
        .catch(e => setError(String(e).replace(/^Error: /, ''))).finally(() => setTrying(false));
    }, 350);
    return () => clearTimeout(timer);
  }, [recipe, tryOn, guid]);
  useEffect(() => () => { void invokeHuman('studio.humanTryOn', { wardrobe: null }).catch(() => {}); }, []);
  return { recipe, setRecipe, tryOn, setTryOn, trying, error };
}
export type Outfit = ReturnType<typeof useOutfit>;
