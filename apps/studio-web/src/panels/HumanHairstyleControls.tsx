// Hairstyle library: models whose path mentions hair/hairstyle become cards;
// choosing one puts it in the outfit's "hair" slot (shared skeleton, original
// PBR) and hides the model's own hair meshes. Live try-on shows it at once.
import { useEffect, useState } from 'react';
import { Scissors } from 'lucide-react';
import { invoke } from '../bridge';
import { assetKind } from '../assetTree';
import AssetReferencePicker from '../components/AssetReferencePicker';
import type { StudioAsset } from '../types';
import { HcCard, HcNote } from './HumanCreatorUi';
import type { Outfit } from './useOutfit';

const HAIR = /hair|hairstyle|haircut|groom|braid|ponytail|fringe|bangs|косы|чёлк|причес|причёс|волос/i;
const label = (path: string) => path.split('/').pop()!.replace(/\.(gltf|glb|fbx)$/i, '').replace(/([a-z])([A-Z])/g, '$1 $2');
export default function HumanHairstyleControls({ guid, outfit, onSelect }: { guid: string; outfit: Outfit; onSelect: (asset?: string) => void }) {
  const [styles, setStyles] = useState<StudioAsset[]>([]);
  useEffect(() => {
    let live = true;
    void invoke('studio.assets', {}).then(r => { if (live) setStyles(r.files.filter(f => f.guid && assetKind(f.path) === 'model' && HAIR.test(f.path))); }).catch(() => {});
    return () => { live = false; };
  }, [guid]);
  const current = outfit.recipe.items.find(i => i.slot === 'hair');
  const choose = (asset: string | null) => { if (guid) onSelect(asset ?? undefined); };
  return <HcCard title="Причёска" hint={outfit.trying ? 'Обновляю примерку…' : 'Причёски из проекта: модели с hair / hairstyle в пути'}>
    {!guid && <HcNote tone="warn">Выберите персонажа в «Пресетах»</HcNote>}
    {outfit.error && <HcNote tone="error">{outfit.error}</HcNote>}
    <div className="hc-cards">
      <button type="button" className="hc-card" aria-pressed={!current} onClick={() => choose(null)}><Scissors size={22}/><span>Своя причёска модели</span></button>
      {styles.map(s => <button key={s.guid} type="button" className="hc-card" aria-pressed={current?.asset === s.guid}
        onClick={() => choose(s.guid!)}><Scissors size={22}/><span>{label(s.path)}</span></button>)}
    </div>
    {!styles.length && <p className="hc-hint">В проекте нет моделей причёсок. Положите их в content (например, Hair/Bob.glb) с той же костью головы, что у персонажа, или выберите любую модель ниже.</p>}
    <AssetReferencePicker value={current?.asset ?? ''} kinds={['model']} label="Другая модель причёски" onChange={a => choose(a || null)}/>
    {!outfit.tryOn && current && <HcNote tone="warn">Примерка выключена во вкладке «Одежда» — причёска появится после сборки.</HcNote>}
  </HcCard>;
}
