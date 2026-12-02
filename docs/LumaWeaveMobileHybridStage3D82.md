# Stage 3D.8.2

Commit dbab2a4a950c6aecc3756182a56a19816790aea9 adds generic cluster proxy collection with region filtering, residency, revision, coverage, finite triangle checks, triangle budget and maximum source error propagation. Host must supply a complete hierarchy cut and certified two-sided surface approximation error; empty cut is only valid for certified empty region. No actual STRATA producer, hierarchy selection, revision journal integration or tests yet. No main merge.
