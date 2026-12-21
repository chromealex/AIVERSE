# Second QA wave for 5.1.0

## Desktop native coverage

fd0c43c7a4a4c2b5c945e8b85d682a4f53811ddd updates the platform dimension
of docs/features/asset-license-ledger.json and flito-image-to-3d.json.
[The extraction](../evidence/desktop-qa-773b14710f.json) verified the
commit and 19 exact CTest passes per job in [CI](https://github.com/chromealex/AIVERSE/actions/runs/50811636520).
Both asset_license_import and asset_license_workspace ran on all five.
The latter requires splatconv and aiversemcp. Only synthetic exports
were used. The tool does not verify actual legal rights. No model
inference or real FLiTo export was tested. Keep Studio and release
acceptance separate. Next measure native audit performance.
