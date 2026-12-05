import { StudioButton, StudioInput } from '../ui';
import { HcCard, HcSlider } from './HumanCreatorUi';
import type { HumanLookState } from './useHumanLook';
import { nextSkinPattern, skinFinish } from './humanCreatorSchema';

const labels: Record<string, string> = {
  amount: 'Сила эффекта', tone: 'Насыщенность пигмента', warmth: 'Подтон',
  variation: 'Неравномерность тона', flush: 'Локальный румянец',
  freckles: 'Веснушки', pores: 'Поры', sheen: 'Блеск',
};

export default function HumanSkinGenerator({ h, live }: { h: HumanLookState; live: boolean }) {
  const fields = h.info?.schema.filter(f => f.key.startsWith('skinGen.')) ?? [];
  if (!fields.length) return null;
  const mapped = Object.values(h.draft.materials).includes('skin');
  const seed = h.draft.values['skinGen.seed'] ?? 1;
  const amount = h.draft.values['skinGen.amount'] ?? 0;
  const change = (patch: Record<string, number>) => {
    const look = { ...h.draft, values: { ...h.draft.values, ...patch } };
    h.edit(look);
    if (live) h.live(look, h.face);
  };
  return <HcCard title="Генератор кожи" hint={mapped
    ? 'Номер рисунка задаёт расположение пор, веснушек и пигментации. При нулевой силе видна исходная кожа.'
    : 'В разделе материалов назначьте коже роль skin или загрузите профиль модели.'}>
    <div className="hc-vsliders" onPointerUp={e => e.stopPropagation()}>
      <div className="hc-row">
        <StudioButton variant="primary" disabled={h.busy || !mapped}
          onClick={() => change(nextSkinPattern(h.draft.values))}>Новый рисунок</StudioButton>
        <StudioButton disabled={h.busy || !amount} onClick={() => change({ 'skinGen.amount': 0 })}>Выключить</StudioButton>
      </div>
      <div className="hc-row">
        <label htmlFor="hc-skin-seed">Номер рисунка</label>
        <StudioInput id="hc-skin-seed" type="number" min={0} max={65535} step={1} disabled={h.busy || !mapped}
          value={seed} onChange={e => {
            const n = e.target.valueAsNumber;
            if (Number.isInteger(n) && n >= 0 && n <= 65535) change({ 'skinGen.seed': n, 'skinGen.amount': amount || .65 });
          }}/>
      </div>
      <div className="hc-row">{(['Естественная', 'Матовая', 'С веснушками', 'Сияющая'] as const).map(name =>
        <StudioButton key={name} size="sm" disabled={h.busy || !mapped}
          onClick={() => change(skinFinish(name, amount))}>{name}</StudioButton>)}</div>
      <div className="hc-skin-tones" role="group" aria-label="Тон кожи">
        {Array.from({ length: 10 }, (_, i) => {
          const tone = i / 9;
          return <button type="button" key={i} disabled={!mapped || h.busy}
            aria-label={'Тон кожи ' + (i + 1)} title={'Тон ' + (i + 1)}
            aria-pressed={Math.round((h.draft.values['skinGen.tone'] ?? .52) * 9) === i}
            style={{ backgroundColor: ['#efbfa2','#e2af91','#d19b7b','#c48c6c','#b57c5c',
              '#a16b4d','#8c5b40','#784b35','#68402d','#553222'][i] }}
            onClick={() => change({ 'skinGen.tone': +tone.toFixed(5), 'skinGen.amount': amount || .65 })}/>;
        })}
      </div>
      {fields.filter(f => f.key !== 'skinGen.seed').map(f => {
        const id = f.key.slice(8);
        return <HcSlider key={f.key} id={'hc-skin-' + id} label={labels[id] ?? f.label}
          min={f.min} max={f.max} step={.01} value={h.draft.values[f.key] ?? f.initial}
          disabled={h.busy || !mapped} onChange={v => change(id === 'amount' ? { [f.key]: v }
            : { [f.key]: v, 'skinGen.amount': amount || .65 })}/>;
      })}
    </div>
  </HcCard>;
}
