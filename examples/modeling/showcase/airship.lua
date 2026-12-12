-- Airship showcase (4.1.0 modeling library): Catmull-Rom lathe envelope with swept brass ribs, rounded tail fins,
-- an SDF gondola (smooth union, repeated window cut-outs), a swept deck rail, sagging rigging cables, two engine
-- nacelles on Bezier struts with lofted, twisted propeller blades, and a big tail propeller.
local L = parameter("length", 12)
local R = parameter("radius", 2.1)
local H = 6.0                        -- envelope axis height
material{id = "envelope", preset = "fabric", color = {0.78, 0.72, 0.6}}
material{id = "brass", preset = "gold", color = {0.78, 0.6, 0.3}}
material{id = "wood", preset = "wood"}
material{id = "dark", preset = "steel", color = {0.25, 0.25, 0.27}}
material{id = "paint", preset = "paint", color = {0.55, 0.1, 0.08}}
material{id = "glass", preset = "glass"}

local s2 = math.sqrt(0.5)
local toX = {0, 0, -s2, s2}          -- local +Y -> world +X
local function yaw(a) return {0, math.sin(a / 2), 0, math.cos(a / 2)} end
local function qmul(a, b)
  return {a[4]*b[1] + a[1]*b[4] + a[2]*b[3] - a[3]*b[2], a[4]*b[2] - a[1]*b[3] + a[2]*b[4] + a[3]*b[1],
          a[4]*b[3] + a[1]*b[2] - a[2]*b[1] + a[3]*b[4], a[4]*b[4] - a[1]*b[1] - a[2]*b[2] - a[3]*b[3]}
end

-- Envelope: profile (radius, y) along the ship, nose at +Y (world +X).
local hull = {{0, -L/2}, {R*0.25, -L/2 + 0.25}, {R*0.62, -L*0.38}, {R*0.92, -L*0.2}, {R, 0}, {R*0.97, L*0.2},
              {R*0.8, L*0.36}, {R*0.45, L*0.46}, {0, L/2}}
node{id = "hull", material = "envelope", translation = {0, H, 0}, rotation = toX,
     geometry = {kind = "lathe", segments = 72, profile = {type = "catmullRom", samples = 10, points = hull}}}
-- Brass ribs at the profile's own points (the spline passes through them).
for i = 3, 7 do
  node{id = "rib" .. i, parent = "hull", material = "brass", translation = {0, hull[i][2], 0},
       geometry = {kind = "sweep", profile = {type = "circle", radius = 0.045, samples = 12},
                   path = {type = "circle", radius = hull[i][1] + 0.02, samples = 72}}}
end
-- Tail fins: rounded polyline profiles in the hull frame, extruded, four around the axis.
for k = 0, 3 do
  node{id = "fin" .. k, parent = "hull", material = "paint", rotation = yaw(k * math.pi / 2 + math.pi / 4),
       translation = {0, 0, 0},
       geometry = {kind = "extrude", height = 0.09, profile = {round = 0.25, samples = 6, points = {
         {R*0.3, -L/2 - 0.5}, {R*1.25, -L/2 - 0.3}, {R*1.05, -L*0.33}, {R*0.6, -L*0.3}}}}}
end
-- Tail propeller: hub and three lofted blades.
node{id = "tailHub", parent = "hull", material = "dark", translation = {0, -L/2 - 0.35, 0},
     geometry = {kind = "lathe", segments = 32, profile = {type = "catmullRom", samples = 6,
                 points = {{0, -0.45}, {0.16, -0.3}, {0.22, 0.05}, {0.18, 0.35}, {0, 0.4}}}}}
local function blades(prefix, parent, at, length, chord, count)
  for b = 0, count - 1 do
    local spin = yaw(b / count * 2 * math.pi)
    -- blade sections along local +X (rotate the section planes so +Z = +X), twisting from root to tip
    node{id = prefix .. b, parent = parent, material = "wood", translation = at, rotation = spin,
         geometry = {kind = "loft", steps = 4, sections = {
           {profile = {type = "rect", size = {chord * 0.6, 0.05}, radius = 0.02}, at = {0.1, 0, 0}, rotate = {0, 90, 35}},
           {profile = {type = "rect", size = {chord, 0.045}, radius = 0.02}, at = {length * 0.45, 0, 0}, rotate = {0, 90, 22}},
           {profile = {type = "rect", size = {chord * 0.55, 0.03}, radius = 0.012}, at = {length, 0, 0}, rotate = {0, 90, 10}}}}}
  end
end
blades("tailBlade", "tailHub", {0, -0.1, 0}, 1.3, 0.34, 3)

-- Gondola: SDF body (rounded hull smooth-united with a keel capsule) with a row of windows cut on both sides.
local GY = H - R - 1.25
node{id = "gondola", material = "wood", translation = {0, GY, 0}, geometry = {kind = "volumeCsg", resolution = 80,
  min = {-2.9, -0.95, -1.0}, max = {2.9, 0.75, 1.0}, fields = {
    {id = "cabin", op = "roundedBox", size = {4.8, 1.1, 1.5}, radius = 0.35},
    {id = "keel", op = "capsule", center = {0, -0.45, 0}, radius = 0.45, size = {0.1, 3.6, 0.1}, rotation = {0, 0, 1.5707963}},
    {id = "body", op = "smoothUnion", a = "cabin", b = "keel", k = 0.35},
    {id = "windows", op = "roundedBox", center = {0, 0.12, 0}, size = {0.34, 0.38, 2.4}, radius = 0.06,
     ["repeat"] = {spacing = {0.6, 0, 0}, count = {7, 1, 1}}},
    {id = "hull", op = "smoothSubtract", a = "body", b = "windows", k = 0.03}}, root = "hull"}}
node{id = "deck", parent = "gondola", material = "dark", translation = {0, 0.58, 0},
     geometry = {kind = "bevelBox", size = {4.4, 0.06, 1.3}, bevel = 0.02}}
node{id = "rail", parent = "gondola", material = "brass", translation = {0, 0.95, 0},
     geometry = {kind = "sweep", profile = {type = "circle", radius = 0.03, samples = 10},
                 path = {type = "rect", size = {4.3, 1.2}, radius = 0.25, samples = 6}}}
for i = 0, 8 do
  for side = -1, 1, 2 do
    node{id = "post" .. i .. (side > 0 and "a" or "b"), parent = "gondola", material = "brass",
         translation = {-2.0 + i * 0.5, 0.77, side * 0.6},
         geometry = {kind = "cylinder", radius = 0.02, height = 0.38, segments = 8}}
  end
end

-- Rigging: sagging cables from the deck rail up to the envelope.
local function hullRadiusAt(x)  -- polyline approximation, cables end slightly inside the skin
  for i = 1, #hull - 1 do
    local a, b = hull[i], hull[i + 1]
    if x >= a[2] and x <= b[2] then return a[1] + (b[1] - a[1]) * (x - a[2]) / (b[2] - a[2]) end
  end
  return 0
end
for i = 0, 4 do
  for side = -1, 1, 2 do
    local x = -2.0 + i
    local r = hullRadiusAt(x) * 0.97
    node{id = "cable" .. i .. (side > 0 and "a" or "b"), material = "dark",
         geometry = {kind = "cable", radius = 0.012, sag = 0.08, segments = 16, sides = 6,
                     anchors = {{x, GY + 0.95, side * 0.6}, {x * 1.05, H - r * 0.82, side * r * 0.57}}}}
  end
end

-- Engines: nacelles on Bezier struts, three-blade propellers at their rear.
for side = -1, 1, 2 do
  local id = side > 0 and "R" or "L"
  local nz = side * 2.35
  local nx, ny = -0.6, GY + 0.1
  node{id = "nacelle" .. id, material = "paint", translation = {nx, ny, nz}, rotation = toX,
       geometry = {kind = "lathe", segments = 40, profile = {type = "catmullRom", samples = 8,
                   points = {{0, -0.95}, {0.26, -0.75}, {0.34, -0.1}, {0.3, 0.6}, {0.12, 0.95}, {0, 1.0}}}}}
  node{id = "intake" .. id, parent = "nacelle" .. id, material = "brass", translation = {0, 0.55, 0},
       geometry = {kind = "sweep", profile = {type = "circle", radius = 0.035, samples = 10},
                   path = {type = "circle", radius = 0.33, samples = 40}}}
  node{id = "strut" .. id, material = "dark",
       geometry = {kind = "sweep", profile = {type = "rect", size = {0.22, 0.07}, radius = 0.03},
                   up = {1, 0, 0}, scale = {1, 0.7},
                   path = {type = "bezier", samples = 20, points = {
                     {nx, GY - 0.1, side * 0.7}, {nx, GY - 0.35, side * 1.4}, {nx, ny - 0.2, nz - side * 0.6}, {nx, ny, nz - side * 0.25}}}}}
  node{id = "hub" .. id, parent = "nacelle" .. id, material = "dark", translation = {0, -1.1, 0},
       geometry = {kind = "cone", radius = 0.14, height = 0.3, segments = 24}}
  blades("blade" .. id, "hub" .. id, {0, 0, 0}, 0.9, 0.26, 3)
end
