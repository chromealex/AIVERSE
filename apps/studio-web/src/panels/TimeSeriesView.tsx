import { ClinicalWorkspace } from '../ui/ClinicalWorkspace';
import { useEffect, useState } from 'react';
import { invoke, nativeConnected } from '../bridge';
import type { StudioTimeSeries } from '../types';
import { StudioAlert, StudioBadge, StudioButton, StudioInput, StudioTextarea } from '../ui';

const example = `AITS1
@ Height camera mm 0 500000
0 655360
500000 851968
1000000 1310720
1500000 1114112
2000000 786432
2500000 655360
3000000 720896
3500000 983040
4000000 1179648
@ Speed tracker mm/s -100000 1000000
100000 196608
1100000 458752
2100000 ?
3100000 131072
4100000 393216
`;

export function Trace({channel, times, cursor}: {
  channel: StudioTimeSeries['channels'][number]; times: number[]; cursor: number;
}) {
  const data = channel.readings.map(r => r ? Number(r.raw) / 65536 : null);
  const values = data.filter((v): v is number => v !== null);
  const min = Math.min(...values), max = Math.max(...values);
  const x = (i: number) => 6 + 588 * (times[i] - times[0]) / (times[times.length-1] - times[0] || 1);
  const y = (v: number) => min === max ? 40 : 72 - 64 * (v - min) / (max - min);
  const path = data.map((v,i) => v === null ? '' : (i && data[i-1] !== null ? 'L' : 'M') + x(i) + ' ' + y(v)).join(' ');
  const active = channel.readings[cursor];
  return <div className="series-trace">
    <div className="series-caption"><strong>{channel.id} · {channel.unit}</strong><span>{channel.source}</span>
      <StudioBadge tone={active ? 'accent' : 'warning'}>{active ? (active.recorded ? 'Recorded' : 'Interpolated') : 'Missing'}</StudioBadge>
      <strong title={active?.raw}>{data[cursor]?.toLocaleString(undefined,{maximumFractionDigits:6}) ?? '—'}</strong>
    </div>
    <svg viewBox="0 0 600 80" preserveAspectRatio="none" role="img" aria-label={channel.id+' by session time'}>
      <path className="simulation-profiler-trace" d={path} vectorEffect="non-scaling-stroke"/>
      <line x1={x(cursor)} x2={x(cursor)} y1="0" y2="80" className="simulation-profiler-budget"/>
      {data.map((v,i) => v === null ? <path key={i} d={'M'+x(i)+' 72v6'} className="series-gap"/> :
        (channel.readings[i]?.recorded || i === cursor) && <circle key={i} cx={x(i)} cy={y(v)} r={i === cursor ? 5 : 3}
          className="simulation-profiler-dot"><title>{times[i]} µs · {v} {channel.unit}</title></circle>)}
    </svg>
    <small>{values.length ? 'Range '+min+' – '+max+' '+channel.unit : 'No valid samples'} · {data.length-values.length} missing</small>
  </div>;
}

export function TimeSeriesView({projectPath}: {projectPath:string}) {
  const [originLabel,setOriginLabel] = useState('AITS1');
  const [source,setSource] = useState('');
  const [data,setData] = useState<StudioTimeSeries>();
  const [cursor,setCursor] = useState(0);
  const [playing,setPlaying] = useState(false);
  const [pending,setPending] = useState(false);
  const [error,setError] = useState('');
  const connected = nativeConnected() && !!projectPath;
  useEffect(() => {
    if (!playing || !data) return;
    const times = data.timeUs;
    const start = performance.now(), origin = times[cursor];
    let frame = 0, i = cursor;
    function advance(now:number) {
      const t = origin + (now-start)*1000;
      while (i+1 < times.length && times[i+1] <= t) ++i;
      setCursor(i);
      if (i+1 < times.length) frame = requestAnimationFrame(advance);
      else setPlaying(false);
    }
    frame = requestAnimationFrame(advance);
    return () => cancelAnimationFrame(frame);
  },[playing,data]);

  async function load(recording:string) {
    if (pending || !connected) return;
    setPlaying(false); setPending(true); setError('');
    try {
      const {result} = await invoke('studio.op',{op:'time_series_preview',params:{recording},expectedProject:projectPath});
      const next = result as StudioTimeSeries;
      if (typeof next?.recording !== 'string' || !Array.isArray(next.timeUs) || !next.timeUs.length ||
          !Array.isArray(next.channels) || !next.channels.length ||
          next.channels.some(c => !Array.isArray(c.readings) || c.readings.length !== next.timeUs.length))
        throw new Error('Incomplete time series response.');
      setOriginLabel(recording===example ? 'Synthetic example' : 'AITS1 recording');
      setCursor(0); setData(next); setSource(next.recording);
    } catch (e) {
      setError((e instanceof Error ? e.message : String(e)) + (data ? ' Previous recording retained.' : ''));
    } finally { setPending(false); }
  }
  return <ClinicalWorkspace title="Time series" source={originLabel} inspectorLabel="recording"
    notice={error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    inspector={<div className="series-import">
      <small>Paste an AITS1 recording or open a synthetic two-clock example. Gaps stay blank.</small>
      <div className="simulation-profiler-actions">
        <StudioButton disabled={!connected || pending} onClick={()=>void load(example)}>Load example</StudioButton>
        <StudioButton variant="primary" disabled={!connected || pending || !source.trim()} onClick={()=>void load(source)}>
          {pending ? 'Reading…' : 'Import text'}</StudioButton>
      </div>
      <StudioTextarea rows={3} maxLength={65536} disabled={pending} aria-label="AITS1 recording" placeholder="AITS1" value={source}
        onChange={e=>setSource(e.target.value)}/>
      {data&&<>
        <details><summary>Export recording</summary>
          <StudioTextarea aria-label="Canonical AITS1 export" readOnly rows={5} value={data.recording} onFocus={e=>e.target.select()}/>
        </details>
      </>}
    </div>}
    timeline={data&&<>
          <StudioButton disabled={pending || data.timeUs.length < 2} onClick={()=>{
            if (!playing && cursor === data.timeUs.length-1) setCursor(0);
            setPlaying(!playing);
          }}>{playing ? 'Pause' : 'Play'}</StudioButton>
          <StudioButton disabled={pending} onClick={()=>{setPlaying(false); setCursor(0);}}>Rewind</StudioButton>
          <StudioBadge>{data.timeUs[cursor]} µs</StudioBadge>
        <StudioInput type="range" aria-label="Session time" min={0} max={data.timeUs.length-1} value={cursor}
          onChange={e=>{setPlaying(false);setCursor(Number(e.target.value));}}/>
    </>}>
    {data ? data.channels.map(channel=><Trace key={channel.id} channel={channel} times={data.timeUs} cursor={cursor}/>) :
      <div className="medical-fields">
        <strong>No recording loaded</strong>
        <small>Open the recording controls to import channels or load the two-clock example.</small>
      </div>}
  </ClinicalWorkspace>;
}
