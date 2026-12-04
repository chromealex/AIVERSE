Head f0bdf55a31be3f8cc4482c24fe51b4d3cc051c27, 2026-12-04.
docs/evidence/strata-opaque-20261204.{json,log.txt} passed on 17e680e79.
The readiness check correctly rejected the earlier receipt because its
manifest pointer was unchanged. No runtime effect. Next update the reference
and rerun readiness and compliance.
