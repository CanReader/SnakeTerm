# Snake — Terminal Edition

> A compact, configurable, terminal-based Snake game written in modern C++.

This is a small, hackable implementation of the classic Snake game that runs in your terminal. It supports WASD and arrow-key controls, flexible visual settings, wrap-around (disable borders), and a variety of command-line options so you can tweak the gameplay experience instantly.

---

## Highlights

- Tiny, single-binary game (no heavy deps).
- Configurable at runtime via command-line flags (speed, glyphs, RNG seed, border behavior, and more).
- Supports both WASD and Arrow keys. Restart/quit on game over.
- Optional auto-restart and control inversion for extra challenge.

---

## Build

Requirements

- A recent GCC (g++) or Clang with C++17 support.
- Make or CMake (both supported — the repo contains a small `Makefile` and a `CMakeLists.txt`).

Quick build using the provided Makefile:

```bash
make -j$(nproc)
```

Or with CMake (out-of-source build):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

The resulting executable is `./snake` (or `build/snake` when built with CMake).

---

## Run and basic controls

Run the game:

```bash
./snake
```

Controls (in game):

- Move: W A S D or Arrow keys (Up / Left / Down / Right)
- On game over: press `r` to restart or `q` to quit (unless `--auto-restart` is enabled)

Tip: run in a monospace terminal large enough to comfortably show the map (default map is 20×20).

---

## Command-line options

The game supports many runtime options — here are the most useful ones. You can pass them when starting the executable.

| Flag | Arg | Description | Example |
|------|-----|-------------|---------|
| `--speed` | ms | Frame delay in milliseconds (smaller = faster). Default 200 | `--speed 100` |
| `--body` | char | Snake body character | `--body #` |
| `--head-w` | char | Head glyph when moving west (left) | `--head-w <` |
| `--head-n` | char | Head glyph when moving north (up) | `--head-n ^` |
| `--head-e` | char | Head glyph when moving east (right) | `--head-e >` |
| `--head-s` | char | Head glyph when moving south (down) | `--head-s v` |
| `--head` | 4chars | Provide all 4 head chars in order W N E S (e.g. `"<^>v"`) | `--head '<^>v'` |
| `--food` | char | Food glyph | `--food *` |
| `--seed` | num | RNG seed (0 = use time) | `--seed 42` |
| `--hide-score` | - | Hide the score display | `--hide-score` |
| `--auto-restart` | - | Automatically restart when game over | `--auto-restart` |
| `--invert-controls` | - | Invert WASD and arrow mappings for a challenge | `--invert-controls` |
| `--disable-borders` | - | Enable wrap-around (pass through one edge to appear on the opposite edge) | `--disable-borders` |
| `-h, --help` | - | Show help and exit | `-h` |

Examples

```bash
# slightly faster, custom look
./snake --speed 120 --body '@' --head '<^>v' --food '$'

# auto-restart, wrap-around
./snake --auto-restart --disable-borders
```

---

## Defaults

- Map: 20 × 20
- Default speed: 200 ms per frame
- Default glyphs: body `@`, head `< ^ > v`, food `*`

You can change all of the above using the command-line switches.

---

## Implementation notes (for tinkerers)

- Input thread: the project uses a small background thread to consume stdin and update the snake direction without blocking the main loop.
- Non-canonical terminal mode: the program turns off canonical input so single keystrokes (including arrow sequences) are readable immediately.
- Settings: runtime configuration is stored in `runtime_config.cpp/h` and consumed by `snake.cpp`, `input.cpp` and `snake_map.cpp`.

If you want to add new settings, update `runtime_config.h` and wire the new setting into the appropriate files.

---

## Contributing

Pull requests welcome. Keep changes small and focused. If you add new command-line options, please also update this README and add a short usage example.

---

## License

This project is provided as-is for learning and tinkering. Add your preferred license file if you plan to distribute.

---

## Demo

Below is a placeholder for a demo GIF. Add a `assets/demo.gif` file (or change the path) to show a short gameplay animation here.

![Gameplay demo](assets/demo.gif)

Enjoy! 🚀
