# Changelog
## 0.9.0 — Serra Dourada
- Layered sunset, garage orbit, pit buildings, signal bridge and Gol GTS tail details.
- Midfield grid, revised opponents, smoother steering, lighter side contact and speed camera.
- Signed timing-line crossings, best lap and reserve pace for pit return.
- Preserve low-speed U-turns and 120 Hz KartCore integration.


## 0.8.6 — Free turnaround
- Low-speed sustained steering switches to unrestricted heading, including wrong-way travel.
- Returns to KartCore assisted handling when aligned forward and steering released.
- Wrong-way HUD warning and forward-only lap gate.
- 0.8.5 introduced the original KartCore drive equations at 120 Hz without drift.
- Emulator validation pending.

## 0.8.0 — Production pipeline preview
- Editable OBJ mesh with UV coordinates and material slots, converted at build time.
- First Gol GTS body study, directional face shading, higher-resolution wheels and simple contact shadows.
- Existing procedural textures, other cars and circuit remain provisional; not a finished vertical slice.
- CDI 0.8.0; emulator and hardware validation pending.

## 0.7.0 — Arcade presentation (includes 0.6.0)
- Portuguese title, garage selection, race results and bitmap lettering.
- Speed, fuel, nitro, rank, lap, elapsed time and FPS HUD.
- Original procedural eight-second music loop and engine, impact and nitro samples; X toggles new audio playback.
- Audio assets included in CDI; emulator validation pending.

## 0.5.2 — Continuous road
- Camera-space near-plane polygon clipping with interpolated texture coordinates.
- Preserve visible portions of road, barriers and scenery; fast path for fully visible quads.
- CDI 0.5.2; visual validation pending.

## 0.5.1 — Timing fix
- Fixed 60 Hz simulation driven by KOS microsecond timer, independent of render FPS.
- Buffered controller press events, fixed-step camera and AI, bounded catch-up after stalls.
- CDI 0.5.1; emulator validation pending.

## 0.5.0 — Arcade handling & rivals
- Stronger high-speed steering, quicker input response, separate travel heading and brake-assisted drift.
- Rival acceleration, curvature-dependent speed and lane changes for overtaking.
- Reduced distant scenery draw range; performance measurement pending.
- CDI 0.5.0; emulator tuning pending.

## 0.4.5 — Graphite & independent steering (includes 0.4.4)
- Player world-space position and independent heading; neutral steering no longer follows track curvature.
- Nearest-track projection for wall contact, lap progress and rival collision; checkpoint gate for laps.
- Smoothed chase camera, graphite edges on nearby car body/glass, paper HUD panels and simple impact/nitro strokes.
- CDI 0.4.5; handling and visual validation pending.

## 0.4.3 — Colored Pencil World (includes 0.4.2)
- Six distinct procedural body textures, separate glass, rubber and metal finishes.
- Dedicated paper, graphite road, grass, rock and concrete textures.
- Fourteen 64x64 RGB565 textures (112 KiB total), cached polygon header selection.
- CDI 0.4.3; emulator visual validation pending.

## 0.4.1 — Pencil rendering prototype
- Native PowerVR RGB565 procedural 64x64 grain and crosshatch texture, modulated by surface color.
- Textured car and scenery polygons, paper-like sky and ground, muted pencil palette.
- No external assets or programmable shaders; visual and performance validation pending.
- CDI 0.4.1.

## 0.4.0
- Revised original speedway geometry, grandstands, pit buildings, trees, mountain scenery, covered tunnel section, colored roadside boards and start gantry/checkered line.
- Distance culling for track and rival meshes.
- CDI 0.4.0; emulator and hardware validation pending.

## 0.3.0
- Six original procedural low-poly body and cabin profiles.
- Four polygonal wheels per car, hubcaps, shaded body panels, windows, bumpers, front and rear lights.
- Selfboot CDI version 0.3.0; visual and performance validation pending.

## 0.2.0
- D-pad steering, throttle and brake; analog steering retained.
- Smoothed steering, lateral inertia and model-specific grip.
- Arcade player/rival and barrier collision, speed penalties and impact indicator.
- Visible barriers and lane markings.
- Three camera modes (Y), rival speed based on track distance, reset of rival positions.
- CDI packaging version 0.2.0. Emulator validation pending.

## 0.1.0
- Native SH-4 racing prototype, six placeholder cars, eleven rivals, eight laps, fuel and nitro.
- Selfboot CDI reported working in Flycast by user.

