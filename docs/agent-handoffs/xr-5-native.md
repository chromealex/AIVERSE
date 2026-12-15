# XR 5.0 • X10b/X10c and X8f follow-up

Roadmap inputflow/xr-ar remains in progress for 5.0.0. The remaining platform checks are listed in docs/agents/xr.md.
Continued claude/project-thread-0lvhp4 at a70561082c15bcee3486534f02c4948453f058b5 after checking 197 linked worktrees and four open PRs.
The previous commit was in main as #606. Merged main 5e16bb08056b090641b4e183bd44704665a82990 into the branch at 5148d86626af6dd86bac43850ab6bc7db184388a.

Verify the registered tools in a built standalone MCP and native StudioSession using synthetic recordings. Check the five readers on live ECS pools through StudioRuntimeInspect, the InputFlow simulator and the ARKit translation unit after the unified images() change. No camera, microphone, mobile device, or XR runtime is needed for these checks.

Pre-fix regression on the existing Mac aiversemcp binary using a reversed three-frame recording returned trackedSeconds = -3 instead of 2. Use the ordered ArRecordedBackend frames in the summary to align recording playback and tool output. Two XR read operations also lack the Studio read-only flag.
