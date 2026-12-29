# ZOS Repository Structure

This document describes the current repository and the intended growth path. It is deliberately additive: Phase 0–1 must not mass-move, rename, or delete working files.

## 1. Current layout

```text
zos/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   ├── PULL_REQUEST_TEMPLATE.md
│   └── workflows/
│       ├── build.yml
│       ├── desktop-package-tests.yml
│       ├── live-image.yml
│       ├── mobile-prototype.yml
│       └── runtime-prototypes.yml
├── config/
│   ├── bootloaders/
│   ├── includes.chroot/
│   └── package-lists/
├── docs/
│   ├── adr/
│   ├── architecture.md
│   ├── bootable-image.md
│   ├── hybrid-architecture.md
│   ├── repository-structure.md
│   ├── platforms.md
│   └── ...
├── mobile/android/
├── scripts/
│   ├── build-live-image.sh
│   ├── test-live-image-qemu.sh
│   └── ...
├── src/
│   ├── core/
│   └── hal/
├── tests/
├── tools/
├── CMakeLists.txt
├── LICENSE
├── README.md
├── CONTRIBUTING.md
└── SECURITY.md
```

## 2. Ownership boundaries

| Path | Responsibility | Change policy |
|---|---|---|
| `.github/workflows` | CI, cross-platform builds, image and prototype validation | Keep workflows focused; require evidence from their runs |
| `config` | Live-image bootloader, package selection, and image customizations | Treat as image-build input; validate through clean image builds |
| `docs/adr` | Accepted architecture decisions and their trade-offs | Add a new ADR when a foundational decision changes |
| `docs` | Architecture, platform, build, testing, and contributor documentation | Keep claims aligned with verified implementation |
| `mobile/android` | Android-hosted mobile feasibility application | Do not describe it as a bootable mobile OS |
| `scripts` | Reproducible build, QEMU, emulator, and fixture helpers | Use strict error handling; never modify the host package database |
| `src/core` | Portable C++17 user-space core and service prototypes | Keep host-independent interfaces testable |
| `src/hal` | Hardware and host capability abstraction | Add platform-specific behavior behind explicit interfaces |
| `tests` | C++ and Python automated tests plus controlled fixtures | Every new behavior should add focused coverage |
| `tools` | Development utilities and isolated package fixtures | Keep test tools away from host system state |

## 3. Intended growth (additive)

Create new directories only when a concrete implementation needs them:

- `platforms/desktop`: desktop-only adapters and packaging integration.
- `platforms/mobile`: mobile BSP and device-specific integration.
- `runtime/linux`, `runtime/windows`, `runtime/android`: independently tested runtime adapters.
- `framework`: stable public application APIs and SDK.
- `ui/desktop` and `ui/mobile`: device-specific presentation layers.
- `kernel/research`: isolated kernel experiments, not part of the supported image build.

The current `src/core/runtime.*` files remain in place until a separately reviewed migration proves that moving them is necessary and preserves all build/test behavior.

## 4. Dependency direction

- `src/core` may depend on documented HAL interfaces, not on desktop widgets or Android framework classes.
- `src/hal` exposes portable capability interfaces; platform implementations stay isolated.
- UI and runtime adapters consume core APIs; core must not depend on UI.
- Experimental kernel work must not become a dependency of the production Debian image.
- Build scripts and tests must operate on explicit output/fixture directories.

## 5. Phase 0–1 preservation rules

1. Do not rewrite or delete the existing C++ prototype.
2. Do not rename current directories merely to match a future ideal tree.
3. Keep `main` protected and submit focused pull requests.
4. Run CMake/CTest, Python component tests, and relevant image/QEMU checks.
5. Update documentation and issue acceptance evidence in the same change.
6. Mark a milestone complete only after its acceptance criteria pass.
