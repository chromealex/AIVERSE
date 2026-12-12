-- The pulse twin with the Stage 36 v2 edit (twice the amount per pulse): the form a mobile preview sends.
function tick(s)
  local period = s.v["cfg.period"]
  if game.tick() % period == 0 then
    s.v.pulse = s.v.pulse + 2 * s.v["cfg.amount"]
  end
end
