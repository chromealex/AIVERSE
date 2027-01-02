-- Run by nemi_fledge_game_menus_tests --android-startup with GameMenus.
local menu = false
function game.engineMenu(v) menu=v end
local loads, opened, errors, retries = {}, 0, 0, 0
function _nemiStartup(phase, name)
    if phase==0 then loads[name]=(loads[name] or 0)+1 end
    if phase==3 then errors=errors+1 elseif phase==4 then retries=retries+1 end
end
function checkStartup()
    local function run() for _=1,600 do game._tick(1/60) end end
    ui.screen("retry",{open=function()
        opened=opened+1
        if opened==1 then error("injected open error") end
    end})
    ui.reset("home")
    local marker = function() end
    ui.reset("transient", {marker=marker})
    run()
    assert(ui.current()=="transient" and loads.transient==2)
    assert(ui.params().marker==marker)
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
end
