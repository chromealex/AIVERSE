# material-contact-sound

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Modes of a shape by finite elements, blow by Hertz' theory, scraping and rolling from the surface profile, and a PHYSIS scene that is heard by itself. Presentation only: the physics is read and moves bit for bit the same. Clips go through the existing bank and mixer.

**Files.** `engine/audio/contact/ContactSound.h`, `engine/audio/contact/ModalShape.h`, `engine/audio/contact/PhysicsSound.h`; document `docs/contact-sound.md`, skill `aiverse-contact-sound`, page `demos/contact-sound`.

**Checked.** Tests `contact_sound*` and the operations over MCP: `docs/evidence/material-contact-sound-520.json`, `docs/evidence/systems-520-studio.json`. Run on Linux x64 with gcc and in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** Peak level is too high at large speeds; air inside hollow bodies does not resonate.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
