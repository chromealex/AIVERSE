# Stage 4.3C

09360f8c25cab05ded74ae6f59148bd9600890e1 adds RGBA16F storage atlas allocation, layout validation, Metal/Vulkan pipeline creation and checked partial update dispatch with ray capacity and integration operation budget. Uses nearest filtering pending explicit seam-aware sampling. Caller owns initialization, actual texture dimensions, fences and destruction; no resource owner or temporal history yet. No builds/tests or main merge. Next: visibility moments and resource lifetime owner.
