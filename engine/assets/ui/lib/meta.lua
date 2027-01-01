-- What the scripts of a game in Lua call: the tables `ui`, `profile` and `shop`, and game.on / game.off. The client runs it before
-- the game's ui/main.lua. What they do is engine/ui/fledge/menus.fdg; here are only the values and functions of Lua.
-- Reference: docs/ui-scripting.md. Games extend these tables from ui/main.lua; don't edit this file.

local menus = _menus
_menus = nil
local ask = menus.ask

-- ------------------------------------------------------------------ events
local startup = _nemiStartup
local retryRoot
local handlers = {}
-- Optional host observer for individual callbacks. Keep the original pcall in
-- yieldable coroutines and when there is no standalone diagnostic session.
local pulseEvent = _nemiPulseEvent

local function run(what, fn, ...)
    local call = pulseEvent and not coroutine.isyieldable() and pulseEvent or pcall
    local ok, err = call(fn, ...)
    if not ok then print(what .. ": " .. tostring(err)) end
end

function game.on(event, fn)
    handlers[event] = handlers[event] or {}
    table.insert(handlers[event], fn)
    return fn
end

function game.off(event, fn)
    local list = handlers[event]
    if not list then return end
    for i = #list, 1, -1 do if list[i] == fn then table.remove(list, i) end end
end

function game._emit(event, data)
    local list = handlers[event]
    if not list then return end
    for _, fn in ipairs({table.unpack(list)}) do run("event " .. event, fn, data) end   -- a copy: handlers may unsubscribe themselves
end

function game._tick(dt)
    if handlers.update then game._emit("update", dt) end
end

-- ------------------------------------------------------------------ profile
local data = menus.value("profile")
local shared = false   -- the game has a table of the profile and may change it by itself

-- The tables that the game has stay the same ones
local function refill(old, new)
    for k in pairs(old) do if new[k] == nil then old[k] = nil end end
    for k, v in pairs(new) do
        if type(v) == "table" and type(old[k]) == "table" then refill(old[k], v)
        elseif old[k] ~= v then old[k] = v end
    end
end

profile = setmetatable({}, {__index = function(_, key)
    if key == "data" then shared = true; return data end
end})

function profile.get(path, default)
    local v = data
    for part in tostring(path):gmatch("[^%.]+") do
        if type(v) ~= "table" then return default end
        v = v[part]
    end
    if v == nil then return default end
    if type(v) == "table" then shared = true end
    return v
end

function profile.set(path, value) ask("set", tostring(path), value); return value end
function profile.add(path, n) ask("add", tostring(path), n or 1); return profile.get(path) end
function profile.can(costs) return table.unpack(select(2, ask("can", nil, costs))) end
function profile.spend(costs) return table.unpack(select(2, ask("spend", nil, costs))) end
function profile.give(gifts) ask("give", nil, gifts) end
function profile.merge(tbl) ask("merge", nil, tbl) end
function profile.reset() ask("resetProfile") end
function profile.save() ask("save") end

-- ------------------------------------------------------------------ shop
shop = {}
local waiting, last = {}, 0

local function later(what, id, done)
    last = last + 1
    waiting[last] = done or function() end
    ask(what, id, last)
end

function shop.list(kind) return select(2, ask("shop", kind)) end
function shop.buy(id) return table.unpack(select(2, ask("buy", id))) end
function shop.buyReal(id, done) later("buyReal", id, done) end
function shop.restore(done) later("restore", nil, done) end
function shop.watch(id, done) later("watch", id, done) end
function shop.cooldown(id) return select(2, ask("cooldown", tostring(id))) end
function shop.loadPrices() ask("loadPrices") end

-- ------------------------------------------------------------------ screens
ui = {}
local hooks, params = {}, {}
local top     -- the screen or popup in front
local given   -- the parameters of the ask that runs: they may have functions, which the menus do not see

local function go(what, name, p)
    given = p or {}
    if not ask(what, name, given) then error("ui: no screen '" .. tostring(name) .. "' (ui/screens/" .. tostring(name) .. ".rml)", 3) end
end

-- ui.screen(name, {open = fn(params, doc), close = fn(doc), back = fn() -> true when handled})
function ui.screen(name, h) hooks[name] = h; return h end
function ui.open(name, p) go("open", name, p) end
function ui.replace(name, p) go("replace", name, p) end
function ui.reset(name, p) go("reset", name, p) end        -- clears the history
function ui.popup(name, p) go("popup", name, p) end
function ui.home(p) go("home", nil, p) end                 -- "start" of ui/screens.json, clears the history
function ui.start(name, p) go("start", name, p) end        -- instead of the engine main menu
function ui.preview(name, p) go("preview", name, p) end    -- MCP: one screen, nothing is saved, no matches start
function ui.boot(isPreview) go("boot", nil, isPreview or false) end   -- the client after ui/main.lua
function ui.closePopup(name) return select(2, ask("closePopup", name)) end
function ui.back() return select(2, ask("back")) end       -- true when something closed
function ui.current() return top end
function ui.root() return select(2, ask("root")) end
function ui.isOpen(name) return select(2, ask("isOpen", name)) end
function ui.params(name) return params[name or ui.current()] or {} end
function ui.document(name)
    name = name or ui.current()
    return name and menus.document(name)
end
function ui._reload() ask("reload") end                    -- LivePatch Kind::Ui (docs/livepatch.md)

-- ------------------------------------------------------------------ data model "meta"
local own = {profile = true, params = true, menu = true, screen = true, shop = true, game = true, safe = true, safeStyle = true}   -- of the menus
for _, key in ipairs({"wiz", "wizCur", "wizLevels", "wizUpgrades", "wizDaily", "wizResult"}) do own[key] = menus.value(key) ~= nil end   -- of the game wizard
local model = rmlui.contexts["main"]:OpenDataModel("meta", {
    state = {},                       -- free for the game: ui.set("state", {...}) or ui.set(key, value)
})

function ui.set(key, value)
    if own[key] then menus.value(key, value) else model[key] = value end
    return value
end
function ui.get(key)
    if key == "profile" then return profile.data end
    if own[key] then return menus.value(key) end
    return model[key]
end
function ui.refresh(key) ui.set(key, ui.get(key)) end

-- ------------------------------------------------------------------ what the menus ask
local answers = {}
function menus.on(what, ...) return answers[what](...) end

function answers.profile(new) refill(data, new) end
function answers.current(name) top = name end
function answers.changed() return shared and data or nil end
function answers.params(name, new)
    -- a popup of the menus names what its buttons do
    for _, which in ipairs({"ok", "cancel"}) do
        local act = new and new[which]
        if type(act) == "string" then new[which] = function() ask("call", act) end end
    end
    params[name] = new or given
end
-- call('shop.buy', it.id) of a document: any global function by dotted name
function answers.call(name, ...)
    local f = _G
    for part in name:gmatch("[^%.]+") do f = type(f) == "table" and f[part] or nil end
    if type(f) ~= "function" then return false end
    f(...)
    return true
end
function answers.choice(name, which)
    local fn = (params[name] or {})[which]
    if type(fn) == "function" then fn() end
end
function answers.event(name, value)
    if startup and name == "_nemiStartup" then
        startup(value.phase, value.screen, value.attempt)
        retryRoot = value.phase == 3 and value.attempt < 3 and params[value.screen] or nil
        return
    end
    if name == "profile" then
        shared = shared or handlers.profile ~= nil
        value = data
    elseif name == "open" then value.params = params[value.screen] end
    game._emit(name, value)
end
function answers.hook(name, what)
    local root = what == "openRoot"
    if root then what = "open" end
    local fn = hooks[name] and hooks[name][what]
    if not fn then return root end
    local ok, result
    if what == "open" then ok, result = pcall(fn, params[name] or {}, ui.document(name))
    elseif what == "close" then ok, result = pcall(fn, ui.document(name))
    else ok, result = pcall(fn) end
    if not ok and what ~= "back" then print("ui: " .. tostring(result)) end
    if root then return ok end
    return ok and result and true or false
end
function answers.done(id, values)
    local fn = waiting[id]
    waiting[id] = nil
    run("shop", fn, table.unpack(values, 1, 3))
end

if startup then
    ask("enableStartup")
    game.on("update", function(dt)
        if not retryRoot then return end
        given = retryRoot
        local _, pending = ask("advanceStartup", nil, dt)
        if not pending then retryRoot = nil end
    end)
end
