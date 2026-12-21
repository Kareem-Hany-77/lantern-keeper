<div align="center">

<img src="assets/loading.jpg" alt="Lantern Keeper - the fire remembers" width="100%">

# 🏮 LANTERN KEEPER 🏮

### *The fire remembers.*

A hand-built 2D cave platformer in **C++ / OpenGL**.
Carry the last lantern through ten caves, keep the dark away, and bring the fire back to the village.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/OpenGL-GLUT-5586A4?style=for-the-badge&logo=opengl&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-MSVC-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Levels](https://img.shields.io/badge/Levels-10%20%2B%20Boss-f5b942?style=for-the-badge)

[**Play**](#-quick-start) · [**Gameplay**](#-gameplay) · [**Screenshots**](#-screenshots) · [**Controls**](#-controls) · [**The Boss**](#-the-boss) · [**Dev docs**](#-for-developers)

<br>

<img src="docs/menu.gif" alt="Main menu" width="70%">

</div>

---

## 📖 The story

The village fire has gone out. You take the last lantern and walk down into the cave to light it again.
Every level is darker than the one before. At the very bottom waits the stone that can restart the fire, and the **Umbra Keeper** that guards it.

The game opens and closes with a short story video (`intro.mp4`, `outro.mp4`).

---

## ✨ Features

| | |
|---|---|
| 🕯️ **Light is everything** | Your lantern is your health, your weapon and your map. Oil runs out. Pick up drops to keep it burning. |
| 🗺️ **10 handcrafted levels** | Earn up to ⭐⭐⭐ per level by finishing with oil to spare. |
| ♾️ **Survival mode** | An endless room where the danger rises every 20 seconds. Your best time is saved. |
| 👹 **Final boss** | The Umbra Keeper: dashes, shadow bolts, two phases. |
| 👻 **Smart enemies** | Crawlers, bats, and a ghost that only moves when your back is turned. |
| 🎨 **Styled UI** | Cinzel and Alegreya Sans fonts, gold-framed panels, embers and a glowing lantern. |
| 🔥 **Lantern-fire death** | The flame flares, collapses, and the music sinks underwater. |
| 🔊 **Custom audio engine** | A software mixer with music, effects and an underwater filter. |
| 🖥️ **16:9 fullscreen** | Starts fullscreen. Press **F11** to toggle. |
| 🎬 **Story videos** | Media Foundation playback with an MCI fallback. |

---

## 🎮 Gameplay

<div align="center">
<img src="docs/gameplay.gif" alt="Gameplay" width="70%">
</div>

### 🕹️ Modes

| Mode | What you do |
|---|---|
| **Levels** | Reach the door in each of the 10 caves. **3 stars** at 60% oil or more, **2 stars** at 30% or more. |
| **Survival** | Stay alive as long as you can. Oil is **hidden outside your light**. Hold your light on an enemy for **4 seconds** to dissolve it. |
| **Boss** | Unlocks after level 10. Burn the Umbra Keeper with your lantern light. |

### 👾 Enemies

| Enemy | Behavior |
|---|---|
| 🐛 **Crawler** | Patrols the ground. Touch it and you lose oil and get knocked back. |
| 🦇 **Bat** | Swoops through the air. Slow, but hard to dodge in tight rooms. |
| 👻 **Ghost** | Moves **only when your back is turned**. Keep it in front of you. |
| 🛢️ **Oil drop** | Not an enemy. Grab it to refill the lantern. |

> 💡 **Tip:** enemies freeze inside your light. Frozen enemies still hurt if you walk into them.

---

## 👹 The Boss

<div align="center">
<img src="docs/boss.jpg" alt="Boss fight" width="70%">
</div>

The **Umbra Keeper** guards the heart of the cave.

- 🔥 Keep it inside your lantern light to burn it (100 HP).
- 🌀 It hovers, telegraphs, then **dashes**.
- 🌑 It fires **shadow bolts**: 2 at first, 3 in phase 2.
- 💢 At **50 HP** it becomes **enraged** and spawns minions.
- 😵 It staggers at HP thresholds, which is your chance to burn it.

---

## 🖼️ Screenshots

<table>
<tr>
<td align="center"><img src="docs/menu.jpg" alt="Menu"><br><b>Main menu</b></td>
<td align="center"><img src="docs/levels.jpg" alt="Level select"><br><b>Level select</b></td>
</tr>
<tr>
<td align="center"><img src="docs/level.jpg" alt="Level"><br><b>In a cave</b></td>
<td align="center"><img src="docs/survival.jpg" alt="Survival"><br><b>Survival mode</b></td>
</tr>
<tr>
<td align="center"><img src="docs/pause.jpg" alt="Pause"><br><b>Pause</b></td>
<td align="center"><img src="docs/settings.jpg" alt="Settings"><br><b>Settings</b></td>
</tr>
</table>

### 💀 When the lantern goes out

<div align="center">
<img src="docs/death.gif" alt="Death animation" width="60%">
</div>

The fire flares up, collapses into the dark, and the music drops underwater, right before the death panel opens.

---

## ⌨️ Controls

| Action | Keys |
|---|:---:|
| Move | <kbd>←</kbd> <kbd>→</kbd> or <kbd>A</kbd> <kbd>D</kbd> |
| Jump | <kbd>Space</kbd> / <kbd>↑</kbd> / <kbd>W</kbd> |
| Restart level | <kbd>R</kbd> |
| Pause | <kbd>P</kbd> or <kbd>Esc</kbd> |
| Fullscreen | <kbd>F11</kbd> |
| Menus | <kbd>Enter</kbd> or the mouse |
| Unlock all levels (testing) | <kbd>U</kbd> in level select |

The **Settings** menu has music and sound-effect volume. They are saved in `settings.dat`. Progress is saved in `progress.dat`.

---

## 🚀 Quick start

**Requirements:** Windows, [Visual Studio](https://visualstudio.microsoft.com/) with *Desktop development with C++*, and VS Code with the *C/C++* extension.

```text
1. Clone the repo
     git clone https://github.com/Kareem-Hany-77/lantern-keeper.git
2. Open the folder in VS Code
3. Press F5
```

Or run `build_game.bat` from a Developer Command Prompt. It compiles `main.cpp` and every `.cpp` under `src/`.

📦 **Share it with friends:** run `make_release.bat`. It builds `release\LanternKeeper.zip` with everything needed to play.

> The story videos are `assets/video/intro.mp4` and `outro.mp4`. H.264 is recommended. If a video does not play, check `video_log.txt`.

---

## 🧰 For developers

<details>
<summary><b>📁 Project layout</b></summary>

```text
main.cpp                  entry point, GLUT setup
build_game.bat            builds everything under src/
make_release.bat          packs a release zip
src/
├── audio/      sound engine and software mixer
├── core/       config, input, game state
├── entities/   player, enemies, boss
├── gameplay/   play loop, death animation
├── physics/    collision
├── render/     shapes, sprites, glow
├── ui/         menu, HUD, text, panels
├── video/      story video playback
└── world/      levels, tiles, background
assets/
├── fonts/      glyph atlases and license
├── sounds/     music and effects
├── video/      intro.mp4, outro.mp4
└── loading.jpg, cave_bg.tga, rock.tga
tools/make_font_atlas.py  regenerates the font atlases
docs/                     README images
```

One file per feature, so changes stay small.

</details>

<details>
<summary><b>🗺️ Editing levels</b></summary>

Levels are text maps of **24 × 14** tiles (40 px each, a 960 × 540 world), in `src/world/level_data_a.cpp` (levels 1-5) and `level_data_b.cpp` (levels 6-10, plus the survival arena and boss map).

| Glyph | Meaning |
|:---:|---|
| `#` | solid block |
| `=` | ledge |
| `P` | player start |
| `D` | door |
| `c` | crawler |
| `b` | bat |
| `g` | ghost |
| `o` | oil drop |

</details>

<details>
<summary><b>🔤 Fonts and the text renderer</b></summary>

Titles use **Cinzel Bold**, small text uses **Alegreya Sans Medium**. Both are baked into glyph atlases (`assets/fonts/display.tga`, `body.tga`) with metrics in `src/ui/font_data.cpp`.

To change the fonts:

```bash
python tools/make_font_atlas.py display.ttf body.ttf
```

If the atlases are missing the game falls back to GLUT bitmap fonts. Both fonts are under the SIL Open Font License (see `assets/fonts/FONTS_LICENSE.txt`).

</details>

<details>
<summary><b>🔥 Death animation and audio</b></summary>

`src/gameplay/death_fx.cpp` runs the lantern-fire death: flare, hold, shrink, dark. The music goes underwater at the first frame, the death sound lands with the shock ring, and the death panel opens right after.

The underwater effect lives in `src/audio/mixer.cpp` (half-speed pitch, low-pass filter, slight wobble).

</details>

<details>
<summary><b>🎚️ Tuning numbers</b></summary>

Most gameplay numbers sit in `src/core/config.h`, such as the freeze distance, hit damage, dissolve time and star thresholds. Per-level tweaks are in `src/world/level_tuning.cpp`.

</details>

---

<div align="center">

**🏮 Keep the fire alive. 🏮**

</div>
