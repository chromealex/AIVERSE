# Stage 4.11F.3O

beeb19e8bf6d6d74e3c86a7fc0ee753164b09caa adds Metal/GLSL visibility initialization and compact hit scatter, checked two-pass RHI dispatch, unknown retention for overflow and incomplete trace segments. Caller must supply matching successful trace results, unique source indices, actual buffer capacities and ordered synchronization. Visibility is float per candidate (-1 unknown, 0 blocked, 1 clear). Irradiance reduction and surfel publication remain pending. No builds/tests or main merge.
