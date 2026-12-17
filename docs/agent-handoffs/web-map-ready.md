# Web map readiness

Base d3674b359f. Reuse existing map loading, shader readiness and progress smoothing. Avoid repeated view footprint calculations and stop waiting for progress easing after web resources finish. Verify map progress timing on CPU and compile the client.

c98a1cc85551b1baa041b60734763f0a02fd5423 — docs/features/web-map-ready.json and docs/devlog/systems.json. Feed generation and staged privacy check passed. Next remove the progress tail and test under frame budgets.
