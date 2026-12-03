# Local volume import

The host adapter in tools/modeling/MedicalImport.h accepts local byte buffers.
The caller must review pixel content before import. Only use synthetic or
appropriately cleared inputs. The output contains sample values, dimensions,
channel and frame counts, source scalar encoding, physical calibration and
scale. Study, series and instance identifiers are transient grouping keys.
No original headers, names, comments, filenames or extensions are exported.

**This is metadata minimisation, not proof of anonymity.** Names can appear
in pixels and anatomy may identify a person. The adapter cannot establish
consent or scrub faces. It does not implement a certified DICOM confidentiality
profile. Do not publish source files, pixel exports or reconstructed volumes
on the strength of stripped metadata alone.

## Supported subset

- DICOM Part 10, explicit or implicit little-endian VR, one MONOCHROME2
  image per file, native integer pixel data with 8/16/32 bits allocated.
  The adapter requires Burned In Annotation NO. Stored bits are masked
  and signed samples are extended from High Bit. Optional rescale slope
  and intercept must appear as a pair. Compressed data, undefined lengths,
  enhanced multiframe objects, modality LUTs and inconsistent stacks fail.
- Group by Study and Series Instance UID. Sort along the cross product
  of the two patient direction cosines. Pixel Spacing is row then column.
  Validate position, orientation, spacing, shape, reference and scaling
  across the stack. A single slice needs explicit Spacing Between Slices.
  Gaps cannot always be inferred if spacing is absent and all remaining
  slices are equally spaced. A tilted stack requires prior resampling.
- Uncompressed single-file NIfTI-1, 3D or 4D, either byte order, 8/16/32-bit
  integers or float32. Prefer sform, otherwise use qform with qfac. Reject
  missing transforms, unknown spatial units and inconsistent payload sizes.
  Convert right-anterior-superior coordinates to left-posterior-superior mm.
- Each batch is bounded to 512 MiB and at most 8192 DICOM instances.
  Unsupported data fails the entire import without publishing partial results.

References include the [DICOM image plane module](https://dicom.nema.org/medical/dicom/current/output/chtml/part03/sect_C.7.6.2.html),
[DICOM data element encoding](https://dicom.nema.org/medical/dicom/current/output/chtml/part05/chapter_7.html),
[confidentiality options](https://dicom.nema.org/medical/dicom/current/output/chtml/part15/sect_E.3.html)
and [NIfTI-1 header definitions](https://github.com/NIFTI-Imaging/nifti_clib/blob/master/niftilib/nifti1.h).
