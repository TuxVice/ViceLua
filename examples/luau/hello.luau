-- hello: a small VISE script for ViceLuau. it draws a box with the player's position, and logs once a second
-- copy it to vicehook/plugins/scripts/ next to ViceLuau.so

local x, y, z = 0, 0, 0

vise.on_tick(function()
  local ped = vise.native.call("PLAYER::PLAYER_PED_ID", "->h")
  x, y, z = vise.native.call("ENTITY::GET_ENTITY_COORDS", "h,b->v3", ped, true)
  vise.wait(0)
end)

vise.timer.every(1000, function()
  vise.log(string.format("at %.1f %.1f %.1f", x, y, z))
end)

vise.ui.on_hud(function()
  vise.ui.draw_rect(24, 120, 260, 52, 0, 0, 0, 0.6)
  vise.ui.draw_text_px(36, 128, "Hello from Luau", 18, 1, 1, 1, 1, 1, 0)
  vise.ui.draw_text_px(36, 150, string.format("%.1f  %.1f  %.1f", x, y, z), 14, 0.7, 0.8, 1, 1, 0, 0)
end)
