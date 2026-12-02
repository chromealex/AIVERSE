# Stage 3D.8.3.4

Commit 9d7e670859259116585dde86ae425d5600232ab3 adds inclusive dirty vertex rectangle updates, adjacent cell expansion, ancestor propagation, preflight cell-work budget and finite sample validation before mutation. Caller supplies complete updated height snapshot and guarantees no changes outside rectangle; owner must serialize queries/updates. Budget counts cells, not elapsed time. Heightfield slope refresh, geometry journal integration, native Earthworks/NEREID/PHYSIS producers and GPU upload remain pending. No builds/tests or main merge.
