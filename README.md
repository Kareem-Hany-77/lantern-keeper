# Lantern Keeper

A 2D cave platformer written in C++ with OpenGL (GLUT). Your lantern is your health:
the oil burns down, the light shrinks, and shadow creatures freeze while inside your light
(but they still hurt if you touch them).

## Game modes
- **Survival** - one endless room. Oil drops and enemies keep spawning and the danger rises
  every 20 seconds. Oil is only visible near your light, so you have to search for it. Hold your light on an enemy for 4 seconds to dissolve it. Touching any enemy costs oil, knocks you back and flashes red. Your best time is saved.
- **Levels** - 10 hand-made levels. Reach the glowing exit door before the oil runs out.
  Finish with 60% oil for 3 stars (30% for 2). Finishing a level unlocks the next one.

## Controls
| Key | Action |
|---|---|
| Arrows or A / D | Move |
| SPACE (or UP / W) | Jump |
| R | Restart |
| P or ESC | Pause |
| F11 | Fullscreen on/off |
| ENTER / mouse | Menus |

In the level select, **U** unlocks every level (for testing).

## Settings
**SETTINGS** is on the main menu and in the pause panel: music volume, sound-effects volume
(drag the bars with the mouse, or use LEFT / RIGHT), fullscreen, and a controls reminder.
Your choices are saved in `settings.dat` next to the exe.

## Story videos
Level 1 starts with an intro video and finishing level 10 plays an outro video (then the result
panel opens). Put them in `assets/video/` as `intro.mp4` and `outro.mp4` (see `assets/video/README.txt`).
They play with their own sound (the game music is switched off meanwhile) and can be skipped with
SPACE, ENTER, ESC or a click. If a file is missing the game just carries on.

## Run it
1. Install **Visual Studio** (Community is fine) with the *Desktop development with C++* workload.
2. Install the **C/C++ extension** in VS Code.
3. Open this folder in VS Code (**File > Open Folder**) and press **F5**.

**Share it with your team:** double-click `make_release.bat`. It builds the game and creates
`release\LanternKeeper.zip` (exe + glut32.dll + assets). Send that zip; they unzip it and run `lantern_keeper.exe`.

`build_game.bat` finds the compiler, compiles `main.cpp` and every `.cpp` under `src/`, and links
GLUT from `include/` and `lib/`. `glut32.dll` must stay next to the exe.

## Project layout
```
main.cpp            window + GLUT callbacks only
build_game.bat      builds everything (new files are picked up automatically)
include/  lib/      GLUT headers and library
src/
  core/       config.h (all constants), game (state machine), input, settings (saved options), window (fullscreen)
  ui/         menu, level_select, pause, results, settings_panel, hud, button_list, ui, text
  audio/      sound (what plays when), mixer + output (software mixer, waveOut), wav (loader)
  video/      video (plays the intro / outro through Windows MCI)
  gameplay/   play (the gameplay screen), oil, progress (saves), survival, spawner
  entities/   player, enemy, enemy_ai
  physics/    movement (gravity, jump, collisions)
  world/      platform, objects, door, background, level, level_data_a/b, level_tuning
  render/     shapes, light (darkness + glow), sprite, sprite_player, sprite_enemy
```
Rule of thumb: one file per feature, every file under about 150 lines, file names unique.
Saved progress lives in `progress.dat` next to the exe (ignored by Git).

## Editing levels
Levels are ASCII maps in `src/world/level_data_a.cpp` (1-5) and `level_data_b.cpp` (6-10).
Each map is 20 x 15 tiles (40 px each), row 0 is the top of the screen.

| Char | Meaning |
|---|---|
| `#` | solid block |
| `=` | thin ledge (top half of a tile) |
| `P` | player start |
| `D` | exit door |
| `o` | oil drop |
| `c` | crawler (walks, turns at edges) |
| `b` | bat (flies at you in the dark) |
| `g` | ghost (drifts through walls, but only while your back is turned) |

Jump limits to keep a level fair: about 2 tiles up (80 px) and a 2-3 tile gap sideways.
Per-level difficulty (oil burn speed, enemy speed) is in `src/world/level_tuning.cpp`.
Every enemy placed next to the route is a real obstacle now: frozen ones still hurt if you touch them.
The survival room is `ARENA_MAP` at the end of `level_data_b.cpp`.

## Sprites
Characters are pixel art stored as text rows in `src/render/sprite_player.cpp`,
`sprite_player_walk.cpp` and `sprite_enemy.cpp` (one character = one pixel, colours in `sprite.cpp`). The cave background (`assets/cave_bg.tga`) and platform rock (`assets/rock.tga`) are
pictures loaded at start (keep the `assets/` folder next to the exe; if they are missing the game falls back to plain shapes).

## Tuning numbers
All in `src/core/config.h`: gravity, jump, speeds, oil drain and pickup, light radius,
enemy speeds, freeze distance, hit damage and knockback, star thresholds, survival dissolve time.

## Not in v1 (planned for v2)
Sound effects, music and an options menu with volume.

## Loading screen

On start the game shows `assets/loading.jpg` with a yellow loading bar (drawn in code, `src/ui/loading.cpp`) while it loads saves, sounds and textures, then fades into the menu. See `assets/README_loading.txt`.

## Fonts, menu style and the death animation

- Text is drawn from baked font pictures in `assets/fonts/` (Cinzel for titles and buttons, Alegreya Sans for small text, both SIL OFL, see `FONTS_LICENSE.txt`). To change the fonts run `tools/make_font_atlas.py` (instructions inside). If the pictures are missing the game falls back to the old GLUT fonts.
- `src/ui/decor.cpp` holds the menu atmosphere (embers, vignette, lantern icon); `src/render/shapes.cpp` has the carved panel / chamfered button shapes.
- `src/gameplay/death_fx.cpp` is the lantern death animation. The circle starts growing and the music slows and sinks underwater at once; the death sound lands on the circle's peak together with a shock ring, and the result panel opens right then while the fire collapses behind it. Timings (`SFX_AT`, `IMPACT`, `PANEL_AT`...) are constants at the top of the file. The underwater effect lives in `src/audio/mixer.cpp` (`MixerSetWater`).
