---
name: aiverse-store-kit
description: Store listing and store art for an AIVERSE game - fact sheet read from the build, name, 80-character short description, full description, captions and alt text, screenshot posters with a real engine capture pasted into a generated frame, icon and feature graphic, checked against store limits.
---

# Store kit

A listing converts people who already arrived and tells them what they get. Every claim is true of the
current build, and every screenshot shows the real game. Store limits below are Google Play's as of
2026-10; re-read the store's metadata policy and preview-asset pages before a launch.

## 1. Fact sheet from the build, before a word is written

Read counts, modes, ads, purchases, internet use and permissions from the built version
(`skills/workflow/aiverse-release-build`), not from the design document. A count is what ships today ("40+"
only with 40 or more). "No ads", "offline" and "no internet" are tested on the build. Planned social
features are cut. No superlatives, rankings, ratings, download counts, prices, promo words, "new", the year,
other games' names, real people or characters you do not own.

## 2. Text

| Field | Limit | Job |
|---|---|---|
| name | 30 characters | the game's current name; no emoji, rank or promo words |
| short description | 80 characters | genre + fantasy or loop + one difference. Shapes: loop in verbs; "from X to Y"; odd premise + genre; promise + proof |
| full description | 4,000 characters | hook (about 200 characters, must work alone), genre and loop, the ladder of goals, five to nine verb-led feature lines with real counts, the genre's honesty paragraph, how it plays, good to know (ads, purchases, internet, permissions), support last |
| alt text | 140 characters per screenshot | what the frame shows |

No Markdown the store does not render, no keyword blocks, no unattributed testimonials. One voice to the
end; keywords as people say them; mechanics in plain words. Proofread captions letter by letter.

## 3. Screenshots: a poster with a hole in it

1. Plan up to eight frames that tell the loop in order: promise, loop, the genre's turn, the ladder, depth,
   variety, characters, long game (only what ships). The first three sell the game alone. One caption per
   frame, two to six words, under 20 % of the image. The owner rules the set and approves poster 1 before
   the rest.
2. Capture the real game at store size with the engine: `device_set` to the store aspect, `play_start` from
   a throwaway save (never the player's), `view_screenshot {window: game}`; menus with `ui_preview`.
   Open every shot; pick from a contact sheet.
3. An image model draws the frame, headline and a character taken from the game's own art, with the screen
   as one flat pure-magenta (#FF00FF) rectangle at about 60 % of the width, at 16:9 (or 9:16), with the
   lettering style named in every prompt. One chat per set so the style holds.
4. Paste the capture in:
   `python3 tools/store/composite.py poster.png capture.png out.png --size 1920x1080`
   It replaces only magenta and its anti-aliased rim (art drawn over the screen stays on top), refuses two
   screens, a sparse box or an aspect crop that cuts the screen, fits the capture whole on dark, writes RGB
   without alpha at exactly the size and prints the screen box, scale and "no magenta left". A run that
   failed or printed nothing has verified nothing.
5. Store limits: screenshots 320-3,840 px per side, long side at most twice the short, JPEG or 24-bit PNG
   without alpha, 2-8 per device type, at least 3 at 1920x1080 or 1080x1920 for recommendation slots.

## 4. Icon and feature graphic

Drawn in the same chat as the posters. Icon 512x512 32-bit PNG under 1,024 KB, no text, the face inside the
central 80 %; check it at 96 and 48 px under a rounded mask. Feature graphic 1024x500 without alpha:
draw 16:9 with everything important in the middle 85 % of the height, crop the band at 2.048:1, scale.

## 5. Deliver

The whole set as one contact sheet (same character and frame, captions readable at thumbnail size), text
lengths counted by script, every claim ticked against the fact sheet. Keep store PNGs out of folders the
game export packs. Commit the kit with the owner's yes.

Code: `tools/store/composite.py` (tests `tools/store/test_composite.py`, needs Pillow and NumPy).
No library target.
