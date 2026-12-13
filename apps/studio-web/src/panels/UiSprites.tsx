import {useEffect, useId, useMemo, useState} from 'react';
import {invoke} from '../bridge';
import {StudioAlert, StudioButton, StudioField, StudioInput, StudioSection, StudioSelect, StudioSkeleton} from '../ui';
import './UiSprites.css';

const finishes = [
  ['candy', 'Candy · glossy'], ['pixel', 'Pixel · stepped'],
  ['relic', 'Relic · gilded'], ['neon', 'Neon · cut corners'],
];
type Recipe = {style: string; scale: number; accent?: string};
type Preview = {png_base64: string; accent: string; sprites: Record<string, unknown>};

export default function UiSprites({project}: {project: string}) {
  const id = useId();
  const [style, setStyle] = useState('candy');
  const [scale, setScale] = useState(1);
  const [accent, setAccent] = useState('');
  const [name, setName] = useState('');
  const [frame, setFrame] = useState<{recipe: Recipe; data: Preview}>();
  const [error, setError] = useState('');
  const [path, setPath] = useState('');
  const [saving, setSaving] = useState(false);
  const recipe = useMemo(() => ({style, scale, ...(accent ? {accent} : {})}), [style, scale, accent]);
  const preview = frame?.recipe === recipe ? frame.data : undefined;
  const pack = name || style;
  const valid = /^[a-zA-Z0-9_-]{1,48}$/.test(pack);

  useEffect(() => {
    let live = true;
    setError('');
    setPath('');
    const timer = setTimeout(() => {
      void invoke('studio.op', {op:'ui_sprites_preview', expectedProject:project, params:recipe})
        .then(({result}) => {
          if (!live) return;
          const data = result as Preview;
          if (!data?.png_base64) throw new Error('Sprite preview unavailable');
          setFrame({recipe, data});
        }).catch(e => { if (live) setError(String(e)); });
    }, 140);
    return () => { live = false; clearTimeout(timer); };
  }, [project, recipe]);

  async function create() {
    if (!preview || !valid || saving) return;
    setSaving(true);
    setError('');
    try {
      const {result} = await invoke('studio.op', {
        op:'ui_sprites_create', expectedProject:project, params:{...recipe, name:pack},
      });
      const {stylesheet} = result as {stylesheet?: string};
      if (!stylesheet) throw new Error('Pack creation was not confirmed');
      setPath(stylesheet);
    } catch (e) { setError(String(e)); }
    finally { setSaving(false); }
  }

  return <div className="au-stack ui-sprites">
    <StudioSection title="Sprite sheet">
      <div className="ui-sprites__options">
        <StudioField label="Style" htmlFor={id+'-style'}>
          <StudioSelect id={id+'-style'} disabled={saving} value={style}
            onChange={e => { setStyle(e.target.value); setAccent(''); }}>
            {finishes.map(([key,label]) => <option key={key} value={key}>{label}</option>)}
          </StudioSelect>
        </StudioField>
        <StudioField label="Resolution" htmlFor={id+'-scale'}>
          <StudioSelect id={id+'-scale'} disabled={saving} value={scale} onChange={e => setScale(Number(e.target.value))}>
            <option value="1">1× · 640 × 224</option>
            <option value="2">2× · 1280 × 448</option>
          </StudioSelect>
        </StudioField>
        <StudioField label="Accent" htmlFor={id+'-accent'}>
          <span className="au-row">
            <StudioInput id={id+'-accent'} type="color" disabled={saving || !frame}
              value={accent || frame?.data.accent || '#000000'} onChange={e => setAccent(e.target.value)}/>
            <StudioButton disabled={saving || !accent} onClick={() => setAccent('')}>Reset</StudioButton>
          </span>
        </StudioField>
      </div>
      {preview ? <figure>
        <img src={'data:image/png;base64,'+preview.png_base64} alt={style+' controls and resource icons'}/>
        <figcaption>{Object.keys(preview.sprites).length} sprites · Default, hover, pressed and disabled buttons, panel, slots, bars and resources</figcaption>
      </figure> : !error && <StudioSkeleton height={160}/>}
    </StudioSection>
    <StudioSection title="New pack">
      <div className="au-stack">
        <StudioField label="Folder name" htmlFor={id+'-name'} error={valid ? undefined : 'Use letters, numbers, underscores or hyphens.'}>
          <StudioInput id={id+'-name'} placeholder={style} value={name} maxLength={48} disabled={saving}
            onChange={e => { setName(e.target.value); setPath(''); setError(''); }}/>
        </StudioField>
        <small>Creates PNG, RCSS and JSON in ui/sprites/{pack}/. Existing folders are preserved.</small>
        <StudioButton variant="primary" loading={saving} disabled={!valid || !preview || !!path}
          onClick={() => void create()}>Create sprite pack</StudioButton>
        {path && <StudioAlert tone="success">Created {path}. Link this stylesheet in your RML screen.</StudioAlert>}
      </div>
    </StudioSection>
    {error && <StudioAlert tone="danger">{error}</StudioAlert>}
  </div>;
}
