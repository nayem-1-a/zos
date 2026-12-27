# ADR 0001: Linux desktop image foundation

- **Status:** Accepted for the first desktop image
- **Date:** 2026-12-27
- **Decision owners:** ZOS maintainers

## Context

The current ZOS repository is a C++ user-space prototype, not a bootable operating system. The first bootable milestone should use a maintained Linux distribution and kernel rather than attempting to create a kernel and hardware-driver stack from scratch.

## Decision

| Area | Decision |
|---|---|
| Base distribution | Debian 13 (Trixie) |
| Target architecture | x86_64 / Debian `amd64` |
| Kernel | Debian `linux-image-amd64` metapackage, resolved from the configured Debian archive at build time |
| Desktop | Xfce desktop task with LightDM |
| Image format | Hybrid bootable ISO |
| Image tooling | Debian `live-build`; `xorriso` and SquashFS tooling are build dependencies |
| Boot validation | QEMU x86_64 smoke test in GitHub Actions |
| Default archive components | `main` only |

## Kernel and update policy

ZOS does not maintain a forked kernel for this milestone. The Debian kernel metapackage selects the supported kernel from Debian 13's configured repositories. Rebuilding the image installs the currently published package versions, including available Debian security updates.

The image does not silently replace the running kernel. Kernel updates are delivered through a future, explicitly designed system-update workflow; that workflow is not implemented by this image builder.

## Licensing and firmware policy

The default image uses Debian's `main` archive component only. Non-free firmware, proprietary drivers, proprietary applications, and closed-source bundled components are excluded. This can mean that some physical devices, particularly hardware requiring non-free firmware, will not work out of the box.

Third-party package copyright and license notices remain those supplied by Debian and are available under `/usr/share/doc/*/copyright` in the image. ZOS-specific notices are installed at `/usr/share/doc/zos/THIRD-PARTY-NOTICES.md`.

## Reproducibility boundary

The repository pins the distribution codename, architecture, package-selection files, image tooling, and build commands. This makes the build procedure repeatable and reviewable.

It does **not** currently promise byte-for-byte identical ISO files: packages in the Debian archive can change between builds. Bit-identical rebuilds require a dated Debian snapshot and additional timestamp normalization; that is a future hardening task and must not be claimed until verified.

## Consequences

- The first image is a Debian-based ZOS development desktop, not a new kernel or a complete replacement for Windows, Android, macOS, or iOS.
- Debian provides the initial kernel, drivers, boot chain, and package infrastructure.
- Desktop UI and ZOS services can evolve independently on top of this base.
- Hardware support is constrained by the free-software-only archive policy.
