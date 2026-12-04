# Metal mesh performance on M3 Ultra

Started from 4607f88121c9100068592da44ac1061ac02adfdd. Keep the existing 368-byte rigid draw, v3 editor assets and the indexed compatibility path. Reduce per-vertex Metal output and test group sizes and conservative visibility rejection. Compare the same geometry and camera sequence using tools/strata/metal-hiz-scene.py --mode mesh. Require actual hardware dispatch counters and byte-identical captures. Report GPU and wall time separately. Feature remains in progress pending evidence and the integrated gate.
