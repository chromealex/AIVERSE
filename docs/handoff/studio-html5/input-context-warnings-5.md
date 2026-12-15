# InputFlow 5.0 • Same-context binding warnings

Continued the registered inputflow-xr branch claude/project-thread-0lvhp4 at 50546cf22678fa64a5ec4dd519b3f412a0e063bb. A fresh merge of origin/main 5e16bb08056b090641b4e183bd44704665a82990 confirmed it was already included. No matching work in 198 registered trees or four open PRs. Roadmap inputflow/xr-ar remains in progress.

The parity inventory links Input to apps/editor/windows/InputWindow.cpp. It flags duplicate controls within each context even when that context is disabled. The WebView manual report considers active contexts together and misses this case. Add a scoped read using studio.inputConflicts on an isolated active copy. Keep the existing binding resolver, context states and manual cross-context diagnostics. Verify inactive XR.UI, left and right hands, draft updates and persistence with an isolated native Studio profile, without devices.
