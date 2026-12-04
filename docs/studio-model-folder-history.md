# Undo a model replacement and folder move

Open **History** and choose **Assets**. When a glTF or GLB replacement and
a move of its containing folder are adjacent, **Undo model and folder** restores
the previous file and the earlier folder path together. **Redo model and folder**
reapplies both edits, including after reopening the project. The ordinary
**Undo** and **Redo** buttons still move one entry at a time.

For example, replace `Pack/Mesh.gltf` with a version using `Paint.png`, then move
`Pack` into `B`. A paired undo restores the original model in `Pack`. Redo restores
`B/Pack/Mesh.gltf` and keeps its texture reference bound to the same asset.

Use one model and one folder per operation. If the file, its metadata or a sibling
changed outside Studio, check those changes before navigating history. Moves that
also require rewriting a replacement payload in recovery storage remain separate.
