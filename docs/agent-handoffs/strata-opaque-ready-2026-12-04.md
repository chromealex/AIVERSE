Head 3f67877d68119a7c1c1252ab2af7b28e8c943e26 on 2026-12-04.
docs/features/strata-unlit-render.json now references the complete receipt.
check_feature.py --ready and audit_compliance.py --base origin/main each
passed with one manifest and zero errors. No format or runtime change.
Next run the full Mac quick gate on this candidate. The 30 fps target
remains open and is not part of the structural readiness verdict.
