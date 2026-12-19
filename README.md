# CSC4118 - Computer Graphics Project

An interactive 2D scene built with **C++**, **OpenGL** and **GLUT**. It has a **Day mode** and a **Night mode** that share the same landscape (mountains, waterfall, river, houses, tent, big tree) while the sky and lighting change.

## Preview

| Day Mode | Night Mode |
|:---:|:---:|
| ![Day mode](screenshots/day-mode.png) | ![Night mode](screenshots/night-mode.png) |

## Features

- Day and night scenes, switchable at runtime (`1` / `2`)
- **Day sky:** moving sun, drifting clouds, flying kites, birds, and a rainbow
- **Night sky:** glowing full moon, 5-pointed twinkling stars, dark cloud, and a passing rocket
- **Shared landscape:** layered mountains & midground hills, animated waterfall with bubbles, river with sailing ships, wind turbine on the shore, wooden fences, and a big tree with a layered teal canopy
- **Lighting (`f` / `n` / `o`):** glowing lantern glass panes in both Day and Night modes, plus glowing house windows and tent entrance light in Night mode
- **Night extra:** floating `"Zzz"` sleeping animation above the tent (Night mode only)
- **Sound effect:** looping waterfall audio (`waterfall.wav`) via `8` / `0`

## Key-Press Controls (Same in Both Day & Night)

| Key | Action | Owner |
| :---: | :--- | :--- |
| **`1`** | Switch to **Day Mode** (stops current sound) | Shared |
| **`2`** | Switch to **Night Mode** (stops current sound) | Shared |
| **`8`** | Play & loop **waterfall sound** (`waterfall.wav`) | Shared |
| **`0`** | **Stop** sound | Shared |
| **`f`** | Turn **lights off** (lanterns, tent shadow, house windows) | Pranjoy & Rayeen |
| **`n`** / **`o`** | Turn **lights on** | Pranjoy & Rayeen |
| **`s`** | Stop **sun** | Sarita |
| **`r`** | Move **sun** | Sarita |
| **`k`** | Stop **kites** | Sarita |
| **`l`** | Move **kites** | Sarita |
| **`c`** | Stop / Start **clouds** (toggle) | Sarita |
| **`a`** | Move **rocket** forward | Sarita |
| **`d`** | Move **rocket** backward | Sarita |
| **`t`** | Start **wind turbine** | Pranjoy |
| **`p`** | Stop **wind turbine** | Pranjoy |
| **`b`** | Stop **ship** | Pranjoy |
| **`m`** | Move **ship** | Pranjoy |
| **`w`** | Stop / Start **waterfall** & bubbles (toggle) | Pranjoy |
| **`ESC`** | **Exit** program | Shared |

## Project Structure

```
Computer Graphics Project/
├── CG project.cpp       # Full Windows C++/OpenGL/GLUT source code
├── CG-project-mac.cpp   # macOS-compatible source code
├── waterfall.wav        # Waterfall sound effect
├── screenshots/
│   ├── day-mode.png
│   └── night-mode.png
├── .gitignore
└── README.md
```

## Project Architecture

`CG project.cpp` follows the standard GLUT pattern: shared helpers, member-organized draw functions, and core GLUT callbacks (`display`, `reshape`, `keyboard`, `update`, `main`).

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

    N["keyboard()"] --> R["Toggle flags, switch scene, play or stop sound"]
    R -. "read by" .-> F
```

### Member Breakdown (`CG project.cpp`)

| Member | Zone | Exact Functions / Parts | Lines |
| :--- | :--- | :--- | :---: |
| **Member 1 (Sarita)** | Sky (Day & Night) | `drawDaySky`, `drawRainbow`, `drawCloud`, `drawBird`, `drawKite`, `drawNightSky`, `drawStarLarge`, `drawStarSmall` | **410** |
| **Member 2 (Mahin)** | Mountains & Back Hills | `drawMountainsAndBackHills`, `drawBackTree` (×4) | **228** |
| **Member 3 (Pranjoy)** | Bottom-Left: Village, Water & Boats | Left shore land, `drawHouse` (×2), `drawWindTurbine`, `drawRiver`, `drawWaterfallAndBubbles`, `drawShip` (×2) | **338** |
| **Member 4 (Rayeen)** | Bottom-Right: Campsite & Big Tree | `drawRightHillAndTree`, `drawTreeTrunkAndBranches`, `drawTreeLeaves`, `drawTent`, `drawTentLightShadow`, `drawSleepZ`, `drawLantern` (×2), `drawFence` (×4), `drawCampsiteProps` | **531** |
| **Shared / Mixed** | Core & Multi-Member | `scene`, `lightOn`, `drawCircle`, `drawTransparentCircle`, `setColor`, `drawLanternLights`, `drawLandscape`, `display`, `reshape`, `keyboard`, `update`, `main` | **327** |

### Draw order (back to front)

`drawLandscape()` paints in painter's-algorithm order. Objects drawn later appear in front.

```mermaid
flowchart LR
    S["Sky (day or night)"] --> L1["1. Mountains & midground hills"]
    L1 --> L2["2. Waterfall & bubbles"]
    L2 --> L3["3. Right hill cliff & big tree"]
    L3 --> L4["4. Left shore, houses & wind turbine"]
    L4 --> L5["5. Lantern light & river"]
    L5 --> L6["6. Fences, tent, Zzz & lanterns"]
    L6 --> L7["7. Ships & background pine trees"]
```

There is no depth buffer. Layering is controlled only by the order of the draw calls, so a new object has to be placed at the right point in `drawLandscape()`.

## Build and Run

### Windows

Build with a GLUT or freeglut setup (for example Code::Blocks or MinGW) and link `freeglut`, `opengl32`, `glu32` and `winmm`:

```bash
g++ "CG project.cpp" -o "CG project.exe" -lfreeglut -lopengl32 -lglu32 -lwinmm
```

Keep `waterfall.wav` in the same folder as the executable.

### macOS

```bash
g++ CG-project-mac.cpp -o cg -framework GLUT -framework OpenGL -Wno-deprecated
./cg
```

Needs Xcode Command Line Tools (`xcode-select --install`). GLUT and OpenGL come with macOS.

## Tech Stack

C++ · OpenGL (fixed-function, immediate mode) · GLUT

## Credits

- **Waterfall sound:** ["Flowing Water"](https://pixabay.com/sound-effects/nature-flowing-water-246403/) by Creator Creative_Spark on [Pixabay](https://pixabay.com/). Used under the [Pixabay Content License](https://pixabay.com/service/license-summary/). The original MP3 was converted to WAV (`waterfall.wav`) for use in this project.

## Authors

- Sarita Islam Usmita
- Iqbal Chowdhury Mahin
- Pranjoy
- MD. Rayeen Rahman Jumma
