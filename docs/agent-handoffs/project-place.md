# Project Place scenes

Base d665fbac83. Studio owns scene selection and launch validation. Reuse Place without a second physics host. Test sample compatibility, project change, traversal, missing files, reconnect and stop.

4dba4a27d181b3288aec3d82c41c79cdbc7627ee — docs/features/project-place.json and docs/devlog/systems.json. Site feed regenerated, staged diff and privacy scan passed. Next implement Studio group discovery and project validation.

d69f4dd36ec39ac337a3348fffc7b31c967583b5 — StudioPlaceGroup.h, StudioHost.cpp and StudioSessionTests.cpp. Staged diff and privacy scan passed. Native build started. Next connect Game panel, run session tests and exercise a real project launch.

17edd0541f076ddb1ffbd53fc44326ecc01f541f — GamePanel.tsx, PlaceGroup.tsx and typed bridge/mock. Diff and privacy checks passed. Next typecheck, bundle and run web tests plus the project scene fixture.
