# VIVID portrait · Iris, Omar and Nobody

One portrait entity using Renderer3D and the VIVID asset library. InputFlow routes
normalized controls to individual settings. The original bind model remains
unchanged while the renderer receives a private copy. The demo shows static edits
of age, left cheek pressure, initial moisture, pupil illumination and air temperature.
Each edit samples three seconds at 120 Hz, starting from the specified moisture
and 50% humidity. Set high moisture and move air temperature to −20 °C to see
frost on skin and strands. The expression control selects rest, smile, anger and surprise.
On full portraits the lips, brows, jaw and attached facial hair move
with the material response. Packs without the motion binding show
only the material response.

### Compare the Nobody ages

On a measured Nobody pack with eyelids, use the four links below
the age slider or append `#8`, `#24`, `#58` or `#90` to the demo URL.
Each link resets the face and expression, turns the camera to 15°,
sets the key to +16° and the pupil control to +18, and closes the
lids by 10% at 8 and 24 or 3% at 58 and 90. These are comparison
settings chosen in VIVID. Reset returns to the selected view.
Open without a fragment for the original 34-year starting pose.

The gaze control offsets both eyes horizontally by up to 12° from the
camera target. At zero each eye aims from its own shaped socket. The
Nobody profile adds its optical axis offsets. The catalog pair keeps
its own geometry. The edit rotates the eye surfaces, normals and
tangents together. Enable «Живой взгляд» for automatic horizontal
fixations. Models exported with all four eyelid targets also blink.
Use «Смыкание век» to set minimum closure manually. Reset restores
the still view. Iris has no measured eyelid targets.

The measured eyes reflect a finite studio key in their wet coat.
Rotate «Свет» or change gaze to move both reflections. Closing the
eyelids hides them. Compare with the pre-reflection build c2365ec6ac
at matching density using Pillow and the full portrait benchmark.

```sh
python3 tests/vivid/portrait_cornea.py "$PREVIOUS_FRAMES" "$CURRENT_FRAMES"
```

This checks both reflected highlights, partial occlusion, five complete
closures and unchanged pixels outside the eye region. The window models
the key's bright core. It does not trace individual reflected lashes.

## Choose the portrait before configuring

For [Nobody](https://github.com/EddizEge/nobody), generate the
[live asset](../../tools/vivid-creator/README.md#full-portrait-preview)
with `--eyes --skin --groom --shirt --relief --blink --complexion --strand-light`.
Use the following commands from the repository root with Fledge
wasm32-emscripten library output and Emscripten 6.0.13.

To preview Iris instead, verify and extract the
[CC0 vivid-heads 1.0.0 pack](https://github.com/chromealex/AIVERSE-PACKAGES/tree/main/characters/vivid-heads)
against its package manifest. Change the first line to point to
the directory containing VividHeads and looks.

```sh
portrait_assets="$PWD/build/nb-portrait/live"
emcmake cmake -S . -B "$BUILD_ROOT" -DCMAKE_BUILD_TYPE=Release \
  -DNEMI_BUILD_TOOLS=OFF -DNEMI_BUILD_TESTS=OFF -DNEMI_WEB_EXCEPTIONS=wasm \
  -DNEMI_ENABLE_CLOTH=ON -DNEMI_VIVID_FLEDGE="$FLEDGE" \
  -DNEMI_VIVID_DEMO_ASSETS="$portrait_assets"
cmake --build "$BUILD_ROOT" --target nemi_vivid_portrait
python3 -m http.server 8080 --bind 127.0.0.1 --directory "$BUILD_ROOT/portrait"
```

## Measured portrait

With `--strand-light`, rotate the key to inspect the reflection along
scalp and beard fibres. For the measured hair preview use the optional
`--age-groom` conversion in the linked guide and configure the build
with its live directory. The source compute pass runs offline. VIVID
interpolates strand shape and optical transmission with portrait age. The Renderer3D host preloads the Nobody model, its 34-year preset
and the MIT license. CMake substitutes the model title and credits.
Reconfigure when changing assets. This preview uses simplified strand
geometry and baked spectral colour maps. It has no free strand simulation
or original WebGPU lighting. The measured camera uses a
1.5 m orbit, 385 mm field height, 16° yaw and 3° pitch. The direct key,
fill and rim approximate the three studio boxes. Use «Поворот» to orbit ±40° around the
head. Eyes track the camera and the key follows 80% of its azimuth.
«Масштаб» narrows the lens field up to 3× at the same distance. The
two cheek regions use the home view calibration. Drag endpoints are
reprojected through a plane at eye depth, an approximation at steep
angles. «Сбросить» also restores the original framing.

For the age montage, try 12° at 100%. This is a comparison angle chosen
for the published stills. The interactive default remains 16°.
The browser bench records both views at ages 8, 24, 58 and 90.

Use «Свет» to rotate the key by ±60° around the head. «Зрачок»
adjusts pupil illumination independently. The key uses a fixed local
shadow volume and a 2048² directional map. Only skin adds receiver
diffusion. The point fill and rim remain fixed while the key moves.
Reset returns the light to the home camera setup. Iris keeps the
original unshadowed key.

The measured demo approximates the broad HEYKEL key with one shadowed
direction at −50° azimuth and 42° elevation before camera follow.
The original box centre is at −44° and 43°. The same intensity and
fill settings apply at every age. To check a new build, use the same
full export and browser with DPR 1 for both captures. The baseline
for this calibration is the hair lighting revision 3f9e7bf458.

```sh
python3 tests/vivid/portrait_balance.py "$NOBODY_SOURCE/docs/ages.jpg" "$PREVIOUS_FRAMES" "$CURRENT_FRAMES"
```

With Pillow installed, this compares mean luminance at seven landmarks
and 161 grid positions used for calibration. It reports eight more
patches separately. Their aggregate can improve while one age gets
worse. The comparison measures exposure in the home view only.

Open the root URL. Use Home and End on the focused age range. Check both eyes,
hair and jaw, then compare the left cheek against the other side. Reset returns
the original 34-year-old profile. Press either cheek, pull diagonally and release.
The first contact selects a side until pointer release, capture loss or blur.
Dragging from the nose must leave the image unchanged. Repeat after reloading.

The build embeds just the requested model and its referenced files. The catalog
stores mesh data for multiple appearances in a shared binary, so the preload
is large. Keep generated files out of source control. Each cheek retains its own volume state. The demo samples the
current grip at 120 Hz, with up to 12 ticks per frame. Release the pointer
and watch the tissue return and dry skin regain its colour. Re-grab either
side during the two-second recovery. The left pressure slider supplies the
resting pressure. The benchmark compares held, recovering and final frames
on both sides before and after reload.

At 20 °C set the initial moisture to maximum and watch the cheeks. The three
second sample sets the film level. Individual beads continue moving at that
level until another exposure is selected. Compare two frames at −20 °C and
again after reset. Neither frozen nor dry skin should show moving highlights.

## Edit latency

The measured portrait requests WebGL canvas MSAA for subpixel hair.
The direct Renderer3D pass also uses device pixel density with a default
1280² pixel budget. The web host retains its mobile limits. Normalized
pointer coordinates stay relative to the CSS rectangle. Use `VIVID_DPR=2`
for the desktop high-density benchmark or `VIVID_DPR=3` to check the cap. The browser chooses the
sample count and can decline it. Iris retains the single-sample default.
Set `NEMI_WEB_CANVAS_MSAA=0` in the Emscripten environment before startup
to compare coverage. The benchmark expects the default settings.

With Chrome and Playwright installed, run from the engine root.

```sh
node tests/vivid/portrait_bench.cjs "$BUILD_ROOT/portrait"
```

An optional second argument names a local output directory for PNG
captures. Use the same Chrome and hardware on both revisions. The test
starts a loopback server and repeats the edits after reload. It samples
8, 90, 16, 24, 58, 45 and 80 years, then resets to 34. Timings start at
the range input event. Upload is the first WebGL array buffer update,
submit is the engine callback after the render pass, and RAF is the
next browser animation callback. None measures GPU completion. Startup
uses local files and does not predict download time on a public host.

For a full export, set `VIVID_REQUIRE_BLINK=1` for the benchmark.
It closes and opens the eyes before editing any material. Both this
first blink and subsequent closures after changing age must reuse
the morph programs. Compare the first ready time as well, since these
programs are selected at initial draw.

The benchmark counts WebGL program links between input and submission
on each visit. Each age edit can link one program per pass
(colour and, on Nobody, shadow). Dry
cheek pressure and light edits must reuse the loaded programs.
Repeat pressure on damp skin at 9% initial moisture and 20 °C. After
the three-second sample the beads adhere, so they cannot account for
frame changes during release. Pressure must reuse the wet program too.
At maximum moisture hold either cheek while smiling and watch the
beads continue moving as the colour returns after release.

For the measured head, a per-actor brush snapshot retains the resolved
age vertices and the set of vertices near each cheek. A drag reuses
the authoring field for these vertices, including hair and points whose
normal samples reach the contact. Gaze runs on the sampled pose.
Changing age rebuilds both contact regions. The catalog face still uses
the full authoring pass because its proportions and brush displacement
are evaluated together. The benchmark checks a round trip through ages
8, 90, 58 and 34 with pressure and gaze active, then exact release.


For the home exposure comparison use the upstream docs/ages.jpg
and two capture directories at the benchmark viewport. The first
capture uses the unshadowed measured preview from 8ae0507b40.
With Pillow installed run

```sh
python3 tests/vivid/portrait_light.py "$NOBODY_SOURCE/docs/ages.jpg" "$BEFORE" "$AFTER"
```

This checks brightness in seven patches per age. The reference
framing differs slightly. Inspect the nose, neck and hairline visually
as well. The score cannot establish material or geometry parity.

## Individual face shapes

The measured build has a face selector. The default is the source
portrait. Roman and Miron are original landmark sculpts on that same
mesh. They share its textures, groom, clothing and measured age targets.
The two version 1 HumanFaceShape documents are also suitable for
Creator and the Studio humanAppearanceApply face field. To reproduce
a comparison use the same head, camera, age and light for each face.
The catalog Iris demo keeps its named identity and hides the selector.

The HTML5 benchmark exercises both faces, switching back to the
original and reapplying age, blink, pressure and gaze. Compare the
resulting captures with Pillow.

```sh
python3 -B tests/vivid/portrait_identities.py "$FRAMES"
```

## Age motion on Iris and Omar

Use the paired Nobody export containing 8, 24, 58 and 90 subdirectories
with head.gltf and head.bin, plus live/LICENSE. Use the original CC0
VIVID Heads archive and Python 3.10+ with NumPy and SciPy.

```sh
python3 tools/vivid-creator/transfer_age.py "$ANCHORS" "$HEADS_ZIP" iris "$IRIS_PACK"
python3 tools/vivid-creator/transfer_age.py "$ANCHORS" "$HEADS_ZIP" omar "$OMAR_PACK"
python3 tests/vivid/portrait_transfer.py "$HEADS_ZIP" "$IRIS_PACK" "$OMAR_PACK"
```

Choose a fresh output directory for each. Configure the HTML5 portrait
target with NEMI_VIVID_DEMO_ASSETS pointing to one output directory.
Keep Nobody-LICENSE with the added buffer. The original catalog textures,
indices and identity channels stay intact. The field is fitted to the
named identity only. Blending other identities in that pack is uncalibrated.

Each VIVID_TRANSFER channel stores motion from 24 to its named age in
metres. VIVID subtracts the age curve at 34 so the original adult bind
remains exact. Skin, lashes and hair sample one smoothed volume, with
rigid eye regions. Only the motion transfers. Skin detail, hair density,
eyelid animation and clothing remain those of the catalog.

### Transfer pigmentation

After the geometry bake, install Pillow alongside NumPy and SciPy.
Use the live export with the 2048 × 2048 Nobody pigment map. Keep
the original license with each pack.

```sh
python3 tools/vivid-creator/transfer_pigment.py "$ANCHORS/live" "$IRIS_PACK" "$IRIS_SKIN"
python3 tools/vivid-creator/transfer_pigment.py "$ANCHORS/live" "$OMAR_PACK" "$OMAR_SKIN"
python3 tests/vivid/portrait_pigment.py "$ANCHORS/live" "$IRIS_PACK" "$IRIS_SKIN" "$OMAR_PACK" "$OMAR_SKIN"
```

Use a fresh output directory for each skin pack. The offline tool maps
the forehead, cheeks, nose and chin to the shared catalog face island.
The four 2048 × 2048 tiles combine local source contrast with catalog
albedo. The lip and brow centres stay protected. Keep the transferred
material name in the appearance profile. It selects age sampling with
the catalog UVs for expression folds and contact. Normals and oil
maps still come from the catalog.

Configure NEMI_VIVID_DEMO_ASSETS with one skin pack. The web demo uses
the Nobody lighting rig and 16° orbit. The tighter crop accommodates a
catalog bust without shoulders. Run portrait_bench.cjs with
VIVID_REQUIRE_LIGHT=1 to require shadows, key control and the combined
gaze and pressure age round trip.

### Fit the catalog bust

Export the live Nobody pack with `--shirt`. Run the following after
the pigment bake. Choose new output directories and retain the MIT
notice alongside the geometry.

```sh
python3 tools/vivid-creator/transfer_bust.py "$ANCHORS/live" "$IRIS_SKIN" "$IRIS_BUST"
python3 tools/vivid-creator/transfer_bust.py "$ANCHORS/live" "$OMAR_SKIN" "$OMAR_BUST"
```

The fitter joins the 46 catalog neck vertices to the inner edge of the
160-column Nobody jersey. It trims six hidden rows under the collar
after computing the fabric normals. The fitter uses SciPy to register
the recipient neck to the live 58-year surface by height and azimuth.
It blends the source radial profile into the lower neck and samples
shading normals from each measured age. Thirteen intermediate rings
follow the widening shoulder with the same signed weights as the face. The fitted garment
retains its four age samples. Its drape is baked and does not simulate
cloth at runtime. The fit is specific to the named actor in each pack.

Point NEMI_VIVID_DEMO_ASSETS to the bust pack and rebuild the portrait.
The camera and cheek picking now use the same framing as Nobody.
Verify each build using the corresponding skin and bust directories.

```sh
VIVID_REQUIRE_LIGHT=1 VIVID_REQUIRE_BUST=1 node tests/vivid/portrait_bench.cjs "$WEB/portrait" "$FRAMES"
python3 -B tests/vivid/portrait_bust.py "$IRIS_SKIN" "$IRIS_BUST" "$FRAMES"
```

To compare with the earlier catalog loft, retain the corresponding
portrait and captures from commit 275f8b52ff at the same stage of the
pipeline. Both packs must use the same actor. The first pair of arguments
checks orientation between anchors. Add the two capture directories for
the rendered neck comparison at the default benchmark resolution.

```sh
python3 -B tests/vivid/portrait_neck.py "$OLD_PACK" "$NEW_PACK" "$OLD_FRAMES" "$NEW_FRAMES"
```

### Transfer the measured haircut

Use the Nobody live export with `--groom --strand-light --age-groom`
and its age tables. This step follows the bust fit and uses the same
Python dependencies. Keep the original licenses in each new pack.

```sh
python3 -B tools/vivid-creator/transfer_strands.py "$ANCHORS/live" "$IRIS_BUST" "$IRIS_HAIR"
python3 -B tests/vivid/portrait_strands.py "$IRIS_HAIR" "$IRIS_BUST"
python3 -B tools/vivid-creator/transfer_strands.py "$ANCHORS/live" "$OMAR_BUST" "$OMAR_HAIR"
python3 -B tests/vivid/portrait_strands.py "$OMAR_HAIR" "$OMAR_BUST"
```

The transfer selects the three-segment scalp ribbons and five-segment
late-life curls by topology and root position. It replaces the hair
cards while retaining catalog lashes and brows. The two actors share
the source haircut and pattern of thinning. Each root follows one
triangle of its recipient across all four ages. Optical transmission
is stored per age in the four vertex colour channels. The corresponding
skin tiles contain baked root shadows. The exporter assumes the paired
VIVID Heads UV layout and the same age curve as vivid_face.fdg.

Use the output as NEMI_VIVID_DEMO_ASSETS with the same browser checks
as the bust. Changing age captures a new neutral mesh for the brush
preview. Gaze and cheek edits reuse it until the next age edit.

### Measured corneas for the two catalog heads

Use a Nobody export with `--eyes` and the fitted strand packs above.
Choose fresh output directories for each actor.

```sh
python3 -B tools/vivid-creator/transfer_eyes.py "$ANCHORS/live" "$IRIS_HAIR" "$IRIS_EYES"
python3 -B tools/vivid-creator/transfer_eyes.py "$ANCHORS/live" "$OMAR_HAIR" "$OMAR_EYES"
```

Build and run the portrait benchmark with each output as
`NEMI_VIVID_DEMO_ASSETS`. Use the corresponding capture directory
for the binocular response test.

```sh
python3 -B tests/vivid/portrait_eyes.py "$ANCHORS/live" "$IRIS_HAIR" "$IRIS_EYES" "$IRIS_CAPTURES"
python3 -B tests/vivid/portrait_eyes.py "$ANCHORS/live" "$OMAR_HAIR" "$OMAR_EYES" "$OMAR_CAPTURES"
```

The measured globes follow the catalog sockets through the age curve.
They retain the measured iris diameter and use the recipient's RGB
pigment. Eyelids, brows and lashes still use catalog geometry.

### Catalog face relief

Use live anchors exported with `--relief`. Keep the benchmark captures
from the eye transfer above as a baseline. Each command creates a new
pack with signed positions and normals on the existing skin targets.

```sh
python3 -B tools/vivid-creator/transfer_relief.py "$ANCHORS/live" "$IRIS_EYES" "$IRIS_RELIEF"
python3 -B tools/vivid-creator/transfer_relief.py "$ANCHORS/live" "$OMAR_EYES" "$OMAR_RELIEF"
```

Build each new pack as `NEMI_VIVID_DEMO_ASSETS` and repeat the same
browser benchmark with unchanged viewport, lighting and DPR. Set
`VIVID_REQUIRE_RELIEF=1` for two additional age 90 light directions.

```sh
python3 -B tests/vivid/portrait_relief.py "$IRIS_EYES" "$IRIS_RELIEF" "$IRIS_CAPTURES" "$IRIS_RELIEF_CAPTURES"
python3 -B tests/vivid/portrait_relief.py "$OMAR_EYES" "$OMAR_RELIEF" "$OMAR_CAPTURES" "$OMAR_RELIEF_CAPTURES"
```

The two-scale filter extracts changes around the lower lids, cheeks,
forehead and chin in the pigment chart. The child anchor uses a wider
filter and compensates for the signed neutral pose. The face at 34,
inner lid margins and lip seam retain the original shape. Fine lines
below the vertex spacing still depend on texture detail.

### Transfer the measured eyebrows

Run the brow pass on the final fitted face. Retain the previous pack
and its benchmark frames for comparison. The source must have the
age groom and strand lighting enabled.

```sh
python3 -B tools/vivid-creator/transfer_strands.py "$ANCHORS/live" "$IRIS_RELIEF" "$IRIS_BROWS" --brows
python3 -B tools/vivid-creator/transfer_strands.py "$ANCHORS/live" "$OMAR_RELIEF" "$OMAR_BROWS" --brows
```

The previous brow cards guide the centre of each arch. The converter
projects the measured four- and six-segment ribbons onto the fitted
skin triangles. Their signed age offsets use the same barycentric
coordinates throughout the curve. Each pigment group references the
existing scalp material. The flat ribbon normals retain a projected
tangent, and root shadows are baked into the four age tiles.

Build both results with the same portrait benchmark settings as the
relief pass and run the checks on the two capture pairs.

```sh
python3 -B tests/vivid/portrait_brows.py "$ANCHORS/live" "$IRIS_RELIEF" "$IRIS_BROWS" "$IRIS_RELIEF_CAPTURES" "$IRIS_BROW_CAPTURES"
python3 -B tests/vivid/portrait_brows.py "$ANCHORS/live" "$OMAR_RELIEF" "$OMAR_BROWS" "$OMAR_RELIEF_CAPTURES" "$OMAR_BROW_CAPTURES"
```

### Childhood anatomy and skin

For the eight-year profile, insert this pass after relief and before
brow binding. Keep the ordinary brow output above as the baseline.

```sh
python3 -B tools/vivid-creator/transfer_youth.py "$ANCHORS/live" "$IRIS_RELIEF" "$IRIS_CHILD"
python3 -B tools/vivid-creator/transfer_strands.py "$ANCHORS/live" "$IRIS_CHILD" "$IRIS_FINAL" --brows
python3 -B tools/vivid-creator/transfer_youth.py "$ANCHORS/live" "$OMAR_RELIEF" "$OMAR_CHILD"
python3 -B tools/vivid-creator/transfer_strands.py "$ANCHORS/live" "$OMAR_CHILD" "$OMAR_FINAL" --brows
```

The child target registers the mouth landmark and the front envelope
of the measured head in cylindrical coordinates. The first atlas tile
takes the measured complexion relative to the recipient forehead.
The brow pass reduces the preview ribbon width at eight while retaining
the measured fibre paths. The standard age curve interpolates these
changes up to 24. Adult targets and pigment tiles remain unchanged.

For a second fit of the lateral cheeks and jaw, keep the full catalog
package with its original youth.bin and run the volume pass once on a
new destination. This also works after fitting blink, brows and lashes.

```sh
python3 -B tools/vivid-creator/transfer_youth.py --volume "$ANCHORS/live" "$IRIS_FINAL" "$IRIS_VOLUME"
python3 -B tools/vivid-creator/transfer_youth.py --volume "$ANCHORS/live" "$OMAR_FINAL" "$OMAR_VOLUME"
```

The pass compares front and side profiles in sections at equal fractions
of the distance from the eyes to the chin. Only the eight-year position
and normal deltas in youth.bin change. The fit keeps the vertical
coordinates, upper face and neck seam. The ordinary age curve blends
the correction out by 24. Use tests/vivid/portrait_child_volume.py with
a pack root containing fibreaa-nobody, fibreaa-iris, fibreaa-omar and
childvol-{iris,omar}. The optional second argument is a frame root with
the baseline and updated portrait_bench.cjs captures in
{iris,omar}-{fixation,childvol}-check.

To include the measured child cheek shading and orbital complexion,
pass `--volume --skin` together on the same input. Use a fresh output.
The skin option samples the child tile from `$ANCHORS/live/pigment.png`.
It preserves the recipient's forehead tone, texture alpha, lash geometry,
eye materials and the adult tiles. The cheek fit blends shading normals
from the measured surface without changing the volume pass positions.
Use `tests/vivid/portrait_child_skin.py` with the same root as above,
plus childskin-{iris,omar} and, optionally, the matching frame root
with {iris,omar}-{childvol,childskin}-check directories.

Build each final pack and repeat the same portrait benchmark. Compare
against the ordinary brow frames at the same viewport and lighting.

```sh
python3 -B tests/vivid/portrait_youth.py "$ANCHORS/live" "$IRIS_BROWS" "$IRIS_CHILD" "$IRIS_FINAL" "$IRIS_BROW_CAPTURES" "$IRIS_FINAL_CAPTURES"
python3 -B tests/vivid/portrait_youth.py "$ANCHORS/live" "$OMAR_BROWS" "$OMAR_CHILD" "$OMAR_FINAL" "$OMAR_BROW_CAPTURES" "$OMAR_FINAL_CAPTURES"
```

The cheek comparison uses twelve depth windows in the eye-centred
frame. It measures local fit and cannot establish likeness or age
perception for the complete portrait.

### Catalog eyelids

Use anchors exported with `--blink` and run the lid pass after the
brows. It reads the ratio of upper to lower lid travel and globe
retraction from each measured pose. The recipient margins define
the closure curve. Lashes use the same deformation. This is a fit
to the catalog topology, including its 28-section lid loops.

```sh
python3 -B tools/vivid-creator/transfer_lids.py "$ANCHORS/live" "$IRIS_FINAL" "$IRIS_LIDS"
python3 -B tools/vivid-creator/transfer_lids.py "$ANCHORS/live" "$OMAR_FINAL" "$OMAR_LIDS"
```

Build both portrait packs in turn. Use each pack as
`NEMI_VIVID_DEMO_ASSETS` and run the benchmark on the corresponding
build. Pass the matching previous and current frame directories.

```sh
VIVID_REQUIRE_LIGHT=1 VIVID_REQUIRE_BUST=1 VIVID_REQUIRE_BLINK=1 node tests/vivid/portrait_bench.cjs "$WEB/portrait" "$LID_FRAMES"
python3 -B tests/vivid/portrait_lids.py "$ANCHORS/live" "$FINAL_PACK" "$LID_PACK" "$FINAL_FRAMES" "$LID_FRAMES"
```

The overlay decodes the signed age offsets about the 34-year catalog
bind with the Fledge curve. The measured portrait retains its 58-year
bind. Both previews use the shared GPU morph pipeline. The eyelid
control stays hidden on assets without the complete blink targets.

### Measured surface on catalog heads

Export the source with `--skin --pores`. After the lid pass, fit the
two surface maps to a fresh copy of the pack. The offline tool uses
NumPy, Pillow and SciPy, the same dependencies as pigment transfer.

```sh
python3 -B tools/vivid-creator/transfer_surface.py "$ANCHORS/live" "$IRIS_LIDS" "$IRIS_SURFACE"
python3 -B tools/vivid-creator/transfer_surface.py "$ANCHORS/live" "$OMAR_LIDS" "$OMAR_SURFACE"
```

The catalog UV island swaps the forehead-to-chin axis and the lateral
axis. The transfer rotates and reflects pore slopes using the local
chart orientation, then adds them to the existing normal map. The
green roughness channel blends the squared GGX widths. Neither map
adds a sampler. The resting pattern follows the skin through age and
expression. Runtime controls still supply the age and wetness response.
This calibration covers Iris and Omar and assumes the original map
sizes and the same UV layout as the pigment pass.

Build both the previous and fitted portraits using NEMI_VIVID_DEMO_ASSETS.
Record each with portrait_bench.cjs at DPR 1 and the same viewport.

```sh
VIVID_REQUIRE_LIGHT=1 VIVID_REQUIRE_BUST=1 VIVID_REQUIRE_BLINK=1 node tests/vivid/portrait_bench.cjs "$WEB/portrait" "$SURFACE_FRAMES"
python3 -B tests/vivid/portrait_surface.py "$ANCHORS/live" "$LID_PACK" "$SURFACE_PACK" "$LID_FRAMES" "$SURFACE_FRAMES"
```

The test compares tangent directions, oil distribution, protected areas
and local contrast at 2×. The contrast measurement includes fine shadows
and does not establish perceptual similarity to the age montage.

### Fine scalp preview

Append `--fine-groom` to the measured age export for denser scalp
sampling. Reconfigure the HTML5 build against the new live directory.
For catalog previews, repeat the scalp pass and downstream fits from
the same bust with the fine source. Keep the two versions in separate
directories for comparison. Compare the same camera and light at the
four age anchors. Use the standard density for smaller downloads.

```sh
python3 -B tests/vivid/portrait_fine_groom.py "$ANCHORS/live" "$FINE/live" "$ORIGINAL_FRAMES" "$FINE_FRAMES"
```

For directional root shading use the output directory from
[transfer_scalp.py](../../tools/vivid-creator/README.md#scalp-transmission)
as NEMI_VIVID_DEMO_ASSETS. Frame the temples at age 24 or 58 and
move the key light from left to right. Reset before comparing with
the same RGB pack. The portable material bake retains ambient shading.

### Skin reflection and the HEYKEL rig

On age portraits the material graph exposes skinOil from the existing
oiliness control. For GGX quality the renderer estimates regional oil
from the green roughness channel, mixes narrow and broad correlated
Smith responses and uses the existing film state for the wet weight.
Transferred heads retain their blended roughness map, so this is an
estimate. Low quality keeps the Blinn fallback.

PortraitCamera.h rotates the key, side and strip centres from Nobody's
studio with the camera. The key control rotates the main light alone.
The renderer approximates the rectangular sources with a directional
light, two local lights and hemispherical fill. It does not integrate
the rectangular emitters or trace their separate shadow maps.

For a matched comparison use the same scalp pack and display scale
in all three runs. Capture the old renderer, the new renderer with
the old demo lighting, then the current build. Use portrait_bench.cjs
for complete frames. The optional third script argument below
holds the measured head with only the BRDF changed.

```sh
c++ -std=c++20 -I. tests/vivid/portrait_studio_lights.cpp -o build/portrait_studio_lights
build/portrait_studio_lights
python3 -B tests/vivid/portrait_specular.py "$OLD_FRAMES" "$NEW_FRAMES" "$MATERIAL_FRAMES"
```

### Eyelid aperture

On the measured and transferred blink packs, fitEyeMargins samples
three vertical sections of each shaped eye opening after gaze. The
measured head uses the actual skin edge, the transfers use LidMargin.
The quadratic fit is an approximation to Nobody's sampled arcs. It
expects the unpainted pair of globes in upright head-local metres.
The preview stores signed upper and lower clearances at 1/8 mm
precision in vertex red and green and the upper travel share in
blue. The runtime reads closure from the 0.7 mm corneal retraction
in the existing GPU morph. The two vertical samples approximate the
key's exposed fraction. The live graph keeps the UV fallback for
missing data. Portable bakes retain the resting UV treatment.

Run the same pack in the previous and current build at matching
viewport and DPR. Use the complete cold frames from portrait_bench.cjs.

```sh
python3 -B tests/vivid/portrait_aperture.py "$OLD_FRAMES" "$NEW_FRAMES"
```

The check compares both eyes at five ages, partial closure at 34,
full closure, gaze and key sweeps. It bounds changes outside the eyes.

For individual lashes, stage the output of the Creator transfer_lashes.py
pass, including fibres.bin. Check age, partial closure, full closure and both
gaze directions at portrait zoom. The fine tips can be subpixel at fit scale.
Run tests/vivid/portrait_lashes.py with the Nobody checkout, before and after
pack folders, then matching portrait_bench.cjs capture folders in that order.
Use the same viewport, device scale and lighting for both captures.

For measured facial hair, use the age-groom pack from the Creator
README, then apply the scalp and lash passes. Run portrait_bench.cjs
with VIVID_DPR=2 on both the previous constant-pigment pack and the
new pack. Append those two frame directories in that order to the
portrait_beard.py command. Compare the lower face in the same light,
at both side angles, at 2x and during cheek pressure. These frames
check where the image changed. They cannot establish reference parity.

For the default 385 mm field, compare the Creator `--portrait-fibres`
conversion against the same age-groom pack without that switch. Use
DPR 2 for the measured portrait and DPR 1 for Iris and Omar. Use
the same device scale within each pair. The catalog pairs include
the brow shadow on the age atlas. The measured pair also covers
fine hairs on the child's cheeks. This pass retains a fixed footprint
when zooming in.

### Camera-following key

The portrait uses the VIVID `nobody` studio preset. The shadowed
directional light represents the centre of Nobody's HEYKEL key.
A second sample 0.7875 m down the panel represents the centre of
the bottom row of its outer four-by-four grid. It moves with the
key control. The side and rim boxes follow the camera independently.
The raster approximation uses three local lights and one shadow
map. Continuous rectangular integration and the rim flag remain open.
The light target uses the measured adult eye midpoint as its origin.
All ages share that rig. Only VIVID_AGE_Skin receives a colour correction
interpolated in exposure stops with the Fledge phase of the pigment atlas.
Live and baked materials share the same gains. Catalog skin keeps its
own authored colours.

To compare the four age anchors against the upstream reference, run
`python3 -B tests/vivid/portrait_colour.py "$NOBODY_AGES_JPG" "$BEFORE" "$AFTER"`
with DPR2 HTML5 portrait_bench frames. The grid informed the calibration.
Read each age alongside the mean and inspect the portraits in motion.

Compare two matching portrait_bench.cjs runs with
`python3 -B tests/vivid/portrait_key.py nobody "$BEFORE" "$AFTER"`.
Substitute iris or omar for the catalog packs. The test samples fixed
upper-lid and forehead patches at the home view, checks clipping and
compares clear pixels. It does not measure source-image similarity.

### Cheek runoff

On a lit bust set orbit to 0°, zoom to 175%, age to 58, initial moisture
to 100% and temperature to 20 °C. Watch both cheeks. At 25% moisture or
age 8 the drops stay pinned in still air. At −20 °C the film freezes.
The demo replays three seconds of exposure when age or weather changes.
The three cap tracks use local film estimates. They do not spawn LIQUA
particles. To check a locally served build, run
`node tests/vivid/portrait_runoff.cjs http://127.0.0.1:8000/` with
Playwright, Chrome and Python Pillow. An optional second argument saves
two stills from the wet adult preview.

### Chin detachment

On the measured and transferred busts, use the same wet adult settings
at 100% zoom. Leave the portrait running for a few seconds. A small drop
leaves the jaw and falls across the neck. Switching age, humidity or
temperature clears the detached particles. To test, run
`node tests/vivid/portrait_drips.cjs http://127.0.0.1:8000/`.
The observer compares actual framebuffer pixels around SpectraFX draws
and checks downward travel and exact restoration of the dry image.

### Crosswind

On supported rigid portrait packs, move Wind (Ветер) from −35 to +35 m/s.
At zero the ribbons return to their authored pose. The Studio equivalent
is Crosswind (m/s) with playback running. A single 120 Hz VIVID guide
drives four age-dependent scalp fields. Roots, brows and facial hair stay
fixed. Wetness and frost attenuate motion. This approximation omits
individual lock collisions and wind-dependent shading normals.

### Rigid portrait expressions

The full blink and wind packs expose Мимика. Compare rest, smile, anger
and surprise on the same actor. The Studio expression control drives
the same FaceFrame channels. On these rigid previews the GPU copy uses
three signed shapes for the mouth corners and cheeks, brows and sliding
jaw. Facial ribbon roots follow the head pose. The CPU source keeps the
identity and age shapes. Channel pairing is bilateral. The projection
does not include a full muscle solve, teeth, tongue or lip contact.

### Eyelid response

With a full portrait, Smile and Anger narrow the eyelid opening.
Surprise lifts the upper rim. The two eyes share the mean face signal.
The Nobody AU6, AU7 and AU12 mix controls squint. AU5 extrapolates
the measured blink by up to 16% because there is no separate raised
lid target. Closure fades both contributions to zero. Wet lash fibres
follow the signed lid movement while their wetness correction stays
between the captured open and closed states. Imported Studio clips
retain their original eyelid weights.

For comparison serve the previous build at `<actor>-motion/` and
the candidate at `<actor>-squint/`. Use the same WebGL device and DPR.
The capture run records both builds under `$FRAMES/<actor>/`.

```sh
VIVID_SQUINT=1 node tests/vivid/portrait_arcs.cjs "$URL" "$FRAMES" nobody iris omar
python3 tests/vivid/portrait_squint.py "$FRAMES" nobody iris omar
```

### Jaw and oral cavity

Use the [oral pack conversion](../../tools/vivid-creator/README.md#oral-geometry-for-a-full-portrait)
after the full portrait export. Configure NEMI_VIVID_DEMO_ASSETS with
the converted directory. «Открытие рта» sets a minimum JawOpen signal
through InputFlow. Start in «Покой», open to 35% and then 100%, and
rotate the view to ±25°. Compare the fixed upper teeth with the lower
arch and resting tongue. Surprise contributes its own jaw movement.
Reset restores the original pose. The control is hidden on earlier
packs and does not change the selection of catalog actors.

Serve the previous and current builds at `<actor>-squint/` and
`<actor>-oral/`. Each pack argument below ends in its actor name,
for example `build/occlusion-nobody`.

```sh
VIVID_ORAL=1 node tests/vivid/portrait_arcs.cjs "$URL" "$FRAMES" nobody iris omar
python3 tests/vivid/portrait_oral.py "$FRAMES" "$NOBODY_PACK" "$IRIS_PACK" "$OMAR_PACK"
```
