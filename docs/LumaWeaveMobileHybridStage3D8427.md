# Stage 3D.8.4.27

Commit 851c463bdf220aa47eabf6a94ebd1ac62f5069e7 adds persistent level/page storage buffers, CPU mirrors, changed contiguous range uploads, logical allocation/transfer budgets and explicit fence lifetime. Fixed descriptor counts; partial failure invalidates handles. Host must pair descriptors with exact immutable atlas snapshot, mark all uses and submit pending operations. Double buffering, GPU per-page revisions, signed retention and native integration pending. No builds/tests or main merge.
