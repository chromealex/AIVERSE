# Stage 3D.8.4.3

Commit f714c04b076b5673ad4d1fde3a08e411338b057e adds world/region/tick volume snapshot, entity/generation/revision metadata and bounded ordered CSG evaluation against a signed base field. Complete immutable snapshot and matching coordinate frame are host requirements. Order is semantically significant; no spatial pruning or arbitrary CSG tree yet. Native ECS/Caverns producer, dirty journal, GPU packing and tests pending. No builds or main merge.
