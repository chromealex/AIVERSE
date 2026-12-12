import { useEffect, useState } from 'react';
import { invoke } from '../bridge';
import { invokeHuman } from '../humanCreatorApi';
import { StudioButton, StudioSelect } from '../ui';
import { HcCard, HcSlider } from './HumanCreatorUi';
import { headFamilies, headStyles, headRecipe, refreshPortraitLook, irisDefaults, browCoverage, browPigment, type Family, type Style } from './headLibrary';
import type { HumanLookState } from './useHumanLook';

export default function HumanHeadLibrary({ h, onShow }: { h: HumanLookState; onShow: () => void }) {
  const [files, setFiles] = useState<Record<string, string>>({});
  const [actor, setActor] = useState(false);
  const [family, setFamily] = useState<Family>('Female');
  const [first, setFirst] = useState('ama');
  const [second, setSecond] = useState('iris');
  const [mix, setMix] = useState(0);
  const [style, setStyle] = useState<Style>('clay');
  useEffect(() => {
    let active = true;
    void invoke('studio.assets', {}).then(r => {
      if (!active) return;
      const paths: Record<string, string> = {};
      for (const f of r.files) if (f.guid && /^(VividHeads|VividActors)\//.test(f.path)) paths[f.path] = f.guid;
      setFiles(paths);
    }).catch(e => { if (active) h.setError(String(e)); });
    return () => { active = false; };
  }, []);
  useEffect(() => {
      const paths = files;
      const path = Object.keys(paths).find(k => paths[k] === h.guid);
      if (!path) {
        setActor(!Object.keys(paths).some(k => k.startsWith('VividHeads/')));
        return;
      }
      setActor(path.startsWith('VividActors/'));
      const group = path.includes('/Male/') ? 'Male' : 'Female';
      const [base, finish] = path.split('/').pop()!.replace(/\.gltf$/, '').split('-');
      const weights = h.face?.identities ?? {};
      const keys = Object.keys(weights).filter(k => Object.hasOwn(headFamilies[group], k));
      const a = Object.hasOwn(headFamilies[group], base) ? base : keys[0] ?? Object.keys(headFamilies[group])[0];
      const b = keys.find(k => k !== a) ?? Object.keys(headFamilies[group]).find(k => k !== a)!;
      setFamily(group); setFirst(a); setSecond(b); setMix(weights[b] ?? 0);
      setStyle(Object.hasOwn(headStyles, finish) ? finish as Style : 'clay');
  }, [files, h.guid]);
  const recipe = headRecipe(family, first, second, mix, style, actor);
  const guid = files[recipe.path];
  if (!Object.keys(files).length) return <HcCard title="Базовые головы VIVID"
    hint="Распакуйте VividActors или VividHeads в папку content проекта и откройте проект заново.">
    <span className="hc-hint">Без пакета пресеты ниже меняют черты исходной модели.</span></HcCard>;
  const options = Object.entries(headFamilies[family]).map(([id, name]) => <option key={id} value={id}>{name}</option>);
  const applyDetail = () => void h.run(async () => {
    const look = refreshPortraitLook(h.draft, recipe.look);
    const current = await invokeHuman('studio.humanAppearanceInfo', {});
    const result = await invokeHuman('studio.humanAppearanceApply', {
      guid, revision: current.preview.revision, look, face: h.face,
    });
    h.editPreset({ look, face: h.face });
    h.setInfo(result); h.setStatus('Материалы портрета обновлены');
  });
  const show = () => void h.run(async () => {
    const source = Object.keys(files).find(path => files[path] === h.guid);
    const compatible = h.face?.meshes[0] === 'VividHead' && source?.split('/')[1] === family;
    const face = compatible ? { ...h.face!, identities: recipe.face.identities } : recipe.face;
    const initialize = style !== 'clay' && (!h.draft.materials.Skin || (actor && !h.draft.materials.Outfit));
    const values = initialize ? { ...h.draft.values, ...recipe.look.values } : { ...h.draft.values };
    const prior = source?.split('/').pop()?.split('-')[0];
    if (!initialize && prior && prior !== first && style !== 'clay' &&
      Object.entries(irisDefaults(prior)).every(([k, v]) => Math.abs(values[k] - v) < 1e-6))
      Object.assign(values, irisDefaults(first));
    if (!initialize && prior && prior !== first && style !== 'clay' &&
      Math.abs(values['brows.coverage'] - browCoverage(prior)) < 1e-6)
      values['brows.coverage'] = browCoverage(first);
    if (!initialize && prior && prior !== first && style !== 'clay' &&
      Math.abs(values['brows.melanin'] - browPigment(prior)) < 1e-6)
      values['brows.melanin'] = browPigment(first);
    const look = compatible ? { ...recipe.look, values } : recipe.look;
    const current = await invokeHuman('studio.humanAppearanceInfo', {});
    // Native serialization can reorder keys and rounds controls to float32.
    const same = (a: unknown, b: unknown): boolean => {
      if (typeof a === 'number' && typeof b === 'number') return Math.fround(a) === Math.fround(b);
      if (!a || !b || typeof a !== 'object' || typeof b !== 'object') return a === b;
      return Object.keys(a).length === Object.keys(b).length &&
        Object.entries(a).every(([k, v]) => Object.hasOwn(b, k) && same(v, Reflect.get(b, k)));
    };
    const defaults = Object.fromEntries(current.schema.map(field => [field.key, field.initial]));
    const ready = current.preview.runtimeReady && !current.preview.compare && guid === current.preview.guid &&
      same({ ...current.look, values: { ...defaults, ...current.look.values } },
        { ...look, values: { ...defaults, ...look.values } }) && same(current.face, face);
    const result = ready ? current : await invokeHuman('studio.humanAppearanceApply', { guid, revision: current.preview.revision, look, face });
    if (guid !== h.guid) { h.setGuid(guid); h.setFace(face); h.setDraft(look); }
    else h.editPreset({ look, face });
    h.setInfo(result); h.setStatus(actor ? 'Персонаж применён' : 'Голова применена'); onShow();
  });
  return <HcCard title="Базовые головы VIVID" hint="Смешиваются формы двух голов. Текстура и брови берутся от первой.">
    <div className="hc-vsliders">
      <StudioSelect aria-label="Формат персонажа" value={actor ? 'actor' : 'head'}
        onChange={e => setActor(e.target.value === 'actor')}>
        <option value="head" disabled={!Object.keys(files).some(p => p.startsWith('VividHeads/'))}>Только голова</option>
        <option value="actor" disabled={!Object.keys(files).some(p => p.startsWith('VividActors/'))}>В полный рост</option>
      </StudioSelect>
      <StudioSelect aria-label="Группа голов" value={family} onChange={e => {
        const group = e.target.value as Family;
        const names = Object.keys(headFamilies[group]);
        setFamily(group); setFirst(names[0]); setSecond(names[1]); setMix(0);
      }}><option value="Female">Женские</option><option value="Male">Мужские</option></StudioSelect>
      <StudioSelect aria-label="Первая голова" value={first} onChange={e => setFirst(e.target.value)}>{options}</StudioSelect>
      <StudioSelect aria-label="Вторая голова" value={second} onChange={e => setSecond(e.target.value)}>{options}</StudioSelect>
      <HcSlider id="hc-head-mix" label="Доля второй головы" min={0} max={1} step={.01} value={mix}
        disabled={first === second} format={v => Math.round(v * 100) + '%'} onChange={setMix}/>
      <StudioSelect aria-label="Вид головы" value={style} onChange={e => setStyle(e.target.value as Style)}>
        {Object.entries(headStyles).map(([id, name]) => <option key={id} value={id}>{name}</option>)}
      </StudioSelect>
      {!guid && <span className="hc-hint">В проекте отсутствует {recipe.path}</span>}
      <StudioButton variant="primary" disabled={!guid || !h.info || h.busy} onClick={show}>{actor ? 'Показать персонажа' : 'Показать голову'}</StudioButton>
      {style !== 'clay' && guid && guid === h.guid && h.face?.meshes[0] === 'VividHead' &&
        <StudioButton disabled={h.busy || !h.info} onClick={applyDetail}
          title={actor ? "Обновить кожу, глаза, волосы, брови и материалы рта без изменения формы лица" : "Обновить кожу без изменения формы лица"}>Обновить материалы портрета</StudioButton>}
    </div>
  </HcCard>;
}
