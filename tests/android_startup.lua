-- Run from the engine root with lua tests/android_startup.lua
local function noop() end
local ctx = {OpenDataModel=function(_,_,m) return m end}
rmlui = {contexts={main=ctx}}
storage = {load=noop, save=noop}
local menu = false
game = {preview=noop, name=noop, maps=noop, language=noop, touch=noop,
    engineMenu=function(v) menu=v end,
    safeArea=function() return {top=0,right=0,bottom=0,left=0} end,
    json=function(p) if p=="ui/screens.json" then return {start="home"} end end}
local loads, opened, errors, retries = {}, 0, 0, 0
function ctx:LoadDocument(path)
    local n = path:match("screens/(.-)%.rml")
    loads[n] = (loads[n] or 0)+1
    if n=="missing" or (n=="transient" and loads[n]==1) then return nil end
    return {Show=noop,Hide=noop}
end
function _aiverseStartup(phase, name)
    if phase==3 then errors=errors+1 elseif phase==4 then retries=retries+1 end
end
dofile("engine/assets/ui/lib/meta.lua")
local function run() for _=1,600 do game._tick(1/60) end end
ui.screen("retry",{open=function()
    opened=opened+1
    if opened==1 then error("injected open error") end
end})
ui.reset("home")
ui.reset("transient")
run()
assert(ui.current()=="transient" and loads.transient==2)
ui.reset("retry")
run()
assert(ui.current()=="retry" and opened==2 and errors==2 and retries==2)
ui.reset("missing")
run()
assert(loads.missing==4 and ui.current()=="home" and not menu)
ui.reset("missing")
ui.reset("replacement")
run()
assert(loads.missing==5 and ui.current()=="replacement")
ui.screen("nested",{open=function() ui.reset("replacement"); error("superseded") end})
ui.reset("nested")
run()
assert(ui.current()=="replacement" and loads.nested==1)
print("Android root screen recovery passed")
