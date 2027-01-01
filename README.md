# The Snake That Can't Pass Level 3

A pixel-art Snake in C with three levels, mystery boosters, and a third level that is harder than it looks.

![A snake on level 2 with a mystery star, rocks and the speed booster active](docs/screenshot.png)

## Team

| Student ID | GitHub | Contribution (parts worked on) |
| --- | --- | --- |
| F74151534 | GoblinInTheCave | Map system; snake movement and collision; game rules and levels; menu and keyboard input; smooth movement |
| F74156039 | coldwater0325 | Booster system; sound effects and music; pixel art and sprite drawing |

## Links

- **Playable game (itch.io):** coming soon
- **Code walkthrough video:** coming soon
- **1-minute showcase video:** coming soon

## About the Game

Choose the size of your map, eat enough food to clear each level, and try to survive all three. Every level is faster and has more rocks than the one before. Some of the food is a mystery star: it always helps you grow, but you only find out which booster is inside after you eat it.

## Controls

| Key | Action |
| --- | --- |
| W / A / S / D | Move up / left / down / right |
| 0-9, Backspace | Type the map size in the menu |
| Tab | Switch between width and length |
| Enter | Start the game, or go to the next level |
| P | Pause and continue |
| M | Sound off or on |
| Y / N | Play again, or quit, after the game ends |

## How to Build and Run

- **Language:** C
- **Compiler and library:** gcc and [Raylib](https://www.raylib.com/)
- **Platform tested on:** Windows, with MSYS2 (UCRT64)

**Install** (in the MSYS2 UCRT64 terminal)

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

The folder `C:\msys64\ucrt64\bin` must be in your `PATH`.

**Build** (in the root folder of this repository)

```
gcc src/main.c src/game.c src/render.c src/snake.c src/map.c src/booster.c src/audio.c -o snake -Wall -Wextra -lraylib
```

**Run**

```
.\snake
```

Run the game from the root folder, because it loads its images and sounds from `assets/`.

**Web version**

Install [Emscripten](https://emscripten.org/docs/getting_started/downloads.html) and build Raylib for the web ([guide](https://github.com/raysan5/raylib/wiki/Working-for-Web-(HTML5))). Change the two paths at the top of `build_web.bat`, `EMSDK_ENV` and `RAYLIB_SRC`, to match your computer. Then run these commands in the root folder:

```
.\build_web.bat
python -m http.server 8080 --directory web
```

Open `http://localhost:8080` in a browser.

## Features

### Basic Part

- **Map system**
  - The player types the width (5 to 40) and the length (5 to 25). They can be different.
  - The grid is a 2D array created with `malloc`, and it is freed when the game ends.
  - Food and obstacles are placed with `rand()`.
  - Hitting a wall, a rock or the snake's own body costs one life. The snake then starts again at the center, and the score is kept. The game is over when no lives are left.
  - Clearing all three levels wins the game. After a win or a loss, the player can play again or quit.
- **Booster system:** about 30% of the food is a mystery star. `rand()` picks one of three boosters when it is eaten, and the top bar shows which one it was.

| Booster | Effect |
| --- | --- |
| Speed Booster | The snake moves faster for 5 seconds |
| Size Reducer | The snake loses 3 segments, but never gets shorter than 3 |
| Extra Life | One more life, up to 5. The game starts with 3 |

### Extra Part

- **Three levels:** every level has a shorter step time and more obstacles. The food needed for a level depends on the map size (3 to 10).
- **Fair maps:** a recursive flood fill checks every new obstacle, so the free cells always stay connected. Food is not placed in dead ends when there is a better cell.
- **Pixel art:** 8x8 sprites with rotated corners, scaled without blur (Raylib textures).
- **Smooth movement:** the head and the tail slide between cells, although the rules still work cell by cell.
- **Turn queue:** two quick turns are remembered, so fast key presses are not lost.
- **Sound:** five sound effects and looping music (Raylib audio).

## Code Structure

| File | Purpose |
| --- | --- |
| `src/main.c` | Window, keyboard input and main loop |
| `src/game.c` | States, rules, levels, score and lives |
| `src/snake.c` | Snake body and movement |
| `src/map.c` | Grid memory, obstacles and food |
| `src/booster.c` | The three boosters |
| `src/render.c` | All drawing |
| `src/audio.c` | Sounds and music |
| `src/config.h` | All values that can be tuned, such as speed and lives |
| `build_web.bat`, `shell.html` | Web build script and its HTML page |
| `docs/SPEC.md` | Design document |

There are no global variables. The whole game state is in one `Game` struct, and functions receive a pointer to it. The rules never call Raylib, and the drawing code only reads the game state.

`test_booster.c`, `test_audio.c` and `test_window.c` are small programs that we used to test single parts.

## Tools and Libraries Used

- Raylib (graphics, sound and keyboard input)
- The C standard library
- Emscripten (web version)
- gcc (MSYS2), Visual Studio Code, Git and GitHub

## Use of Generative AI

We used Gemini (Google) and Claude (Anthropic) to learn how a program with several files works, to plan the project, and to write parts of the code.

- **Design:** Claude (Anthropic) wrote `docs/SPEC.md`. We made the design decisions.
- **Snake, map, game rules and input (F74151534):** Claude explained each step and gave code frames and hints, and many of the function bodies were then written by hand. Claude also wrote complete helper functions, and it reviewed and tested the code.
- **Boosters, sound and sprite drawing (F74156039):** parts of the code were written with Gemini and Claude. They are marked with `AI-assisted` comments.
- **README:** drafted by Claude and checked by us.

The comment at the top of each source file, or above each function, says which parts were written with AI and how we checked them. We checked the code by compiling with `-Wall -Wextra`, printing the map and the snake in an early text version, and playing the game.
