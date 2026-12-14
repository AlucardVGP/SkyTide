# Sky Tide

Sky Tide is a 2D vertical scrolling shooter developed in C using Raylib.
The goal is to destroy enemy planes and survive as long as possible.
The player starts with 3 lives and earns 100 points for each enemy destroyed.

## How to Play

Run SkyTide.exe to start the game.

- Arrow keys: Move
- Spacebar: Shoot
- R: Restart after losing all lives
- ESC: Exit the game

## Developer Guide

Requirements:
- CMake 3.24 or higher
- Visual Studio with C development tools

Raylib, AIV-Collections (xvector) and CLove-Unit are included in the vendor folder.

Open the Visual Studio x64 Developer Command Prompt in the project folder and run:

```
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

The executable will be available in the build folder.