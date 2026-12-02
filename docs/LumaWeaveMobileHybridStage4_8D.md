# Stage 4.8D

59cda81b9132115b03d1e04bc2f6f6479a96f0df adds paired history scrolling with revision and texel budget checks. 16d31ae2e455b5a96cb89474beb82ebda74f27ef adds CPU metadata remap with fresh records cleared. Caller must supply validated mapping from planDdgiScroll and coordinate publication with GPU metadata upload. Existing metadata sync invalidates all history on offset revision change, so scrolling history preservation is not yet end-to-end; a scroll-specific sync transaction is needed. Remap buffer ownership/upload and priority scheduling pending. No builds/tests or main merge.
