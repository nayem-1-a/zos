# zos
ZOS (Universal Operating System) is an ambitious hybrid OS project designed to bring Android, Windows, Linux, and potentially Apple platform applications into one unified ecosystem.

## Current status

The repository contains an early C++17 ZOS desktop prototype. It provides:

- Host hardware detection
- A system status view
- A registered application catalog
- Runtime capability reporting
- An interactive desktop shell

ZOS is not a bootable operating system yet. Windows, Android, and Apple runtime
support is represented explicitly, but not implemented as host compatibility
runtimes.

## Build

ZOS uses CMake 3.16 or newer:

```sh
cmake -S . -B build
cmake --build build
./build/zos-core
```

Run `zos-core --help` for command-line options.

Start the interactive desktop prototype:

```sh
./build/zos-core --desktop
```

## Test

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Project layout

- `src/core`: ZOS core application and platform definitions
- `src/hal`: hardware abstraction layer
- `tests`: C++ tests
- `docs`: architecture, platform, and vision documents

## Roadmap

The implementation priorities are shared core services, a bootable Linux-based
foundation, desktop and mobile prototypes, compatibility runtimes, and a unified
application ecosystem.
