# Keychain toy

A desktop stand-in for a keychain-size game console: a 280x240 screen, eight buttons, a scroll wheel and a one-note buzzer. The game code in `core/` knows nothing about the computer, so ESP32 firmware can reuse it unchanged.

## Setup

Needs a C++17 compiler, CMake 3.20 or newer, and SDL2. On a Mac:

```bash
xcode-select --install   # skip if already installed
brew install cmake sdl2
```

Build, test and run from the project root:

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/desktop/keychain_toy
```

Save one frame as an image without opening a window:

```bash
./build/desktop/keychain_toy --screenshot frame.bmp
```

## Controls

| Device | Computer |
| --- | --- |
| D-pad | Arrow keys |
| A / B | X / Z |
| Left / right shoulder | A / S |
| Scroll wheel up / down | Mouse wheel, or `]` / `[` for one click at a time |
| Quit | Escape or close the window |

See [PLAN.md](PLAN.md) for the build plan.
