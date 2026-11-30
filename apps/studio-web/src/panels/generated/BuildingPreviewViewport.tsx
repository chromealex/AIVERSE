// Reusable interactive 3D preview viewport shared between Building and Bridge tabs.

import { useRef, type MutableRefObject } from 'react';
import { StudioAlert, StudioButton, StudioEmptyState, StudioSection } from '../../ui';

export interface PreviewCamera {
  yaw: number;
  pitch: number;
  zoom: number;
  panX: number;
  panY: number;
}

export interface LivePreviewState {
  token: string;
  url: string;
  key: string;
}

export interface BuildingPreviewViewportProps {
  kind: 'building' | 'bridge';
  livePreview: LivePreviewState | null;
  expectedKey: string;
  canPreview: boolean;
  previewBusy: boolean;
  cameraBusy: boolean;
  viewCamera: PreviewCamera;
  desiredCameraRef: MutableRefObject<PreviewCamera>;
  onUpdateCamera: (next: PreviewCamera) => void;
  onTriggerPreview: () => void;
}

export function BuildingPreviewViewport({
  kind,
  livePreview,
  expectedKey,
  canPreview,
  previewBusy,
  cameraBusy,
  viewCamera,
  desiredCameraRef,
  onUpdateCamera,
  onTriggerPreview,
}: BuildingPreviewViewportProps) {
  const dragView = useRef<{ x: number; y: number; pan: boolean } | null>(null);
  const isStale = Boolean(livePreview && livePreview.key !== expectedKey);
  const resetCam: PreviewCamera =
    kind === 'bridge'
      ? { yaw: 0.75, pitch: 0.38, zoom: 1.15, panX: 0, panY: 0 }
      : { yaw: 0.65, pitch: 0.42, zoom: 1, panX: 0, panY: 0 };

  return (
    <StudioSection
      title={kind === 'bridge' ? 'Bridge 3D preview' : 'Building 3D preview'}
      className="abg__preview"
    >
      {livePreview ? (
        <>
          <div
            className="abg__preview-frame"
            onPointerDown={(e) => {
              if (!previewBusy && (e.button === 0 || e.button === 1)) {
                e.preventDefault();
                dragView.current = { x: e.clientX, y: e.clientY, pan: e.shiftKey || e.button === 1 };
                e.currentTarget.setPointerCapture(e.pointerId);
              }
            }}
            onPointerMove={(e) => {
              const start = dragView.current;
              if (!start || previewBusy) return;
              const dx = e.clientX - start.x;
              const dy = e.clientY - start.y;
              dragView.current = { x: e.clientX, y: e.clientY, pan: start.pan };
              const v = desiredCameraRef.current;
              if (start.pan) {
                onUpdateCamera({
                  ...v,
                  panX: Math.max(-2, Math.min(2, v.panX - dx * 0.006 * v.zoom)),
                  panY: Math.max(-2, Math.min(2, v.panY + dy * 0.006 * v.zoom)),
                });
              } else {
                onUpdateCamera({
                  ...v,
                  yaw: (v.yaw + dx * 0.012) % 6.2831853,
                  pitch: Math.max(-1.35, Math.min(1.35, v.pitch + dy * 0.012)),
                });
              }
            }}
            onWheel={(e) => {
              const v = desiredCameraRef.current;
              onUpdateCamera({
                ...v,
                zoom: Math.max(0.55, Math.min(2.5, v.zoom * Math.exp(e.deltaY * 0.0015))),
              });
            }}
            onPointerCancel={() => {
              dragView.current = null;
            }}
            onLostPointerCapture={() => {
              dragView.current = null;
            }}
            onPointerUp={() => {
              dragView.current = null;
            }}
          >
            <img
              src={livePreview.url}
              alt={
                kind === 'bridge'
                  ? 'Native generated bridge preview'
                  : 'Native generated building preview'
              }
              draggable={false}
            />
            {(previewBusy || cameraBusy) && (
              <span className="abg__preview-busy">Rendering…</span>
            )}
          </div>
          <div className="abg__actions">
            <StudioButton
              size="sm"
              disabled={previewBusy}
              onClick={() => onUpdateCamera({ ...viewCamera, yaw: viewCamera.yaw - 0.4 })}
            >
              Rotate left
            </StudioButton>
            <StudioButton
              size="sm"
              disabled={previewBusy}
              onClick={() => onUpdateCamera({ ...viewCamera, yaw: viewCamera.yaw + 0.4 })}
            >
              Rotate right
            </StudioButton>
            <StudioButton
              size="sm"
              disabled={previewBusy || viewCamera.zoom <= 0.55}
              onClick={() =>
                onUpdateCamera({ ...viewCamera, zoom: Math.max(0.55, viewCamera.zoom * 0.8) })
              }
            >
              Zoom in
            </StudioButton>
            <StudioButton
              size="sm"
              disabled={previewBusy || viewCamera.zoom >= 2.5}
              onClick={() =>
                onUpdateCamera({ ...viewCamera, zoom: Math.min(2.5, viewCamera.zoom * 1.25) })
              }
            >
              Zoom out
            </StudioButton>
            <StudioButton
              size="sm"
              disabled={previewBusy}
              onClick={() => onUpdateCamera(resetCam)}
            >
              Reset view
            </StudioButton>
          </div>
          {isStale && (
            <StudioAlert tone="warning">
              Parameters changed. Click Preview 3D to refresh the model.
            </StudioAlert>
          )}
          <small className="abg__note">
            Drag to orbit · Shift-drag or middle button to pan · wheel to zoom. Rendered
            independently of the Scene viewport.
          </small>
        </>
      ) : (
        <StudioEmptyState
          title={kind === 'bridge' ? 'Preview a bridge' : 'Preview a building'}
          description="Render the current procedural mesh here without modifying the Scene."
          action={
            <StudioButton disabled={!canPreview} onClick={onTriggerPreview}>
              {kind === 'bridge' ? 'Preview Bridge 3D' : 'Preview 3D'}
            </StudioButton>
          }
        />
      )}
    </StudioSection>
  );
}
