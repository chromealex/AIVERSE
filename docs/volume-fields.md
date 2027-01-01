# VOLUME · scalar fields in RPAK

`engine/fledge/volumes.fdg` makes the files of a volume (`volumes.files(field)`) for
any resource pack and reads them block by block (`volumes.reader(load, budget)`),
where `load` gives a file of the pack and checks it. The data
is a presentation asset. A scene entity can reference the pack through its
asset identifier without serializing streaming state into the simulation.

The index at volume/index.bin stores VOL1, version 2, edge 16, X/Y/Z counts,
channels, frames, scalar type, four millimetre landmarks and scale/offset.
Little-endian integers, marks with 32 bits behind the point (version 1: 16 bits,
still read), the two doubles as IEEE bit patterns.
Landmarks are voxel centres at (0,0,0), (1,0,0), (0,1,0) and (0,0,1).
Calibrate once with frames.calibrate(1, layout.marks). Physical values equal raw × scale
plus offset. Channels are interleaved, followed by X, Y, Z and frame.
Types are signed and unsigned 8/16/32-bit integers and 32-bit float.

Each block has path volume/frame/level/z_y_x.bin. Boundary blocks contain
only valid samples. At level L each axis samples index i × 2^L from level
zero. This nearest decimation preserves labels and the original voxel centre,
but can miss thin structures. Use level zero for quantitative comparisons.
Frame indices and block coordinates start at zero. A pack can contain
1–16 channels, 1–65536 frames, axes up to 32768 and 1 TiB total logical
source data. `volumes.files` holds the dense source and derived blocks in
memory. Size the authoring workload for available memory.

For a split pack include volume/index.bin and the coarsest paths in
SplitOptions::base. Use the normal chunk manager to verify and attach
missing chunks. Retry the requested block after attachment. Each read
verifies the RPAK entry hash before admission. The default 8 MiB LRU
budget counts decoded bytes, excluding metadata and temporary decoder
buffers. Each reader belongs to one consumer. Copy a borrowed block before
calling read again. Full frame decoding defaults to a separate 256 MiB cap.

See tests/fledge/modules/volumes_test.fdg for series, cache eviction and parts
that come later.

## Physical projection

The Modeling CPU reference in https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/tools/modeling/VolumeRenderer.h accepts dense
fields (including `volumes.frame` output), optional source-to-reference affine
registrations in millimetres and indexed Modeling meshes in metres. Layer
order is front to back at the same ray distance. Give an overlay priority
by putting it before an opaque base. Transfer stops use physical sample
values, RGB and opacity in [0,1]. The composite mode corrects opacity for
the ray step in mm. Maximum projects each scalar layer separately. Iso
shades the first sample of each above-threshold interval. Thin surfaces
can require a higher sample count. The opaque mesh depth clips the rays.

All four views share View::cursorMm. Image::point(cursorPixel.x,cursorPixel.y)
maps back to that coordinate on the reference plane. Pixel coordinates refer
to centres. Image::rightMm and downMm encode the physical display scale.
For an oblique input the three slices remain orthogonal in world space.
Use nearest sampling for categorical layers and trilinear interpolation
for continuous values. Output is straight RGBA8. CPU limits are 8 layers,
8 surfaces, 1024 pixels per side, 1024 ray steps, 128 million layer samples
and 64 million mesh bounding-box fragments per request.
