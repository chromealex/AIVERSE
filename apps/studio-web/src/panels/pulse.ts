import type {PulseOp, PulseSummary, PulseDetail, PulseComparison, PulseLocation} from '../types';

export type PulseResult = PulseSummary | PulseDetail | PulseComparison;
export function frameId(input: string): number | undefined {
  const id = Number(input);
  return /^\d+$/.test(input) && Number.isSafeInteger(id) ? id : undefined;
}

// A changed file in between queries could make an unrelated frame look like
// the selected hotspot. Bind drill-downs to the actual bytes of the overview.
export function readPulse(op: PulseOp, report: unknown, digest?: string, frame?: number): PulseResult {
  const r = report as PulseResult;
  if (r?.schema !== 1 || r.snapshotOnly !== true || !/^[a-f0-9]{64}$/.test(r.captureSha256)
     || 'pulse_' + r.view !== op || !r.summary || !r.coverage || !Number.isSafeInteger(r.summary.worstFrame))
    throw new Error('incompatible');
  if (digest && r.captureSha256 !== digest) throw new Error('changed');
  if (r.view === 'summary' && (!Array.isArray(r.hotspots) || !Array.isArray(r.situations)
      || r.worst?.f !== r.summary.worstFrame || !r.contrast
      || [...r.hotspots, ...r.situations].some(g => !Number.isSafeInteger(g.worstFrame))))
    throw new Error('incompatible');
  if (r.view === 'frame' && (!r.contrast || r.frame?.f !== frame)) throw new Error('incompatible');
  if (r.view === 'compare' && (!r.compare?.baseline || !/^[a-f0-9]{64}$/.test(r.baselineSha256)))
    throw new Error('incompatible');
  return r;
}

// Compress large unobserved gaps without allocating a dense world grid.
function axis(indices: number[]) {
  const values = [...new Set(indices)].sort((a,b) => a - b);
  const span = values.at(-1)! - values[0] + 1;
  if (!values.length || span > 12) return values;
  return Array.from({length: span}, (_, i) => values[0] + i);
}

export function projectCells(groups: PulseLocation[], layer: number | null) {
  const all = groups.flatMap((g,index) => g.cell ? [{index, x:g.cell[0], y:g.cell[1], z:g.cell[2], peak:g.peakMs}] : []);
  const rows = all.filter(r => layer === null || layer === r.y);
  const cells = new Map<string, typeof rows[number]>();
  for (const row of rows) {
    const key = row.x + ',' + row.z;
    if (!cells.has(key) || cells.get(key)!.peak < row.peak) cells.set(key, row);
  }
  return {
    xs: axis(rows.map(r => r.x)), zs: axis(rows.map(r => r.z)), cells,
    layers: [...new Set(all.map(r => r.y))].sort((a,b) => a - b),
  };
}
