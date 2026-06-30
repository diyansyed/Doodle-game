# Doodle Jump Game

<p align="center">
  <img src="game.jpeg" alt="Doodle Jump Game Screenshot" width="420">
</p>

<p align="center">
  <b>A colorful SFML-powered Doodle Jump style game built in C++.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-17-blue?style=for-the-badge&logo=cplusplus" alt="C++">
  <img src="https://img.shields.io/badge/SFML-2.x-green?style=for-the-badge" alt="SFML">
  <img src="https://img.shields.io/badge/Platform-Windows-lightgrey?style=for-the-badge&logo=windows" alt="Windows">
</p>

## Overview

This is a simple arcade jumping game inspired by **Doodle Jump**. The player jumps from platform to platform, climbs as high as possible, avoids deadly red platforms, and tries to keep the score climbing.

The game is written in **C++** using the **SFML** graphics library.

## Features

- Smooth left and right player movement
- Keyboard controls with arrow keys and WASD
- Screen wraparound movement
- Normal platforms for jumping
- Red deadly platforms that end the game
- Auto-scrolling world as the player climbs
- Score tracking
- Game over messages for falling or touching a deadly platform
- Custom images, font, and bundled SFML DLL files

## Controls

| Key | Action |
| --- | --- |
| `Left Arrow` / `A` | Move left |
| `Right Arrow` / `D` | Move right |
| `Close Window` | Exit game |

## Project Structure

```text
Doodle Game/
|-- main.cpp
|-- game.jpeg
|-- doodle.exe
|-- images/
|   |-- doodle.png
|   |-- platform.png
|   |-- Dead_platform.png
|   `-- tile_0016.png
|-- font/
|   `-- ARIAL.TTF
|-- sound/
|   `-- jump.wav
`-- sfml-*.dll
```

## Requirements

To build the project from source, you need:

- C++ compiler such as **MinGW-w64**
- **SFML 2.x**
- Windows environment

The project folder already contains the required SFML DLL files for running the compiled executable on Windows.

## How To Run

### Option 1: Run the executable

If you are on Windows, run:

```powershell
.\doodle.exe
```

Make sure the `images`, `font`, `sound`, and SFML `.dll` files stay in the same folder as the executable.

### Option 2: Build from source

Example MinGW command:

```powershell
g++ main.cpp -o doodle.exe -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

Then run:

```powershell
.\doodle.exe
```

Depending on your SFML installation, you may need to add include and library paths:

```powershell
g++ main.cpp -o doodle.exe -I"path\to\SFML\include" -L"path\to\SFML\lib" -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

## Gameplay

Jump on green platforms to keep climbing. Each successful platform jump increases your score. As you move upward, platforms scroll down and new ones appear from the top.

Avoid the red platforms. Touching one ends the game instantly.

## Assets

The game uses local assets from:

- `images/` for the background, player, and platforms
- `font/` for the score and game over text
- `sound/` for audio assets

## Notes

- `main.cpp` currently loads `images/background.png`. If your background image is named `tile_0016.png`, rename it to `background.png` or update the path in the code.
- On Windows, `font/ARIAL.TTF` works even though the code loads `font/arial.ttf`. On case-sensitive systems, rename the file or update the path in `main.cpp`.

## Author

Made with C++ and SFML.
