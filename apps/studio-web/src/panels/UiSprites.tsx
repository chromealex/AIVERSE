import {useEffect, useId, useMemo, useState} from 'react';
import {invoke} from '../bridge';
import {StudioAlert, StudioButton, StudioField, StudioInput, StudioSection, StudioSelect, StudioSkeleton} from '../ui';
import './UiSprites.css';

const finishes = [
  ['auto', 'Generate a style'],
  ['illustrated', 'Illustrated · 100 designs'],
  ['candy', 'Candy · glossy'], ['pixel', 'Pixel · stepped'],
  ['relic', 'Relic · gilded'], ['neon', 'Neon · cut corners'],
];
function newSeed() {
  return String(crypto.getRandomValues(new Uint32Array(1))[0]);
}

type Recipe = {style: string; scale: number; accent?: string; seed?: number; variant?: number; expanded: boolean};
type Preview = {seed?: number; variant?: number; design?: {contour: string; surface: string; ornament: string}; png_base64: string; accent: string; sprites: Record<string, unknown>};

export default function UiSprites({project}: {project: string}) {
  const id = useId();
  const [style, setStyle] = useState('auto');
  const [seed, setSeed] = useState(newSeed);
  const painted = style === 'illustrated';
  const [variant, setVariant] = useState(1);
  const automatic = style === 'auto' || painted;
  const [expanded, setExpanded] = useState(true);
  const validSeed = !automatic || (/^\d{1,10}$/.test(seed) && Number(seed) <= 4294967295);
  const [scale, setScale] = useState(1);
  const [accent, setAccent] = useState('');
  const [name, setName] = useState('');
  const [frame, setFrame] = useState<{recipe: Recipe; data: Preview}>();
  const [error, setError] = useState('');
  const [path, setPath] = useState('');
  const [saving, setSaving] = useState(false);
  const recipe = useMemo<Recipe>(() => ({
    style, scale, expanded, ...(painted ? {variant} : {}), ...(accent ? {accent} : {}), ...(automatic ? {seed:Number(seed)} : {}),
  }), [style, scale, accent, automatic, seed, expanded, painted, variant]);
  const preview = frame?.recipe === recipe ? frame.data : undefined;
  const pack = name || (painted ? `art-${variant}-${seed}` : automatic ? `${style}-${seed}` : style);
  const valid = /^[a-zA-Z0-9_-]{1,48}$/.test(pack);

  useEffect(() => {
    let live = true;
    setError('');
    setPath('');
    if (!validSeed) return;
    const timer = setTimeout(() => {
      void invoke('studio.op', {op:'ui_sprites_preview', expectedProject:project, params:recipe})
        .then(({result}) => {
          if (!live) return;
          const data = result as Preview;
          if (!data?.png_base64) throw new Error('Sprite preview unavailable');
          if (automatic && data.seed !== recipe.seed) throw new Error('Preview seed mismatch');
          if (recipe.variant && data.variant !== recipe.variant) throw new Error('Preview variant mismatch');
          setFrame({recipe, data});
        }).catch(e => { if (live) setError(String(e)); });
    }, 140);
    return () => { live = false; clearTimeout(timer); };
  }, [project, recipe, validSeed, automatic]);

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
        {painted && <StudioField label="Artwork" htmlFor={id+'-variant'}>
          <StudioSelect id={id+'-variant'} disabled={saving} value={variant} onChange={e => setVariant(Number(e.target.value))}>
            {['Kingdoms','Depths','Stations','Alien'].map((group,g) =>
              <optgroup key={group} label={group}>{Array.from({length:25},(_,i) => {
                const n=g*25+i+1;
                return <option value={n} key={n}>{group} · {n}</option>;
              })}</optgroup>)}
          </StudioSelect>
        </StudioField>}
        <StudioField label="Resources" htmlFor={id+'-pack'}>
          <StudioSelect id={id+'-pack'} disabled={saving} value={expanded?'50':'10'}
            onChange={e => setExpanded(e.target.value==='50')}>
            <option value="50">All 50 icons</option>
            <option value="10">Basic 10 icons</option>
          </StudioSelect>
        </StudioField>
        <StudioField label="Resolution" htmlFor={id+'-scale'}>
          <StudioSelect id={id+'-scale'} disabled={saving} value={scale} onChange={e => setScale(Number(e.target.value))}>
            <option value="1">1× · 640 × {expanded?480:224}</option>
            <option value="2">2× · 1280 × {expanded?960:448}</option>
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
      {automatic && <div className="ui-sprites__seed">
        <StudioField label={painted?'Palette seed':'Style seed'} htmlFor={id+'-seed'} error={validSeed ? undefined : 'Enter a number from 0 to 4294967295.'}>
          <StudioInput id={id+'-seed'} inputMode="numeric" value={seed} disabled={saving}
            onChange={e => setSeed(e.target.value)}/>
        </StudioField>
        {painted && <StudioButton disabled={saving} onClick={() => {
          const next = newSeed();
          setVariant((variant + Number(next)%99)%100+1);
          setSeed(next);
        }}>New design</StudioButton>}
        <StudioButton disabled={saving || (painted && !!accent)} onClick={() => setSeed(newSeed())}>{painted?'New palette':'New style'}</StudioButton>
      </div>}
      {preview ? <figure>
        <img src={'data:image/png;base64,'+preview.png_base64} alt={style+' controls and resource icons'}/>
        <figcaption>{Object.keys(preview.sprites).length} sprites
          {preview.design && ` · ${preview.design.contour} · ${preview.design.surface} · ${preview.design.ornament}`}
        </figcaption>
      </figure> : validSeed && !error && <StudioSkeleton height={160}/>}
    </StudioSection>
    <StudioSection title="New pack">
      <div className="au-stack">
        <StudioField label="Folder name" htmlFor={id+'-name'} error={valid ? undefined : 'Use letters, numbers, underscores or hyphens.'}>
          <StudioInput id={id+'-name'} placeholder={pack} value={name} maxLength={48} disabled={saving}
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
