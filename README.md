# CHIP-8 Emulator

Just a CHIP-8 emulator for C++ practice.

## Compiling and Running

Compile:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

Run:

```bash
./build/chip8 <Scale> <Delay> <ROM>
```

## Reference

- [Writing a CHIP-8 Emulator (Austin Morlan)](https://austinmorlan.com/posts/chip8_emulator/)