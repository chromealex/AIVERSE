# Stage 4f — device settings and effective bindings

Implementation e1a2d42780452a614a611be2260786965542684f; branch feature/studio-preview-sessions.

Studio Input panel now edits the shared keyboard/mouse/preview gamepad profile with conflict checks and reset. Native/HTML5 main Scene uses effective mouse button and fly capture; left selection and physical Shift+RMB context menu remain fixed. Preview open reply returns device settings and the React viewport displays the effective mapping. Fixed globe navigation to admit swapped look on middle mouse. Corrected regression fixture PadButton namespace.

Native/TS/GPU tests NOT RUN (container git ls-remote failed DNS). Next update Hospital hint display using effective session device metadata, then implement main Scene gamepad/touch routing. No main merge or release.
