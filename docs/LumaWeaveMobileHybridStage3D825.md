# Stage 3D.8.2.5

Commit 6f0f0f64875418f83a1d7c5dfeae7f05ab56feff extends native STRATA SDF adapter with index-provider callback and logicalIndexCount validation, preserving original CPU-index overload. Provider can supply verified archive pages after CPU payload discard; exact returned count and vertex indices checked. Actual .strataidx reader/async worker hookup and conservative surface certificate generation remain pending. Provider must return verified source-matching indices and avoid blocking render thread. No builds/tests or main merge.
