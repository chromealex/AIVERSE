-- Lua twin of the generated native module pulse (tests/livepatch/generated/PulseModule.cpp), LivePatch Stage 39.
-- Same logic as the C++ LOGIC-TICK block; tests/livepatch/lua_twin.cpp checks state parity every tick.
-- Configuration (cfg.*) stays C++: the twin reads the values the module validated. fx values are stored raw.
function tick(s)
  local period = s.v["cfg.period"]
  if game.tick() % period == 0 then
    s.v.pulse = s.v.pulse + s.v["cfg.amount"]
  end
end
