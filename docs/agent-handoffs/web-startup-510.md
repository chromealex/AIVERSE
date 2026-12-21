# Web startup recheck for 5.1.0

Tested main 773b14710f9c5ed8d7ec6a7343a35e13c756c2af.
Stage a52101fc0e8d5dff9329a45a375356dcdbd65a66 refreshed the reports for
docs/features/web-map-ready.json, docs/features/web-transfer.json and
docs/features/web-parallel-bootstrap.json. All three failed provenance
before the repeat and passed check_feature.py --ready afterwards.

See docs/evidence/web-startup-773b14710f.json and its companion log.
On macOS, node syntax, Python preview server and staging tests passed,
including Brotli and validators. Both splash executables from the matching
Mac quick build passed in a separate scratch directory. The earlier Chrome
figures remain historical. Next check a cold and repeat visit using the
Release game-web artifact from Actions run 50811636520.
