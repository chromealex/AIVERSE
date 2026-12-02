# Stage 3D.7.8

Commit 0c6c86cef78246eb97757026534f49befd69d4f9 adds CPU minimum-distance composition with finite truncation radius and GPU packet composition under synthetic root, rebasing node and triangle indices, checking payload budget and propagating maximum coordinate error. Null CPU tree means certified empty; GPU composition requires two nonempty trusted exports in identical coordinate frame. Full packet copy, no incremental upload or native registry integration. CPU visit limit applies per tree. No builds/tests or main merge.
