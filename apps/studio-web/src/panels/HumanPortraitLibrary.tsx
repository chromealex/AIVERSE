import { useState } from 'react';
import { StudioButton, StudioSelect } from '../ui';
import { invokeHuman } from '../humanCreatorApi';
import { HcCard, HcSlider } from './HumanCreatorUi';
import { guessFaceMeshes, LOOK_PARTS, type LookPart } from './humanCreatorSchema';
import { blendPortrait, portraits } from './humanPortraitPresets';
import type { HumanLookState } from './useHumanLook';

const regions = [...new Set(portraits.map(p => p.region))];
const parts = LOOK_PARTS.filter(p => p.id !== 'body');
export default function HumanPortraitPresets({ h, locked, toggle, live }: {
  h: HumanLookState; locked: LookPart[]; toggle: (part: LookPart) => void; live: boolean;
}) {
  const [region, setRegion] = useState(regions[0]);
  const [weight, setWeight] = useState(1);
  const apply = (p: typeof portraits[number]) => void h.run(async () => {
    if (!h.info) return;
    let face = h.face;
    if (!locked.includes('face') && !face?.meshes.length) {
      const meshes = guessFaceMeshes((await invokeHuman('studio.humanWardrobeInfo', { guid: h.guid })).meshes);
      face = { version: 1, meshes, landmarks: [], values: {} };
    }
    const next = blendPortrait(p, h.draft, face, h.info, locked, weight);
    h.editPreset(next);
    if (live) await h.apply(next.face, next.look);
    else h.setStatus('Образ готов — нажмите «Показать»');
  });
  return <HcCard title="Черты выбранной модели" hint="Вымышленные персонажи из разных регионов. Закрепите черты, которые хотите оставить.">
    <div className="hc-vsliders">
      <StudioSelect aria-label="Регион персонажа" value={region} onChange={e => setRegion(e.target.value)}>
        {regions.map(r => <option key={r} value={r}>{r}</option>)}
      </StudioSelect>
      <div className="hc-row">{parts.map(p =>
        <button type="button" key={p.id} className="hc-chip" aria-pressed={locked.includes(p.id)}
          onClick={() => toggle(p.id)}>{locked.includes(p.id) ? '🔒 ' : ''}{p.label}</button>)}</div>
      <HcSlider id="hc-portrait-weight" label="Доля нового образа" min={0} max={1} step={.01} value={weight}
        format={v => Math.round(v * 100) + '%'} onChange={setWeight}/>
      <div className="hc-row">{portraits.filter(p => p.region === region).map(p =>
        <StudioButton key={p.name} disabled={h.busy || !h.guid || !h.info || !weight || parts.every(t => locked.includes(t.id))}
          onClick={() => apply(p)}>{p.name} · {p.eyes.toLowerCase()} глаза</StudioButton>)}</div>
      <span className="hc-hint">Нажмите имя, чтобы смешать с текущим образом. Причёска, возраст, тело и штрихи кисти сохраняются.</span>
    </div>
  </HcCard>;
}
