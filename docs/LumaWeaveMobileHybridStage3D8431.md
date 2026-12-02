# Stage 3D.8.4.31

Commit 5936e714663e49a710a574861de6f45d2d21b0de adds SdfSnapshotCoordinator joining double atlas and descriptor uploads with monotonic snapshot identity, shared write fence, coordinated promotion and paired read leases. Asymmetric promotion fails closed until GPU-idle reset. Host still generates/copies atlas data, certifies correspondence, submits ordered fences and supplies separate atlas/descriptor budgets. Signed retention and native dispatch integration pending. No builds/tests or main merge.
