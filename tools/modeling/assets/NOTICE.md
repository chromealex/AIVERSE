# BodyParts3D reference surfaces

BodyParts3D, © The Database Center for Life Science licensed under CC Attribution 4.0 International

[Provider terms](https://dbarchive.biosciencedbc.jp/en/bodyparts3d/lic.html) ·
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) ·
[Downloads](https://dbarchive.biosciencedbc.jp/en/bodyparts3d/download.html) ·
[Original paper](https://doi.org/10.1093/nar/gkn613)

BodyParts3D.bin is an adapted selection. The geometry has been regrouped,
rotated to Y up, translated, converted from millimetres to metres, simplified
and quantized. Skin regions were split for articulation. A regional inset of
the abdominal surface illustrates fat. Mesh colours and schematic route
guides are project additions. Neither the provider nor the authors have
validated these changes. Retain attribution with redistributed models and
captures. The five source lung lobes from the 2011 archive retain this
historical notice in their OBJ headers, predating the current database terms.

> BodyParts3D, Copyright(C) 2010-2011 The Database Center for Life Science licensed under CC Attribution-Share Alike 2.1 Japan.

[Original terms](https://creativecommons.org/licenses/by-sa/2.1/jp/)

## Rebuilding the offline pack

Use an external working directory. Download the following files there.

- [4.0 is-a meshes](https://dbarchive.biosciencedbc.jp/data/bodyparts3d/LATEST/isa_BP3D_4.0_obj_99.zip) as isa.zip
- [4.0 is-a index](https://dbarchive.biosciencedbc.jp/data/bodyparts3d/LATEST/isa_element_parts.txt) and [part-of index](https://dbarchive.biosciencedbc.jp/data/bodyparts3d/LATEST/partof_element_parts.txt) with their original names
- [3.0 meshes](https://dbarchive.biosciencedbc.jp/data/bodyparts3d/20110915/BodyParts3D_3.0_obj_95.zip) as hi.zip. Only FMA7333, FMA7337, FMA7383, FMA7370 and FMA7371 are used.

Run `python prepare_body.py SOURCE_DIRECTORY OUTPUT_DIRECTORY/BodyParts3D.bin`
with NumPy 2.5.5 and fast-simplification 0.2.0. Compare the adjacent JSON
mapping and SHA-256 hashes of the uncompressed OBJ entries before replacing
the pack. The normal build needs neither Python packages nor a network.
