"""Optional per-hall content for tools/renderbench/museum_showcase.py.

museum_showcase builds the architecture (shells, doors, base lights, signs) and then, for every
room it publishes in scene.json `museum.halls[]`, imports `museum_rooms/<hall id>.py` if it
exists and calls:

    def build(hall: dict, ctx: RoomContext) -> dict | None

`hall` is the published frame (id, title, thetaDegrees, origin, forward, right, up, yawDegrees,
floorY, size {width, depth, height}, door {center, width, height}, plus room-specific keys such as
`range` for hall 6 or `strataFront` for hall 5). Local coordinates: u forward from the hall's end
wall (u = 0, the drum's outer face) into the room, v to the right, y up from the hall floor.

`ctx` (museum_showcase.RoomContext) adds content without touching the generator:
  ctx.local(u, y, v) -> world xyz            ctx.yaw(extra) -> node yaw (local +X = forward)
  ctx.add(name, mesh, material, u, y, v, yaw, collide=True, emissive=False)
        collide=True -> museum.gltf (walk collision, shadow caster); False -> detail.gltf, streamed with the
        hall (detail_<hall>.gltf: drawn with the cell, still a start-up shadow caster and walk collider; emissive
        materials never cast)
        material: shared key ("floor", "stone", "steel", "chrome", "gold", "wood", "led", "glass",
        "blocks", "blocksDark", "dark", ...) or a dict of Scene.mat kwargs with a unique "name"
  ctx.light(u, y, v, color, radius, intensity, light_id)  (whole scene <= 32 point lights)
  ctx.camera(name, eye_uyv, target_uyv, fov)               (adds a still/tour camera)
  ctx.model({"path": ..., "bake": False, ...}, u, y, v)    (extra scene.json model; no rotation)
  ctx.out / ctx.textures (output folder), ctx.ms (material_showcase), ctx.np, ctx.Tris, ctx.box,
  ctx.arch (museum_arch module)
The returned dict is stored as `museum.halls[i].data` in scene.json.

A second owner of part of a hall adds a companion module `museum_rooms/<hall id>__<part>.py` with the
same build(hall, ctx); it runs after `<hall id>.py` and its dict is stored as `data[<part>]`
(e.g. range__vivid.py: VIVID portraits and walkers in the front area of hall 6). A "recipe" key in
any returned dict holds top-level renderbench recipe keys (e.g. "vivid") merged into scene.json.

Room ids: materials, light, gi, glass, lod_gallery (hall 5, 38 m deep), range (hall 6), darkroom.
"""
