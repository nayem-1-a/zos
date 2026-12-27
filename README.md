# ZOS

ZOS (Universal Operating System) is an ambitious hybrid OS project exploring a unified application and computing experience across desktop and mobile devices.

## Current status

The repository contains an early C++17 ZOS desktop prototype. It provides:

- Host hardware detection
- A system status view
- A registered application catalog
- Runtime capability reporting
- An interactive desktop shell

The first Debian-based desktop image build pipeline is being added. Until its clean build and QEMU boot checks pass, ZOS should not be described as a verified bootable operating system. Windows, Android, and Apple runtime support remains a research goal; these are not currently implemented host compatibility runtimes.

## Build the C++ prototype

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

## Build the live desktop image

See [the live-image build and QEMU test guide](docs/bootable-image.md) and [ADR 0001](docs/adr/0001-linux-desktop-image.md). The build uses Debian 13 (Trixie), amd64, Debian's Linux kernel, and an Xfce desktop. The current recipe is repeatable but not yet guaranteed to produce byte-identical ISO files across dates.

## Project layout

- `src/core`: ZOS core application and platform definitions
- `src/hal`: hardware abstraction layer
- `config`: live-image package selection and image customizations
- `scripts`: image build and QEMU smoke-test scripts
- `tests`: C++ tests
- `docs`: architecture, platform, vision, and collaboration documents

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

## Roadmap

The implementation priorities are:
1. Maintain a reproducible and tested core prototype.
2. Validate a Linux-based desktop foundation.
3. Develop a mobile feasibility prototype.
4. Evaluate application compatibility runtimes individually.
5. Build a sustainable open-source contributor community.

**ZOS — One OS. All Apps. One Ecosystem.**
