# Stage 3B.2

77b6f83d64afc9562bc107a05e1c0bc45236f2be adds CPU virtual-to-physical residency map, pending/resident/retired/free slots, reservation tickets, revision checks, LRU candidate and fence quarantine. Call markUsed for every upload and every GPU reference before retirement; zero fence requires verified GPU idle. Publish only after upload ordering is established. Actual GPU page-table serialization, buffers, upload and shader lookup are pending. Payload budget excludes metadata. No builds/tests or main merge.
