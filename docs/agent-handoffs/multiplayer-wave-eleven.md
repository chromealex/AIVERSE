
fdd69e6ac024ff05775230dcbb9d28c544038eca - docs/agents/feature-policy.json, docs/features/multiplayer-wave-eleven.json and docs/devlog. Feed and privacy checks passed. Next implement signed lockstep checkpoint transfer and ECS restore.

15aea158313c0fc186fbc85f536aab368820e626 - engine/net/server/{Server.h,ServerHosted.cpp,ServerMatch.cpp,BattleControl.cpp}. Signed control checkpoints and history restore. Diff and privacy checks passed. Next build aiverse_server and test transfer.

d64f6515d16601a01ef10075b04da2a9554ae156 - apps/client/ClientScript.cpp, engine/net/{NetClient,Rollback}.*, engine/net/online/OnlineLua.*, tests/ecs_cow_rollback_session_test.cpp and tests/online/online_client_tests.cpp. Server built. Diff and privacy checks passed. Next verify native continuation and fresh ticket delivery.
