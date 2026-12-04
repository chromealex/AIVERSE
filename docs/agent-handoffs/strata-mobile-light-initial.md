# Mobile forward lighting, 2026-12-04

Base 791a98414b93c3f5a611daf4150958ed3e23a747 on codex/strata-mobile-light-dec04.
Keep the original model, camera path, render scale, taps and all scene effects.
Specialize the active GLES single-compare, no-grid path in existing owners.
General variants must remain usable when a camera or quality changes.
Only an external diagnostic prototype ran on Galaxy A05s. Production tests pending.
Next implement and validate actual draws including re-selection and pixel parity.
