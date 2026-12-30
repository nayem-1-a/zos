# ZOS

ZOS (Universal Operating System) is an ambitious hybrid OS project exploring a unified application and computing experience across desktop and mobile devices.

## Current status

The repository contains an early C++17 ZOS user-space prototype and a Debian-based live-image build pipeline. The image recipe and QEMU validation are still being verified by CI; until the clean build and boot test pass, do not describe ZOS as a verified bootable operating system.

The initial graphical image uses Xfce, X11, LightDM, Thunar, and Xfce Terminal. ZOS desktop launch entries are provided through standard freedesktop `.desktop` files. The C++ application registry remains metadata-only and does not yet launch arbitrary application processes.

Windows, Android, and Apple compatibility are not general-purpose implemented runtimes. See the platform and runtime feasibility notes before making compatibility claims.

## Architecture and project structure

- [Hybrid architecture and kernel evolution](docs/hybrid-architecture.md)
- [Repository structure and preservation policy](docs/repository-structure.md)
- [ADR 0002 — Hybrid architecture decision](docs/adr/0002-hybrid-architecture.md)

ZOS starts with the Debian/Linux foundation and evolves its own user-space platform in stages. Independent kernel work remains isolated research; it is not part of the current bootable image.

## Build the C++ prototype

ZOS uses CMake 3.16 or newer:

```sh
cmake -S . -B build
cmake --build build
./build/zos-core
```

Run `zos-core --help` for command-line options.

Start the interactive command-shell prototype:

```sh
./build/zos-core --desktop
```

## Test

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Run desktop/package component tests:

```sh
python3 -m unittest discover -s tests -p 'test_desktop_entries.py' -v
python3 -m unittest discover -s tests -p 'test_zos_pkg.py' -v
```

## Build the live desktop image

See [the live-image build and QEMU test guide](docs/bootable-image.md) and [ADR 0001](docs/adr/0001-linux-desktop-image.md). The build uses Debian 13 (Trixie), amd64, Debian's Linux kernel, and an Xfce desktop. The current recipe is repeatable but not yet guaranteed to produce byte-identical ISO files across dates.

## Desktop and package prototypes

- [Graphical desktop shell and manual smoke test](docs/desktop-shell.md)
- [Application registry and launch status](docs/application-launching.md)
- [Linux package-management design and fixture prototype](docs/package-management.md)

The package fixture tool is restricted to a dedicated directory under the system temporary directory. It is not a production package manager and does not modify APT/dpkg.

## Mobile and compatibility feasibility

- [Android ARM64 emulator prototype](docs/mobile-feasibility.md)
- [Wine/Proton and Waydroid evaluation](docs/runtime-feasibility.md)

The Android prototype is an app running inside Android, not a bootable ZOS mobile OS. Wine and Waydroid support must be validated independently for each host and application.

## Cross-platform experience

- [Detailed six-platform feature catalogue](docs/platform-feature-catalogue.md)
- [Cross-platform OS feature matrix](docs/os-feature-matrix.md)
- [Unified ZOS experience specification](docs/unified-experience.md)
- [Cross-platform feature roadmap](docs/platform-feature-roadmap.md)

These documents map ideas from Windows, Android, Zorin OS, Winux-style Linux desktops, iOS, and macOS into original ZOS capabilities. They distinguish specified features from implemented and validated functionality; they do not claim universal application compatibility.

## Project layout

- `src/core`: ZOS core application and platform definitions
- `src/hal`: hardware abstraction layer
- `config`: live-image package selection and image customizations
- `scripts`: image build, QEMU smoke test, and package fixture helpers
- `tools`: fixture-only package-management prototype
- `tests`: C++ and component tests
- `docs`: architecture, platform, runtime, vision, and collaboration documents

## License

Unless a file states otherwise, the original ZOS code in this repository is licensed under the GNU General Public License v2.0 or any later version (GPL-2.0-or-later). See [LICENSE](LICENSE). Third-party components retain their own licenses and notices.

## Collaboration

ZOS welcomes focused, reviewable contributions. Start with:

- [Contributing guide](CONTRIBUTING.md)
- [Code of Conduct](CODE_OF_CONDUCT.md)
- [System architecture](docs/architecture.md)
- [Platform strategy](docs/platforms.md)
- [Collaboration roadmap](docs/collaboration-roadmap.md)
- [Google technology evaluation strategy](docs/google-technology-strategy.md)
- [License decision record](docs/license-decision.md)

ZOS is an independent project. References to Google projects describe technologies being evaluated; they do not imply Google sponsorship, endorsement, or participation.

**ZOS — One OS. All Apps. One Ecosystem.**
