# CSC4118 - Computer Graphics Project

An interactive 2D scene built with **C++**, **OpenGL** and **GLUT**. It has a **Day mode** and a **Night mode** that share the same landscape (mountains, waterfall, river, houses, tent) while the sky and lighting change.

## Features

- Day and night scenes, switchable at runtime
- Day sky: moving sun, clouds, kites
- Night sky: blinking moon, twinkling stars, dark cloud, passing rocket
- Shared landscape: layered mountains, animated waterfall with bubbles, river with ships, swaying tree leaves, wind turbine, windwheel
- Night extras: glowing house windows, lantern light cones, butterfly, tent light
- Tent with floating "Zzz" sleeping animation
- Sound effects (waterfall, background music)

## Controls

Click the window first so it has keyboard focus.

| Key | Day mode | Night mode |
|---|---|---|
| `1` | Switch to Day | Switch to Day |
| `2` | Switch to Night | Switch to Night |
| `s` / `r` | Stop / resume sun | - |
| `b` / `n` | Stop / start ship | - |
| `k` / `l` | Stop / start kite | - |
| `f` / `n` | - | Lights off / on |
| `a` / `d` | - | Rocket forward / backward |
| `t` / `p` | Start / stop turbine | Start / stop turbine |
| `8` | Waterfall sound | Waterfall sound |
| `9` | Background music | Background music |
| `0` | Stop sound | Stop sound |
| `Esc` | Exit | Exit |

Switching scene with `1` or `2` also stops any playing sound.

## Project Architecture

The whole program lives in one source file, `CG-project-mac.cpp`. It follows the standard GLUT pattern: global state variables, draw functions that read that state, and callbacks that tie everything together.

### Runtime flow

```mermaid
flowchart TD
    A["main()"] --> B["glutInit and create window 1200x700"]
    B --> C["Register callbacks: display, reshape, keyboard, timer"]
    C --> D["glutMainLoop()"]

    D --> E["update() every 16 ms"]
    E --> F["Update animation variables"]
    F --> G["glutPostRedisplay()"]
    G --> H["display()"]
    G --> E

    H --> I{"scene"}
    I -- "1 (Day)" --> J["drawDaySky()"]
    I -- "2 (Night)" --> K["drawNightSky()"]
    J --> L["drawLandscape(false)"]
    K --> M["drawLandscape(true)"]

    N["keyboard()"] --> O{"scene"}
    O -- "1" --> P["dayKeyboard()"]
    O -- "2" --> Q["nightKeyboard()"]
    P --> R["Change flags, play or stop sound"]
    Q --> R
    R -. "read by" .-> F
```

### How the pieces connect

| Part | Role |
|---|---|
| **Global state** | Animation variables and flags (`sunX`, `rocketX`, `waterfallY`, `lightOn`, `sleepY`, ...) and the current `scene` (1 = Day, 2 = Night) |
| **`update()`** | Timer callback, runs about every 16 ms (about 60 FPS). Changes the state variables, calls `glutPostRedisplay()`, then re-registers itself |
| **`display()`** | Clears the screen, then draws the sky and landscape for the current `scene` |
| **`keyboard()`** | Handles scene switching, then forwards the key to `dayKeyboard()` or `nightKeyboard()` depending on the scene |
| **`reshape()`** | Sets the viewport and a fixed 2D world with `gluOrtho2D(0, 14, 0, 7.87)`, so the scene scales with the window |
| **Draw functions** | Each `drawX()` draws one object with `glBegin/glEnd` polygons. Many take an `isNight` flag to change colors |

The Day and Night scenes share the same landscape code. `drawLandscape(bool isNight)` draws all the same objects at the same coordinates and only switches colors and night-only elements.

### Code organization

Approximate line ranges in `CG-project-mac.cpp`:

| Section | Lines | Contents |
|---|---|---|
| Platform and sound setup | 1-35 | `#ifdef __APPLE__` includes and the macOS `PlaySound()` replacement |
| Global variables | ~42-93 | Animation state for sun, clouds, kites, moon, rocket, waterfall, leaves, ships, lights, butterfly, Zzz |
| Basic and object helpers | ~94-969 | `drawCircle`, `drawCloud`, `drawRainbow`, `drawKite`, `drawWindTurbine`, `drawHouse`, `drawGrass`, `drawFlower`, `drawStarLarge/Small`, `drawFence`, `drawBackTree`, `drawLantern`, `drawRock`, `drawShip`, `drawLeaf` |
| Tent | ~970-1052 | `drawTent`, `drawTentLightShadow`, `drawSleepZ` |
| Tree, butterfly, windwheel, hills | ~1053-1597 | `drawTreeTrunkAndBranches`, `drawTreeLeaves`, `drawButterfly`, `drawWindwheel`, `drawWaterfallHills` |
| Skies | ~1598-1820 | `drawDaySky`, `drawNightSky` |
| Landscape | ~1821-2543 | `drawLandscape(isNight)`, which composes the full scene |
| Core callbacks | ~2544-end | `display`, `reshape`, `dayKeyboard`, `nightKeyboard`, `keyboard`, `update`, `main` |

### Draw order (back to front)

`drawLandscape()` paints in painter's-algorithm order. Objects drawn later appear in front.

```mermaid
flowchart LR
    S["Sky (day or night)"] --> L1["1. Central mountain"]
    L1 --> L2["2. Midground hills"]
    L2 --> L3["3-4. Waterfall mountain, waterfall, bubbles"]
    L3 --> L4["5. Right hill foreground"]
    L4 --> L5["6-7. Grass, stones, main tree"]
    L5 --> L6["8-10. Houses, wind turbine"]
    L6 --> L7["11-12. Lantern light, river"]
    L7 --> L8["13-14. Rocks, fences, tent, Zzz"]
    L8 --> L9["15-16. Butterfly, windwheel, flowers"]
    L9 --> L10["17-19. Lanterns, ships, pine trees"]
```

There is no depth buffer. Layering is controlled only by the order of the draw calls, so a new object has to be placed at the right point in `drawLandscape()`.

### Sound

- **Windows:** uses the Windows `PlaySound()` from `winmm`.
- **macOS:** `PlaySound()` is replaced by a small function that loops `afplay` in the background, so the rest of the code stays unchanged on both platforms.
- Sound files `waterfall.wav` and `background_music.wav` are loaded by relative path, so they must be in the folder you run the program from.

## Build and Run

### macOS

```bash
g++ CG-project-mac.cpp -o cg -framework GLUT -framework OpenGL -Wno-deprecated
./cg
```

Needs Xcode Command Line Tools (`xcode-select --install`). GLUT and OpenGL come with macOS.

### Windows

Build with a GLUT or freeglut setup (for example Code::Blocks) and link `opengl32`, `glu32`, `freeglut` and `winmm`.

Keep the `.wav` files in the same folder as the executable.

## Tech Stack

C++ · OpenGL (fixed-function, immediate mode) · GLUT

## Notes

- Apple has deprecated OpenGL and GLUT, but the legacy functions used here still work on current macOS.
- `background_music.wav` is not included in this repository yet. Key `9` plays it only when the file is present.

## Credits

- **Waterfall sound:** ["Flowing Water"](https://pixabay.com/sound-effects/nature-flowing-water-246403/) by Creator Creative_Spark on [Pixabay](https://pixabay.com/). Used under the [Pixabay Content License](https://pixabay.com/service/license-summary/). The original MP3 was converted to WAV (`waterfall.wav`) for use in this project.

## Authors

- MD. Tanzimur Rahman
- MD. Rayeen Rahman Jumma
- Iqbal Chowdhury Mahin
- Sarita Islam Usmita
