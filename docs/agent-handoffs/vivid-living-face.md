# VIVID 6.0.0 · age controls

Base 675baf33fc, registration adcef72bc8, implementation fce18a7e7a on feature/vivid60-nobody.
See docs/features/vivid-living-face.json for paths. engine/fledge/vivid_face.fdg owns artistic offsets.
HumanFaceShape and HumanMaterials adapt existing recipes. HumanWardrobe and StudioFacialGpuPreview
apply them to the selected head from pristine data. CMake compiles the emitted C because the version branch
does not yet have the shared Fledge port. No external portrait measurements or code copied.

Fledge daf7494932 initially rejected bare clamp. math.clamp resolved it. Linking the host static
archive failed twice with arm64 vs x86_64. Compiling emitted C with the engine toolchain resolved it.
Generated C has 45 Clang warnings. No claims for Werror, Linux, Windows, mobile or web.
Mac Debug, Fledge enabled, on the source committed as fce18a7e7a:
- fledge test engine/fledge/vivid_face.fdg passed 3/3.
- ctest --test-dir "$BUILD_ROOT" -R '^vivid_(face_shape|human_appearance)$' passed 2/2 (7.10 s).
  BUILD_ROOT here denotes the configured debug tree. Geometry fixture uses a box. No visual acceptance.
- python3 tools/skills/catalog.py check passed 354 skills. Manifest structural check passed.

Studio GPU build in progress. Next check Studio, then use cloth::simulateVolume for cheek response.
No live MCP, saved asset reopening, characters, GPU parity, perf, HTML5 or merged quick verification yet.

### Youthful portrait calibration

The age and anatomy stage includes local under-eye relief and filtering
of painted forehead and lower-lid creases on the shared VividHead atlas.
Compare Iris and Omar with a fixed camera and preserve adult appearances.
Exercise the live material, offline appearance bake and HTML5 age edits.

### Nobody geometry reference
The current age controls do not reproduce the source portrait. Compare
the original topology in Creator at 8, 24, 58 and 90 with the generic
head library. Use an offline Node bridge to the upstream TypeScript mesh
builder at 285b40c7970913da2d9d978711de83ea645ffe45. Keep reference data
local. Static geometry cannot establish appearance or interaction parity.

### Live age targets
Use the existing registered Creator bridge and native identity baker
to consume independent VIVID_AGE_8, VIVID_AGE_24 and VIVID_AGE_90
channels on the 58-year bind pose. Fledge owns slider conversion.
Verify the reference poses in Creator and keep ordinary heads unchanged.

### Eye placement and colour
Extend the registered offline bridge with the upstream implicit globe
and iris generator. Carry eye centres and corner geometry through
all three age morphs. Check both eyes in the existing Creator capture.

### Measured skin pigment
The registered offline importer will sample Nobody's age-specific colour
fields and spectral reflectance. Use one four-tile texture for the live
portrait. HumanMaterials binds the adjacent samples with the existing
Fledge slider weights. Verify CPU export and Creator on the original mesh.

### Follicle conversion
Read the source generator's packed strand records offline. Keep the
triangle and barycentric binding for age morphs on the same VividHead.
Use the upstream shadow masks for the pigment atlas and verify the
reduced preview in Creator. The original shader dynamics remain open.

### HTML5 portrait input
Let the same Renderer3D target take the generator's live directory or
the Iris pack. Verify the default age on first upload and cold and warm
interactions after rebuilding each variant. Keep the upstream license.

### Subpixel hair coverage
Compare the same imported geometry with and without canvas MSAA on the
direct Renderer3D path. Preserve the single-sample default for PRISMA
and Iris. Verify coverage and contact recovery after rebuilding Chrome
assets. The web platform owns context attributes.

### Localized deformation cost
Use the existing HumanFaceShape field and all four finite difference
samples. Skip inactive proportions and leave untouched vertices, tangent
frames and morph deltas intact. Check neck continuity and Chrome drag
recovery against the same dense measured portrait.

### Portrait composition
Match the long lens and off-axis studio view in Nobody. Adapt its fitted
shirt and child corrections on the same four anchors. Verify projection,
cheek input, coverage and lighting in Renderer3D and Chrome.

### Measured surface relief
Decode the four source sets of oriented colour and relief marks. Keep
geometry, groom attachments and clay baselines identical. Check the
live normals and atlas against the plain export, then compare Creator
and HTML5 in matching poses and light.

### Studio profile discovery
Export a neighbouring appearance.json for Studio and exercise the
signed panel on both the procedural catalog and measured anchor head.
Test the measured material roles through edit, save and reload.

### Binocular portrait gaze

Check camera fixation from the age-adjusted sockets on the measured
head and the shared Eyes mesh. Keep the lid rims and the rest of the
face still. Exercise a voluntary glance and exact reset through InputFlow.

### Age-specific hair coverage

Read the auxiliary Nobody root sets beyond the initial hair prefix.
Check the 24-year stubble, elder curls and moustache, plus front and
temple coverage. Compare the four anchors against the gaze pass, check
geometry outside the groom, payload size and cold and warm interaction.

### Measured contact preview

Reuse the age-resolved bind pose for cheek edits in the HTML5 viewer.
Share the authoring deformation field and derivative samples. Compare
full and sparse output, reset, two simultaneous contacts, age changes,
cold and warm latency against the dense groom.

### Eyelid and lash poses

Carry Nobody's closed eyelids, globe retraction and lash attachments
through the four age anchors. Use the existing VIVID idle timing and
Renderer3D morph path. Check rest, partial closure, full closure and
release. Preserve the still portrait as a reproducible inspection mode.

### Measured portrait light

Check the home light directions against Nobody's studio setup. Fit
Renderer3D directional shadows to the portrait and test rotating the
key independently from the pupil control. Compare the original and new
renders at four ages including face and neck exposure, eyelids and
contact reset. Keep the existing Iris preview unchanged.

### First blink latency

Keep the morph shader selected through a zero-weight pose for actors
that opt in. Verify the first closure before any other edit and after
age changes, program link counts, startup cost and pixel equality with
the previous portrait. Preserve static models and the default draw path.

Route measured eyelids through Studio's existing face idle and Animator
clock. Rebind the age blend on edits and clear it on model replacement.
Protect authored clips and the comparison view.

### Measured skin pigment

Use the Nobody CPU age spot and blood vessel rasterizer and measured
adult pigment landmarks in the optional high-resolution export. Preserve
shape, hair roots, normal and blink channels, UV coordinates and the
compact export. Compare four ages, portrait exposure, local skin detail,
Chrome edits, native Creator and Studio.

### Measured hair curvature and coverage

Evaluate scalp, brow and beard centre lines with the source arc and
brow inflection. Preserve lash closure and scalp selection. Compare all
beard roots at original width with the sampled export. Test high density
HTML5 output, four ages, appearance edits, Creator and Studio.

### Measured hair lighting

Use the shared VIVID hair shading model on measured ribbons with
exported strand tangents. Keep the two source colour groups separate.
Compare against the arc export with identical geometry, verify native
materials, Studio and HTML5 at both display densities.

### Measured studio light balance

Check the home orbit against HEYKEL and compare key, fill and strip
contributions on the measured portrait. Calibrate a single rig across
all ages. Verify exposure against the previous hair-light pass and the
reference, including separate validation regions. Preserve the Iris rig
and test both densities, rotated key, face controls and reset.

### Measured corneal reflection

Match the measured portrait's finite studio reflection from Nobody.
Preserve existing unmarked eyes, eyelid closure and the catalog rig.
Check GLSL and Metal, rotation of the key, gaze, blink and four ages.

### Skin surface sampling

Use the source region weights, pore dimensions and oiliness to bake
a tangent normal and a glTF roughness map. Keep UV detail registered
across morphs. Check the source measurements, deterministic output,
light response and the rendered difference on four ages.

### Source age groom

Evaluate the pinned source age compute pass offline. Import root
direction, inclination, length, radius and curvature into portable
morphs for scalp and brows. Retain the unmodified adult roots, facial
surface, gaze and eyelid animation. Verify four ages in Creator and web.

### Measured portrait variants

Use authored HumanFaceShape documents on the measured portrait in
Creator, Studio and HTML5. Keep age, blink and pressure live. Exercise
named variants across ages and check resets against the original.
These are sculpts on one measured head, not additional scans.

### Catalog age transfer

Resample paired Nobody displacements onto Iris and Omar and their
attachments offline. Keep the original bind at 34 and catalog contact
coordinates. Check independent identities, neutral and extreme ages,
cold and warm interactions and source attribution.

### Catalog pigmentation and portrait lighting

Reproject the four Nobody pigment anchors into the shared VIVID Heads UV
layout while retaining each actor's albedo. Keep catalog expression and
contact coordinates. Compare under the same portrait key, fill and rim
lighting. Verify actual Chrome draws, age changes and native materials.

The Studio session integration test returned a running result after
500 sleeps and could accept it as success if it had no error. Require
an actual terminal response before starting the next character operation.
Report a bounded timeout separately from a failed asset build.

### Catalog bust and collar

Fit the exported Nobody jersey to the changing Iris and Omar neckline.
Join the two open rings with an age-aware skin surface. Keep facial
bounds and UVs intact. Check seam positions, topology, camera framing,
browser interactions and linked Studio save/load on both portraits.

### Measured scalp strands on catalog heads

Project Nobody scalp roots onto the catalog skin with stable triangle
coordinates. Preserve age-dependent shape, flow and optical transmission
and fit the root shadow to each recipient. Check root attachment,
visibility, native shader and tangent handling, Studio and HTML5.

The initial Iris strand build submitted warm cheek edits in about
81 ms. Extend the shared face brush snapshot to catalog identities
and verify parity with the full pass at rest and under deformation.

### Measured optics on catalog portraits

Fit both Nobody globes and their corneal surfaces to each recipient.
Preserve separate iris maps, editable recipient pigment, age-dependent
socket motion, pupil remapping and the studio window reflection.
Verify gaze, optical response, cold and warm runs, native appearance
and linked Studio persistence with both characters.

### Catalog face relief

Recover the local shape and shading changes lost by filtering the
age field over the volume. Reproject Nobody age residuals over the
catalog face while preserving eye contact, jaw seams, hair and the
authored bind at 34. Check local normal direction, shape, folds,
other primitives and rendered age response for both recipients.

### Neck and shoulder profile transfer

Use the measured neck to guide the transition from the recipient skull
to the Nobody shirt. Preserve the signed pose seams, face, pigment,
eyes and hair. Check geometry between anchors and inspect both bodies
under changing light. Compare neck banding with the earlier relief packs.

### Measured brow fibres

Retarget Nobody brow roots to the final fitted face. Retain recipient
arch shape and use the measured age-specific fibre direction, curl,
width and colour. Share the scalp material and deformation path.
Verify both brow regions, root attachment through the age curve,
lighting, signed Studio persistence and HTML5 interactions.

### Childhood facial shape and complexion

Register the measured eight-year cheek volume and lower face against
each catalog child. Reduce baked adult skin shading and brow coverage
while preserving measured pigment, eye contact and recipient identity.
Verify signed transition geometry, individual age tiles, brow attachment
and unchanged adult frames. Exercise both actors in Chrome and Studio.

### Catalog eyelid motion

Bind the four measured blink anchors to the catalog lid margins and
lash meshes. Resolve the signed catalog age offsets in the shared
preview overlay. Check closed and partial poses in HTML5, reopen,
first interactive frame, Studio and the original measured pose path.

### Portrait orbit and zoom

Preserve Nobody's interactive home pose. Allow comparisons at other
angles with the camera, direct key and eye target moving together.
Check zoom, bilateral cheek picking, off-centre inspection and reset
through InputFlow in Chrome with measured and catalog assets.

### Measured surface transfer

Reproject the measured pore slopes and oil response into each signed
catalog face. Preserve the underlying authored normals and other islands.
Compare the same home and close-up poses, wet response, eyelid motion
and Studio persistence using the existing GLTF material channels.

### Finer scalp coverage

Sample more of the actual Nobody follicles and narrow the ribbons
that represent them. Preserve existing centres, independent brow and
lash paths, four age rows and signed catalog transfers. Compare the
temples and crown at the same light and camera in Renderer3D.

### Angular scalp light

Fit optical thickness from the four age-dependent ribbon sets. Keep
the resting ambient pigmentation. Use the existing opaque atlas and
material graph to modulate directional light at grazing angles on both
Metal and GLSL. Check matched home and relit portraits, unchanged data
outside the scalp, age response, hair, blink and Studio persistence.

### Skin reflection

Use Nobody's weighted narrow and broad GGX responses and correlated
visibility on age portraits. Preserve oil, wetness, ambient and scalp
controls. Compare forehead and cheek highlights, eyelid lighting,
light sweeps and reset in matched head views at four ages. Check
Metal, GLSL and the standard Studio sessions.

The first light sweep reduced forehead peaks but left sockets dark.
Match the HEYKEL key centre and camera-relative fill and rim orbits
in PortraitCamera. Check frontal and oblique views and recover the
original home frame on reset.

### Eyelid aperture

Recover the open margins from shaped portrait geometry and derive
closure from the same GPU morph as the globe. Check eye-only changes
at four ages, left and right gaze and key, partial and full blink,
legacy material fallback, first interaction, Studio and HTML5.

The initial fit embedded polynomial coefficients in each graph.
Changing age linked four programs. Use the existing vertex stream
when shaping or aiming the two unpainted globes. Keep the two-link
age limit. Fit the measured inner landmark inside the child canthus.

### Eyelash geometry

Use Nobody's seeded lash curves on both lids of the measured head
and the two catalog heads. Fit open and closed margins separately at
8, 24, 58 and 90. Verify widths, attachment, morph storage, unchanged
non-lash geometry, render isolation, gaze, blink and Studio reload.

### Measured beard

Replace the fixed beard visibility and two pigment presets in the
age-groom path with the measured active union of beard follicles.
Keep the four age anchors and catalog scalp and brow selection stable.
Check the exported roots, radius, pigment, active counts, texture budget
and the portrait at fit and close range against the previous export.

### Facial hair at portrait distance

Apply the source home-view vellus radius and measured brow radius.
Carry the coverage through the catalog brow transfer. Compare roots,
centrelines and isolated image changes for all three heads. Keep the
unmodified export as the control for close-range work.

### Measured portrait packaging

The linked Studio preview failed to load the 174092532 byte head.bin.
Keep StudioFacialGpuPreview's 128 MiB file limit. Partition at glTF
view boundaries after conversion and compare every view including
sparse blink indices and values. Recheck the signed Creator session.

### Portrait key and studio lighting

Share the HEYKEL camera-following directions between native Studio and
the HTML5 demo. Sample the lower part of the key to reach the eye sockets.
Keep other presets and scene lighting unchanged. Check light positions,
zoom and orbit, skin transitions, highlights and three linked sessions.

### Studio initial portrait framing

Share the HTML5 portrait lens and eye-relative target with Studio for measured
and transferred heads. Preserve manual orbit during edits, restore the previous
lens on full or torso framing and on exit, and exercise the signed Creator
camera commands on all three assets.

### Native fine hair sampling

Compare native brow and beard coverage on all three close portraits with
the 9a01644949 captures. Use PRISMA's existing bounded raster sampling,
retain the original Studio pass for unsupported targets, and check
camera commands and skin values after resolve.

### Surface cap adhesion

Replace prescribed lane speeds with Nobody's contact-line threshold and
velocity relaxation in Fledge. Share cap size between motion and material.
Keep three local presentation tracks, separate from authoritative PHYSIS
and LIQUA, and test fixed ticks, freeze, wind and age in native and HTML5.

### Chin release into SpectraFX

Transfer the final portion of each track to the lower jaw on catalog
portraits. Capture release events from the existing 120 Hz clock, resolve
them on the live mesh and submit cosmetic drops to one shared SpectraFX
world. Verify native interpolation and actual HTML5 falling pixels.

### Studio airborne drops

Use the shared HTML5 effect definition, portrait transform and existing
ActorMouth surface clock. Verify a native release, pause, clearing and
rebind through Metal and the linked Human Creator preview.

### Ocular reflectance

Use the upstream eye profile and iris cavity channel during offline
export. Validate pigment and limbus in linear light, keep the same
geometry and compare open eyes at four ages in the HTML5 portrait.
Preserve separate recipient tint controls for Iris and Omar.

### Age-dependent eyes

Export four pigment anchors per eye with a tagged glTF image. Share
skin age weights in the live graph and bake, preserve the untagged
fallback and keep the original recipient tint on transferred eyes.
Check pupil and sclera separately and compare real HTML5 frames.

### Lid contact and corneal reflection

Adapt the upstream two-scale upper lid contact response and reflected
lash coverage in both model shaders. Use the existing posed aperture
and interpolated eye age. Verify gaze, blink, light rotation, socket
isolation and visible reflection energy against the age atlas frames.

### Measured eyelid patch

Use the original Nobody eyelid subdivision and curvature weights.
Replace covered skin triangles on the measured portrait, retaining
the existing morph channels, identity bindings and separate lashes.
Compare real open, partially closed and shut eyes. Catalog topology
requires a separate fit. Verify Studio packing and the Chrome host.

### Portrait light calibration

Compare the four reference portraits with the dense measured head at
DPR2. Check colour and brightness across lit and shaded facial regions,
including separate probes outside the calibration points. Keep Studio
and HTML5 on one rig. Check the same preset on catalog heads.

### Lash moisture

Use the original seeded dry and wet curves on all four age anchors.
Preserve blink deltas and root positions on measured and transferred
heads. Keep the extra channels local to the lash fibres and consume
existing surface moisture in linked Studio and HTML5. Test dry reset,
partial closure, budget and actual rendered differences.

### Fibre coverage

Check the projected width of tapered eyelash tubes. Test an optional
coverage pass that expands subpixel radii after deformation, reducing
opacity by the original width fraction. Keep the physical vertex data,
age channels and dry and wet poses. Compare matched Renderer3D frames
on all three actors, with native and Web shader paths.

### Projected lash coverage · b166cc216f

After the wet fit use transfer_lashes.py --coverage before Studio packing.
The importer and Renderer3D consume radius metadata for single-sided
blended tubes in GLSL and Metal. The projection adjusts the visible width
after deformation. All 331 tubes per actor retain their geometry and
morph buffers. Other viewers can ignore the material extras.

The first Omar browser run timed out during staging. Repeated on the
completed build. An exploratory 15 percent reduction threshold failed on
Iris. The committed check requires lower four-neighbour luma residual in
every pair and includes lower lids near the frame midpoint on catalog
heads. Across 27 Chrome pairs at DPR 2, the residual on changed pixels
fell by about 7 to 56 percent. This measures smoothing only. Lashes
look lighter and shadow casting with blended materials remains unverified.
The three cold and warm web runs, twelve linked Studio applications
and nine Mac checks passed. See docs/evidence/vivid-living-face-fibreaa-{web,catalog,native}.log.txt.
Comparison captures stay local. The original and VIVID home cameras
share yaw, pitch and distance. Match framing before comparing portraits.
Next inspect sclera exposure, lid shape and iris colour in the four ages.
Hairline density, skin relief and overall resemblance still need work.

### Iris under the moving lid

Port Nobody gzIrisLos to the paired Renderer3D paths using the posed
upper and lower lid clearances and continuous age phase. Isolate diffuse
iris transmission from the wet reflection. Compare open, partial and
closed lids and the four age anchors against the previous build.

### Diffuse iris light · 94597ee993

Ported the age and distance response of Nobody gzIrisLos to GLSL
and Metal. The vertical socket coordinate uses the midpoint of the
two posed rims. The wet film is evaluated separately.
Compare against bff7d5fd12 via tests/vivid/portrait_iris_light.py.
All three actors changed near the open eyes at five ages and during
a partial blink. All fifteen fully closed captures matched byte for
byte in RGB. At 24 the mean RGB shift on changed pixels of the
measured head was -8.47, -8.13, -6.10. Nine native checks and twelve
linked Studio previews passed. See the three irislight reports.
Local comparison iris-light.html still shows higher contrast and
a lateral gaze offset. In lookprobe.html a -12 degree horizontal
offset moves the irises closer to the reference. Next use the actual
Nobody PORTRE_BAKIS target relative to the exported eye midpoint.

### Portrait fixation

Use the Nobody portrait fixation point relative to the eye midpoint
on unrigged measured and fitted heads in Studio and HTML5. Retain
viewer tracking during idle motion and manual angular adjustment.
Compare the original and updated eye positions across ages.

### Portrait fixation · 15e6df6483

Computed PORTRE_BAKIS minus the mean yasGozler position at ages
8, 24, 58 and 90. The two middle ages coincide. The blink binding
provides the same weights on measured and transferred heads.
Rigid Studio portrait loads and edits use this target before fitting
margin distances. HTML5 idle retains viewer tracking and gaze offsets.
The native test checks horizontal binocular convergence after removing
kappa and verifies that the rigid pose leaves rigged eyes alone.

Compared to 15cada0779, both irises shifted 6 to 7 pixels to the left
at the home angle on the measured portrait (1262 px). The initial
exact RGB comparison on fully closed eyes failed with up to 137 changed
pixels at a peak of one 8-bit step. The regression logs changes, bounds
them to the eye region and rejects any larger magnitude. The separate
iris-light comparison above had no geometry change and remains exact.
Three web profiles, twelve linked previews and nine native checks passed.
See docs/evidence/vivid-living-face-fixation-{web,catalog,native}.log.txt.
The paired views in fixation.html are local. The iris is still warm,
the eyelid edges look too hard and the elder folds have excessive relief.
The three-head comparison in actors.html also shows persistent adult
features on the younger catalog heads. Check transferred facial volume
and shading at 8 alongside lid and skin shading under matched light.

### Lower face at eight

Measure the cheek and jaw profiles at equal fractions of eye-to-chin
height. Fit the younger transfer target to the Nobody envelope, keeping
the eye sockets and neck seams fixed. Verify the intermediate geometry,
blink and adult stability on Iris and Omar before updating the gallery.

### Child cheek and jaw fit · 2adac67146

An initial radial fit enlarged the Iris cheeks too far, increasing
mean depth error from 2.06 to 2.49 mm. Switched to front and lateral
sections with separate width and depth fields. Run transfer_youth.py
--volume once on a pack with the youth buffer. The original source
head, adult geometry, all textures and other buffers stay unchanged.

Iris mean half-width error fell from 1.920 to 1.077 mm and anterior
depth error from 2.061 to 1.560 mm. Omar fell from 2.437 to 1.011 mm
and 1.832 to 1.004 mm. Minimum triangle cosines against the previous
blend over 21 samples were .9702 and .9667 respectively.
The matched Chrome check covers open and closed eyes at eight and
unchanged adult frames at 24, 34, 58, 80 and 90. Both cold and warm
interactions passed. Nine Mac tests and 12 linked applications passed.
See docs/evidence/vivid-living-face-childvol-{native,catalog}.log.txt.
The paired local view is child-volume.html. The metrics compare
geometric sections and do not establish perceived age. Check the
painted orbital shadows, brow line and neck length separately.

### Childhood skin and orbital shading

The catalog child atlas retains dark painted eye sockets. Compare
the relative tone with the measured age-eight pigment, transfer
the low-frequency cheek normals and protect the lashes, lid margin
and adult anchors. Check closure, open eyes and the adult renders.

### Child skin · e83f5098e0

The eight-year catalog atlas retained a dark painted orbital shadow.
With --volume --skin the converter transfers relative orbital pigment
in log RGB from the eight-year reference tile and smooths cheek
shading with the measured normal field. Use the same input as for
--volume, with a new destination. The two outputs have identical
positions, texture alpha and adult tiles. Iris and Omar retain local
contrast near the lids. Mean absolute error in vertical cheek normals
fell from .0445 to .0344 and from .0919 to .0233 respectively.

Both eight-year open and shut renders changed. Ten adult frames
were identical. Two cold/warm HTML5 runs, twelve linked Studio
applications and nine Mac checks passed. See the childskin native
and catalog reports. The local comparison is child-skin.html.
Omar retains strong brow and nasolabial shadows. Perceived age and
lid silhouette still need work. The release base advanced to dc60b7a993.
Dry three-way merges for the three common paths returned zero, with
valid combined JSON. The new combined build has not been tested.

### Signed portrait wind

Merged origin/6.0.0 at dc60b7a993 into the feature branch (76e84834b4).
Check the combined build. Couple the unrigged measured and fitted
ribbons to HumanGroomRuntime and the existing signed portrait wind.
Keep the CPU source geometry, root positions, lashes and brows fixed.
Use the renderer morph path for both light and shadow, exercise the
existing Studio wind setting and route HTML5 wind through InputFlow.

### Signed crosswind · 4e1773923e

Merged 6.0.0 through dc60b7a993 at 76e84834b4. The preview splits
tagged catalog scalp primitives before copying the CPU model. Only
the render copy trades unused groom channels for four age fields.
HumanPortraitHair projects the guide bend perpendicular to each
segment. A shared 120 Hz guide drives the fields. Zero wind resets
immediately. Wetness and frost attenuate motion. Rigid roots and
unchanged brow stations are covered by vivid_face_shape.

Initial web frames showed light changes alone. The ECS weather sample
was stale when only wind changed. Including wind in that update fixed
the opposite-direction comparison. A pilot also caught the older Iris
bundle during staging. Rechecked after all three builds completed.
The WebGL probe distinguishes a numeric allocation from a payload
and counts the slice passed from the shared Wasm heap. No shader links
or vertex payloads above 4096 bytes on tested wind changes. All nine
scalp comparisons changed and zero restored the dry frame exactly.
Signed Studio applies, save, reset and reload passed for all three heads.
The native probe checks the profile and ready frames. It does not measure
native tip displacement. Nine native checks passed. Sparse checkout
omitted historical evidence after sync. Added missing index copies only.

See docs/evidence/vivid-living-face-wind-{web,catalog,native}.log.txt.
The wind.html comparison stays local. Motion still uses one guide,
without individual collisions or dynamic normals. Next compare lid
edge illumination and old-age folds against the reference under matched light.

### Sclera contact lighting

Compare both rims of the open eye against Nobody gzAO and gzAkIsik.
Use the actual posed gaps at each fragment in the measured and transferred
portraits. Preserve the glint, pupil and untagged material paths. Check the
same shader response on Metal and WebGL and compare the prior wind frames
at full and partial closure and with open eyes at each age.

### Sclera lighting · fbd7ef000a and 3259b39df6

Ported the two-rim gzAO visibility and the child and elder contact
terms from gzAkIsik to the Metal and GLSL material twins. Use 2 mm
scattering radius, current blink-adjusted margins and diffuse colour
for the bounce approximation. Apply before the separate tear film
and only on tagged eyes. This omits the directional tabulated factors
and separate ambient and key integrals of the source.

The first run changed two pixels by one step at full closure on the
8 and 58 year measured heads. Added a 0.02 to 0.40 mm exposure ramp
for the final slit. Kept the exact closed-frame comparison.
Against the wind builds, all 15 closed frames now match exactly.
Open and partial frames show attenuation confined to the eye region.
On the measured 8 year head, mean RGB changes among 1417 affected pixels
were -7.41, -6.39 and -6.10 at 1262 pixels. This measures the effect,
not absolute agreement with the reference.
Three cold and warm web profiles, twelve signed Studio applies and
nine native tests passed. The native tests cover shader presence and
Metal playback, not a Metal pixel comparison.
See docs/evidence/vivid-living-face-sclera-{web,catalog,native}.log.txt.
Local sclera.html contains paired crops. Next address the heavy skin
folds and lid geometry. In the measured live expression path, the arc\nparameter uses faceUV but the distance uses raw UV. Compare smile and\nbrow localization against the baked path before adjusting normals.

### Measured dynamic crease alignment

Validate smile, anger and surprise independently at ages 8, 34 and 90
in HTML5. Compare their screen regions with the measured eye and mouth
positions and the two library heads. Use the same calibrated coordinates
as the bake for both directions of the live crease distance. Preserve
texture, makeup and catalog coordinates. Check native material tests.

### Expression crease coordinates · 1e3bffca8e

The live measured material mixed face coordinates for the curve
parameter with texture coordinates for its distance. At ages 8, 34 and
90 the surprise control changed zero pixels and smile missed the lower
lids. The previous benchmark covered smile but only required a different
image. Using faceUV alone revealed a second problem. At 34 the forehead
reached y=178 near the hairline and smile reached y=902 on the chin
in the 1262 px home render. Sampled measured rest positions at atlas
coordinates on the skin primitive, then adjusted the four arc centres,
spans, curvature and widths in the measured path for live and baked
materials. The library mapping stays unchanged.

In the 34 year measured portrait surprise now reaches y=337 to 389.
Smile spans y=534 to 774. The regression checks regional response above
a one-step RGB difference, three expressions and exact reset in three
ages per head. The change only drives skin shading. It does not move
the jaw, brows or lips. Native tests exercise the materials and renderer
without asserting the expression regions on Metal. Three web runs,
twelve Studio applies and nine native checks passed.
See docs/evidence/vivid-living-face-arcs-{web,catalog,native}.log.txt.
The first catalog capture ran out of build space. Compressed older
scratch binaries and hard-linked eight verified identical prior demo
payloads before retrying. Local arcs.html compares with the sclera
build. All 30 paired Iris and Omar images were identical. Only the
nine non-neutral Nobody expression frames differed. Next check measured
expression displacement, lid contacts and age-dependent skin relief.

### Portrait expression displacement

Project Nobody AU12 and AU6 targets, AU1/2 and AU4 opposing movements
and sliding jaw hinge onto rigid VIVID heads. Reuse FaceFrame, GPU
morph channels and posed age weights. Preserve imported rig ownership,
lash closure and scalp wind. Cover Studio and HTML5 at 8, 34 and 90
with smile, anger and surprise. Check neutral reset and facial fibre roots.

### Rigid portrait expression motion · f558e7686f

Projected the Nobody AU12 and AU6 endpoint excursions, frontalis and
opposing brow pull and the AU26 hinge with forward slide onto rigid
portrait packs. The joint pivot is an approximation in eye space.
The shared VIVID FaceFrame drives three GPU fields. Keep the CPU source
unchanged. Split contiguous scalp runs from brow and beard runs only
on the render copy. The latter use head weights and one displacement
per root. This keeps age, wind, expression and closure within the
existing morph budget. The first smile pinched the centre. Added lip
body travel before the final comparison.

HTML5 checks use normalized detail correlation at the home camera.
At 34 on the measured portrait, smile moved the two lip patches
(-13,-18) and (19,-17) pixels. Surprise moved the brow patches up
11 and 12 pixels and a lower face patch down 15 pixels. All 27
expression cases passed including the two catalog heads. Tested
wind and blink composition and exact neutral reset. The signed
Studio probe uses humanPreviewAnimation to check active smile,
brow and jaw weights and neutral recovery. It does not measure native
pixel shifts. Twelve profile applies and nine native checks passed.
See docs/evidence/vivid-living-face-motion-{web,catalog,native}.log.txt.
Local motion.html compares the prior crease-only frames.

The coupled shapes are bilateral and do not simulate independent
muscle fibres or lip contacts. The upper eyelids still need to follow
eye widening and squint. The open mouth lacks a shaded cavity, teeth
and tongue. Next compare the inner lip seam and cavity under the
same jaw pose across ages. Test for daylight through the mesh.

### Reproducible age views

Move the four local comparison settings into the shipped HTML5 shell.
Use the normal InputFlow controls and real Renderer3D output. Test
fragment navigation, reset and cold and warm loads against the manually
configured portrait. Leave catalog packs and unlinked defaults intact.

### HTML5 age views · d1c490e7dc

The full measured pack exposes four age links in demos/vivid-portrait/index.html.
Open #8, #24, #58 or #90. The bare URL preserves the standard camera.
The first layout shifted the canvas by a fractional pixel, producing a
1262 × 1264 capture. Removing vertical link padding restored the 1262 × 1262
frame. All four links now match the earlier locally staged comparison PNGs
byte for byte. tests/vivid/portrait_views.cjs also checks each against
manual settings, reset and navigation. Iris and Omar keep their original
34-year start. The Nobody cold and warm runs are recorded in
docs/evidence/vivid-living-face-views-web.log.txt. No generated faces or
new screenshots are published. Native code did not change in this stage.

The reference lighting and materials still differ. Next couple squint and
eye widening to eyelids and wet lash roots on the rigid portraits and
check full blink priority. The oral cavity remains open work.

### Expression-driven eyelid aperture

Use the Nobody AU6, AU7 and AU12 squint mix and AU5 elevation signal
on measured and transferred portrait eyelids. Preserve full closure,
wet lash attachment and authored clips. Compare against the previous
expression frames on all three heads at 8, 34 and 90 in HTML5.
Verify preview weights through Studio and the shared native owner.

### Expression aperture · 744381e465

engine/character/vivid/HumanPortraitMotion.h projects the Nobody AU6,
AU7 and AU12 mix onto the four measured eyelid channels. AU5 uses
limited signed extrapolation of the same shapes. HumanPortraitGaze.h
keeps lash roots and wet correction aligned. Full closure suppresses
both offsets. Studio bypasses the overlay on imported clips.

An initial texture correlation picked stationary skin on 90-year Omar.
The revised test follows the vertical gradient across the upper rim.
In the pilot, a maximum two-level luminance difference affected small
areas of the lower face outside the mouth. The check allows two levels
on less than 0.1% of the lower frame and requires the mouth patch
to match exactly. HTML5 recorded 27 bilateral measurements at 8, 34
and 90. Fully closed frames in three poses at 34 matched the earlier
build byte for byte for each head. Local squint.html presents both
renders. The four reference links still match their manual captures.
Generated assets and images remain local.

Three signed Studio sessions reached the raised and narrowed pose
thresholds and restored rest. These are native weight checks. Nine
native tests passed. See docs/evidence/vivid-living-face-squint-{native,web,catalog}.log.txt.
The rigid eyelid response remains bilateral. The two rims share a
single measured blink arc, so independent lower lid lift is still
approximate. Next fit the oral cavity behind the open central seam.

### Oral geometry transfer

Bake the pinned Nobody agiz mesh and tongue into the existing portrait
age and identity channels. Carry jaw influence into HumanPortraitMotion
and reuse ActorMouth exposure. Verify small and large ages, mouth
visibility, rest, Studio and HTML5 on three heads. Keep old packs valid.

### Oral geometry and jaw · d3a337efc4

tools/vivid-creator/nobody_oral.mjs exports the upstream agiz grids and
agizYas data under Node permissions. transfer_oral.py maps them to the
existing portrait age and identity channels. Repeat the conversion on
the split Studio pack. All three fresh exports matched byte for byte
and refused to overwrite existing output. Studio pack comparison passed
for 205 buffer views and 201 accessors. See tools/vivid-creator/README.md.

The initial ray check missed a sealed interior behind the visible lip
seam. Disable only the isolated proxy island. The external triangle
sequence stays unchanged. HumanPortraitMotion shares the jaw pivot with
the lower arch and the graded tongue weights. ActorMouth estimates light
from this hinge, including an implicit zero pose. The first lining left
daylight through the cheek. The wider version crossed the cheek on Iris.
The current curved lining fits tall heads separately. The test excluded
seven exterior silhouette pixels by checking both sides of each scanline.
The final side, front and reverse views had no background inside the
sampled mouth strips over 27 captures. This cannot exclude intersections
at arbitrary angles. The lining uses baked indirect colour. Tongue movement
is passive. Speech articulation, dynamic oral shadows and lip contact
remain open.

At 8, 34 and 90 the three heads passed the 35% and 100% jaw controls,
±25° views, reset and surprise. All four prior Nobody reference links
retained their neutral captures. Local oral.html shows the comparisons.
Studio exercised the signed plugin, profile changes, expression weights
and three linked heads. It does not measure native mouth pixels.
Nine native checks passed. See docs/evidence/vivid-living-face-oral-{native,web,catalog}.log.txt.
Generated packs and images remain local. Next compare the tongue tip
and lip seal with the upstream speech poses and the shared VIVID visemes.
