# Star Fuel

Educational project for the C++ course (1st year, semester project).

A 2D top-down space shooter made with [raylib](https://www.raylib.com/).
Every shot costs fuel, every destroyed enemy refuels the ship.
Survive three levels and defeat three bosses to win.

![Gameplay](docs/screenshot.png)

## Controls

| Key | Action |
|---|---|
| Arrows / WASD | Move |
| Space (hold) | Shoot |
| Esc / P | Pause |
| Enter | Confirm |

## Download

Windows build: [Releases](https://github.com/peccatum-ignaviae/star-fuel/releases).
Unzip and run `StarFuel.exe` (keep the `assets` folder next to it).

## Build

1. Install [Visual Studio Build Tools 2022](https://visualstudio.microsoft.com/downloads/) (workload "Desktop development with C++") and [CMake](https://cmake.org/download/) 3.22 or newer.
2. Clone the repository and build:

```powershell
git clone https://github.com/peccatum-ignaviae/star-fuel.git
cd star-fuel
cmake -S . -B build
cmake --build build --config Release
.\build\Release\StarFuel.exe
```

raylib 6.2 is downloaded automatically by CMake during the first build (internet required).

## Libraries and assets

- [raylib 6.2](https://github.com/raysan5/raylib) (zlib license)
- Sprites and music: "Spaceship Shooter Environment" by Ansimuz (CC0)
- Sounds: "Sci-fi Sounds" by Kenney (CC0)
- Boss sprites: "Boss ships" by RSL Labs, [OpenGameArt](https://opengameart.org/content/boss-ships) (CC-BY-SA 3.0, modified)

Details: [`assets/CREDITS.txt`](assets/CREDITS.txt).

## Authors

Artem Sychov, Zakhar Novytskyi
