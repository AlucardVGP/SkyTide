# Sky Tide

Sky Tide is a 2D vertical scrolling shooter developed in C using Raylib.
The goal is to destroy enemy planes and survive as long as possible.
The player starts with 3 lives and earns 100 points for each enemy destroyed.

## How to Play

Extract the game folder and run SkyTide.exe. Select Gioca to start or Esci to quit.
Use Up and Down to select a menu option and Enter to confirm.

Every fourth kill drops a pickup. POW gives you triple shots for 9 seconds. The red arrow grants an extra life. After 12 kills, defeat the boss to earn 1,500 points and advance to the next wave.

- Arrow keys: Move
- Spacebar: Shoot
- R: Restart from the Game Over screen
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
