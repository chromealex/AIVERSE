# Stage 3D.8.4.36

Commit 31ed8ab8792cecb25e58ec7f9443fdcb4c73083c adds SdfPageReadback using existing branch gfx::Device::readBufferAsync. Full page-table readback bounded by bytes, exact payload size, shared callback state, snapshot/page lookup for pending publications, explicit failed/reset states. Host retains GPU buffer and schedules request inside frame outside encoders. Range readback and native bootstrap/streaming call sites pending; actual Metal/Vulkan backend behavior not tested. No builds/tests or main merge.
