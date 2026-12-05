# Studio scene · rigid model transparency

Branch feature/studio-plugin-dependencies, base 45d42b99c416232f04e0ccc50f139a3597481a16. Render owner, existing scene preview.
StudioScene rejected entire static assets containing BLEND primitives. Preserve rigid geometry checks and let Renderer3D compose the authored material. Test the existing Scene capture operation with mixed transparent and opaque geometry. Check both sides of a window and compare to the player. CPU picking remains geometric. Verification pending.
