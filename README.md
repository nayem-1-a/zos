# ZOS — Universal Operating System

**One OS. All Apps. One Ecosystem.**

ZOS is an early-stage project exploring a unified computing environment built on a Linux foundation, with separate compatibility technologies for Linux, Windows, and Android applications.

> **Current status:** ZOS is a small C++17 host-information prototype. It is not yet a bootable operating system, Linux distribution, desktop environment, or application-compatibility platform. Those are future milestones and will be implemented and tested incrementally.

## Project goals

- Establish a reliable Linux-based desktop foundation.
- Build modular ZOS system services and a hardware abstraction layer.
- Support native Linux applications.
- Evaluate Windows compatibility through Wine.
- Evaluate Android compatibility through Waydroid where supported.
- Develop a consistent desktop experience and application-management tools.
- Treat security, maintainability, and hardware support as core requirements.

Apple-platform compatibility is research-only and subject to technical, legal, licensing, and authorization constraints.

## Repository layout

```text
.
├── docs/                 # Vision, architecture, and platform plans
├── src/
│   ├── core/             # ZOS core prototype
│   └── hal/              # Host hardware-information abstraction
├── CMakeLists.txt
└── README.md
```

## Build the current prototype

### Requirements

- CMake 3.16 or newer
- A C++17-compatible compiler (GCC, Clang, or MSVC)

### Configure and build

```sh
cmake -S . -B build
cmake --build build --config Release
```

### Run

On Linux and macOS:

```sh
./build/zos-core
```

On Windows with a multi-configuration generator:

```powershell
.\build\Release\zos-core.exe
```

The current program reports host operating-system and CPU information. It does not boot hardware or manage processes, memory, devices, or applications as an operating system would.

## Development principles

- Build small, testable increments.
- Keep the prototype distinct from future OS functionality.
- Prefer documented interfaces and modular components.
- Validate changes with automated builds and tests.
- Do not claim compatibility until it has been demonstrated by tests.

## Documentation

- [Project vision](docs/vision.md)
- [System architecture](docs/architecture.md)
- [Platform strategy](docs/platforms.md)

## License

No license has been selected yet. Until a license is added, the repository should not be assumed to grant broad permission to reuse, modify, or redistribute its contents.