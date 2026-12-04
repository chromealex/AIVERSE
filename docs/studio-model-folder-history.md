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

## Recover a deleted asset

Check the asset’s dependencies before moving it to Trash. If deletion is the
latest asset operation, choose **History** → **Assets** and undo the deletion.
Redo moves the asset back to Trash. Through MCP, each of these changes
requires explicit confirmation against the current asset history version.

To recover a specific item from Trash through MCP, request a restore review
with `studio_asset_trash_restore_review`. Check the destination before confirming
`studio_asset_trash_restore` with the returned token and version. If another
edit changes the history, refresh it and review the operation again.
