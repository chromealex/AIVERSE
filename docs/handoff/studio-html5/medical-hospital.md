# Hospital Lab

The optional Medical SDK mounts HospitalLab.tsx in the Modeling extension and uses the project-bound studio.op bridge. ClinicalWorkspace owns the header, inspector, content and timeline. See [the guide](../../medical-hospital.md). The native planning document owns all input state. Keep route, flow and comparison reports read-only. The capture endpoint returns one consistent set of attachments for each tick. The WKWebView exercise is apps/studio-web/tests/hospitalLab.tsx.
