# Stage 3D.8.3.16

Commits ee198500d7b5c3b4e601d38dfc168945e1ef571d and 288e850d930c5d5cc97fc239d19f2c61fff207d9 add rationalized regional radial offset shader helper and CPU parameter packing, plus checked RHI dispatch for existing six-face planetary kernel. Precision helper is not yet invoked by kernel; host must certify FP32 errors and frame. Regional height streaming, compensated kernel integration, atlas pipeline and hardware tests pending. No builds or main merge.
