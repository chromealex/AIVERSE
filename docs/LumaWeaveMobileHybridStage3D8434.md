# Stage 3D.8.4.34

Commit a6edb2acebbb0998c6516bfd9f71a02901b09998 adds bounded pending publication queue with snapshot/page/slot identity, duplicate rejection, fence-gated collection, revision/format revalidation and independent metadata readback callback. Missing readback remains pending; stale or invalid results retire after fence. Host retains leases and implements readback/publish/retire. Bootstrap, actual Metal/Vulkan readback and coordinator integration pending. Collection budget limits completed candidates, not total scan length. No builds/tests or main merge.
