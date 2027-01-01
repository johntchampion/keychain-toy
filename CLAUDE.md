# Keychain toy

`core/` holds all game code, `desktop/` runs it with SDL2, and `tests/` checks the core.

## Commands

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/desktop/keychain_toy
./build/desktop/keychain_toy --screenshot frame.bmp   # no window
```

## Rules for core code

These keep the code able to run on the chip.

- Never include SDL, ESP-IDF or operating system headers in `core/`.
- Count time in frames. Never read a clock.
- Allocate no memory while a game is running. The chip has 512 KB of internal memory and one frame uses 134,400 bytes of it.
- Make the single `Canvas` static.
- Store sprites and jingles as `constexpr` data, so they can stay in flash.
- Clip all drawing at the screen edges.
- Use names that explain themselves. Comment only on workarounds or anything surprising, and keep doc comments to a line.
- Give each function one job, and split files before they grow unwieldy.
