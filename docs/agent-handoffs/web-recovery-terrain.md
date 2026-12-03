# WebGL terrain, recovery and loading, issue 298

In progress on c6b187f8945b6bdb2fe73ca20b5375c8bbc068aa. Restore the shared boot lifecycle on GPU recreation, validate terrain links during tier selection, use the existing mobile GPU list and move model warmup into map loading. Preserve CSS input coordinates, explicit quality controls, checked buffer creation and native defaults. Verify boot replay, mobile resolution, shader fallback, actual context loss and first map frame on Chrome and physical mobile browsers. No new device support promise.
