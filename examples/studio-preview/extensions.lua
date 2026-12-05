-- Example: merge into your project's editor/extensions.lua after reviewing
-- its existing callbacks. Two independent cameras over the current map.
-- This does not open a game-specific scene or edit any authored object.
local labels = { overview = "Overview", detail = "Detail" }
local version = 0

local function camera(ctx, yaw, distance)
    return {
        x = ctx.map_width / 2, y = 0, z = ctx.map_height / 2,
        distance = math.max(3, distance), yaw = yaw, pitch = 40, ortho = false
    }
end

function window(ctx)
    local extent = math.max(ctx.map_width, ctx.map_height, 8)
    return {
        {kind = "button", id = "reset_preview_cameras", label = "Reset preview cameras"},
        {kind = "preview3d", id = "overview", label = labels.overview,
         camera = camera(ctx, 35, extent * 1.5), cameraRevision = version},
        {kind = "preview3d", id = "detail", label = labels.detail,
         camera = camera(ctx, 145, extent * 0.4), cameraRevision = version}
    }
end

function on_action(ctx, id)
    if id == "reset_preview_cameras" then
        version = version + 1
        return {command = "status", text = "Preview cameras reset"}
    end
end

function on_preview_pick(ctx, id, hit)
    -- Only a status string is returned; do not issue editor mutation commands.
    if hit.hit then
        return id .. ": " .. (hit.entityId ~= "" and hit.entityId or hit.objectId)
    end
    return id .. ": no object"
end
