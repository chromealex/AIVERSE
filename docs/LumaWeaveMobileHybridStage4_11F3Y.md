# Stage 4.11F.3Y

a98f0c68a88086a07db69547646a60c9aded76f1 adds optional GPU light grid to runtime begin, captures list width, tiles by that width, selects indexed/dense dispatch and aborts on width changes. Caller must keep index identity, mode, revision and light snapshot immutable for entire update; width equality alone does not establish identity. Zero-width and zero-light updates still rejected. Automatic coordinate certification, directional lights, resource ownership integration and native host invocation remain pending. No builds/tests or main merge.
