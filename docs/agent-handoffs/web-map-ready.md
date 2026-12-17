# Web map readiness

Base d3674b359f. Reuse existing map loading, shader readiness and progress smoothing. Avoid repeated view footprint calculations and stop waiting for progress easing after web resources finish. Verify map progress timing on CPU and compile the client.
