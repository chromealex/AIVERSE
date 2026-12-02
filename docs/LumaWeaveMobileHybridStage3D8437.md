# Stage 3D.8.4.37

Commit f97f250fe511884e02fdef1b282aac8beabcb773 adds SdfAsyncRuntime joining bootstrap, native asynchronous page readback and snapshot coordinator. Start encodes generation and queues readback; poll waits for readback and generation fence, invokes host descriptor validation/build, and submits publication. Failed readback cancels after fence. Host owns generation, authoritative validation, ordered submission and promotion. Retained-copy streaming and publication queue integration still pending; native renderer call sites absent. No builds/tests or main merge.
