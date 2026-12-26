import { useEffect, useState } from 'react';
import { Hammer, Save } from 'lucide-react';
import { StudioAlert, StudioButton, StudioInput, StudioSelect } from '../ui';
import { invoke } from '../bridge';

// "Contact" tab of the Sound Generator: a sound computed from what an object is made of, its size and how fast it hits or rubs.
// Ops: audio_contact_* (apps/editor/core/SoundGenOps.cpp), docs/contact-sound.md.
interface Material { name: string; density: number }
interface Stem { name: string; seconds: number; decibels: number; volume: number; wav_base64?: string }
interface Result { summary: string; mass: number; modes: { hz: number; seconds: number }[]; stems: Stem[] }
type Shape = 'box' | 'sphere' | 'capsule' | 'cylinder';
type Motion = 'impact' | 'scrape' | 'roll';

export interface ContactForm {
  material: string; against: string; shape: Shape; size: number[]; wall: number; motion: Motion; slow: number; fast: number; takes: number;
}
export const FIELDS: Record<Shape, string[]> = {
  box: ['Width', 'Height', 'Depth'], sphere: ['Radius'], capsule: ['Radius', 'Height'], cylinder: ['Radius', 'Height'],
};
const START: ContactForm = { material: 'steel', against: 'concrete', shape: 'box', size: [0.4, 0.04, 0.1], wall: 0, motion: 'impact', slow: 0.5, fast: 4, takes: 3 };

export function contactParams(f: ContactForm): Record<string, unknown> {
  const count = FIELDS[f.shape].length;
  const shape: Record<string, unknown> = { [f.shape]: count === 1 ? f.size[0] : f.size.slice(0, count) };
  if (f.wall > 0) shape.wall = f.wall;
  return { material: f.material, against: f.against, shape, motion: f.motion,
    ...(f.motion === 'impact' ? { speed: [f.slow, Math.max(f.slow, f.fast)], variations: f.takes } : { speed: f.fast }) };
}

const message = (e: unknown) => e instanceof Error ? e.message : String(e);

export default function ContactSound({ projectPath }: { projectPath: string }) {
  const [form, setForm] = useState(START);
  const [materials, setMaterials] = useState<Material[]>([]);
  const [result, setResult] = useState<Result | null>(null);
  const [name, setName] = useState('');
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState('');
  const [note, setNote] = useState('');
  const set = (part: Partial<ContactForm>) => { setForm({ ...form, ...part }); setNote(''); };
  const op = async (id: string, params: Record<string, unknown> = {}) => (await invoke('studio.op', { expectedProject: projectPath, op: id, params })).result;

  useEffect(() => {
    invoke('studio.op', { expectedProject: projectPath, op: 'audio_contact_materials', params: {} })
      .then(r => setMaterials((r.result as { materials?: Material[] }).materials ?? [])).catch(e => setError(message(e)));
  }, [projectPath]);

  async function run(id: string, params: Record<string, unknown>, done: (r: Result) => void) {
    setBusy(true); setError(''); setNote('');
    try { done(await op(id, params) as Result); } catch (e) { setError(message(e)); } finally { setBusy(false); }
  }
  const save = () => name ? run('audio_contact_sound', { name, ...contactParams(form) }, r => setNote(r.summary)) : setError('Enter a name for the sound in audio.json');
  const number = (label: string, value: number, change: (v: number) => void, step = 0.01) =>
    <label key={label}>{label}<StudioInput type="number" min={0} step={step} value={value} onChange={e => change(Math.max(0, Number(e.target.value) || 0))}/></label>;
  const choice = (label: string, value: string, items: string[], change: (v: string) => void) =>
    <label>{label}<StudioSelect value={value} onChange={e => change(e.target.value)}>{items.map(x => <option key={x}>{x}</option>)}</StudioSelect></label>;
  const names = materials.length ? materials.map(m => m.name) : [form.material];

  return <>
    <div className="sg__form">
      <div className="sg__row">
        {choice('Material', form.material, names, v => set({ material: v }))}
        {choice('Shape', form.shape, Object.keys(FIELDS), v => set({ shape: v as Shape }))}
        {FIELDS[form.shape].map((label, i) => number(`${label}, m`, form.size[i], v => set({ size: form.size.map((x, k) => k === i ? v : x) })))}
        {number('Wall, m (0 = solid)', form.wall, v => set({ wall: v }), 0.001)}
      </div>
      <div className="sg__row">
        {choice('Contact', form.motion, ['impact', 'scrape', 'roll'], v => set({ motion: v as Motion }))}
        {choice('Against', form.against, materials.length ? names : [form.against], v => set({ against: v }))}
        {form.motion === 'impact' && number('Slowest, m/s', form.slow, v => set({ slow: v }), 0.1)}
        {number(form.motion === 'impact' ? 'Fastest, m/s' : 'Speed, m/s', form.fast, v => set({ fast: v }), 0.1)}
        {form.motion === 'impact' && number('Takes', form.takes, v => set({ takes: Math.min(8, Math.max(1, Math.round(v))) }), 1)}
        <StudioButton variant="primary" loading={busy} onClick={() => void run('audio_contact_preview', contactParams(form), setResult)}><Hammer size={14}/> Compute</StudioButton>
      </div>
    </div>
    {error && <StudioAlert tone="danger">{error}</StudioAlert>}
    {result && <div className="sg__result">
      <div className="sg__summary">{result.summary}</div>
      <div className="sg__words">{result.modes.map((m, i) => <span key={i} className="sg__word sg__word--used" title={`rings for ${m.seconds.toFixed(2)} s`}>{Math.round(m.hz)} Hz</span>)}</div>
      <ul className="sg__stems">{result.stems.map(s => <li key={s.name} className="sg__stem">
        <div className="sg__stem-head"><b>{s.name}</b><span className="sg__meta">{s.seconds.toFixed(2)} s, {s.decibels.toFixed(0)} dB at 1 m</span></div>
        {s.wav_base64 && <audio controls preload="none" src={'data:audio/wav;base64,' + s.wav_base64}/>}
      </li>)}</ul>
      <div className="sg__save">
        <StudioInput aria-label="Name in audio.json" placeholder="sound name, e.g. pipe_drop" value={name} onChange={e => setName(e.target.value.replace(/[^A-Za-z0-9_.-]/g, ''))}/>
        <StudioButton variant="primary" loading={busy} onClick={() => void save()}><Save size={14}/> Save to audio.json</StudioButton>
      </div>
      {note && <StudioAlert tone="success">{note}</StudioAlert>}
    </div>}
  </>;
}
