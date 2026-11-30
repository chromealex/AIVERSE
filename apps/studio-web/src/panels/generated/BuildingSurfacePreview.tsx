// Extracted subcomponents for BuildingGeneratorPanel:
// 1. BuildingSurfacePreview — renders and publishes procedural PBR material slot maps.
// 2. GraphFeatureEditor — inline numeric feature editor inside the Structure Graph view.

import { useEffect, useState } from 'react';
import { invoke, nativeConnected } from '../../bridge';
import type {
  StudioBuildingFeature,
  StudioBuildingStyle,
  StudioBuildingSurfacePreview,
} from '../../types';
import {
  StudioAlert,
  StudioButton,
  StudioEmptyState,
  StudioField,
  StudioInput,
  StudioSection,
  StudioSelect,
} from '../../ui';
import { asNumber, explainError, PROPERTY_LABELS } from './BuildingStarterTemplates';

export function BuildingSurfacePreview({
  style,
  visible,
  resolution,
  projectLoaded,
  onPublished,
}: {
  style: StudioBuildingStyle | undefined;
  visible: boolean;
  resolution: 128 | 256 | 512;
  projectLoaded: boolean;
  onPublished: () => void;
}) {
  const slots = Object.keys(style?.surfaces ?? {}).filter(
    (slot) => !!style?.surfaces?.[slot]?.pattern
  );
  const [selected, setSelected] = useState('');
  const slot = slots.includes(selected) ? selected : slots[0] ?? '';
  const [result, setResult] = useState<StudioBuildingSurfacePreview | null>(null);
  const [error, setError] = useState('');
  const [busy, setBusy] = useState(false);
  const styleId = style?.id ?? '';
  const [name, setName] = useState('');
  const [publishing, setPublishing] = useState(false);
  const [published, setPublished] = useState('');
  const defaultName = ('building-' + styleId + '-' + slot + '-' + resolution).slice(0, 64);
  const publishName = name || defaultName;

  const publish = async () => {
    if (publishing || !projectLoaded || !slot || !nativeConnected()) return;
    setPublishing(true);
    setError('');
    setPublished('');
    try {
      const reply = await invoke('studio.buildingPublishMaterial', {
        style: styleId,
        slot,
        name: publishName,
        resolution,
      });
      setPublished(reply.name + ' · ' + reply.assets.length + ' new textures');
      onPublished();
      window.dispatchEvent(new Event('studio:assets-changed'));
      void invoke('studio.windowBroadcast', {
        event: 'ui.assetsChanged',
        payload: { path: reply.path },
      }).catch(() => {});
    } catch (e) {
      setError(explainError(e));
    } finally {
      setPublishing(false);
    }
  };

  useEffect(() => {
    setResult(null);
    setError('');
    setBusy(false);
    if (!visible || !styleId || !slot || !nativeConnected()) return;
    let alive = true;
    setBusy(true);
    void invoke('studio.buildingSurfacePreview', { style: styleId, slot, resolution })
      .then((value) => {
        if (!alive) return;
        if (value.style !== styleId || value.slot !== slot || value.resolution !== resolution) {
          throw Error('Texture preview identity mismatch');
        }
        setResult(value);
      })
      .catch((e) => {
        if (alive) setError(explainError(e));
      })
      .finally(() => {
        if (alive) setBusy(false);
      });
    return () => {
      alive = false;
    };
  }, [styleId, slot, visible, resolution]);

  const current =
    result?.style === styleId && result.slot === slot && result.resolution === resolution
      ? result
      : null;

  return (
    <StudioSection title="Generated PBR textures">
      {!slot ? (
        <StudioEmptyState
          title="No procedural surface"
          description="This style has no procedural surface patterns."
        />
      ) : (
        <>
          <StudioField label="Material slot" htmlFor="abg-surface-slot">
            <StudioSelect
              id="abg-surface-slot"
              value={slot}
              onChange={(e) => setSelected(e.target.value)}
            >
              {slots.map((s) => (
                <option value={s} key={s}>
                  {s} · {style?.surfaces?.[s]?.pattern}
                </option>
              ))}
            </StudioSelect>
          </StudioField>
          {busy && <small>Generating native PBR maps…</small>}
          {error && <StudioAlert tone="danger">{error}</StudioAlert>}
          {current && (
            <div className="abg__surface-grid">
              {current.maps.map((map) => (
                <figure key={map.channel}>
                  <img
                    src={map.url}
                    alt={map.label + ' generated texture'}
                    width={128}
                    height={128}
                  />
                  <figcaption>{map.label}</figcaption>
                </figure>
              ))}
            </div>
          )}
          <StudioField label="Reusable material name" htmlFor="abg-publish-material">
            <StudioInput
              id="abg-publish-material"
              value={publishName}
              disabled={publishing}
              onChange={(e) => setName(e.target.value)}
            />
          </StudioField>
          <StudioButton
            disabled={
              !projectLoaded ||
              publishing ||
              !nativeConnected() ||
              !/^[a-zA-Z0-9_-]{1,64}$/.test(publishName)
            }
            onClick={() => void publish()}
          >
            {publishing ? 'Publishing…' : 'Publish textures + material'}
          </StudioButton>
          {published && <small>{published}</small>}
          <small className="abg__note">
            Publishes the authored style slot, not a seed palette or project override. Existing
            names are never replaced.
          </small>
          <small className="abg__note">
            Actual native style maps (including material cavity AO) · {resolution} × {resolution} ·
            deterministic material seed. Base Color is neutral modulation of the authored tint.
            Imported project textures override corresponding channels; GLB embeds the generated
            PNGs for remaining channels.
          </small>
        </>
      )}
    </StudioSection>
  );
}

type GraphNumericField = 'width' | 'height' | 'depth' | 'open' | 'position' | 'positionZ';

export function GraphFeatureEditor({
  feature,
  disabled,
  onApply,
}: {
  feature: StudioBuildingFeature;
  disabled: boolean;
  onApply: (patch: Partial<StudioBuildingFeature>) => void;
}) {
  const planar = ['sliding-roof', 'stairs', 'elevator'].includes(feature.kind);
  const fields: GraphNumericField[] = [
    'width',
    planar ? 'depth' : 'height',
    'position',
    ...(planar ? (['positionZ'] as const) : []),
    ...(!['window', 'stairs', 'elevator'].includes(feature.kind) ? (['open'] as const) : []),
  ];
  const [draft, setDraft] = useState<Partial<Record<GraphNumericField, string>>>({});
  const valid = (key: GraphNumericField, value: number) =>
    Number.isFinite(value) &&
    (key === 'open'
      ? value >= 0 && value <= 1
      : key === 'position' || key === 'positionZ'
      ? value === -1 || value >= 0
      : value > 0) &&
    value <= 160;
  const changes = Object.entries(draft) as [GraphNumericField, string][];
  const canApply = changes.length > 0 && changes.every(([key, raw]) => valid(key, asNumber(raw)));

  return (
    <div className="au-stack">
      <strong>Edit source feature · {PROPERTY_LABELS[feature.kind]}</strong>
      <div className="abg__fields">
        {fields.map((key) => (
          <StudioField key={key} label={key} htmlFor={'graph-feature-' + key}>
            <StudioInput
              id={'graph-feature-' + key}
              type="number"
              step={0.1}
              value={draft[key] ?? String(feature[key])}
              disabled={disabled}
              onChange={(e) => setDraft((old) => ({ ...old, [key]: e.target.value }))}
            />
          </StudioField>
        ))}
      </div>
      <small>
        Apply changes to the owner recipe; regenerate the candidate to inspect the new geometry.
        Native validation remains authoritative.
      </small>
      <StudioButton
        size="sm"
        disabled={disabled || !canApply}
        onClick={() =>
          onApply(Object.fromEntries(changes.map(([key, raw]) => [key, asNumber(raw)])))
        }
      >
        Apply feature draft
      </StudioButton>
    </div>
  );
}
