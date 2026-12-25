# Hand-over notes

Afro Samurai, European disc, title ID 4E4D07D8, image base 0x82000000. Template: Blades of Time.

| Functions hooked | File | Why |
|---|---|---|
| sub_826E3060, sub_826864A8 | afro_fps.cpp | frame rate and game speed |
| sub_825AE580 | afro_movies.cpp | startup logos |
| sub_827B20E8, sub_82805118, sub_827B9C58, sub_826B10E8 | afro_camera.cpp | field of view, 1:1 mouse aim |
| sub_826620B8, sub_826622E0, sub_82733960 | afro_cheats.cpp | health, focus, hits |
| sub_826FABA0, sub_826FB728, sub_827BB298, sub_827BB170 | afro_cheats.cpp | bloom, depth of field, camera shake |
| sub_825C4260, sub_825C3A90, sub_825C3980 | afro_words.cpp | neutral wording, stick and Start names |
| sub_827E4930 | afro_waypoints.cpp | enemy stuck below its waypoint (combatintro only) |

Causes worth knowing
- Silent cutscene voices: an XMA packet in which no frame starts, last of its stream in the buffer. The stream's
  skip chain must be followed into the next buffer (xma_context_new.cc). `AFRO_XMA_FOLLOW_CHAIN=0` turns it off.
- Black flicker on Afro's headband: Direct3D shrinks a constant depth offset on a float depth buffer, so two
  surfaces fought over which was in front. It is now added to the depth in the vertex shader, as the console does
  (draw_util, `AFRO_FLAT_DEPTH_OFFSET=0` turns it off).
- V-Sync at half the frame rate: the game shows a picture on every second vblank (`kVblanksPerFrame` in options.cpp).
- Pacing: only new game frames are shown, and the game step is smoothed to the even frame time (drift is repaid).
  `AFRO_OLD_PACING=1` turns both off, `AFRO_PACE_CSV=file` records them.
- God mode is left as it is: the first boss has to beat the player, so the option only says to turn it off there.
- Black frames: EDRAM ranges are kept from wrapping (`AFRO_RT_NO_EDRAM_WRAP=0` turns it off).
- Reconfiguring CMake puts the Xenia patch back: regenerate `patches/xenia-afro.patch` after any edit there.
- After a new hook, rebuild `ci/stub_ppc` from the undefined `sub_` symbols (llvm-nm).

Test switches: `AFRO_AUTOPRESS`, `AFRO_AUDIO_DUMP`, `AFRO_DARK_LOG=1` with `AFRO_DUMP_FRAMES`,
`AFRO_TEST_WAYPOINT=8`, `AFRO_NO_WAYPOINT_FIX=1`, `AFRO_NO_TEXT_PATCH=1`, `AFRO_NO_SPLASH=1`.

Not checked: whole levels, bosses, Lowdown East Pass at 60 FPS, long
sessions, handhelds, Linux. The stuck enemy fix was seen working in a real play session.
